#pragma once

#include "../../memory/memory_common.h"
#include "../../memory/memory_manager_dod.h"
#include "../../memory/memory_buffer_selection_pod.h"
#include "../../memory/views/swap_view.h"
#include "../../memory/views/single_element_view.h"
#include "../../memory/views/strategies.h"
#include "../i_native_task.h"
#include "transform_logic_traits.h"
#include <algorithm>
#include <memory>
#include <type_traits>
#include <godot_cpp/variant/vector3.hpp>

namespace ideam::core {
template<typename T>
struct alignas(64) EulerIntegrationTransformLogic {
    using ValueType       = T;
    using DefaultStrategy = FlatStrategy;
    // We use SwapView so we can safely read T and write T+1
    using DefaultView     = SwapView<ValueType, DefaultStrategy>;

    // --- DOD Contract Requirements ---
    static constexpr ViewCapability required_capabilities = ViewCapability::LINEAR_ACCESS | ViewCapability::SWAP_ACCESS;
    static constexpr BufferLayoutType required_layouts    = BufferLayoutType::ANY_LINEAR;
    static constexpr DataType required_types              = DataType::ANY_NUMERIC | DataType::GODOT_VECTOR_TYPES;
    
    // --- Explicit Spatial Contracts ---
    static constexpr size_t dimensions = 0; // Point-based lookup
    static constexpr bool requires_static_kernel = false;
    static constexpr size_t kernel_size = 0;
    
    static constexpr size_t transient_workspace_bytes     = 0;

    static constexpr std::string_view display_name = "Euler Integration";
    static constexpr std::string_view ui_category  = "Spatial";

    // --- Configuration ---
    uint32_t position_buffer_id = INVALID_ID; // The Primary View
    uint32_t velocity_buffer_id = INVALID_ID; // The Secondary View

    float time_scale = 1.0f;

    static godot::Array get_ui_properties() {
        godot::Array props;

        godot::Dictionary time_prop;
        time_prop["name"] = "time_scale";
        time_prop["type"] = godot::Variant::FLOAT;
        time_prop["hint"] = godot::PROPERTY_HINT_NONE;
        time_prop["hint_string"] = "suffix:x"; // Visual indicator for multiplier
        props.push_back(time_prop);

        godot::Dictionary pos_prop;
        pos_prop["name"] = "position_buffer_id";
        pos_prop["type"] = godot::Variant::INT;
        pos_prop["hint_string"] = "buffer_option";
        props.push_back(pos_prop);

        godot::Dictionary vel_prop;
        vel_prop["name"] = "velocity_buffer_id";
        vel_prop["type"] = godot::Variant::INT;
        vel_prop["hint_string"] = "buffer_option";
        props.push_back(vel_prop);

        return props;
    }
    
    [[nodiscard]] inline uint32_t get_target_buffer_id() const {
        return position_buffer_id;
    }

    void apply_properties(const godot::Dictionary& p_props) noexcept {
        if (p_props.has("time_scale")) {
            time_scale = static_cast<float>(p_props["time_scale"]);
        }
        if (p_props.has("position_buffer_id")) {
            position_buffer_id = static_cast<uint32_t>(p_props["position_buffer_id"]);
        }
        if (p_props.has("velocity_buffer_id")) {
            velocity_buffer_id = static_cast<uint32_t>(p_props["velocity_buffer_id"]);
        }
    }

    /**
     * execute_range
     * Intra-task parallel slice entry point invoked by TaskGraphDOD via WorkerThreadPool
     * on cache-line-aligned [p_start, p_start + p_count) chunks when a single wave node
     * processes a large entity buffer.
     */
    template <typename T_View, typename T_Strategy>
    inline void execute_range(const TaskContextPOD& context, T_View& pos_view, int64_t p_start, int64_t p_count) const {
        if (p_count <= 0) return;

        const float dt = static_cast<float>(context.delta) * time_scale;

        const GrantPartPOD* pos_part = context.get_grant_part(position_buffer_id);
        const GrantPartPOD* vel_part = context.get_grant_part(velocity_buffer_id);
        if (!pos_part || !vel_part || !vel_part->raw_base_ptr) return;

        const MemoryBufferSelectionPOD& sel = pos_part->selection;

        // Build a sub-slice selection for RANGE mode, or clamp indices directly for DENSE/SPARSE
        if (sel.mode == SelectionMode::RANGE) {
            MemoryBufferSelectionPOD slice_sel = sel;
            slice_sel.start_index = sel.start_index + p_start;
            slice_sel.element_count = std::min<int64_t>(p_count, std::max<int64_t>(0, sel.element_count - p_start));
            if (slice_sel.element_count <= 0) return;

            if (_try_execute_flat_simd<T_View, T_Strategy>(pos_view, pos_part, vel_part, slice_sel, dt)) {
                return;
            }
        } else if (sel.mode == SelectionMode::DENSE && sel.data.bitset) {
            const int64_t pos_cap = static_cast<int64_t>(pos_part->capacity_bytes / sizeof(ValueType));
            const int64_t vel_cap = static_cast<int64_t>(vel_part->capacity_bytes / sizeof(ValueType));
            const int64_t limit = std::min({sel.capacity, pos_cap, vel_cap, p_start + p_count});
            const uint64_t* IDEAM_RESTRICT bitset = sel.data.bitset;
            using VelView = SingleElementView<ValueType, T_Strategy>;
            VelView vel_view;
            vel_view.bind(vel_part);

            for (int64_t i = p_start; i < limit; ++i) {
                if (bitset[i >> 6] & (1ULL << (i & 63))) {
                    ValueType current_pos = _read_view<T_View>(pos_view, i);
                    ValueType current_vel = _read_view<VelView>(vel_view, i);
                    _write_view<T_View>(pos_view, i, current_pos + (current_vel * dt));
                }
            }
            return;
        }

        // Generic fallback for SPARSE or non-flat views
        const int64_t end = std::min<int64_t>(p_start + p_count, sel.element_count);
        using VelView = SingleElementView<ValueType, T_Strategy>;
        VelView vel_view;
        vel_view.bind(vel_part);

        for (int64_t i = p_start; i < end; ++i) {
            ValueType current_pos = _read_view<T_View>(pos_view, i);
            ValueType current_vel = _read_view<VelView>(vel_view, i);
            _write_view<T_View>(pos_view, i, current_pos + (current_vel * dt));
        }
    }

    template <typename T_View, typename T_Strategy>
    inline void execute(const TaskContextPOD& context, T_View& pos_view) const {
        const float dt = static_cast<float>(context.delta) * time_scale;

        // 1. Resolve Primary Loop Bounds
        const GrantPartPOD* pos_part = context.get_grant_part(position_buffer_id);
        if (!pos_part) return;

        // 2. Resolve Secondary Buffer (Velocity)
        const GrantPartPOD* vel_part = context.get_grant_part(velocity_buffer_id);
        if (!vel_part || !vel_part->raw_base_ptr) return;

        // 3. SIMD Fast Path for FlatStrategy linear buffers
        if (_try_execute_flat_simd<T_View, T_Strategy>(pos_view, pos_part, vel_part, pos_part->selection, dt)) {
            return;
        }

        // 4. Generic Fallback for Spatial / Atomic / Paged Views
        const int64_t count = pos_part->selection.element_count;
        using VelView = SingleElementView<ValueType, T_Strategy>;
        VelView vel_view;
        vel_view.bind(vel_part);

        for (int64_t i = 0; i < count; ++i) {
            ValueType current_pos = _read_view<T_View>(pos_view, i);
            ValueType current_vel = _read_view<VelView>(vel_view, i);
            ValueType new_pos = current_pos + (current_vel * dt);
            _write_view<T_View>(pos_view, i, new_pos);
        }
    }
    
    private:

    template <typename T_View, typename T_Strategy>
    static inline bool _try_execute_flat_simd(
        T_View& pos_view,
        const GrantPartPOD* pos_part,
        const GrantPartPOD* vel_part,
        const MemoryBufferSelectionPOD& p_selection,
        float dt
    ) noexcept {
        if constexpr (std::is_same_v<T_Strategy, FlatStrategy> &&
                      requires { pos_view.read_head; pos_view.write_head; }) {
            const int64_t pos_cap = static_cast<int64_t>(pos_part->capacity_bytes / sizeof(ValueType));
            const int64_t vel_cap = static_cast<int64_t>(vel_part->capacity_bytes / sizeof(ValueType));
            const int64_t max_elements = std::min(pos_cap, vel_cap);
            if (max_elements <= 0 || !pos_view.read_head || !pos_view.write_head) return true;

            const ValueType* src_pos = pos_view.read_head;
            ValueType*       dst_pos = pos_view.write_head;
            const ValueType* vel_raw = reinterpret_cast<const ValueType*>(vel_part->raw_base_ptr);

            if (src_pos != dst_pos && dst_pos != vel_raw) {
                const bool all_aligned =
                    is_aligned_to<SIMD_ALIGNMENT>(src_pos) &&
                    is_aligned_to<SIMD_ALIGNMENT>(dst_pos) &&
                    is_aligned_to<SIMD_ALIGNMENT>(vel_raw);

                if (all_aligned) {
                    _execute_disjoint_simd(
                        p_selection, max_elements,
                        std::assume_aligned<SIMD_ALIGNMENT>(src_pos),
                        std::assume_aligned<SIMD_ALIGNMENT>(dst_pos),
                        std::assume_aligned<SIMD_ALIGNMENT>(vel_raw),
                        dt
                    );
                } else {
                    _execute_disjoint_simd(p_selection, max_elements, src_pos, dst_pos, vel_raw, dt);
                }
                return true;
            } else if (src_pos == dst_pos && dst_pos != vel_raw) {
                const bool all_aligned =
                    is_aligned_to<SIMD_ALIGNMENT>(dst_pos) &&
                    is_aligned_to<SIMD_ALIGNMENT>(vel_raw);

                if (all_aligned) {
                    _execute_inplace_simd(
                        p_selection, max_elements,
                        std::assume_aligned<SIMD_ALIGNMENT>(dst_pos),
                        std::assume_aligned<SIMD_ALIGNMENT>(vel_raw),
                        dt
                    );
                } else {
                    _execute_inplace_simd(p_selection, max_elements, dst_pos, vel_raw, dt);
                }
                return true;
            }
        } else if constexpr (std::is_same_v<T_Strategy, FlatStrategy> &&
                             requires { pos_view.head_ptr; } &&
                             !(requires { pos_view[0].load(); })) {
            const int64_t pos_cap = static_cast<int64_t>(pos_part->capacity_bytes / sizeof(ValueType));
            const int64_t vel_cap = static_cast<int64_t>(vel_part->capacity_bytes / sizeof(ValueType));
            const int64_t max_elements = std::min(pos_cap, vel_cap);
            if (max_elements <= 0 || !pos_view.head_ptr) return true;

            ValueType*       dst_pos = pos_view.head_ptr;
            const ValueType* vel_raw = reinterpret_cast<const ValueType*>(vel_part->raw_base_ptr);
            if (dst_pos != vel_raw) {
                const bool all_aligned =
                    is_aligned_to<SIMD_ALIGNMENT>(dst_pos) &&
                    is_aligned_to<SIMD_ALIGNMENT>(vel_raw);

                if (all_aligned) {
                    _execute_inplace_simd(
                        p_selection, max_elements,
                        std::assume_aligned<SIMD_ALIGNMENT>(dst_pos),
                        std::assume_aligned<SIMD_ALIGNMENT>(vel_raw),
                        dt
                    );
                } else {
                    _execute_inplace_simd(p_selection, max_elements, dst_pos, vel_raw, dt);
                }
                return true;
            }
        }
        return false;
    }

    static inline void _execute_disjoint_simd(
        const MemoryBufferSelectionPOD& p_selection,
        int64_t p_max_elements,
        const ValueType* IDEAM_RESTRICT p_src_pos,
        ValueType* IDEAM_RESTRICT p_dst_pos,
        const ValueType* IDEAM_RESTRICT p_vel,
        float p_dt
    ) noexcept {
        p_selection.for_each_selected(
            p_max_elements,
            [&](int64_t p_start, int64_t p_len) noexcept {
                const ValueType* IDEAM_RESTRICT s = p_src_pos + p_start;
                ValueType* IDEAM_RESTRICT       d = p_dst_pos + p_start;
                const ValueType* IDEAM_RESTRICT v = p_vel + p_start;
                for (int64_t i = 0; i < p_len; ++i) {
                    d[i] = s[i] + (v[i] * p_dt);
                }
            },
            [&](int64_t p_idx) noexcept {
                p_dst_pos[p_idx] = p_src_pos[p_idx] + (p_vel[p_idx] * p_dt);
            }
        );
    }

    static inline void _execute_inplace_simd(
        const MemoryBufferSelectionPOD& p_selection,
        int64_t p_max_elements,
        ValueType* IDEAM_RESTRICT p_pos,
        const ValueType* IDEAM_RESTRICT p_vel,
        float p_dt
    ) noexcept {
        p_selection.for_each_selected(
            p_max_elements,
            [&](int64_t p_start, int64_t p_len) noexcept {
                ValueType* IDEAM_RESTRICT       p = p_pos + p_start;
                const ValueType* IDEAM_RESTRICT v = p_vel + p_start;
                for (int64_t i = 0; i < p_len; ++i) {
                    p[i] = p[i] + (v[i] * p_dt);
                }
            },
            [&](int64_t p_idx) noexcept {
                p_pos[p_idx] = p_pos[p_idx] + (p_vel[p_idx] * p_dt);
            }
        );
    }

    template <typename T_View>
    #if defined(_MSC_VER)
        [[msvc::forceinline]]
    #else
        [[gnu::always_inline]]
    #endif
    inline ValueType _read_view(const T_View& p_view, int64_t idx) const {
        // --- DOD PROXY UNWRAPPING ---
        if constexpr (requires { p_view[idx].read(); }) {
            return static_cast<ValueType>(p_view[idx].read());
        } 
        // --- ATOMIC REFERENCE UNWRAPPING ---
        else if constexpr (requires { p_view[idx].load(); }) {
            return static_cast<ValueType>(p_view[idx].load());
        }
        // --- POINTER / STANDARD RESOLUTION ---
        else {
            if constexpr (std::is_pointer_v<decltype(p_view[idx])>) {
                return *reinterpret_cast<const ValueType*>(p_view[idx]);
            } else {
                return static_cast<ValueType>(p_view[idx]);
            }
        }
    }

    template <typename T_View>
    #if defined(_MSC_VER)
        [[msvc::forceinline]]
    #else
        [[gnu::always_inline]]
    #endif
    inline void _write_view(const T_View& p_view, int64_t idx, const ValueType& value) const {
        if constexpr (std::is_pointer_v<decltype(p_view[idx])>) {
            *reinterpret_cast<ValueType*>(p_view[idx]) = value;
        } 
        // --- DOD PROXY WRITE ---
        // Notice we assign directly to the return of write(), or rely on the proxy's operator=
        else if constexpr (requires { p_view[idx].write(); }) {
            p_view[idx] = value; 
        } 
        // --- ATOMIC REFERENCE STORE ---
        else if constexpr (requires { p_view[idx].store(value); }) {
            p_view[idx].store(value);
        } 
        // --- STANDARD REFERENCE FALLBACK ---
        else {
            p_view[idx] = value; 
        }
    }
};

} // namespace ideam::core
