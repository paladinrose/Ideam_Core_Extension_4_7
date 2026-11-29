#pragma once

/**
 * control_3d_theme.h
 * Tactile 3D UI Theme Resource (`src/godot/controls/3d/`).
 *
 * Replaces legacy `control3d_theme.gd`'s parallel index arrays with a clean typed Resource
 * pairing a Godot 2D `Theme`, optional 3D `Mesh` (curved console, beveled button, wrist arc),
 * optional `Material` override, hover/pressed tint colors, and blend-shape state targets.
 */

#include <godot_cpp/classes/material.hpp>
#include <godot_cpp/classes/mesh.hpp>
#include <godot_cpp/classes/resource.hpp>
#include <godot_cpp/classes/theme.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/variant/color.hpp>
#include <godot_cpp/variant/dictionary.hpp>

namespace ideam::godot_ext {

class Control3DTheme : public godot::Resource {
    GDCLASS(Control3DTheme, godot::Resource)

private:
    godot::Ref<godot::Theme> ui_theme_;
    godot::Ref<godot::Mesh> panel_mesh_;
    godot::Ref<godot::Material> override_material_;

    godot::Color idle_tint_    = godot::Color(1.0f, 1.0f, 1.0f, 1.0f);
    godot::Color hover_tint_   = godot::Color(1.05f, 1.08f, 1.12f, 1.0f);
    godot::Color pressed_tint_ = godot::Color(0.92f, 0.96f, 1.0f, 1.0f);

    // Maps StringName(blend_shape_name) -> float target weight [0..1]
    godot::Dictionary hover_blend_shapes_;
    godot::Dictionary pressed_blend_shapes_;
    float blend_transition_speed_ = 14.0f;

protected:
    static void _bind_methods();

public:
    Control3DTheme() = default;
    ~Control3DTheme() override = default;

    void set_ui_theme(const godot::Ref<godot::Theme> &p_theme);
    [[nodiscard]] godot::Ref<godot::Theme> get_ui_theme() const { return ui_theme_; }

    void set_panel_mesh(const godot::Ref<godot::Mesh> &p_mesh);
    [[nodiscard]] godot::Ref<godot::Mesh> get_panel_mesh() const { return panel_mesh_; }

    void set_override_material(const godot::Ref<godot::Material> &p_mat);
    [[nodiscard]] godot::Ref<godot::Material> get_override_material() const { return override_material_; }

    void set_idle_tint(const godot::Color &p_color);
    [[nodiscard]] godot::Color get_idle_tint() const noexcept { return idle_tint_; }

    void set_hover_tint(const godot::Color &p_color);
    [[nodiscard]] godot::Color get_hover_tint() const noexcept { return hover_tint_; }

    void set_pressed_tint(const godot::Color &p_color);
    [[nodiscard]] godot::Color get_pressed_tint() const noexcept { return pressed_tint_; }

    void set_hover_blend_shapes(const godot::Dictionary &p_shapes);
    [[nodiscard]] godot::Dictionary get_hover_blend_shapes() const { return hover_blend_shapes_; }

    void set_pressed_blend_shapes(const godot::Dictionary &p_shapes);
    [[nodiscard]] godot::Dictionary get_pressed_blend_shapes() const { return pressed_blend_shapes_; }

    void set_blend_transition_speed(float p_speed);
    [[nodiscard]] float get_blend_transition_speed() const noexcept { return blend_transition_speed_; }
};

} // namespace ideam::godot_ext
