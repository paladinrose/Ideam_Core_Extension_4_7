#ifdef TOOLS_ENABLED

#include "ideam_vr_plugin.h"
#include "../tools/tool_registry.h"
#include <godot_cpp/classes/editor_interface.hpp>
#include <godot_cpp/classes/viewport.hpp>

#include <godot_cpp/variant/callable.hpp>

using namespace godot;

namespace ideam::godot_ext {

IdeamVRPlugin *IdeamVRPlugin::singleton_ = nullptr;

void IdeamVRPlugin::_bind_methods() {
    ClassDB::bind_method(D_METHOD("_on_toggle_editor_vr_menu"), &IdeamVRPlugin::_on_toggle_editor_vr_menu);
    ClassDB::bind_method(D_METHOD("get_coordinator"), &IdeamVRPlugin::get_coordinator);
}

IdeamVRPlugin::IdeamVRPlugin() {
    if (!singleton_) {
        singleton_ = this;
    }
}

IdeamVRPlugin::~IdeamVRPlugin() {
    if (singleton_ == this) {
        singleton_ = nullptr;
    }
}

void IdeamVRPlugin::_enter_tree() {
    set_plugin_active("IdeamVR", true);

    coordinator_ = memnew(IdeamXRSessionCoordinator);
    coordinator_->set_name("IdeamXRSessionCoordinator");
    add_child(coordinator_);

    vr_debugger_plugin_.instantiate();
    add_debugger_plugin(vr_debugger_plugin_);

    add_tool_menu_item("Ideam/Toggle Editor VR Session", Callable(this, "_on_toggle_editor_vr_menu"));

    auto &reg = ToolRegistry::get_singleton();
    Ref<ToolDescriptor> desc;
    desc.instantiate();
    desc->set_tool_id("IdeamXRSessionCoordinator");
    desc->set_tier(TOOL_TIER_BRIDGE);
    desc->set_plugin_id("IdeamVR");
    desc->set_display_name("XR Session & Playtest Handoff Coordinator");
    desc->set_description(
        "Manages Editor OpenXR ownership, synchronous pre-playtest headset handoff, "
        "GameHub headset/monitor switching IPC, and automatic post-playtest VR restoration."
    );
    desc->set_handled_classes(PackedStringArray({"IdeamXRSessionCoordinator", "GameHub"}));
    desc->set_semantic_tags(PackedStringArray({"vr", "xr", "openxr", "playtest", "handoff", "editor"}));
    desc->set_help_topic_id("IdeamVR");
    reg.register_tool_descriptor(desc);
}

void IdeamVRPlugin::_exit_tree() {
    remove_tool_menu_item("Ideam/Toggle Editor VR Session");

    if (vr_debugger_plugin_.is_valid()) {
        remove_debugger_plugin(vr_debugger_plugin_);
        vr_debugger_plugin_.unref();
    }

    if (coordinator_) {
        coordinator_->end_editor_vr_session();
        coordinator_->queue_free();
        coordinator_ = nullptr;
    }
    if (editor_xr_window_) {
        editor_xr_window_->queue_free();
        editor_xr_window_ = nullptr;
        editor_vr_rig_ = nullptr;
    }

    ToolRegistry::get_singleton().unregister_plugin_tools("IdeamVR");
    set_plugin_active("IdeamVR", false);
    IdeamEditorPlugin::_exit_tree();
}

bool IdeamVRPlugin::_build() {
    // Runs synchronously right before Godot launches the playtest child process.
    // Guarantees the Editor releases OpenXR cleanly before GameHub::start_xr() executes.
    if (coordinator_) {
        coordinator_->prepare_for_playtest_launch();
    }
    return true;
}

void IdeamVRPlugin::_ensure_editor_xr_host() {
    if (!editor_xr_window_) {
        editor_xr_window_ = memnew(Window);
        editor_xr_window_->set_name("IdeamEditorXRWindow");
        editor_xr_window_->set_title("Ideam Editor VR Mirror");
        editor_xr_window_->set_size(Vector2i(1280, 720));
        editor_xr_window_->set_visible(false);
        add_child(editor_xr_window_);
    }
    if (!editor_vr_rig_) {
        editor_vr_rig_ = memnew(IdeamVRSpatialRig3D);
        editor_vr_rig_->set_name("IdeamEditorVRSpatialRig3D");
        editor_xr_window_->add_child(editor_vr_rig_);
        Ref<IdeamUndoRedo> ur;
        ur.instantiate();
        ur->set_editor_undo_redo(get_undo_redo());
        editor_vr_rig_->set_undo_redo(ur);
    }
    _sync_editor_world_3d();
    if (coordinator_) {
        coordinator_->set_editor_xr_viewport(editor_xr_window_);
    }
}

void IdeamVRPlugin::_sync_editor_world_3d() {
    if (!editor_xr_window_) return;
    if (EditorInterface *ei = EditorInterface::get_singleton()) {
        if (Node *root = ei->get_edited_scene_root()) {
            if (Viewport *vp = root->get_viewport()) {
                editor_xr_window_->set_world_3d(vp->get_world_3d());
            }
            if (editor_vr_rig_) {
                editor_vr_rig_->set_target_scene_root(root);
            }
        }
    }
}

void IdeamVRPlugin::_on_toggle_editor_vr_menu() {
    if (!coordinator_) return;
    _ensure_editor_xr_host();
    const bool active = coordinator_->toggle_editor_vr_session();
    if (editor_xr_window_) {
        editor_xr_window_->set_visible(active);
    }
}

} // namespace ideam::godot_ext

#endif // TOOLS_ENABLED
