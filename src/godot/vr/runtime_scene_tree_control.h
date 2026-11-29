#pragma once

/**
 * runtime_scene_tree_control.h
 * Traditional 2D Hierarchy List Control (`VBoxContainer` + `Tree`) for VR & Runtime (`src/godot/vr/`).
 *
 * Designed to sit inside a `Control3D` panel (sharing `UIAtlasSubViewport`) alongside
 * `RuntimeInspector`, giving developers traditional tree selection & search for ALL nodes
 * (including non-Node3D nodes) while pairing with `SpatialSceneTreeVisualizer3D` in the 3D scene.
 */

#include <godot_cpp/classes/button.hpp>
#include <godot_cpp/classes/check_box.hpp>
#include <godot_cpp/classes/h_box_container.hpp>
#include <godot_cpp/classes/line_edit.hpp>
#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/tree.hpp>
#include <godot_cpp/classes/tree_item.hpp>
#include <godot_cpp/classes/v_box_container.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/object_id.hpp>
#include <godot_cpp/variant/string.hpp>

namespace ideam::godot_ext {

class RuntimeSceneTreeControl : public godot::VBoxContainer {
    GDCLASS(RuntimeSceneTreeControl, godot::VBoxContainer)

private:
    godot::ObjectID target_root_id_;
    godot::String search_filter_;

    godot::LineEdit *search_edit_ = nullptr;
    godot::Button *refresh_btn_ = nullptr;
    godot::CheckBox *lines_toggle_ = nullptr;
    godot::CheckBox *xray_toggle_ = nullptr;
    godot::Tree *tree_ = nullptr;

    void _build_ui();
    bool _node_matches_filter_recursive(godot::Node *p_node, const godot::String &p_lower_filter) const;
    void _populate_branch(godot::Node *p_node, godot::TreeItem *p_parent_item, const godot::String &p_lower_filter);

    void _on_search_changed(const godot::String &p_text);
    void _on_refresh_pressed();
    void _on_lines_toggled(bool p_enabled);
    void _on_xray_toggled(bool p_xray);
    void _on_tree_item_selected();

protected:
    static void _bind_methods();

public:
    RuntimeSceneTreeControl();
    ~RuntimeSceneTreeControl() override = default;

    void set_target_root(godot::Node *p_root);
    [[nodiscard]] godot::Node *get_target_root() const;

    void rebuild_tree();
};

} // namespace ideam::godot_ext
