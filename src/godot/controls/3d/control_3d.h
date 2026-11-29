#pragma once

/**
 * control_3d.h
 * Lightweight 3D Diegetic UI Surface (`Node3D`) backed by `UIAtlasSubViewport` (`src/godot/controls/3d/`).
 *
 * Projects any Godot 2D `Control` (including `RuntimeInspector`) onto a flat quad, a curved
 * VR ergonomic arc (`curvature_radians`), or an arbitrary custom `Mesh` from `Control3DTheme`.
 * Uses GPU `instance uniform vec4 atlas_uv_rect` so atlas repacks require zero mesh rebuilds.
 */

#include "control_3d_theme.h"
#include "ui_atlas_subviewport.h"

#include <godot_cpp/classes/area3d.hpp>
#include <godot_cpp/classes/collision_shape3d.hpp>
#include <godot_cpp/classes/control.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/object_id.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <godot_cpp/variant/vector3.hpp>
#include <godot_cpp/variant/vector4.hpp>

namespace ideam::godot_ext {

class Control3D : public godot::Node3D {
    GDCLASS(Control3D, godot::Node3D)

private:
    godot::ObjectID atlas_viewport_id_;
    godot::ObjectID bound_control_id_;
    bool restore_control_on_release_ = false;

    godot::Ref<Control3DTheme> theme_3d_;
    godot::Vector2 panel_size_ = godot::Vector2(0.8f, 0.5f); // Physical meters in 3D space
    float curvature_radians_ = 0.0f;                         // > 0 creates a curved VR cockpit arc
    int32_t curve_segments_ = 16;
    uint32_t collision_layer_ = 1u << 19;                    // Dedicated layer 20 by default for UI rays

    godot::MeshInstance3D *mesh_instance_ = nullptr;
    godot::Area3D *hit_area_ = nullptr;
    godot::CollisionShape3D *hit_shape_ = nullptr;

    bool is_hovered_ = false;
    bool is_pressed_ = false;
    godot::Vector2 last_local_uv_ = godot::Vector2(0.5f, 0.5f);

    void _ensure_internal_nodes();
    void _rebuild_panel_mesh_and_collider();
    void _apply_theme_3d();
    void _on_atlas_repacked();
    void _on_theme_changed();

    [[nodiscard]] UIAtlasSubViewport *_resolve_atlas() const;
    [[nodiscard]] godot::Control *_resolve_control() const;
    [[nodiscard]] godot::Vector2 _world_hit_to_local_uv(const godot::Vector3 &p_world_hit) const;

protected:
    static void _bind_methods();

public:
    Control3D() = default;
    ~Control3D() override;

    void _ready() override;
    void _process(double p_delta) override;

    // --- Binding API ---
    void set_atlas_viewport(UIAtlasSubViewport *p_atlas);
    [[nodiscard]] UIAtlasSubViewport *get_atlas_viewport() const { return _resolve_atlas(); }

    void set_bound_control(godot::Control *p_control);
    [[nodiscard]] godot::Control *get_bound_control() const { return _resolve_control(); }

    void set_restore_control_on_release(bool p_restore);
    [[nodiscard]] bool get_restore_control_on_release() const noexcept { return restore_control_on_release_; }

    void set_theme_3d(const godot::Ref<Control3DTheme> &p_theme);
    [[nodiscard]] godot::Ref<Control3DTheme> get_theme_3d() const { return theme_3d_; }

    void set_panel_size(const godot::Vector2 &p_size);
    [[nodiscard]] godot::Vector2 get_panel_size() const noexcept { return panel_size_; }

    void set_curvature_radians(float p_radians);
    [[nodiscard]] float get_curvature_radians() const noexcept { return curvature_radians_; }

    void set_ui_collision_layer(uint32_t p_layer);
    [[nodiscard]] uint32_t get_ui_collision_layer() const noexcept { return collision_layer_; }

    [[nodiscard]] godot::Area3D *get_hit_area() const noexcept { return hit_area_; }
    [[nodiscard]] godot::MeshInstance3D *get_mesh_instance() const noexcept { return mesh_instance_; }

    void sync_atlas_uv_uniform();

    // --- Pointer Event Entry Point (Called by SpatialPointer3D) ---
    void handle_pointer_event(
        SpatialPointerEventType p_event_type,
        const godot::Vector3 &p_world_hit,
        const godot::Vector3 &p_world_origin,
        int32_t p_button_index = 1
    );
};

} // namespace ideam::godot_ext
