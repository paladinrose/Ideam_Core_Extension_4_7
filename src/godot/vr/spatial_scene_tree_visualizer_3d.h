#pragma once

/**
 * spatial_scene_tree_visualizer_3d.h
 * Stage 4 In-Scene 3D SceneTree Visualizer (`src/godot/vr/`).
 *
 * Renders color-coded parent -> child connection lines directly in the 3D scene with
 * directional chevron arrowheads spaced along each segment pointing from parent to child.
 * Supports:
 *   - Color coding by Node type or hierarchy depth.
 *   - Selected-lineage highlighting (bright gold on ancestor/descendant paths, dimmed siblings).
 *   - Optional X-ray (`no_depth_test`) mode to inspect hierarchies through solid geometry.
 *   - Single `ImmediateMesh` draw call per update for high VR frame rates.
 */

#include <godot_cpp/classes/immediate_mesh.hpp>
#include <godot_cpp/classes/mesh_instance3d.hpp>
#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/standard_material3d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/object_id.hpp>
#include <godot_cpp/variant/color.hpp>
#include <godot_cpp/variant/vector3.hpp>

#include <unordered_set>

namespace ideam::godot_ext {

enum SceneTreeColorMode : int32_t {
    TREE_COLOR_BY_NODE_TYPE = 0, // Distinct colors for Mesh, Physics/Area, Light/Camera, generic Node3D
    TREE_COLOR_BY_DEPTH     = 1  // Smooth HSV depth gradient from root to leaves
};

class SpatialSceneTreeVisualizer3D : public godot::Node3D {
    GDCLASS(SpatialSceneTreeVisualizer3D, godot::Node3D)

private:
    godot::ObjectID target_root_id_;
    godot::ObjectID selected_node_id_;

    bool visualizer_enabled_ = true;
    bool xray_no_depth_test_ = true;
    SceneTreeColorMode color_mode_ = TREE_COLOR_BY_NODE_TYPE;

    float arrow_spacing_ = 0.65f;      // Meters between directional arrowheads along each line
    float arrow_size_ = 0.06f;         // Half-width / length of chevron arrowheads
    float min_edge_length_ = 0.02f;    // Skip coincident parent/child origins
    float refresh_interval_sec_ = 0.05f;
    float refresh_accum_ = 0.0f;
    bool animate_arrow_flow_ = true;
    float arrow_flow_speed_ = 0.35f;   // Meters/sec parent -> child flow phase
    float arrow_flow_phase_ = 0.0f;

    godot::Color selected_lineage_color_ = godot::Color(1.0f, 0.85f, 0.22f, 1.0f);
    float unselected_alpha_scale_ = 0.45f;

    godot::MeshInstance3D *mesh_instance_ = nullptr;
    godot::Ref<godot::ImmediateMesh> immediate_mesh_;
    godot::Ref<godot::StandardMaterial3D> line_material_;

    void _ensure_mesh_resources();
    void _update_material_flags();
    godot::Color _resolve_edge_color(
        godot::Node3D *p_child,
        int32_t p_depth,
        bool p_in_selected_lineage,
        bool p_has_selection
    ) const;
    void _emit_directed_edge(
        const godot::Vector3 &p_from,
        const godot::Vector3 &p_to,
        const godot::Color &p_color
    );
    void _collect_selected_lineage(
        godot::Node *p_selected,
        std::unordered_set<uint64_t> &r_lineage_ids
    ) const;
    void _traverse_and_draw(
        godot::Node *p_node,
        godot::Node3D *p_nearest_parent_3d,
        int32_t p_depth,
        const std::unordered_set<uint64_t> &p_lineage_ids,
        bool p_has_selection
    );

protected:
    static void _bind_methods();

public:
    SpatialSceneTreeVisualizer3D() = default;
    ~SpatialSceneTreeVisualizer3D() override = default;

    void _ready() override;
    void _process(double p_delta) override;

    void set_target_root(godot::Node *p_root);
    [[nodiscard]] godot::Node *get_target_root() const;

    void set_selected_node(godot::Node *p_node);
    [[nodiscard]] godot::Node *get_selected_node() const;

    void set_visualizer_enabled(bool p_enabled);
    [[nodiscard]] bool is_visualizer_enabled() const noexcept { return visualizer_enabled_; }

    void set_xray_no_depth_test(bool p_xray);
    [[nodiscard]] bool get_xray_no_depth_test() const noexcept { return xray_no_depth_test_; }

    void set_color_mode(SceneTreeColorMode p_mode);
    [[nodiscard]] SceneTreeColorMode get_color_mode() const noexcept { return color_mode_; }

    void set_arrow_spacing(float p_spacing);
    [[nodiscard]] float get_arrow_spacing() const noexcept { return arrow_spacing_; }

    void set_arrow_size(float p_size);
    [[nodiscard]] float get_arrow_size() const noexcept { return arrow_size_; }

    void set_animate_arrow_flow(bool p_animate);
    [[nodiscard]] bool get_animate_arrow_flow() const noexcept { return animate_arrow_flow_; }

    void set_refresh_interval_sec(float p_interval);
    [[nodiscard]] float get_refresh_interval_sec() const noexcept { return refresh_interval_sec_; }

    void refresh_now();
};

} // namespace ideam::godot_ext

VARIANT_ENUM_CAST(ideam::godot_ext::SceneTreeColorMode);
