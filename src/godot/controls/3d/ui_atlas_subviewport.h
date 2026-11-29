#pragma once

/**
 * ui_atlas_subviewport.h
 * Single-SubViewport Dynamic 2D UI Texture Atlas (`src/godot/controls/3d/`).
 *
 * Packs multiple Godot 2D `Control` trees into ONE shared `SubViewport` using
 * `core::RectAtlasPacker` (MaxRects-BSSF), exposes a shared GPU-instanced `ShaderMaterial`
 * driven by `instance uniform vec4 atlas_uv_rect` (zero `ArrayMesh` vertex buffer rebuilds!),
 * renders on-demand (`UPDATE_ONCE`) to preserve VR frame budgets, and routes 3D pointer UV
 * events directly into `SubViewport::push_input()`.
 */

#include "../../../core/ui/rect_atlas_packer.h"

#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/shader.hpp>
#include <godot_cpp/classes/shader_material.hpp>
#include <godot_cpp/classes/sub_viewport.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/object_id.hpp>
#include <godot_cpp/variant/rect2i.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <godot_cpp/variant/vector4.hpp>

#include <vector>

namespace ideam::godot_ext {

enum SpatialPointerEventType : int32_t {
    POINTER_EVENT_ENTERED  = 0,
    POINTER_EVENT_EXITED   = 1,
    POINTER_EVENT_MOVED    = 2,
    POINTER_EVENT_PRESSED  = 3,
    POINTER_EVENT_RELEASED = 4
};

class UIAtlasSubViewport : public godot::SubViewport {
    GDCLASS(UIAtlasSubViewport, godot::SubViewport)

private:
    struct PackedEntry {
        godot::ObjectID control_id;
        godot::ObjectID original_parent_id;
        bool restore_on_release = false;
        godot::Rect2i pixel_rect;
        godot::Vector4 uv_rect = godot::Vector4(0.0f, 0.0f, 1.0f, 1.0f);
    };

    std::vector<PackedEntry> entries_;
    int32_t atlas_padding_px_ = 4;
    bool always_update_ = false;
    bool repack_pending_ = false;

    godot::Ref<godot::Shader> shared_atlas_shader_;
    godot::Ref<godot::ShaderMaterial> shared_atlas_material_;

    void _ensure_shared_material();
    int32_t _find_entry_index(const godot::Control *p_control) const;
    void _on_viewport_size_changed();

protected:
    static void _bind_methods();

public:
    UIAtlasSubViewport();
    ~UIAtlasSubViewport() override = default;

    void _ready() override;

    // --- Configuration ---
    void set_atlas_padding_px(int32_t p_padding);
    [[nodiscard]] int32_t get_atlas_padding_px() const noexcept { return atlas_padding_px_; }

    void set_always_update(bool p_always);
    [[nodiscard]] bool get_always_update() const noexcept { return always_update_; }

    // --- Control Registration & Packing ---
    bool register_control(godot::Control *p_control, bool p_restore_on_release = false);
    void unregister_control(godot::Control *p_control);
    bool repack_atlas();
    void mark_dirty();

    [[nodiscard]] godot::Vector4 get_control_uv_rect(const godot::Control *p_control) const;
    [[nodiscard]] godot::Rect2i get_control_pixel_rect(const godot::Control *p_control) const;
    [[nodiscard]] godot::Ref<godot::ShaderMaterial> get_shared_atlas_material();

    // --- 3D UV -> 2D SubViewport Input Routing ---
    void dispatch_pointer_event(
        godot::Control *p_control,
        SpatialPointerEventType p_event_type,
        const godot::Vector2 &p_local_uv,
        const godot::Vector2 &p_prev_local_uv,
        int32_t p_button_index = 1
    );
};

} // namespace ideam::godot_ext

VARIANT_ENUM_CAST(ideam::godot_ext::SpatialPointerEventType);
