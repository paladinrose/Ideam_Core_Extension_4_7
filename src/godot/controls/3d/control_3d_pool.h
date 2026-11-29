#pragma once

/**
 * control_3d_pool.h
 * Zero-Allocation Shared-Atlas Pool for `Control3D` Callouts & Labels (`src/godot/controls/3d/`).
 *
 * All pooled `Control3D` panels share ONE `UIAtlasSubViewport` so 30 floating world-space
 * badges or SceneTree callouts cost a single SubViewport texture instead of 30.
 */

#include "control_3d.h"
#include "ui_atlas_subviewport.h"

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/object_id.hpp>

#include <vector>

namespace ideam::godot_ext {

class Control3DPool : public godot::Node {
    GDCLASS(Control3DPool, godot::Node)

private:
    godot::ObjectID atlas_viewport_id_;
    godot::Ref<Control3DTheme> default_theme_;
    godot::Vector2 default_panel_size_ = godot::Vector2(0.32f, 0.12f);
    int32_t max_pool_size_ = 32;

    struct PoolSlot {
        godot::ObjectID control_3d_id;
        bool available = true;
    };
    std::vector<PoolSlot> slots_;

    Control3D *_create_pooled_control();

protected:
    static void _bind_methods();

public:
    Control3DPool() = default;
    ~Control3DPool() override = default;

    void set_atlas_viewport(UIAtlasSubViewport *p_atlas);
    [[nodiscard]] UIAtlasSubViewport *get_atlas_viewport() const;

    void set_default_theme(const godot::Ref<Control3DTheme> &p_theme);
    [[nodiscard]] godot::Ref<Control3DTheme> get_default_theme() const { return default_theme_; }

    void set_default_panel_size(const godot::Vector2 &p_size);
    [[nodiscard]] godot::Vector2 get_default_panel_size() const noexcept { return default_panel_size_; }

    void set_max_pool_size(int32_t p_max);
    [[nodiscard]] int32_t get_max_pool_size() const noexcept { return max_pool_size_; }

    Control3D *request_control();
    void return_control(Control3D *p_control);
    [[nodiscard]] int32_t get_active_count() const;
};

} // namespace ideam::godot_ext
