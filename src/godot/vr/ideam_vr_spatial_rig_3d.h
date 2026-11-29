#pragma once

/**
 * ideam_vr_spatial_rig_3d.h
 * Stage 3 Trans-Environment VR Navigation, Selection, Gizmo & Diegetic Inspector Rig (`src/godot/vr/`).
 *
 * Works identically in:
 *   1. Godot Editor (mounted inside a shared-World3D XR Window/SubViewport by `IdeamVRPlugin`)
 *   2. Runtime 3D Scenes (mounted directly in the game SceneTree)
 *
 * Capabilities:
 *   - 6DoF free-fly + vertical elevation + snap/smooth yaw turn + grip grab-world-to-move,
 *     optionally driven by `GameplayControlMap`'s VR locomotion settings.
 *   - Priority-arbitrated controller rays: `SpatialPointer3D` (UI) > `IdeamGizmoSession` (3D gizmos)
 *     > 3D scene object selection (synced bidirectionally with `EditorSelection` in Editor mode).
 *   - Wrist-mounted curved `Control3D` hosting `RuntimeInspector` bound to the shared `UIAtlasSubViewport`,
 *     with `IdeamUndoRedo` commit integration.
 *   - Automatic pose & workspace snapshot/restore across `IdeamXRSessionCoordinator` playtest handoffs.
 */

#include "../controls/3d/control_3d.h"
#include "../controls/3d/control_3d_pool.h"
#include "../controls/3d/labeller_3d.h"
#include "../controls/3d/spatial_pointer_3d.h"
#include "../controls/3d/ui_atlas_subviewport.h"
#include "../controls/runtime_inspector.h"
#include "../games/gameplay/gameplay_control_map.h"
#include "../gizmos/ideam_gizmo_backend.h"
#include "../utilities/ideam_undo_redo.h"
#include "runtime_scene_tree_control.h"
#include "spatial_scene_tree_visualizer_3d.h"

#include <godot_cpp/classes/node3d.hpp>
#include <godot_cpp/classes/xr_camera3d.hpp>
#include <godot_cpp/classes/xr_controller3d.hpp>
#include <godot_cpp/classes/xr_origin3d.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/object_id.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/vector2.hpp>
#include <godot_cpp/variant/vector3.hpp>

namespace ideam::godot_ext {

class IdeamVRSpatialRig3D : public godot::Node3D {
    GDCLASS(IdeamVRSpatialRig3D, godot::Node3D)

private:
    // --- XR Rig Hierarchy ---
    godot::XROrigin3D *xr_origin_ = nullptr;
    godot::XRCamera3D *xr_camera_ = nullptr;
    godot::XRController3D *left_controller_ = nullptr;
    godot::XRController3D *right_controller_ = nullptr;
    SpatialPointer3D *left_pointer_ = nullptr;
    SpatialPointer3D *right_pointer_ = nullptr;

    // --- Shared Diegetic UI & Wrist Inspector ---
    UIAtlasSubViewport *ui_atlas_ = nullptr;
    Control3D *wrist_inspector_panel_ = nullptr;
    RuntimeInspector *runtime_inspector_ = nullptr;
    Control3DPool *callout_pool_ = nullptr;
    Labeller3D *labeller_3d_ = nullptr;

    // --- Stage 4 In-Scene 3D SceneTree Visualizer & Hierarchy Panel ---
    SpatialSceneTreeVisualizer3D *scene_tree_visualizer_ = nullptr;
    Control3D *scene_tree_panel_ = nullptr;
    RuntimeSceneTreeControl *scene_tree_control_ = nullptr;

    // --- Trans-Environment Gizmo & Undo/Redo ---
    IdeamGizmoSession *gizmo_session_ = nullptr;
    godot::Ref<IdeamUndoRedo> undo_redo_;
    godot::Ref<GameplayControlMap> control_map_;

    // --- Locomotion Parameters ---
    float fly_speed_ = 3.5f;
    float vertical_speed_ = 2.5f;
    float snap_turn_degrees_ = 30.0f;
    float smooth_turn_speed_deg_ = 90.0f;
    bool use_snap_turn_ = true;
    bool right_hand_dominant_ = true;
    uint32_t scene_pick_collision_mask_ = 0xFFFFFFFFu;

    // --- Runtime Tracking ---
    godot::ObjectID selected_node_id_;
    bool prev_dominant_trigger_ = false;
    bool prev_offhand_trigger_ = false;
    bool snap_turn_armed_ = true;
    bool world_grab_active_ = false;
    godot::Vector3 world_grab_anchor_;

    void _ensure_rig_nodes();
    void _sync_from_control_map();
    void _process_locomotion(double p_delta);
    void _process_controller_interaction(
        godot::XRController3D *p_ctrl,
        SpatialPointer3D *p_pointer,
        bool p_is_dominant,
        bool &r_prev_trigger
    );
    godot::Node3D *_pick_scene_node_3d(const godot::Vector3 &p_origin, const godot::Vector3 &p_dir) const;

    void _on_coordinator_snapshot_requested();
    void _on_coordinator_restored(const godot::Dictionary &p_snapshot);
    void _on_tree_panel_node_selected(godot::Node *p_node);
    void _on_tree_visualizer_toggled(bool p_enabled);
    void _on_tree_visualizer_xray_toggled(bool p_xray);

protected:
    static void _bind_methods();

public:
    IdeamVRSpatialRig3D() = default;
    ~IdeamVRSpatialRig3D() override = default;

    void _ready() override;
    void _process(double p_delta) override;

    // --- Configuration ---
    void set_control_map(const godot::Ref<GameplayControlMap> &p_map);
    [[nodiscard]] godot::Ref<GameplayControlMap> get_control_map() const { return control_map_; }

    void set_undo_redo(const godot::Ref<IdeamUndoRedo> &p_undo_redo);
    [[nodiscard]] godot::Ref<IdeamUndoRedo> get_undo_redo() const { return undo_redo_; }

    void set_fly_speed(float p_speed);
    [[nodiscard]] float get_fly_speed() const noexcept { return fly_speed_; }

    void set_use_snap_turn(bool p_snap);
    [[nodiscard]] bool get_use_snap_turn() const noexcept { return use_snap_turn_; }

    void set_right_hand_dominant(bool p_right);
    [[nodiscard]] bool get_right_hand_dominant() const noexcept { return right_hand_dominant_; }

    void set_wrist_inspector_visible(bool p_visible);
    [[nodiscard]] bool is_wrist_inspector_visible() const;

    void set_target_scene_root(godot::Node *p_root);
    [[nodiscard]] godot::Node *get_target_scene_root() const;

    void set_scene_tree_visualizer_enabled(bool p_enabled);
    [[nodiscard]] bool is_scene_tree_visualizer_enabled() const;

    void set_scene_tree_panel_visible(bool p_visible);
    [[nodiscard]] bool is_scene_tree_panel_visible() const;

    // --- Selection & Sub-System Accessors ---
    void select_node(godot::Node3D *p_node);
    void select_any_node(godot::Node *p_node);
    [[nodiscard]] godot::Node3D *get_selected_node() const;

    [[nodiscard]] godot::XROrigin3D *get_xr_origin() const noexcept { return xr_origin_; }
    [[nodiscard]] godot::XRCamera3D *get_xr_camera() const noexcept { return xr_camera_; }
    [[nodiscard]] UIAtlasSubViewport *get_ui_atlas() const noexcept { return ui_atlas_; }
    [[nodiscard]] RuntimeInspector *get_runtime_inspector() const noexcept { return runtime_inspector_; }
    [[nodiscard]] IdeamGizmoSession *get_gizmo_session() const noexcept { return gizmo_session_; }
    [[nodiscard]] Control3DPool *get_callout_pool() const noexcept { return callout_pool_; }
    [[nodiscard]] Labeller3D *get_labeller_3d() const noexcept { return labeller_3d_; }
    [[nodiscard]] SpatialSceneTreeVisualizer3D *get_scene_tree_visualizer() const noexcept { return scene_tree_visualizer_; }
    [[nodiscard]] RuntimeSceneTreeControl *get_scene_tree_control() const noexcept { return scene_tree_control_; }
    [[nodiscard]] Control3D *get_scene_tree_panel() const noexcept { return scene_tree_panel_; }
};

} // namespace ideam::godot_ext
