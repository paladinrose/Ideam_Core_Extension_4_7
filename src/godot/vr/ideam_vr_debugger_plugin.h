#pragma once

#ifdef TOOLS_ENABLED

#include <godot_cpp/classes/editor_debugger_plugin.hpp>
#include <godot_cpp/classes/editor_debugger_session.hpp>
#include <godot_cpp/variant/array.hpp>
#include <godot_cpp/variant/string.hpp>

#include <cstdint>

namespace ideam::godot_ext {

/**
 * IdeamVRDebuggerPlugin
 * Editor-side IPC bridge for the `ideam_vr` message namespace.
 * Listens for playtest session start/stop events and `GameHub` runtime XR mode transitions
 * (`ideam_vr:xr_state_changed`, `ideam_vr:request_headset`), coordinating headset ownership
 * cleanly with `IdeamXRSessionCoordinator`.
 */
class IdeamVRDebuggerPlugin : public godot::EditorDebuggerPlugin {
    GDCLASS(IdeamVRDebuggerPlugin, godot::EditorDebuggerPlugin)

private:
    void _on_session_started(int32_t p_session_id);
    void _on_session_stopped(int32_t p_session_id);

protected:
    static void _bind_methods();

public:
    IdeamVRDebuggerPlugin() = default;
    ~IdeamVRDebuggerPlugin() override = default;

    bool _has_capture(const godot::String &p_capture) const override;
    bool _capture(
        const godot::String &p_message,
        const godot::Array &p_data,
        int32_t p_session_id
    ) override;
    void _setup_session(int32_t p_session_id) override;

    void send_headset_released(int32_t p_session_id);
};

} // namespace ideam::godot_ext

#endif // TOOLS_ENABLED
