#pragma once

/**
 * ideam_xr_session_coordinator.h
 * Stage 1 OpenXR Ownership & Playtest Handoff Coordinator (`src/godot/vr/`).
 *
 * Solves the single-process OpenXR ownership constraint when developing VR tools in the
 * Godot Editor and playtesting in a child game process (including GameHub's mid-play
 * headset <-> monitor switching via switch_to_immersive_mode() / switch_to_windowed_mode()):
 *
 *   IDLE_DESKTOP -> EDITOR_VR_ACTIVE -> HANDING_OFF_TO_PLAYTEST ->
 *   PLAYTEST_OWNED_VR / PLAYTEST_MONITOR_ONLY -> RECLAIMING_EDITOR_VR -> EDITOR_VR_ACTIVE
 */

#include <godot_cpp/classes/node.hpp>
#include <godot_cpp/classes/viewport.hpp>
#include <godot_cpp/core/class_db.hpp>
#include <godot_cpp/core/object_id.hpp>
#include <godot_cpp/variant/dictionary.hpp>
#include <godot_cpp/variant/string.hpp>
#include <godot_cpp/variant/transform3d.hpp>

#include <cstdint>

namespace ideam::godot_ext {

enum XRSessionOwnerState : int32_t {
    XR_STATE_IDLE_DESKTOP            = 0, // Flat desktop editing; OpenXR not held
    XR_STATE_EDITOR_VR_ACTIVE        = 1, // Godot Editor process owns the OpenXR session
    XR_STATE_HANDING_OFF_TO_PLAYTEST = 2, // Editor released OpenXR synchronously in _build()
    XR_STATE_PLAYTEST_OWNED_VR       = 3, // Child playtest process owns OpenXR
    XR_STATE_PLAYTEST_MONITOR_ONLY   = 4, // Playtest active on monitor (headset reserved by default)
    XR_STATE_RECLAIMING_EDITOR_VR    = 5  // Playtest exited; settling & reclaiming OpenXR for Editor
};

class IdeamXRSessionCoordinator : public godot::Node {
    GDCLASS(IdeamXRSessionCoordinator, godot::Node)

private:
    static IdeamXRSessionCoordinator *singleton_;

    XRSessionOwnerState state_ = XR_STATE_IDLE_DESKTOP;
    godot::ObjectID editor_xr_viewport_id_;
    int32_t original_vsync_mode_ = 1; // DisplayServer::VSYNC_ENABLED
    bool cached_vsync_mode_ = false;

    // --- Playtest Handoff State ---
    bool resume_editor_vr_after_playtest_ = false;
    bool allow_editor_vr_during_monitor_playtest_ = false;
    int32_t active_playtest_session_id_ = -1;

    // --- Reclaim Settle & Retry State ---
    float reclaim_delay_sec_ = 0.45f;
    float reclaim_retry_interval_sec_ = 0.25f;
    int32_t max_reclaim_retries_ = 12;
    float reclaim_timer_ = 0.0f;
    int32_t reclaim_attempts_ = 0;

    // --- Snapshot for Seamless Post-Playtest Restoration ---
    bool has_saved_snapshot_ = false;
    godot::Transform3D saved_rig_transform_;
    godot::Dictionary saved_workspace_state_;

    // --- Optional VR Memory Budget Recommendation (Hooks into Phase 3 MemoryManagerDOD) ---
    float vr_recommended_memory_scale_ = 0.65f;

    void _set_state(XRSessionOwnerState p_new_state);
    godot::Viewport *_resolve_editor_xr_viewport() const;
    bool _try_initialize_editor_openxr();
    void _teardown_editor_openxr();

protected:
    static void _bind_methods();

public:
    IdeamXRSessionCoordinator();
    ~IdeamXRSessionCoordinator() override;

    static IdeamXRSessionCoordinator *get_singleton() { return singleton_; }

    void _process(double p_delta) override;

    // --- Configuration Properties ---
    void set_editor_xr_viewport(godot::Viewport *p_viewport);
    [[nodiscard]] godot::Viewport *get_editor_xr_viewport() const;

    void set_allow_editor_vr_during_monitor_playtest(bool p_allow);
    [[nodiscard]] bool get_allow_editor_vr_during_monitor_playtest() const noexcept {
        return allow_editor_vr_during_monitor_playtest_;
    }

    void set_reclaim_delay_sec(float p_seconds);
    [[nodiscard]] float get_reclaim_delay_sec() const noexcept { return reclaim_delay_sec_; }

    void set_max_reclaim_retries(int32_t p_retries);
    [[nodiscard]] int32_t get_max_reclaim_retries() const noexcept { return max_reclaim_retries_; }

    void set_vr_recommended_memory_scale(float p_scale);
    [[nodiscard]] float get_vr_recommended_memory_scale() const noexcept { return vr_recommended_memory_scale_; }

    [[nodiscard]] XRSessionOwnerState get_session_state() const noexcept { return state_; }
    [[nodiscard]] bool is_editor_vr_active() const noexcept { return state_ == XR_STATE_EDITOR_VR_ACTIVE; }
    [[nodiscard]] bool is_playtest_active() const noexcept {
        return state_ == XR_STATE_HANDING_OFF_TO_PLAYTEST ||
               state_ == XR_STATE_PLAYTEST_OWNED_VR ||
               state_ == XR_STATE_PLAYTEST_MONITOR_ONLY;
    }

    // --- Editor VR Session Lifecycle ---
    bool begin_editor_vr_session(godot::Viewport *p_override_viewport = nullptr);
    void end_editor_vr_session();
    bool toggle_editor_vr_session();

    // --- Pose & Diegetic Workspace Snapshot ---
    void save_editor_vr_snapshot(
        const godot::Transform3D &p_rig_transform,
        const godot::Dictionary &p_workspace_state = godot::Dictionary()
    );
    [[nodiscard]] godot::Dictionary get_saved_editor_vr_snapshot() const;
    void clear_saved_editor_vr_snapshot();

    // --- Playtest Handoff Hooks (Driven by IdeamVRPlugin & IdeamVRDebuggerPlugin) ---
    bool prepare_for_playtest_launch();
    void notify_playtest_session_started(int32_t p_session_id);
    void notify_playtest_xr_state_changed(bool p_is_immersive);
    bool handle_playtest_headset_request(int32_t p_session_id);
    void notify_playtest_session_stopped(int32_t p_session_id);

    // Optional manual override when playtest is running on monitor only
    bool reclaim_editor_vr_during_monitor_playtest();
};

} // namespace ideam::godot_ext

VARIANT_ENUM_CAST(ideam::godot_ext::XRSessionOwnerState);
