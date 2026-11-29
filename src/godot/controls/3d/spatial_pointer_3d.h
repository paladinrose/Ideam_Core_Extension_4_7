#pragma once

/**
 * spatial_pointer_3d.h
 * Unified Trans-Environment 3D Pointer (`src/godot/controls/3d/`).
 *
 * Works identically in Godot Editor and Runtime:
 *   - Casts a 3D laser ray (along -Z of this node, or from a desktop Camera3D mouse ray)
 *     against `Control3D` Area3D surfaces with drag-target locking so sliders never drop mid-drag.
 *   - Optional direct fingertip poke (`enable_direct_poke` + `poke_radius`) for wrist UI.
 *   - Exposes `is_hitting_ui()` so Stage 3's `IdeamGizmoSession` cleanly yields to UI panels.
 */

#include "control_3d.h"

#include <godot_cpp/classes/camera3d.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/object_id.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <godot_cpp/variant/vector3.hpp>

namespace ideam::godot_ext {

class SpatialPointer3D : public godot::Node3D {
    GDCLASS(SpatialPointer3D, godot::Node3D)

private:
    float max_distance_ = 12.0f;
    uint32_t ui_collision_mask_ = 1u << 19; // Matches Control3D default layer 20
    bool pointer_enabled_ = true;
    bool show_laser_beam_ = true;

    bool enable_direct_poke_ = false;
    float poke_radius_ = 0.025f;

    godot::ObjectID hovered_control_id_;
    godot::ObjectID locked_control_id_;
    godot::Vector3 last_hit_point_;
    godot::Vector3 last_ray_origin_;
    bool has_hit_ = false;
    int32_t active_button_id_ = 1;

    godot::MeshInstance3D *beam_mesh_ = nullptr;
    godot::MeshInstance3D *reticle_mesh_ = nullptr;

    void _ensure_visuals();
    void _update_visuals(const godot::Vector3 &p_origin, const godot::Vector3 &p_dir, float p_hit_dist, bool p_hit);
    Control3D *_raycast_control_3d(const godot::Vector3 &p_origin, const godot::Vector3 &p_dir, godot::Vector3 &r_hit_point) const;
    void _process_ray(const godot::Vector3 &p_origin, const godot::Vector3 &p_dir);

protected:
    static void _bind_methods();

public:
    SpatialPointer3D() = default;
    ~SpatialPointer3D() override = default;

    void _ready() override;
    void _process(double p_delta) override;

    void set_max_distance(float p_dist);
    [[nodiscard]] float get_max_distance() const noexcept { return max_distance_; }

    void set_ui_collision_mask(uint32_t p_mask);
    [[nodiscard]] uint32_t get_ui_collision_mask() const noexcept { return ui_collision_mask_; }

    void set_pointer_enabled(bool p_enabled);
    [[nodiscard]] bool get_pointer_enabled() const noexcept { return pointer_enabled_; }

    void set_show_laser_beam(bool p_show);
    [[nodiscard]] bool get_show_laser_beam() const noexcept { return show_laser_beam_; }

    void set_enable_direct_poke(bool p_enable);
    [[nodiscard]] bool get_enable_direct_poke() const noexcept { return enable_direct_poke_; }

    void set_poke_radius(float p_radius);
    [[nodiscard]] float get_poke_radius() const noexcept { return poke_radius_; }

    // --- Input & Query API ---
    void press_button(int32_t p_button_id = 1);
    void release_button(int32_t p_button_id = 1);
    void update_from_camera_mouse(godot::Camera3D *p_camera, const godot::Vector2 &p_screen_pos);

    [[nodiscard]] bool is_hitting_ui() const noexcept { return has_hit_ || locked_control_id_.is_valid(); }
    [[nodiscard]] Control3D *get_hovered_control() const;
    [[nodiscard]] godot::Vector3 get_last_hit_point() const noexcept { return last_hit_point_; }
};

} // namespace ideam::godot_ext
