#pragma once

/**
 * metamorphic_container_3d.h
 * Godot `MetamorphicMutationResource` and `MetamorphicContainer3D` (`src/godot/design/`).
 *
 * `MetamorphicContainer3D` wraps a character or biological subtree and non-destructively
 * drives progressive metamorphosis along a live `mutation_phase` (`0.0 .. 1.0`) slider:
 *   - Captures lossless baseline rest transforms & container layout params on first bind
 *   - Fractures `SymmetricalContainer3D` bilateral locks when `auto_unlock_symmetry` is on
 *   - Modulates nested `RadialContainer3D` / `BranchingContainer3D` / `Node3D` targets
 *   - Can also drive a `FormScaffoldResource` directly via `apply_to_scaffold_resource()`
 */

#include "container_3d.h"
#include "form_scaffold_resource.h"
#include "../../core/design/metamorphic_core.h"

#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/templates/hash_map.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/transform3d.hpp>
#include <godot_cpp/variant/typed_array.hpp>
#include <godot_cpp/variant/vector3.hpp>

namespace ideam::godot_ext {

class MetamorphicMutationResource : public godot::Resource {
    GDCLASS(MetamorphicMutationResource, godot::Resource)

private:
    core::MetamorphicCore core_;

protected:
    static void _bind_methods();

public:
    MetamorphicMutationResource() = default;
    ~MetamorphicMutationResource() override = default;

    [[nodiscard]] const core::MetamorphicCore &get_core() const noexcept { return core_; }
    [[nodiscard]] core::MetamorphicCore &get_core_mut() noexcept { return core_; }

    void set_profile_name(const godot::String &p_name);
    [[nodiscard]] godot::String get_profile_name() const;

    void set_global_seed(int p_seed);
    [[nodiscard]] int get_global_seed() const noexcept { return static_cast<int>(core_.get_global_seed()); }

    void set_rules_data(const godot::TypedArray<godot::Dictionary> &p_rules);
    [[nodiscard]] godot::TypedArray<godot::Dictionary> get_rules_data() const;

    void clear_rules();
    int add_rule(
        const godot::String &p_rule_name,
        const godot::String &p_target_name,
        int p_op = 1,
        real_t p_phase_start = static_cast<real_t>(0.0),
        real_t p_phase_end = static_cast<real_t>(1.0),
        real_t p_intensity = static_cast<real_t>(1.0),
        const godot::Vector3 &p_offset_delta = godot::Vector3(),
        const godot::Vector3 &p_rotation_delta_deg = godot::Vector3(),
        const godot::Vector3 &p_scale_multiplier = godot::Vector3(1.0f, 1.0f, 1.0f),
        bool p_force_break_symmetry = true
    );
    [[nodiscard]] int get_rule_count() const noexcept { return static_cast<int>(core_.rules().size()); }

    void load_asymmetric_hypertrophy_preset();
    void load_radial_bloom_preset();
    void generate_sporadic_preset(int p_seed = 1337);
    void load_resident_evil_g_stage_preset();
};

class MetamorphicContainer3D : public Container3D {
    GDCLASS(MetamorphicContainer3D, Container3D)

private:
    godot::Ref<MetamorphicMutationResource> mutation_profile_;
    real_t mutation_phase_    = static_cast<real_t>(0.0);
    int sporadic_seed_        = 1337;
    bool auto_unlock_symmetry_ = true;
    bool baseline_captured_   = false;

    godot::HashMap<uint64_t, godot::Transform3D> baseline_transforms_;
    godot::HashMap<uint64_t, godot::Dictionary> baseline_container_params_;
    godot::HashMap<uint64_t, bool> baseline_symmetry_locks_;

    void _on_profile_changed();
    void _capture_subtree_baseline(godot::Node *p_root);
    void _apply_deltas_to_subtree(
        godot::Node *p_root,
        const std::vector<core::EvaluatedMetamorphicNodeDelta> &p_deltas,
        bool p_any_sym_broken
    );

protected:
    static void _bind_methods();

public:
    MetamorphicContainer3D() = default;
    ~MetamorphicContainer3D() override;

    void set_mutation_profile(const godot::Ref<MetamorphicMutationResource> &p_profile);
    [[nodiscard]] godot::Ref<MetamorphicMutationResource> get_mutation_profile() const { return mutation_profile_; }

    void set_mutation_phase(real_t p_phase);
    [[nodiscard]] real_t get_mutation_phase() const noexcept { return mutation_phase_; }

    void set_sporadic_seed(int p_seed);
    [[nodiscard]] int get_sporadic_seed() const noexcept { return sporadic_seed_; }

    void set_auto_unlock_symmetry(bool p_unlock);
    [[nodiscard]] bool get_auto_unlock_symmetry() const noexcept { return auto_unlock_symmetry_; }

    void capture_baseline();
    void reset_to_baseline();

    void apply_to_scaffold_resource(
        const godot::Ref<FormScaffoldResource> &p_target,
        const godot::Ref<FormScaffoldResource> &p_baseline
    ) const;

    void refit_children_3d() override;
};

} // namespace ideam::godot_ext
