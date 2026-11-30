#include "register_types.h"

#include <gdextension_interface.h>
#include <godot_cpp/core/defs.hpp>
#include <godot_cpp/godot.hpp>

// UI/Editor Handshake
#include "godot/editor/ideam_editor_plugin.h"
#include "godot/editor/ideam_editor_inspector_plugin.h"

// --- Utilities ---
#include "godot/utilities/ideam_undo_redo.h"
#include "godot/utilities/node_retargeter.h"
#include "godot/utilities/signal_connector.h"

// --- Controls ---
#include "godot/controls/runtime_resource_picker.h"
#include "godot/controls/runtime_inspector.h"
#include "godot/controls/3d/ui_atlas_subviewport.h"
#include "godot/controls/3d/control_3d_theme.h"
#include "godot/controls/3d/control_3d.h"
#include "godot/controls/3d/spatial_pointer_3d.h"
#include "godot/controls/3d/control_3d_pool.h"
#include "godot/controls/3d/labeller_3d.h"
#include "godot/controls/heatmap_grid.h"
#include "godot/controls/circular_gauge.h"
#include "godot/controls/selection_list.h"

#include "godot/controls/theme_registry.h"
#include "godot/controls/theme_selector.h"

// --- Tools Framework (5-Tier Architecture: Domain, Bridge, Smart, Workflow, Agent) ---
#include "godot/tools/tool_descriptor.h"
#include "godot/tools/tool_context.h"
#include "godot/tools/tool_registry.h"
#include "godot/tools/tool_workspace.h"
#include "godot/tools/bridge/bridge_contract.h"
#include "godot/tools/smart/smart_tool_profile.h"
#include "godot/tools/smart/smart_tool_base.h"
#include "godot/tools/workflow/workflow_profile.h"
#include "godot/tools/workflow/semantic_coverage_report.h"
#include "godot/tools/workflow/workflow_orchestrator.h"
#include "godot/tools/agent/semantic_style_rubric.h"
#include "godot/tools/agent/agent_tool_bridge.h"

// --- IdeamTutorials (Editor & Runtime Guided Learning + Co-Pilot) ---
#include "godot/tutorials/resources/tutorial_step_resource.h"
#include "godot/tutorials/resources/tutorial_resource.h"
#include "godot/tutorials/tutorial_progress_tracker.h"
#include "godot/tutorials/ui/tutorial_input_validator.h"
#include "godot/tutorials/ui/tutorial_spotlight_overlay.h"
#include "godot/tutorials/ui/tutorial_checklist_dock.h"
#include "godot/tutorials/ui/tutorial_macro_recorder.h"
#include "godot/tutorials/copilot/tutorial_context_indexer.h"
#include "godot/tutorials/copilot/tutorial_tool_dispatcher.h"
#include "godot/tutorials/copilot/tutorial_slm_bridge.h"
#include "godot/tutorials/ideam_tutorials_plugin.h"

// --- IdeamCymatics (Acoustic Waves, Chladni/Bessel Modal Fields & Music Zones) ---
#include "core/tasks/domains/cymatics/registration/cymatics_task_domain_pack.h"
#include "godot/cymatics/cymatic_map.h"
#include "godot/cymatics/jukebox_resource.h"
#include "godot/cymatics/editor/cymatics_inspector.h"
#include "godot/cymatics/ideam_cymatics_plugin.h"
#include "godot/tasks/domains/cymatics/data_oriented_cymatics.h"
#include "godot/tasks/domains/cymatics/cymatics_task_host.h"

// --- Project Tools (Tier 2 Ecosystem Bridge) ---
#include "godot/project_tools/project_blueprint_resource.h"
#include "godot/project_tools/ideam_project_contribution_registry.h"
#include "godot/project_tools/project_scaffold_engine.h"
#include "godot/project_tools/ui/class_picker_dialog.h"
#include "godot/project_tools/ui/project_blueprint_editor.h"
#include "godot/project_tools/ui/project_workspace.h"
#include "godot/project_tools/ideam_project_plugin.h"

// --- Graphs ---
#include "godot/graphs/ideam_graphs_plugin.h"

#include "godot/graphs/ideam_graph_resource.h"
#include "godot/graphs/ideam_graph_node_resource.h"
#include "godot/graphs/ideam_graph_edit.h"
#include "godot/graphs/ideam_graph_group_resource.h"
#include "godot/graphs/ideam_graph_node.h"
#include "godot/graphs/ideam_graph_inspector.h"
#include "godot/graphs/graph_composer.h"

// --- Memory ---
#include "godot/memory/ideam_memory_plugin.h"

#include "godot/memory/memory_manager_resource.h"
#include "godot/memory/memory_profiler.h"
#include "godot/memory/memory_ribbon.h"
#include "godot/memory/memory_ribbon_button.h"
#include "godot/memory/memory_block_button.h"
#include "godot/memory/block_grant_badge.h"
#include "godot/memory/memory_manager_inspector.h"

#include "godot/memory/memory_buffer_column_panel.h"
#include "godot/memory/memory_buffer_linkage_panel.h"
#include "godot/memory/managed_buffer_resource.h"
#include "godot/memory/managed_buffer_view.h"
#include "godot/memory/memory_buffer_tooltip.h"

#include "godot/memory/memory_buffer_resource.h"
#include "godot/memory/memory_buffer_view.h"

#include "godot/memory/aos_visualizer.h"
#include "godot/memory/flat_visualizer.h"
#include "godot/memory/memory_page_grid.h"
#include "godot/memory/ring_visualizer.h"
#include "godot/memory/soa_visualizer.h"
#include "godot/memory/sparse_set_visualizer.h"
#include "godot/memory/tiled_soa_visualizer.h"

#include "godot/memory/memory_grant_resource.h"
#include "godot/memory/memory_grant_view.h"

#include "godot/memory/grant_part_resource.h"
#include "godot/memory/grant_part_view.h"

#include "godot/memory/memory_buffer_selection_resource.h"
#include "godot/memory/memory_buffer_selection_view.h"
#include "godot/memory/grant_request_window.h"
#include "godot/memory/memory_inspectors.h"

#include "godot/memory/memory_graph_resource.h"
#include "godot/memory/memory_graph_edit.h"
#include "godot/memory/memory_graph_inspector.h"

#include "godot/memory/memory_graph_node_resource.h"
#include "godot/memory/memory_graph_node.h"

// --- Tasks ---
#include "godot/tasks/ideam_tasks_plugin.h"

#include "godot/tasks/task_graph_resource.h"
#include "godot/tasks/task_graph_edit.h"
#include "godot/tasks/task_graph_inspector.h"

#include "godot/tasks/task_resource.h"
#include "godot/tasks/task_graph_node.h"
#include "godot/tasks/task_graph_host.h" 

#include "godot/tasks/query_task_graph_node.h"
#include "godot/tasks/query_task_resource.h"

#include "godot/tasks/metadata_task_graph_node.h"
#include "godot/tasks/metadata_task_resource.h"

#include "godot/tasks/transform_task_graph_node.h"
#include "godot/tasks/transform_task_resource.h"

#include "godot/tasks/sub_graph_task_graph_node.h"
#include "godot/tasks/sub_graph_task_resource.h"

#include "godot/tasks/entry_fill_task_graph_node.h"
#include "godot/tasks/entry_fill_task_resource.h"

// --- Task Registration & Domain Packs ---
#include "core/tasks/registration/ideam_task_registry.h"
#include "core/tasks/registration/task_manifest.h"
#include "core/tasks/domains/games/registration/games_task_domain_pack.h"
#include "core/tasks/domains/geometry/registration/geometry_task_domain_pack.h"
#include "core/tasks/domains/minds/registration/minds_task_domain_pack.h"
#include "core/tasks/domains/narratives/registration/narratives_task_domain_pack.h"
#include "core/tasks/domains/splines/registration/splines_task_domain_pack.h"
#include "core/tasks/domains/tiles/registration/tiles_task_domain_pack.h"
#include "core/tasks/domains/procedural_generation/registration/procedural_generation_task_domain_pack.h"
#include "core/tasks/domains/wave_function_collapse/registration/wfc_task_domain_pack.h"
#include "core/tasks/domains/quantum_darwinism/registration/quantum_darwinism_task_domain_pack.h"
#include "core/tasks/domains/linguistics/registration/linguistics_task_domain_pack.h"
#include "core/tasks/domains/communications/registration/communications_task_domain_pack.h"
#include "core/tasks/domains/design/registration/design_task_domain_pack.h"
#include "core/tasks/domains/characters/registration/characters_task_domain_pack.h"
#include "core/tasks/domains/geomorphology/registration/geomorphology_task_domain_pack.h"
#include "core/tasks/domains/climatology/registration/climatology_task_domain_pack.h"
#include "core/tasks/domains/ecology/registration/ecology_task_domain_pack.h"

// --- Geometry (Shared Resources, 2D-to-3D Projector, 2D Canvases & Controls, DOD Bridge, Inspectors & Plugin) ---
#include "godot/geometry/geometry_resource.h"
#include "godot/geometry/geometry_2d_projector_3d.h"
#include "godot/geometry/csg_polygon_node_2d.h"
#include "godot/geometry/resources/polygon_2d_resource.h"
#include "godot/geometry/resources/voronoi_diagram_2d_resource.h"
#include "godot/geometry/resources/sdf_grid_2d_resource.h"
#include "godot/geometry/resources/tensor_field_2d_resource.h"
#include "godot/geometry/ui/geometry_canvas_2d_base.h"
#include "godot/geometry/ui/voronoi_2d_canvas.h"
#include "godot/geometry/ui/sdf_grid_2d_canvas.h"
#include "godot/geometry/ui/tensor_field_2d_canvas.h"
#include "godot/geometry/ui/geometry_composer.h"
#include "godot/geomorphology/ui/planetary_systems_modeler.h"
#include "godot/characters/ui/character_modeler.h"
#include "godot/characters/body_plan_resource.h"
#include "godot/characters/character_gallery_bank_resource.h"
#include "godot/characters/ui/body_plan_authoring_control.h"
#include "godot/characters/ui/scaffold_tree_editor.h"
#include "godot/characters/ui/socket_joint_editor.h"
#include "godot/characters/ui/proportion_ruler_editor.h"
#include "godot/characters/ui/constraint_rules_editor.h"
#include "godot/characters/ui/character_generator_control.h"
#include "godot/design/ui/blueprint_editor_control.h"
#include "godot/design/ui/design_composer.h"
#include "godot/design/proportion_ruler_resource.h"
#include "godot/design/form_scaffold_resource.h"
#include "godot/design/form_scaffold_node_3d.h"
#include "godot/design/ui/form_scaffold_control.h"
#include "godot/procedural_generation/ui/procedural_composer.h"
#include "godot/geometry/ui/geometry_csg_bridge_control.h"
#include "godot/geometry/ui/polygon_2d_control.h"
#include "godot/geometry/editor/geometry_editor_inspector_base.h"
#include "godot/geometry/ideam_geometry_plugin.h"
#include "godot/tasks/domains/geometry/data_oriented_geometry.h"
#include "godot/tasks/domains/geometry/geometry_task_host.h"

// --- Splines (Resources, SceneTree Nodes, Projectors, Tweener, DOD Bridge, UI & Plugin) ---
#include "godot/splines/spline_resource.h"
#include "godot/splines/ui/spline_canvas_base.h"
#include "godot/splines/ui/spline_control_base.h"
#include "godot/splines/ui/spline_point_field.h"
#include "godot/splines/ui/spline_section_field.h"
#include "godot/splines/ui/spline_path_container.h"
#include "godot/splines/ui/spline_hitbox_button.h"
#include "godot/splines/ui/spline_envelope_slider.h"
#include "godot/splines/ui/spline_tweener.h"

#include "godot/splines/spline_1d/spline_1d_resource.h"
#include "godot/splines/spline_1d/spline_node.h"
#include "godot/splines/spline_1d/spline_1d_control.h"

#include "godot/splines/spline_2d/spline_2d_resource.h"
#include "godot/splines/spline_2d/spline_node2d.h"
#include "godot/splines/spline_2d/spline_polygon_2d.h"
#include "godot/splines/spline_2d/spline_2d_projector_3d.h"
#include "godot/splines/spline_2d/spline_2d_control.h"

#include "godot/splines/spline_3d/spline_3d_resource.h"
#include "godot/splines/spline_3d/spline_node3d.h"
#include "godot/splines/spline_3d/spline_3d_control.h"
#include "godot/splines/spline_3d/spline_3d_gizmo.h"
#include "godot/splines/spline_3d/spline_cage_volume_resource.h"
#include "godot/splines/spline_3d/spline_cage_node_3d.h"
#include "godot/splines/spline_3d/spline_cage_gizmo.h"
#include "godot/splines/spline_3d/csg_spline_node_3d.h"
#include "godot/splines/spline_3d/csg_spline_gizmo.h"
#include "godot/splines/ui/spline_csg_bridge_control.h"
#include "godot/splines/spline_3d/spline_extrude_mesh_3d.h"
#include "godot/splines/spline_3d/spline_multi_mesh_3d.h"
#include "godot/splines/spline_3d/spline_zone_3d.h"

#include "godot/splines/spline_4d/spline_4d_resource.h"
#include "godot/splines/spline_4d/spline_node4d.h"
#include "godot/splines/spline_4d/spline_4d_control.h"
#include "godot/splines/spline_4d/color_spline_control.h"
#include "godot/splines/spline_4d/spline_4d_gizmo.h"

#include "godot/splines/editor/spline_editor_inspector_base.h"
#include "godot/splines/editor/spline_1d_resource_inspector.h"
#include "godot/splines/editor/spline_2d_resource_inspector.h"
#include "godot/splines/editor/spline_3d_resource_inspector.h"
#include "godot/splines/editor/spline_4d_resource_inspector.h"
#include "godot/splines/editor/spline_2d_viewport_editor.h"
#include "godot/splines/ideam_splines_plugin.h"
#include "godot/tasks/domains/splines/data_oriented_splines.h"
#include "godot/tasks/domains/splines/spline_task_host.h"

// --- Surfaces (Parametric NURBS/Coons/Gordon Curve-Network Quad-Patch Engine & Plugin) ---
#include "godot/surfaces/surface_patch_resource.h"
#include "godot/surfaces/nurbs_patch_3d_resource.h"
#include "godot/surfaces/coons_patch_3d_resource.h"
#include "godot/surfaces/cad_surface_resources.h"
#include "godot/surfaces/spline_collider_builder.h"
#include "godot/surfaces/surface_network_resource.h"
#include "godot/surfaces/surface_mesh_node_3d.h"
#include "godot/surfaces/ui/surface_patch_control.h"
#include "godot/surfaces/ui/surfaces_composer.h"
#include "godot/surfaces/editor/surfaces_inspector.h"
#include "godot/surfaces/ideam_surfaces_plugin.h"

// --- Tiles (Resources, SceneTree Nodes, 2D-to-3D Projector, Non-Euclidean & Planetary Tilings, DOD Bridge, UI Controls, Inspectors & Plugin) ---
#include "godot/tiles/tiling_resource.h"
#include "godot/tiles/wallpaper_tiling_resource.h"
#include "godot/tiles/composite_tiling_resource.h"
#include "godot/tiles/hyperbolic_poincare_tiling_resource.h"
#include "godot/tiles/spherical_goldberg_polyhedron_resource.h"
#include "godot/tiles/tiling_region_node_2d.h"
#include "godot/tiles/tiling_surface_node_3d.h"
#include "godot/tiles/tile_region_2d_projector_3d.h"
#include "godot/tiles/ui/tile_fundamental_domain_canvas.h"
#include "godot/tiles/ui/tiling_region_preview_canvas.h"
#include "godot/tiles/ui/wallpaper_group_selector_control.h"
#include "godot/tiles/ui/wallpaper_tiling_control.h"
#include "godot/tiles/ui/composite_tiling_control.h"
#include "godot/tiles/editor/tiling_editor_inspector_base.h"
#include "godot/tiles/editor/wallpaper_tiling_resource_inspector.h"
#include "godot/tiles/editor/composite_tiling_resource_inspector.h"
#include "godot/tiles/ideam_tiles_plugin.h"
#include "godot/tasks/domains/tiles/data_oriented_tiling.h"
#include "godot/tasks/domains/tiles/tile_task_host.h"

// --- Narratives (Resources, Helpers, DOD Bridge & Plugin) ---
#include "godot/narratives/narreme.h"
#include "godot/narratives/narremes/character.h"
#include "godot/narratives/narremes/location.h"
#include "godot/narratives/narremes/prop.h"
#include "godot/narratives/narremes/incident.h"
#include "godot/narratives/narremes/plot.h"
#include "godot/narratives/narremes/narrative.h"

#include "godot/narratives/helpers/relationship.h"
#include "godot/narratives/helpers/incident_condition.h"
#include "godot/narratives/helpers/causal_condition.h"
#include "godot/narratives/helpers/gameplay_condition.h"
#include "godot/narratives/helpers/narrative_condition.h"
#include "godot/narratives/helpers/plot_event.h"

#include "godot/narratives/editor/narratives_inspector.h"
#include "godot/narratives/ui/narrative_condition_field.h"
#include "godot/narratives/ui/narrative_control.h"
#include "godot/narratives/ui/location_map.h"
#include "godot/narratives/ui/relationship_map.h"
#include "godot/narratives/ui/plot_outliner.h"
#include "godot/narratives/ui/narratives_composer.h"
#include "godot/narratives/ideam_narratives_plugin.h"
#include "godot/tasks/domains/narratives/data_oriented_narrative.h"
#include "godot/tasks/domains/narratives/narrative_task_host.h"

// --- Minds (Akashic Tome & Reference Catalogue Resources, Nodes, DOD Bridge & Plugin) ---
#include "godot/minds/information_matrix_resource.h"
#include "godot/minds/agent_mind_resource.h"
#include "godot/minds/mind_agent_node.h"
#include "godot/minds/ideam_minds_plugin.h"
#include "godot/tasks/domains/minds/data_oriented_mind.h"
#include "godot/tasks/domains/minds/mind_task_host.h"

// --- Design (3D Styles, Themes, Sockets, Containers & Plugin) ---
#include "godot/design/style_3d_resource.h"
#include "godot/design/socket_3d.h"
#include "godot/design/container_3d.h"
#include "godot/design/symmetrical_container_3d.h"
#include "godot/design/bio_containers_3d.h"
#include "godot/design/metamorphic_container_3d.h"
#include "godot/design/parametric_assembly_resource.h"
#include "godot/design/blueprint_resource.h"
#include "godot/design/editor/design_inspector.h"
#include "godot/design/ideam_design_plugin.h"
#include "godot/tasks/domains/design/data_oriented_design.h"
#include "godot/tasks/domains/design/design_task_host.h"

// --- Characters (Parametric Character Blueprints, Apparel, Nodes, UI, DOD Bridge & Plugin) ---
#include "godot/characters/character_apparel_resource.h"
#include "godot/characters/loomis_character_3d_resource.h"
#include "godot/characters/loomis_character_node_3d.h"
#include "godot/characters/ui/character_morph_slider_panel.h"
#include "godot/characters/editor/characters_inspector.h"
#include "godot/characters/ideam_characters_plugin.h"
#include "godot/tasks/domains/characters/data_oriented_characters.h"
#include "godot/tasks/domains/characters/characters_task_host.h"

// --- Geomorphology (Tectonics, Stratigraphy, Pipe Hydrology, Karst, UI, DOD Bridge & Plugin) ---
#include "godot/geomorphology/geomorphology_terrain_resource.h"
#include "godot/geomorphology/ui/stratigraphic_column_inspector_control.h"
#include "godot/geomorphology/ui/geomorphology_map_layer_preview_canvas.h"
#include "godot/geomorphology/editor/geomorphology_inspector.h"
#include "godot/geomorphology/ideam_geomorphology_plugin.h"
#include "godot/tasks/domains/geomorphology/data_oriented_geomorphology.h"
#include "godot/tasks/domains/geomorphology/geomorphology_task_host.h"

// --- Climatology (Synoptic Winds, Foehn Microphysics, Tornado Vortices, UI, DOD Bridge & Plugin) ---
#include "godot/climatology/climatology_weather_resource.h"
#include "godot/climatology/ui/thermodynamic_sounding_skewt_control.h"
#include "godot/climatology/ui/climatology_synoptic_map_preview_canvas.h"
#include "godot/climatology/editor/climatology_inspector.h"
#include "godot/climatology/ideam_climatology_plugin.h"
#include "godot/tasks/domains/climatology/data_oriented_climatology.h"
#include "godot/tasks/domains/climatology/climatology_task_host.h"

// --- Ecology (Whittaker Biomes, Succession, Soil NPK, Rothermel Wildfire, Trophic Web, UI, DOD Bridge & Plugin) ---
#include "godot/ecology/ecology_biosphere_resource.h"
#include "godot/ecology/ui/whittaker_ordination_and_trophic_control.h"
#include "godot/ecology/ui/ecology_biome_map_preview_canvas.h"
#include "godot/ecology/editor/ecology_inspector.h"
#include "godot/ecology/ideam_ecology_plugin.h"
#include "godot/tasks/domains/ecology/data_oriented_ecology.h"
#include "godot/tasks/domains/ecology/ecology_task_host.h"

// --- Procedural Generation, Wave Function Collapse & Quantum Darwinism ---
#include "godot/procedural_generation/procedural_generator_resource.h"
#include "godot/procedural_generation/analysis_rule.h"
#include "godot/procedural_generation/generation_rule.h"
#include "godot/procedural_generation/procedural_pattern.h"
#include "godot/procedural_generation/procedural_patterner.h"
#include "godot/procedural_generation/editor/procedural_generator_inspector_base.h"
#include "godot/procedural_generation/ideam_procedural_generation_plugin.h"
#include "godot/tasks/domains/procedural_generation/data_oriented_procedural_generation.h"
#include "godot/tasks/domains/procedural_generation/procedural_generation_task_host.h"
#include "godot/wave_function_collapse/wfc_rule_tensor_resource.h"
#include "godot/wave_function_collapse/ideam_wave_function_collapse_plugin.h"
#include "godot/tasks/domains/wave_function_collapse/data_oriented_wfc.h"
#include "godot/tasks/domains/wave_function_collapse/wfc_task_host.h"
#include "godot/quantum_darwinism/quantum_darwinism_channel_spec.h"
#include "godot/quantum_darwinism/quantum_darwinism_generator_resource.h"
#include "godot/quantum_darwinism/quantum_darwinism_stabilizer_resource.h"
#include "godot/quantum_darwinism/ui/pointer_state_horizon_visualizer.h"
#include "godot/quantum_darwinism/editor/quantum_darwinism_inspector.h"
#include "godot/quantum_darwinism/ideam_quantum_darwinism_plugin.h"
#include "godot/tasks/domains/quantum_darwinism/data_oriented_quantum_darwinism.h"
#include "godot/tasks/domains/quantum_darwinism/quantum_darwinism_task_host.h"

// --- Linguistics & Communications ---
#include "godot/linguistics/sememe_resource.h"
#include "godot/linguistics/lexicon_resource.h"
#include "godot/linguistics/semantic_prompt_parser.h"
#include "godot/linguistics/metadata_linguistics_manager.h"
#include "godot/linguistics/linguistic_object_profiler.h"
#include "godot/linguistics/editor/linguistics_inspector.h"
#include "godot/linguistics/ideam_linguistics_plugin.h"
#include "godot/tasks/domains/linguistics/data_oriented_linguistics.h"
#include "godot/tasks/domains/linguistics/linguistics_task_host.h"
#include "godot/communications/communication_medium_resource.h"
#include "godot/communications/discourse_resource.h"
#include "godot/communications/transceiver_nodes.h"
#include "godot/communications/editor/communications_inspector.h"
#include "godot/communications/ideam_communications_plugin.h"
#include "godot/tasks/domains/communications/data_oriented_communications.h"
#include "godot/tasks/domains/communications/communications_task_host.h"

// --- Games Plugin & DOD Bridge ---
#include "godot/games/ideam_games_plugin.h"

#include "godot/games/game_hub.h"
#include "godot/vr/ideam_xr_session_coordinator.h"
#include "godot/vr/ideam_vr_spatial_rig_3d.h"
#include "godot/vr/spatial_scene_tree_visualizer_3d.h"
#include "godot/vr/runtime_scene_tree_control.h"
#ifdef TOOLS_ENABLED
#include "godot/vr/ideam_vr_debugger_plugin.h"
#include "godot/vr/ideam_vr_plugin.h"
#endif
#include "godot/games/game.h"

#include "godot/games/game_player_manager.h"
#include "godot/games/game_player.h"
#include "godot/games/game_player_profile.h"

#include "godot/games/game_entity.h"
#include "godot/games/game_entities/game_board.h"
#include "godot/games/game_entities/game_agent.h"
#include "godot/games/game_entities/actions/game_agent_action.h"
#include "godot/games/game_entities/game_piece.h"
#include "godot/games/game_entities/actions/game_piece_action.h"

#include "godot/games/game_entities/actions/game_interaction.h"

#include "godot/games/game_property.h"
#include "godot/games/game_property_modifier.h"

#include "godot/games/scene_transition.h"
#include "godot/tasks/domains/games/data_oriented_game.h"
#include "godot/tasks/domains/games/data_oriented_game_board.h"

// --- Gameplay ---
#include "godot/games/gameplay/gameplay_resource.h"
#include "godot/games/gameplay/gameplay_accessibility_option.h"
#include "godot/games/gameplay/gameplay_audio_option.h"
#include "godot/games/gameplay/gameplay_graphics_option.h"
#include "godot/games/gameplay/gameplay_difficulty.h"
#include "godot/games/gameplay/gameplay_control_map.h"
#include "godot/games/gameplay/gameplay_mode.h"
#include "godot/games/gameplay/gameplay_perspective.h"
#include "godot/games/gameplay/gameplay_rule.h"
#include "godot/games/gameplay/gameplay_style.h"
#include "godot/games/gameplay/xr_eye_effect_resource.h"

// --- Games UI ---
#include "godot/games/ui/game_hub_ui.h"
#include "godot/games/ui/game_menu.h"
#include "godot/games/ui/game_options_menu.h"
#include "godot/games/ui/game_pause_menu.h"
#include "godot/games/ui/chapter_select.h"

#include "godot/games/ui/game_agent_action_tool.h"
#include "godot/games/ui/game_agent_action_sequencer.h"

#include "godot/games/ui/accessibility_live_preview_card.h"
#include "godot/games/ui/control_action_rebind_matrix.h"
#include "godot/games/ui/control_stick_deadzone_visualizer.h"
#include "godot/games/ui/cymatic_audio_compass.h"
#include "godot/games/ui/difficulty_profile_radar.h"
#include "godot/games/ui/gameplay_context_hud_indicator.h"
#include "godot/games/ui/game_property_gauge.h"
#include "godot/games/ui/perspective_frustum_visualizer.h"

// --- Games Editors ---
#include "godot/games/editor/game_agent_editor_inspector_plugin.h"
#include "godot/games/editor/game_agent_action_editor_inspector_plugin.h"

#include "godot/games/editor/gameplay_editor_debugger_plugin.h"
#include "godot/games/editor/gameplay_resource_editor_inspector_plugin.h"
#include "godot/games/editor/gameplay_rule_editor_inspector_plugin.h"
#include "godot/games/editor/gameplay_style_cascade_dock.h"

// --- Trans-Environment Gizmos (Phase 1) ---
#include "godot/gizmos/ideam_gizmo.h"
#include "godot/gizmos/ideam_gizmo_style_resolver.h"
#include "godot/gizmos/ideam_gizmo_backend.h"
#include "godot/gizmos/ideam_spatial_toolbar.h"
#include "godot/gizmos/ideam_viewport_3d_host.h"

// --- Characters Scaffolding Gizmo (Phase 2) ---
#include "godot/characters/character_feature_gizmo.h"
#include "godot/characters/character_scaffold_gizmo.h"
#include "godot/characters/character_topology_gizmo.h"
#include "godot/climatology/climatology_weather_gizmo.h"
#include "godot/cymatics/music_zone_gizmo.h"
#include "godot/ecology/ecology_biosphere_gizmo.h"
#include "godot/geometry/geometry_projector_gizmo.h"
#include "godot/geomorphology/geomorphology_terrain_gizmo.h"

using namespace godot;
using namespace ideam::core;

void initialize_ideam_core_module(ModuleInitializationLevel p_level) {
    // ========================================================================
    // SCENE LEVEL
    // ========================================================================
    if (p_level == MODULE_INITIALIZATION_LEVEL_SCENE) {
        
        GDREGISTER_CLASS(ideam::core::IdeamTaskRegistry);
        GDREGISTER_CLASS(ideam::core::TaskManifest);
        
        // --- Utilities ---
        GDREGISTER_CLASS(ideam::godot_ext::IdeamUndoRedo);
        GDREGISTER_CLASS(ideam::godot_ext::NodeRetargeter);
        GDREGISTER_CLASS(ideam::godot_ext::SignalConnector);

        // --- Trans-Environment Gizmos & Spatial Toolbars (Phase 1) ---
        GDREGISTER_CLASS(ideam::godot_ext::IdeamGizmoStyleResolver);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamViewportGizmoBackend);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamGizmoSession);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamSpatialToolbar);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamViewport3DHost);

        // --- Controls ---
        GDREGISTER_CLASS(ideam::godot_ext::RuntimeResourcePicker);
        GDREGISTER_CLASS(ideam::godot_ext::RuntimeInspector);
        GDREGISTER_CLASS(ideam::godot_ext::UIAtlasSubViewport);
        GDREGISTER_CLASS(ideam::godot_ext::Control3DTheme);
        GDREGISTER_CLASS(ideam::godot_ext::Control3D);
        GDREGISTER_CLASS(ideam::godot_ext::SpatialPointer3D);
        GDREGISTER_CLASS(ideam::godot_ext::Control3DPool);
        GDREGISTER_CLASS(ideam::godot_ext::Labeller3D);
        GDREGISTER_CLASS(ideam::godot_ext::CircularGauge);
        GDREGISTER_CLASS(ideam::godot_ext::HeatmapGrid);
        GDREGISTER_CLASS(ideam::godot_ext::SelectionList);

        GDREGISTER_CLASS(ideam::godot_ext::ThemeRegistry);
        GDREGISTER_CLASS(ideam::godot_ext::ThemeSelector);
        // --- Tools Framework (5-Tier Architecture) ---
        GDREGISTER_CLASS(ideam::godot_ext::ToolDescriptor);
        GDREGISTER_CLASS(ideam::godot_ext::ToolContext);
        GDREGISTER_CLASS(ideam::godot_ext::ToolWorkspace);
        GDREGISTER_CLASS(ideam::godot_ext::BridgeHandoffReceipt);
        GDREGISTER_CLASS(ideam::godot_ext::SmartToolProfile);
        GDREGISTER_CLASS(ideam::godot_ext::SmartToolBase);
        GDREGISTER_CLASS(ideam::godot_ext::WorkflowProfile);
        GDREGISTER_CLASS(ideam::godot_ext::SemanticCoverageReport);
        GDREGISTER_CLASS(ideam::godot_ext::WorkflowOrchestrator);
        GDREGISTER_CLASS(ideam::godot_ext::SemanticStyleRubric);
        GDREGISTER_CLASS(ideam::godot_ext::AgentToolBridge);

        // --- IdeamTutorials (Editor & Runtime Guided Learning) ---
        GDREGISTER_CLASS(ideam::godot_ext::TutorialStepResource);
        GDREGISTER_CLASS(ideam::godot_ext::TutorialResource);
        GDREGISTER_CLASS(ideam::godot_ext::TutorialProgressTracker);
        GDREGISTER_CLASS(ideam::godot_ext::TutorialInputValidator);
        GDREGISTER_CLASS(ideam::godot_ext::TutorialCalloutBubble);
        GDREGISTER_CLASS(ideam::godot_ext::TutorialSpotlightOverlay);
        GDREGISTER_CLASS(ideam::godot_ext::TutorialChecklistDock);
        GDREGISTER_CLASS(ideam::godot_ext::TutorialMacroRecorder);
        GDREGISTER_CLASS(ideam::godot_ext::TutorialContextIndexer);
        GDREGISTER_CLASS(ideam::godot_ext::TutorialToolDispatcher);
        GDREGISTER_CLASS(ideam::godot_ext::TutorialSLMBridge);

        // --- IdeamCymatics ---
        GDREGISTER_CLASS(ideam::godot_ext::CymaticMap);
        GDREGISTER_CLASS(ideam::godot_ext::JukeboxResource);
        GDREGISTER_CLASS(ideam::godot_ext::MusicZoneNode3D);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedCymatics);
        GDREGISTER_CLASS(ideam::godot_ext::CymaticsTaskHost);

        // --- Project Tools (Phase 1 & Phase 2) ---
        GDREGISTER_CLASS(ideam::godot_ext::ProjectScriptSpec);
        GDREGISTER_CLASS(ideam::godot_ext::ProjectResourceSpec);
        GDREGISTER_CLASS(ideam::godot_ext::ProjectSceneNodeSpec);
        GDREGISTER_CLASS(ideam::godot_ext::ProjectSceneSpec);
        GDREGISTER_CLASS(ideam::godot_ext::ProjectSettingPatch);
        GDREGISTER_CLASS(ideam::godot_ext::ProjectModuleManifest);
        GDREGISTER_CLASS(ideam::godot_ext::ProjectBlueprintResource);
        GDREGISTER_CLASS(ideam::godot_ext::ProjectScaffoldEngine);
        GDREGISTER_CLASS(ideam::godot_ext::ClassPickerDialog);
        GDREGISTER_CLASS(ideam::godot_ext::ProjectBlueprintEditor);
        GDREGISTER_CLASS(ideam::godot_ext::ProjectWorkspace);
        
        // --- Graphs ---
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::IdeamGraphResource);
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::IdeamGraphNodeResource);
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::IdeamGraphEdit);
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::IdeamGraphNode);

        GDREGISTER_CLASS(ideam::godot_ext::GraphComposer);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamGraphGroupResource);
        
        // --- Memory ---
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::MemoryGraphResource);
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::MemoryGraphNodeResource);
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::MemoryGraphEdit);
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::MemoryGraphNode);

        GDREGISTER_CLASS(ideam::godot_ext::MemoryManagerResource);

        GDREGISTER_CLASS(ideam::godot_ext::MemoryBufferColumnPanel);
        GDREGISTER_CLASS(ideam::godot_ext::MemoryBufferLinkagePanel);
        GDREGISTER_CLASS(ideam::godot_ext::ManagedBufferResource);
        GDREGISTER_CLASS(ideam::godot_ext::ManagedBufferView);

        GDREGISTER_CLASS(ideam::godot_ext::MemoryBufferResource);
        GDREGISTER_CLASS(ideam::godot_ext::MemoryBufferView);
        GDREGISTER_CLASS(ideam::godot_ext::MemoryBufferTooltip);

        GDREGISTER_CLASS(ideam::godot_ext::MemoryPageGrid);
        GDREGISTER_CLASS(ideam::godot_ext::AoSVisualizer);
        GDREGISTER_CLASS(ideam::godot_ext::FlatVisualizer);
        GDREGISTER_CLASS(ideam::godot_ext::RingVisualizer);
        GDREGISTER_CLASS(ideam::godot_ext::SoAVisualizer);
        GDREGISTER_CLASS(ideam::godot_ext::SparseSetVisualizer);
        GDREGISTER_CLASS(ideam::godot_ext::TiledSoAVisualizer);

        GDREGISTER_CLASS(ideam::godot_ext::MemoryBufferSelectionResource);
        GDREGISTER_CLASS(ideam::godot_ext::MemoryBufferSelectionView);
        GDREGISTER_CLASS(ideam::godot_ext::MemoryGrantResource);
        GDREGISTER_CLASS(ideam::godot_ext::MemoryGrantView);

        GDREGISTER_CLASS(ideam::godot_ext::GrantPartResource);
        GDREGISTER_CLASS(ideam::godot_ext::GrantPartView);

        GDREGISTER_CLASS(ideam::godot_ext::MemoryGrantInspector);
        GDREGISTER_CLASS(ideam::godot_ext::MemorySelectionInspector);
        GDREGISTER_CLASS(ideam::godot_ext::GrantRequestWindow);

        GDREGISTER_CLASS(ideam::godot_ext::MemoryProfiler);
        GDREGISTER_CLASS(ideam::godot_ext::MemoryRibbon);
        GDREGISTER_CLASS(ideam::godot_ext::MemoryRibbonButton);
        GDREGISTER_CLASS(ideam::godot_ext::MemoryBlockButton);
        GDREGISTER_CLASS(ideam::godot_ext::BlockGrantBadge);
        
        // --- Tasks ---
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::TaskResource);
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::TaskGraphNode);

        GDREGISTER_CLASS(ideam::godot_ext::TaskGraphResource);
        GDREGISTER_CLASS(ideam::godot_ext::TaskGraphHost);
        GDREGISTER_CLASS(ideam::godot_ext::TaskGraphEdit);
        
        GDREGISTER_CLASS(ideam::godot_ext::MetadataTaskResource);
        GDREGISTER_CLASS(ideam::godot_ext::MetadataTaskGraphNode);
        
        GDREGISTER_CLASS(ideam::godot_ext::QueryTaskResource);
        GDREGISTER_CLASS(ideam::godot_ext::QueryTaskGraphNode);

        GDREGISTER_CLASS(ideam::godot_ext::TransformTaskResource);
        GDREGISTER_CLASS(ideam::godot_ext::TransformTaskGraphNode);

        GDREGISTER_CLASS(ideam::godot_ext::SubGraphTaskResource);
        GDREGISTER_CLASS(ideam::godot_ext::SubGraphTaskGraphNode);

        GDREGISTER_CLASS(ideam::godot_ext::EntryFillTaskResource);
        GDREGISTER_CLASS(ideam::godot_ext::EntryFillTaskGraphNode);

        // --- Geometry (Base Resource, Shared Geometry Resources, 2D-to-3D Projector, DOD Bridge, Canvases & UI Controls) ---
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::GeometryResource);
        GDREGISTER_CLASS(ideam::godot_ext::Polygon2DResource);
        GDREGISTER_CLASS(ideam::godot_ext::VoronoiDiagram2DResource);
        GDREGISTER_CLASS(ideam::godot_ext::SDFGrid2DResource);
        GDREGISTER_CLASS(ideam::godot_ext::TensorField2DResource);
        GDREGISTER_CLASS(ideam::godot_ext::Geometry2DProjector3D);
        GDREGISTER_CLASS(ideam::godot_ext::CSGPolygonNode2D);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedGeometry);
        GDREGISTER_CLASS(ideam::godot_ext::GeometryTaskHost);

        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::GeometryCanvas2DBase);
        GDREGISTER_CLASS(ideam::godot_ext::Polygon2DCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::Voronoi2DCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::Voronoi2DControl);
        GDREGISTER_CLASS(ideam::godot_ext::SDFGrid2DCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::SDFGrid2DControl);
        GDREGISTER_CLASS(ideam::godot_ext::TensorField2DCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::TensorField2DControl);
        GDREGISTER_CLASS(ideam::godot_ext::GeometryComposer);
        GDREGISTER_CLASS(ideam::godot_ext::PlanetarySystemsModeler);
        GDREGISTER_CLASS(ideam::godot_ext::CharacterModeler);
        GDREGISTER_CLASS(ideam::godot_ext::BodyPlanResource);
        GDREGISTER_CLASS(ideam::godot_ext::LoomisCharacter3DResource);
        GDREGISTER_CLASS(ideam::godot_ext::LoomisCharacterNode3D);
        GDREGISTER_CLASS(ideam::godot_ext::CharacterGalleryBankResource);
        GDREGISTER_CLASS(ideam::godot_ext::BodyPlanAuthoringControl);
        GDREGISTER_CLASS(ideam::godot_ext::ScaffoldTreeEditor);
        GDREGISTER_CLASS(ideam::godot_ext::SocketJointEditor);
        GDREGISTER_CLASS(ideam::godot_ext::ProportionRulerEditor);
        GDREGISTER_CLASS(ideam::godot_ext::ConstraintRulesEditor);
        GDREGISTER_CLASS(ideam::godot_ext::CharacterGeneratorControl);
        GDREGISTER_CLASS(ideam::godot_ext::BlueprintPreviewSurface);
        GDREGISTER_CLASS(ideam::godot_ext::BlueprintEditorControl);
        GDREGISTER_CLASS(ideam::godot_ext::DesignComposer);
        GDREGISTER_CLASS(ideam::godot_ext::ProportionRulerGraphResource);
        GDREGISTER_CLASS(ideam::godot_ext::FormScaffoldResource);
        GDREGISTER_CLASS(ideam::godot_ext::FormScaffoldNode3D);
        GDREGISTER_CLASS(ideam::godot_ext::FormScaffoldControl);
        GDREGISTER_CLASS(ideam::godot_ext::NarrativeConditionField);
        GDREGISTER_CLASS(ideam::godot_ext::NarrativeControl);
        GDREGISTER_CLASS(ideam::godot_ext::LocationMap);
        GDREGISTER_CLASS(ideam::godot_ext::RelationshipMap);
        GDREGISTER_CLASS(ideam::godot_ext::PlotOutliner);
        GDREGISTER_CLASS(ideam::godot_ext::NarrativesComposer);
        GDREGISTER_CLASS(ideam::godot_ext::ProceduralComposer);
        GDREGISTER_CLASS(ideam::godot_ext::GeometryCSGPreviewCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::GeometryCSGBridgeControl);
        GDREGISTER_CLASS(ideam::godot_ext::Polygon2DControl);

        // --- Splines (Resources, SceneTree Nodes, 3D Tools, Tweener, DOD Bridge & Runtime/Editor UI Controls) ---
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::SplineResource);
        GDREGISTER_CLASS(ideam::godot_ext::Spline1DResource);
        GDREGISTER_CLASS(ideam::godot_ext::Spline2DResource);
        GDREGISTER_CLASS(ideam::godot_ext::Spline3DResource);
        GDREGISTER_CLASS(ideam::godot_ext::SplineCageVolumeResource);
        GDREGISTER_CLASS(ideam::godot_ext::Spline4DResource);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedSplines);
        GDREGISTER_CLASS(ideam::godot_ext::SplineTaskHost);

        GDREGISTER_CLASS(ideam::godot_ext::SplineNode);
        GDREGISTER_CLASS(ideam::godot_ext::SplineNode2D);
        GDREGISTER_CLASS(ideam::godot_ext::SplinePolygon2D);
        GDREGISTER_CLASS(ideam::godot_ext::Spline2DProjector3D);
        GDREGISTER_CLASS(ideam::godot_ext::SplineNode3D);
        GDREGISTER_CLASS(ideam::godot_ext::SplineCageNode3D);
        GDREGISTER_CLASS(ideam::godot_ext::CSGSplineNode3D);
        GDREGISTER_CLASS(ideam::godot_ext::SplineExtrudeMesh3D);

        // --- Surfaces (NURBS, Coons/Gordon, Multi-Patch Networks, 3D Node & Tools UI) ---
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::SurfacePatchResource);
        GDREGISTER_CLASS(ideam::godot_ext::NurbsPatch3DResource);
        GDREGISTER_CLASS(ideam::godot_ext::CoonsPatch3DResource);
        GDREGISTER_CLASS(ideam::godot_ext::LoftSurface3DResource);
        GDREGISTER_CLASS(ideam::godot_ext::RevolveSurface3DResource);
        GDREGISTER_CLASS(ideam::godot_ext::BirailSweepSurface3DResource);
        GDREGISTER_CLASS(ideam::godot_ext::SplineColliderBuilder);
        GDREGISTER_CLASS(ideam::godot_ext::SurfaceNetworkResource);
        GDREGISTER_CLASS(ideam::godot_ext::SurfaceMeshNode3D);
        GDREGISTER_CLASS(ideam::godot_ext::SurfacePatchControl);
        GDREGISTER_CLASS(ideam::godot_ext::SurfacesComposer);
        GDREGISTER_CLASS(ideam::godot_ext::SplineMultiMesh3D);
        GDREGISTER_CLASS(ideam::godot_ext::SplineZone3D);
        GDREGISTER_CLASS(ideam::godot_ext::SplineNode4D);

        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::SplineCanvasBase);
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::SplineControlBase);
        GDREGISTER_CLASS(ideam::godot_ext::SplinePointField);
        GDREGISTER_CLASS(ideam::godot_ext::SplineSectionField);

        GDREGISTER_CLASS(ideam::godot_ext::Spline1DEqualizerCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::Spline1DControl);
        GDREGISTER_CLASS(ideam::godot_ext::Spline2DCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::Spline2DControl);
        GDREGISTER_CLASS(ideam::godot_ext::Spline3DControl);
        GDREGISTER_CLASS(ideam::godot_ext::SplineCSGBridgeControl);
        GDREGISTER_CLASS(ideam::godot_ext::Spline4DWChannelCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::Spline4DControl);
        GDREGISTER_CLASS(ideam::godot_ext::ColorSplineWheelCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::ColorSplineControl);

        GDREGISTER_CLASS(ideam::godot_ext::SplinePathContainer);
        GDREGISTER_CLASS(ideam::godot_ext::SplineHitboxButton);
        GDREGISTER_CLASS(ideam::godot_ext::SplineRegionControl);
        GDREGISTER_CLASS(ideam::godot_ext::SplineEnvelopeSlider);

        GDREGISTER_CLASS(ideam::godot_ext::SplineTweenTrack);
        GDREGISTER_CLASS(ideam::godot_ext::SplineTweenResource);
        GDREGISTER_CLASS(ideam::godot_ext::SplineTweener);
        GDREGISTER_CLASS(ideam::godot_ext::SplineTweenerControl);

        // --- Tiles (Resources, SceneTree Nodes, 2D-to-3D Projector, Non-Euclidean & Planetary Tilings, DOD Bridge & Runtime/Editor UI Controls) ---
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::TilingResource);
        GDREGISTER_CLASS(ideam::godot_ext::WallpaperTilingResource);
        GDREGISTER_CLASS(ideam::godot_ext::CompositeTilingResource);
        GDREGISTER_CLASS(ideam::godot_ext::HyperbolicPoincareTilingResource);
        GDREGISTER_CLASS(ideam::godot_ext::SphericalGoldbergPolyhedronResource);
        GDREGISTER_CLASS(ideam::godot_ext::TilingRegionNode2D);
        GDREGISTER_CLASS(ideam::godot_ext::TilingSurfaceNode3D);
        GDREGISTER_CLASS(ideam::godot_ext::TileRegion2DProjector3D);
        GDREGISTER_CLASS(ideam::godot_ext::GeodesicPlanetNode3D);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedTiling);
        GDREGISTER_CLASS(ideam::godot_ext::TileTaskHost);

        GDREGISTER_CLASS(ideam::godot_ext::TileFundamentalDomainCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::TilingRegionPreviewCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::WallpaperGroupSelectorControl);
        GDREGISTER_CLASS(ideam::godot_ext::WallpaperTilingControl);
        GDREGISTER_CLASS(ideam::godot_ext::CompositeTilingControl);
        GDREGISTER_CLASS(ideam::godot_ext::PoincareDiskTilingCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::HyperbolicPoincareTilingControl);
        GDREGISTER_CLASS(ideam::godot_ext::SphericalGoldbergPreviewCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::SphericalGoldbergControl);

        // --- Narratives & DOD Bridge ---
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::Narreme);

        GDREGISTER_CLASS(ideam::godot_ext::Narrative);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedNarrative);
        GDREGISTER_CLASS(ideam::godot_ext::NarrativeTaskHost);
        GDREGISTER_CLASS(ideam::godot_ext::Character);
        GDREGISTER_CLASS(ideam::godot_ext::Location);
        GDREGISTER_CLASS(ideam::godot_ext::Prop);
        GDREGISTER_CLASS(ideam::godot_ext::Incident);
        GDREGISTER_CLASS(ideam::godot_ext::Plot);

        // --- Narrative Helper Classes ---
        GDREGISTER_CLASS(ideam::godot_ext::Relationship);
        GDREGISTER_CLASS(ideam::godot_ext::Incident_Condition);
        GDREGISTER_CLASS(ideam::godot_ext::Causal_Condition);
        GDREGISTER_CLASS(ideam::godot_ext::Gameplay_Condition);
        GDREGISTER_CLASS(ideam::godot_ext::Narrative_Condition);
        GDREGISTER_CLASS(ideam::godot_ext::Plot_Event);

        // --- Minds & DOD Bridge (Section 1.1 & Section 2.2) ---
        GDREGISTER_CLASS(ideam::godot_ext::InformationMatrixResource);
        GDREGISTER_CLASS(ideam::godot_ext::AgentMindResource);
        GDREGISTER_CLASS(ideam::godot_ext::MindAgentNode);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedMind);
        GDREGISTER_CLASS(ideam::godot_ext::MindTaskHost);

        // --- Design (Section 1.1 & Section 2.1) ---
        GDREGISTER_CLASS(ideam::godot_ext::Style3DResource);
        GDREGISTER_CLASS(ideam::godot_ext::Theme3DResource);
        GDREGISTER_CLASS(ideam::godot_ext::Socket3D);
        GDREGISTER_CLASS(ideam::godot_ext::Container3D);
        GDREGISTER_CLASS(ideam::godot_ext::BoxContainer3D);
        GDREGISTER_CLASS(ideam::godot_ext::GridContainer3D);
        GDREGISTER_CLASS(ideam::godot_ext::RadialContainer3D);
        GDREGISTER_CLASS(ideam::godot_ext::SplineContainer3D);
        GDREGISTER_CLASS(ideam::godot_ext::ProportionContainer3D);
        GDREGISTER_CLASS(ideam::godot_ext::SymmetricalContainer3D);
        GDREGISTER_CLASS(ideam::godot_ext::ChainContainer3D);
        GDREGISTER_CLASS(ideam::godot_ext::BranchingContainer3D);
        GDREGISTER_CLASS(ideam::godot_ext::MetamorphicMutationResource);
        GDREGISTER_CLASS(ideam::godot_ext::MetamorphicContainer3D);
        GDREGISTER_CLASS(ideam::godot_ext::Socket3DGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::CharacterScaffoldGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::CharacterTopologyGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::CharacterFeatureGizmo);
        // Trans-Environment Migrated & Domain IdeamGizmos (Runtime + Editor)
        GDREGISTER_CLASS(ideam::godot_ext::Spline3DGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::SplineCageGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::CSGSplineGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::Spline4DGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::SplineExtrudeGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::SplineScatterGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::SplineCorridorGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::SurfacePatchGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::GeodesicPlanetGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::GeomorphologyTerrainGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::GeometryProjectorGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::EcologyBiosphereGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::ClimatologyWeatherGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::MusicZoneGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::SemanticStructure3D);
        GDREGISTER_CLASS(ideam::godot_ext::ParametricAssemblyRecipeResource);
        GDREGISTER_CLASS(ideam::godot_ext::ParametricAssemblyNode3D);
        GDREGISTER_CLASS(ideam::godot_ext::BlueprintResource);
        GDREGISTER_CLASS(ideam::godot_ext::BlueprintCanvas2D);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedDesign);
        GDREGISTER_CLASS(ideam::godot_ext::DesignTaskHost);

        // --- Characters (Section 1.1 & Section 2.2) ---
        GDREGISTER_CLASS(ideam::godot_ext::CharacterApparelResource);
        GDREGISTER_CLASS(ideam::godot_ext::CharacterMorphSliderPanel);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedCharacters);
        GDREGISTER_CLASS(ideam::godot_ext::CharactersTaskHost);

        // --- Geomorphology (Section 2.3) ---
        GDREGISTER_CLASS(ideam::godot_ext::GeomorphologySeedProfileResource);
        GDREGISTER_CLASS(ideam::godot_ext::LithologyStratumResource);
        GDREGISTER_CLASS(ideam::godot_ext::GeomorphologyTerrainResource);
        GDREGISTER_CLASS(ideam::godot_ext::GeomorphologyTerrainNode3D);
        GDREGISTER_CLASS(ideam::godot_ext::StratigraphicColumnInspectorControl);
        GDREGISTER_CLASS(ideam::godot_ext::GeomorphologyMapLayerPreviewCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedGeomorphology);
        GDREGISTER_CLASS(ideam::godot_ext::GeomorphologyTaskHost);

        // --- Climatology (Section 2.3) ---
        GDREGISTER_CLASS(ideam::godot_ext::ClimatologySeedProfileResource);
        GDREGISTER_CLASS(ideam::godot_ext::TornadoVortexProfileResource);
        GDREGISTER_CLASS(ideam::godot_ext::ClimatologyAtmosphereResource);
        GDREGISTER_CLASS(ideam::godot_ext::ClimatologyWeatherNode3D);
        GDREGISTER_CLASS(ideam::godot_ext::ThermodynamicSoundingSkewTControl);
        GDREGISTER_CLASS(ideam::godot_ext::ClimatologySynopticMapPreviewCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedClimatology);
        GDREGISTER_CLASS(ideam::godot_ext::ClimatologyTaskHost);

        // --- Ecology (Section 2.3) ---
        GDREGISTER_CLASS(ideam::godot_ext::EcologySeedProfileResource);
        GDREGISTER_CLASS(ideam::godot_ext::FloraGuildArchetypeResource);
        GDREGISTER_CLASS(ideam::godot_ext::EcologyBiosphereResource);
        GDREGISTER_CLASS(ideam::godot_ext::EcologyBiosphereNode3D);
        GDREGISTER_CLASS(ideam::godot_ext::WhittakerOrdinationAndTrophicControl);
        GDREGISTER_CLASS(ideam::godot_ext::EcologyBiomeMapPreviewCanvas);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedEcology);
        GDREGISTER_CLASS(ideam::godot_ext::EcologyTaskHost);

        // --- Procedural Generation, Wave Function Collapse & Quantum Darwinism ---
        GDREGISTER_CLASS(ideam::godot_ext::ProceduralGeneratorResource);
        GDREGISTER_CLASS(ideam::godot_ext::ProceduralGenerationHost);
        GDREGISTER_CLASS(ideam::godot_ext::AnalysisRule);
        GDREGISTER_CLASS(ideam::godot_ext::AnalysisStyle);
        GDREGISTER_CLASS(ideam::godot_ext::GenerationRule);
        GDREGISTER_CLASS(ideam::godot_ext::ProceduralPattern);
        GDREGISTER_CLASS(ideam::godot_ext::ProceduralPatterner);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedProceduralGeneration);
        GDREGISTER_CLASS(ideam::godot_ext::ProceduralGenerationTaskHost);
        GDREGISTER_CLASS(ideam::godot_ext::WFCRuleTensorResource);
        GDREGISTER_CLASS(ideam::godot_ext::WFCSceneAnalyzer);
        GDREGISTER_CLASS(ideam::godot_ext::WFCSolverNode);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedWaveFunctionCollapse);
        GDREGISTER_CLASS(ideam::godot_ext::WaveFunctionCollapseTaskHost);
        GDREGISTER_CLASS(ideam::godot_ext::QuantumDarwinismChannelSpec);
        GDREGISTER_CLASS(ideam::godot_ext::QuantumDarwinismCouplingRule);
        GDREGISTER_CLASS(ideam::godot_ext::QuantumDarwinismGeneratorResource);
        GDREGISTER_CLASS(ideam::godot_ext::QuantumDarwinismGeneratorNode);
        GDREGISTER_CLASS(ideam::godot_ext::QuantumDarwinismStabilizerResource);
        GDREGISTER_CLASS(ideam::godot_ext::QuantumDarwinismStabilizerNode);
        GDREGISTER_CLASS(ideam::godot_ext::PointerStateHorizonVisualizer);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedQuantumDarwinism);
        GDREGISTER_CLASS(ideam::godot_ext::QuantumDarwinismTaskHost);

        // --- Linguistics & Communications ---
        GDREGISTER_CLASS(ideam::godot_ext::SememeResource);
        GDREGISTER_CLASS(ideam::godot_ext::SemanticTagSetResource);
        GDREGISTER_CLASS(ideam::godot_ext::SemanticFrameResource);
        GDREGISTER_CLASS(ideam::godot_ext::GrammarRuleResource);
        GDREGISTER_CLASS(ideam::godot_ext::LexiconResource);
        GDREGISTER_CLASS(ideam::godot_ext::LanguageAssetResource);
        GDREGISTER_CLASS(ideam::godot_ext::SemanticPromptParser);
        GDREGISTER_CLASS(ideam::godot_ext::MetadataLinguisticsManager);
        GDREGISTER_CLASS(ideam::godot_ext::LinguisticObjectProfiler);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedLinguistics);
        GDREGISTER_CLASS(ideam::godot_ext::LinguisticsTaskHost);
        GDREGISTER_CLASS(ideam::godot_ext::CommunicationMediumResource);
        GDREGISTER_CLASS(ideam::godot_ext::UtteranceResource);
        GDREGISTER_CLASS(ideam::godot_ext::SSMLParser);
        GDREGISTER_CLASS(ideam::godot_ext::DiscourseResource);
        GDREGISTER_CLASS(ideam::godot_ext::CommunicationTransmitterNode);
        GDREGISTER_CLASS(ideam::godot_ext::CommunicationReceiverNode);
        GDREGISTER_CLASS(ideam::godot_ext::CommunicationSpeechBox2D);
        GDREGISTER_CLASS(ideam::godot_ext::CommunicationSpeechBubble3D);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedCommunications);
        GDREGISTER_CLASS(ideam::godot_ext::CommunicationsTaskHost);

        // --- Games & DOD Bridge ---
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::GameEntity);
        
        GDREGISTER_CLASS(ideam::godot_ext::GameHub);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamXRSessionCoordinator);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamVRSpatialRig3D);
        GDREGISTER_CLASS(ideam::godot_ext::SpatialSceneTreeVisualizer3D);
        GDREGISTER_CLASS(ideam::godot_ext::RuntimeSceneTreeControl);
        GDREGISTER_CLASS(ideam::godot_ext::Game);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedGame);
        GDREGISTER_CLASS(ideam::godot_ext::GamePlayer);
        GDREGISTER_CLASS(ideam::godot_ext::GamePlayerProfile);
        GDREGISTER_CLASS(ideam::godot_ext::GamePlayerManager);
        GDREGISTER_CLASS(ideam::godot_ext::GameBoard);
        GDREGISTER_CLASS(ideam::godot_ext::DataOrientedGameBoard);
        GDREGISTER_CLASS(ideam::godot_ext::GameAgent);
        GDREGISTER_CLASS(ideam::godot_ext::GameAgentAction);
        GDREGISTER_CLASS(ideam::godot_ext::GamePiece);
        GDREGISTER_CLASS(ideam::godot_ext::GamePieceAction);
        GDREGISTER_CLASS(ideam::godot_ext::GameInteraction);

        GDREGISTER_CLASS(ideam::godot_ext::GameProperty);
        GDREGISTER_CLASS(ideam::godot_ext::GamePropertyModifier);
        GDREGISTER_CLASS(ideam::godot_ext::SceneTransition);
        
        // --- Gameplay ---
        GDREGISTER_CLASS(ideam::godot_ext::GameplayResource);
        GDREGISTER_CLASS(ideam::godot_ext::GameplayAccessibilityOption);
        GDREGISTER_CLASS(ideam::godot_ext::GameplayAudioOption);
        GDREGISTER_CLASS(ideam::godot_ext::GameplayGraphicsOption);
        GDREGISTER_CLASS(ideam::godot_ext::GameplayDifficulty);
        GDREGISTER_CLASS(ideam::godot_ext::GameplayControlMap);
        GDREGISTER_CLASS(ideam::godot_ext::GameplayMode);
        GDREGISTER_CLASS(ideam::godot_ext::GameplayPerspective);
        GDREGISTER_CLASS(ideam::godot_ext::GameplayRule);
        GDREGISTER_CLASS(ideam::godot_ext::GameplayStyle);
        GDREGISTER_CLASS(ideam::godot_ext::XREyeEffectResource);
        GDREGISTER_CLASS(ideam::godot_ext::XREyeFXNode3D);

        // --- Games UI ---
        GDREGISTER_CLASS(ideam::godot_ext::GameHubUI);
        GDREGISTER_CLASS(ideam::godot_ext::GameMenu);
        GDREGISTER_CLASS(ideam::godot_ext::GameOptionsMenu);
        GDREGISTER_CLASS(ideam::godot_ext::GamePauseMenu);
        GDREGISTER_CLASS(ideam::godot_ext::ChapterSelect);

        GDREGISTER_CLASS(ideam::godot_ext::GameAgentActionTool);
        GDREGISTER_CLASS(ideam::godot_ext::GameAgentActionSequencer);

        GDREGISTER_CLASS(ideam::godot_ext::AccessibilityLivePreviewCard);
        GDREGISTER_CLASS(ideam::godot_ext::ControlActionRebindMatrix);
        GDREGISTER_CLASS(ideam::godot_ext::ControlStickDeadzoneVisualizer);
        GDREGISTER_CLASS(ideam::godot_ext::CymaticAudioCompass);
        GDREGISTER_CLASS(ideam::godot_ext::DifficultyProfileRadar);
        GDREGISTER_CLASS(ideam::godot_ext::GameplayContextHUDIndicator);
        GDREGISTER_CLASS(ideam::godot_ext::GamePropertyGauge);
        GDREGISTER_CLASS(ideam::godot_ext::PerspectiveFrustumVisualizer);

        // --- Native Task & Domain Pack Registration ---
        IdeamTaskRegistry::init();
        GamesTaskDomainPack::register_domain();
        GeometryTaskDomainPack::register_domain();
        MindsTaskDomainPack::register_domain();
        NarrativesTaskDomainPack::register_domain();
        SplinesTaskDomainPack::register_domain();
        TilesTaskDomainPack::register_domain();
        ProceduralGenerationTaskDomainPack::register_domain();
        WaveFunctionCollapseTaskDomainPack::register_domain();
        QuantumDarwinismTaskDomainPack::register_domain();
        ideam::core::CymaticsTaskDomainPack::register_domain();
        LinguisticsTaskDomainPack::register_domain();
        CommunicationsTaskDomainPack::register_domain();
        DesignTaskDomainPack::register_domain();
        CharactersTaskDomainPack::register_domain();
        GeomorphologyTaskDomainPack::register_domain();
        ClimatologyTaskDomainPack::register_domain();
        EcologyTaskDomainPack::register_domain();
    }

    // ========================================================================
    // EDITOR LEVEL
    // ========================================================================
    if (p_level == MODULE_INITIALIZATION_LEVEL_EDITOR) {
        
        // Ecosystem Base Classes - Registered as Abstract to expose API but block direct instantiation
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::IdeamEditorPlugin);
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::IdeamEditorInspectorPlugin);
#ifdef TOOLS_ENABLED
        GDREGISTER_CLASS(ideam::godot_ext::IdeamEditorGizmoAdapter);
#endif
        
        // Graph tooling
        GDREGISTER_CLASS(ideam::godot_ext::IdeamGraphInspector);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamGraphsPlugin);

        // Memory tooling
        GDREGISTER_CLASS(ideam::godot_ext::MemoryGraphInspector);
        GDREGISTER_CLASS(ideam::godot_ext::MemoryManagerInspector);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamMemoryPlugin);

        // Tasks tooling
        GDREGISTER_CLASS(ideam::godot_ext::TaskGraphInspector);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamTasksPlugin);

        // Geometry tooling (Base Inspector must be registered before Splines/Tiles Inspectors)
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::GeometryEditorInspectorBase);
        GDREGISTER_CLASS(ideam::godot_ext::Polygon2DResourceInspector);
        GDREGISTER_CLASS(ideam::godot_ext::VoronoiDiagram2DResourceInspector);
        GDREGISTER_CLASS(ideam::godot_ext::SDFGrid2DResourceInspector);
        GDREGISTER_CLASS(ideam::godot_ext::TensorField2DResourceInspector);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamGeometryPlugin);

        // Splines tooling
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::SplineEditorInspectorBase);
        GDREGISTER_CLASS(ideam::godot_ext::Spline1DResourceInspector);
        GDREGISTER_CLASS(ideam::godot_ext::Spline2DResourceInspector);
        GDREGISTER_CLASS(ideam::godot_ext::Spline3DResourceInspector);
        GDREGISTER_CLASS(ideam::godot_ext::Spline4DResourceInspector);
        GDREGISTER_CLASS(ideam::godot_ext::SplineTweenResourceInspector);
        GDREGISTER_CLASS(ideam::godot_ext::Spline2DViewportEditor);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamSplinesPlugin);

        // Surfaces tooling
        GDREGISTER_CLASS(ideam::godot_ext::SurfacesInspector);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamSurfacesPlugin);

        // Tiles tooling
        GDREGISTER_ABSTRACT_CLASS(ideam::godot_ext::TilingEditorInspectorBase);
        GDREGISTER_CLASS(ideam::godot_ext::WallpaperTilingResourceInspector);
        GDREGISTER_CLASS(ideam::godot_ext::CompositeTilingResourceInspector);
        GDREGISTER_CLASS(ideam::godot_ext::HyperbolicPoincareTilingResourceInspector);
        GDREGISTER_CLASS(ideam::godot_ext::SphericalGoldbergResourceInspector);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamTilesPlugin);

        // Narratives tooling
        GDREGISTER_CLASS(ideam::godot_ext::NarrativesInspector);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamNarrativesPlugin);

        // Minds, Design, Characters, Procedural Generation & WFC tooling (Section 1.1 & 2.2)
        GDREGISTER_CLASS(ideam::godot_ext::IdeamMindsPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::DesignInspector);
        GDREGISTER_CLASS(ideam::godot_ext::FormScaffoldGizmo);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamDesignPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::CharactersInspector);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamCharactersPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::GeomorphologyInspector);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamGeomorphologyPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::ClimatologyInspector);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamClimatologyPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::EcologyInspector);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamEcologyPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::ProceduralGeneratorInspectorBase);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamProceduralGenerationPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::WFCRuleTensorInspector);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamWaveFunctionCollapsePlugin);
        GDREGISTER_CLASS(ideam::godot_ext::QuantumDarwinismInspector);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamQuantumDarwinismPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::LinguisticsInspector);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamLinguisticsPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::CommunicationsInspector);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamCommunicationsPlugin);

        // --- Games Editors ---
        GDREGISTER_CLASS(ideam::godot_ext::GameAgentEditorInspectorPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::GameAgentActionEditorInspectorPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::GameplayEditorDebuggerPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::GameplayResourceEditorInspectorPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::GameplayRuleEditorInspectorPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::GameplayStyleCascadeDock);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamGamesPlugin);
#ifdef TOOLS_ENABLED
        GDREGISTER_CLASS(ideam::godot_ext::IdeamVRDebuggerPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamVRPlugin);
#endif

        // --- Project Tools Editor Plugin ---
        GDREGISTER_CLASS(ideam::godot_ext::IdeamProjectPlugin);

        // --- IdeamTutorials Editor Plugin ---
        GDREGISTER_CLASS(ideam::godot_ext::IdeamTutorialsPlugin);

        // --- IdeamCymatics Editor Plugin ---
        GDREGISTER_CLASS(ideam::godot_ext::CymaticsEditorInspectorPlugin);
        GDREGISTER_CLASS(ideam::godot_ext::IdeamCymaticsPlugin);
    }
}

void uninitialize_ideam_core_module(ModuleInitializationLevel p_level) {
    if (p_level == MODULE_INITIALIZATION_LEVEL_SCENE) {
        // Flush the static factories and dictionaries to prevent Godot memory leak warnings on exit
        IdeamTaskRegistry::cleanup();
        ideam::godot_ext::IdeamProjectContributionRegistry::get_singleton().clear();
        ideam::godot_ext::ToolRegistry::get_singleton().clear();
        ideam::godot_ext::BridgeContractRegistry::get_singleton().clear();
    }

    if (p_level == MODULE_INITIALIZATION_LEVEL_EDITOR) {
        
    }
}

extern "C" {
// Initialization.
GDExtensionBool GDE_EXPORT ideam_core_library_init(GDExtensionInterfaceGetProcAddress p_get_proc_address, const GDExtensionClassLibraryPtr p_library, GDExtensionInitialization *r_initialization) {
    godot::GDExtensionBinding::InitObject init_obj(p_get_proc_address, p_library, r_initialization);

    init_obj.register_initializer(initialize_ideam_core_module);
    init_obj.register_terminator(uninitialize_ideam_core_module);
    
    // We set minimum level to SCENE, but our initialization function handles both SCENE and EDITOR
    init_obj.set_minimum_library_initialization_level(MODULE_INITIALIZATION_LEVEL_SCENE);

    return init_obj.init();
}
}