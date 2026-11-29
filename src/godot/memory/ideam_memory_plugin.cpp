#include "ideam_memory_plugin.h"
#include "memory_graph_inspector.h"
#include "memory_manager_inspector.h"
#include "memory_profiler.h"
#include "../tools/tool_registry.h"

#include <godot_cpp/classes/editor_interface.hpp>
#include <godot_cpp/classes/editor_undo_redo_manager.hpp>
#include <godot_cpp/variant/utility_functions.hpp>

// Bring Godot types into scope locally for the implementation file
using namespace godot;

namespace ideam::godot_ext {

IdeamMemoryPlugin *IdeamMemoryPlugin::singleton = nullptr;

void IdeamMemoryPlugin::_bind_methods() {
    // Stripped of composer methods; cleanly delegates UI heavy lifting to the Graphs plugin
}

IdeamMemoryPlugin::IdeamMemoryPlugin() {
    singleton = this;
}

IdeamMemoryPlugin::~IdeamMemoryPlugin() {
    if (singleton == this) {
        singleton = nullptr;
    }
}

void IdeamMemoryPlugin::_enter_tree() {
    validate_script_templates();
    
    // 1. Handshake: Announce the memory manager DOD plugin is active
    set_plugin_active("IdeamMemory", true);

    // 2. Registry: Register the memory scaffolding settings into the global Wizard ecosystem
    register_to_ecosystem("WizardSettings", "IdeamMemory", String(MEMORY_SETTINGS_PATH.data()));

    // Instantiate and register the Inspector UI for Memory Resources
    
    // This allows us to inspect MemoryBufferPODs and MemoryGrantPODs in the editor
    memory_graph_inspector = Ref<MemoryGraphInspector>(memnew(MemoryGraphInspector));
    add_inspector_plugin(memory_graph_inspector);
    
    // This allows direct access in the editor to the MemoryProfiler.
    memory_manager_inspector = Ref<MemoryManagerInspector>(memnew(MemoryManagerInspector));
    add_inspector_plugin(memory_manager_inspector);

    // 3. Tools & Tutorials Ecosystem Registration (Phase 4)
    auto &reg = ToolRegistry::get_singleton();
    const StringName ws_id("MemoryProfiler");

    reg.register_workspace_launcher({
        ws_id,
        "Memory Profiler",
        [](const Ref<Resource> &p_asset, const Ref<ToolContext> &p_ctx) {
            (void)p_ctx;
            Ref<MemoryManagerResource> mmr = p_asset;
            if (mmr.is_valid()) {
#ifdef TOOLS_ENABLED
                MemoryProfiler::profile_memory_manager(mmr, nullptr, IdeamMemoryPlugin::undo_redo());
#else
                MemoryProfiler::profile_memory_manager(mmr, nullptr);
#endif
            }
        },
        PackedStringArray({"memory", "dod", "profiler", "suballocator", "vr_scaling"}),
        StringName("MemoryProfiler")
    });

    reg.register_control({
        ws_id,
        "MemoryManagerResource",
        "Memory",
        "Memory Manager Profiler",
        UPDATE_ON_COMMIT,
        [](const Ref<Resource> &p_asset, const Ref<ToolContext> &p_ctx) -> Control * {
            (void)p_ctx;
            auto *profiler = memnew(MemoryProfiler);
            Ref<MemoryManagerResource> mmr = p_asset;
            if (mmr.is_valid()) profiler->open_resource(mmr);
            return profiler;
        },
        [](Control *p_ctrl, const Ref<Resource> &p_asset, const Ref<ToolContext> &p_ctx) {
            (void)p_ctx;
            if (auto *profiler = Object::cast_to<MemoryProfiler>(p_ctrl)) {
                Ref<MemoryManagerResource> mmr = p_asset;
                if (mmr.is_valid()) profiler->open_resource(mmr);
            }
        },
        PackedStringArray({"memory", "dod", "free_blocks", "fragmentation", "vr_scaling"}),
        StringName("MemoryProfiler"),
        PackedStringArray({"ideam_memory_profiler_basics"})
    });

    auto add_desc = [&](const char *p_id, ToolTier p_tier, const char *p_name, const char *p_desc,
                        std::initializer_list<const char *> p_classes, std::initializer_list<const char *> p_tags) {
        Ref<ToolDescriptor> d;
        d.instantiate();
        d->set_tool_id(StringName(p_id));
        d->set_tier(p_tier);
        d->set_plugin_id("IdeamMemory");
        d->set_display_name(p_name);
        d->set_description(p_desc);
        PackedStringArray cls;
        for (const char *c : p_classes) cls.append(c);
        d->set_handled_classes(cls);
        PackedStringArray tgs;
        for (const char *t : p_tags) tgs.append(t);
        d->set_semantic_tags(tgs);
        d->set_help_topic_id(StringName(p_id));
        reg.register_tool_descriptor(d);
    };

    add_desc(
        "MemoryProfiler", TOOL_TIER_BRIDGE, "DOD Memory Profiler",
        "Visualizes Master Block buffers, reclaimed free-block gaps, live fragmentation %, rebase counts, incremental compaction, and VR/adaptive memory budget scaling.",
        {"MemoryManagerResource", "MemoryBufferResource"},
        {"memory", "dod", "profiler", "fragmentation", "suballocator", "vr_scaling"}
    );
    add_desc(
        "MemoryRibbon", TOOL_TIER_DOMAIN, "Memory Ribbon",
        "Proportional bar visualization of active buffers, managed buffers, transient arena, reclaimed free-block gaps, and tail slack headroom.",
        {"MemoryManagerResource"},
        {"memory", "ribbon", "free_blocks", "headroom"}
    );
}

void IdeamMemoryPlugin::_exit_tree() {
    // Clean teardown of the inspector plugin
    remove_inspector_plugin(memory_graph_inspector);

    remove_inspector_plugin(memory_manager_inspector);
    
    auto &reg = ToolRegistry::get_singleton();
    reg.unregister_workspace_controls("MemoryProfiler");
    reg.unregister_workspace_launcher("MemoryProfiler");
    reg.unregister_plugin_tools("IdeamMemory");

    // Handshake: Remove plugin from active roster
    set_plugin_active("IdeamMemory", false);
}

#ifdef TOOLS_ENABLED
EditorUndoRedoManager *IdeamMemoryPlugin::undo_redo() {
    if (singleton) {
        return singleton->get_undo_redo();
    }
    return nullptr;
}
#endif

} // namespace ideam::godot_ext