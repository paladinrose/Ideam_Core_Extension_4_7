#pragma once

#ifdef TOOLS_ENABLED

#include "../editor/ideam_editor_plugin.h"
#include "ideam_vr_debugger_plugin.h"
#include "ideam_xr_session_coordinator.h"
#include "ideam_vr_spatial_rig_3d.h"
#include <godot_cpp/classes/window.hpp>

namespace ideam::godot_ext {

/**
 * IdeamVRPlugin
 * EditorPlugin entry point for the Ideam VR Tool Suite (`src/godot/vr/`).
 *
 * Stage 1 Responsibilities:
 *   - Hosts `IdeamXRSessionCoordinator` inside the editor tree so OpenXR reclaim polling ticks cleanly.
 *   - Registers `IdeamVRDebuggerPlugin` to coordinate headset ownership with `GameHub` playtests.
 *   - Overrides `_build()` to synchronously release any active Editor OpenXR session BEFORE Godot
 *     spawns the child playtest process, preventing OS OpenXR contention.
 */
class IdeamVRPlugin : public IdeamEditorPlugin {
    GDCLASS(IdeamVRPlugin, IdeamEditorPlugin)

private:
    static IdeamVRPlugin *singleton_;

    IdeamXRSessionCoordinator *coordinator_ = nullptr;
    godot::Ref<IdeamVRDebuggerPlugin> vr_debugger_plugin_;
    godot::Window *editor_xr_window_ = nullptr;
    IdeamVRSpatialRig3D *editor_vr_rig_ = nullptr;

    void _ensure_editor_xr_host();
    void _sync_editor_world_3d();

    void _on_toggle_editor_vr_menu();

protected:
    static void _bind_methods();

public:
    IdeamVRPlugin();
    ~IdeamVRPlugin() override;

    static IdeamVRPlugin *get_singleton() { return singleton_; }

    void _enter_tree() override;
    void _exit_tree() override;
    bool _build() override;

    [[nodiscard]] IdeamXRSessionCoordinator *get_coordinator() const noexcept { return coordinator_; }
};

} // namespace ideam::godot_ext

#endif // TOOLS_ENABLED
