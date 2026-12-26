// Per-instance registration objects of module server.dll (convar_help): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>,
// DAT_<rva> are data objects whose contents are not recovered.

#include "source2/concommand_base.h"

// src: str "dac_unit_no_damage" (dyninit rva 0x372a0)
static ConVar g_dac_unit_no_damage("dac_unit_no_damage", "0", 0x4000, "Disable damage for all units.");
// src: str "dac_team_dies_as_time_expires" (dyninit rva 0x372e0)
static ConVar g_dac_team_dies_as_time_expires("dac_team_dies_as_time_expires", "0", 0x4000, "Units will die right before time would expire, for testing non-draw long-combats");
// src: str "dac_unit_spew_combat" (dyninit rva 0x37320)
static ConVar g_dac_unit_spew_combat("dac_unit_spew_combat", "0", 0x4000, "Spew combat results.");
// src: str "dac_unit_server_debug" (dyninit rva 0x37360)
static ConVar g_dac_unit_server_debug("dac_unit_server_debug", "0", 0x4000, "Show NPC debug boxes on server.");
// src: str "dac_unit_draw_path" (dyninit rva 0x37a50)
static ConVar g_dac_unit_draw_path("dac_unit_draw_path", "", 0x4000, "Draw Unit's Path. Use debug name");
// src: str "dac_unit_disable_ai" (dyninit rva 0x37a90)
static ConVar g_dac_unit_disable_ai("dac_unit_disable_ai", "0", 0x4000, "Disable running AI state machine.");
// src: str "ent_show_contexts" (dyninit rva 0x51490)
static ConVar g_ent_show_contexts("ent_show_contexts", "0", 0x4000, "Show entity contexts in ent_text display");
// src: str "sv_phys_enabled" (dyninit rva 0x57190)
static ConVar g_sv_phys_enabled("sv_phys_enabled", "1", 0x4000, "Enable all physics simulation");
// src: str "sv_phys_sleep_enable" (dyninit rva 0x57210)
static ConVar g_sv_phys_sleep_enable("sv_phys_sleep_enable", "1", 0x4000, "Enable sleeping for dynamic physics bodies.");
// src: str "sv_phys_debug_callback_entities" (dyninit rva 0x57580)
static ConVar g_sv_phys_debug_callback_entities("sv_phys_debug_callback_entities", "0", 0x4000, "Print all entities that get touch callbacks. Each entity is printed only once.");
// src: str "disable_dynamic_prop_loading" (dyninit rva 0x61d40)
static ConVar g_disable_dynamic_prop_loading("disable_dynamic_prop_loading", "0", 0x4000, "If non-zero when a map loads, dynamic props won't be loaded");
// src: str "skeleton_instance_smear_boneflags" (dyninit rva 0x641b0)
static ConVar g_skeleton_instance_smear_boneflags("skeleton_instance_smear_boneflags", "0", 0x4000, "Smear boneflags across the model.  Costs computation, but tests to make sure your bone flags are consistent.");
// src: str "rr_followup_maxdist" (dyninit rva 0x65620)
static ConVar g_rr_followup_maxdist("rr_followup_maxdist", "1800", 0x4000, "'then ANY' or 'then ALL' response followups will be dispatched only to characters within this distance.");
// src: str "snd_foliage_db_loss" (dyninit rva 0x656f0)
static ConVar g_snd_foliage_db_loss("snd_foliage_db_loss", "4", 0x4000, "foliage dB loss per 1200 units");
// src: str "tf_escort_score_rate" (dyninit rva 0x673a0)
static ConVar g_tf_escort_score_rate("tf_escort_score_rate", "1", 0x4000, "Score for escorting the train, in points per second");
// src: str "rr_remarkables_enabled" (dyninit rva 0x69340)
static ConVar g_rr_remarkables_enabled("rr_remarkables_enabled", "0", 0x4000, "If 1, polling for info_remarkables and issuances of TLK_REMARK is enabled.");
// src: str "particle_test_file" (dyninit rva 0x77740)
static ConVar g_particle_test_file("particle_test_file", "", 0x4000, "Name of the particle system to dynamically spawn");
// src: str "particle_test_attach_mode" (dyninit rva 0x77780)
static ConVar g_particle_test_attach_mode("particle_test_attach_mode", "follow_attachment", 0x4000, "Possible Values: 'start_at_attachment', 'follow_attachment', 'start_at_origin', 'follow_origin'");
// src: str "particle_test_attach_attachment" (dyninit rva 0x777c0)
static ConVar g_particle_test_attach_attachment("particle_test_attach_attachment", "0", 0x4000, "Attachment index for attachment mode");
// src: str "g_debug_constraint_sounds" (dyninit rva 0x78770)
static ConVar g_g_debug_constraint_sounds("g_debug_constraint_sounds", "0", 0x4000, "Enable debug printing about constraint sounds.");
// src: str "phys_use_block_solver" (dyninit rva 0x787b0)
static ConVar g_phys_use_block_solver("phys_use_block_solver", "1", 0x4000, "Use block solving for constraint entities");
// src: str "phys_joint_teleport" (dyninit rva 0x787f0)
static ConVar g_phys_joint_teleport("phys_joint_teleport", "1", 0x4000, "Teleport joint anchors if connected to world");
// src: str "phys_slide_frequency" (dyninit rva 0x78830)
static ConVar g_phys_slide_frequency("phys_slide_frequency", "10", 0x4000, "Spring stiffness for slide constraint");
// src: str "phys_slide_damping_ratio" (dyninit rva 0x78870)
static ConVar g_phys_slide_damping_ratio("phys_slide_damping_ratio", "1", 0x4000, "Spring damping ratio for slide constraint");
// src: str "phys_length_frequency" (dyninit rva 0x788b0)
static ConVar g_phys_length_frequency("phys_length_frequency", "5", 0x4000, "Spring stiffness for length constraint");
// src: str "phys_length_damping_ratio" (dyninit rva 0x788f0)
static ConVar g_phys_length_damping_ratio("phys_length_damping_ratio", "2", 0x4000, "Spring damping ratio for length constraint");
// src: str "player_debug_print_damage" (dyninit rva 0x7b4e0)
static ConVar g_player_debug_print_damage("player_debug_print_damage", "0", 0x4000, "When true, print amount and type of all damage received by player to console.");
// src: str "vr_spawn_at_player_start" (dyninit rva 0x7b8c0)
static ConVar g_vr_spawn_at_player_start("vr_spawn_at_player_start", "0", 0x4000, "Whether to spawn the player or the anchor at the info_player_start. (0 = Honor the info_player_start spawnflags, 1 = spawn at the info_player_start position)");
// src: str "sv_showlagcompensation" (dyninit rva 0x7c020)
static ConVar g_sv_showlagcompensation("sv_showlagcompensation", "0", 0x4000, "Show lag compensated hitboxes whenever a player is lag compensated.");
// src: str "sv_lagcompensationforcerestore" (dyninit rva 0x7c060)
static ConVar g_sv_lagcompensationforcerestore("sv_lagcompensationforcerestore", "1", 0x4000, "Don't test validity of a lag comp restore, just do it.");
// src: str "snd_new_visualize" (dyninit rva 0x82880)
static ConVar g_snd_new_visualize("snd_new_visualize", "0", 0x4000, "Displays soundevent name played at it's 3d position");
// src: str "soundscape_debug" (dyninit rva 0x83ef0)
static ConVar g_soundscape_debug("soundscape_debug", "0", 0x4000, "When on, draws lines to all env_soundscape entities. Green lines show the active soundscape, red lines show soundscapes that aren't in range, and white lines show soundscapes that are in range, but not the active soundscape.");
// src: str "nav_max_view_distance" (dyninit rva 0x8a7e0)
static ConVar g_nav_max_view_distance("nav_max_view_distance", "0", 0x4000, "Maximum range for precomputed nav mesh visibility (0 = default 1500 units)");
// src: str "nav_draw_area_bgcolor" (dyninit rva 0x8c200)
static ConVar g_nav_draw_area_bgcolor("nav_draw_area_bgcolor", "0 0 0 30", 0x4000, "RGBA color to draw as the background color for nav areas while editing.");
// src: str "nav_select_hull" (dyninit rva 0x8c980)
static ConVar g_nav_select_hull("nav_select_hull", "-1", 0x4000, "Restrict area selection to areas that can support a hull of the given category");
// src: str "nav_create_place_on_ground" (dyninit rva 0x8ca40)
static ConVar g_nav_create_place_on_ground("nav_create_place_on_ground", "0", 0x4000, "If true, nav areas will be placed flush with the ground when created by hand.");
// src: str "nav_draw_limit" (dyninit rva 0x8ca80)
static ConVar g_nav_draw_limit("nav_draw_limit", "300", 0x4000, "The maximum number of areas to draw in edit mode");
// src: str "nav_solid_props" (dyninit rva 0x8cac0)
static ConVar g_nav_solid_props("nav_solid_props", "0", 0x4000, "Make props solid to nav generation/editing");
// src: str "nav_create_area_at_feet" (dyninit rva 0x8cb00)
static ConVar g_nav_create_area_at_feet("nav_create_area_at_feet", "0", 0x4000, "Anchor nav_begin_area Z to editing player's feet");
// src: str "nav_max_auto_area_size" (dyninit rva 0x8cbc0)
static ConVar g_nav_max_auto_area_size("nav_max_auto_area_size", "16384", 0x4000, "Max size in x/y of any auto-generated nav area");
// src: str "nav_split_show_free" (dyninit rva 0x8cc00)
static ConVar g_nav_split_show_free("nav_split_show_free", "0", 0x4000, "Show the free split line.");
// src: str "nav_split_show_aa" (dyninit rva 0x8cc40)
static ConVar g_nav_split_show_aa("nav_split_show_aa", "0", 0x4000, "Show the axis-aligned split line.");
// src: str "nav_slope_limit" (dyninit rva 0x8e050)
static ConVar g_nav_slope_limit("nav_slope_limit", "0.7", 0x4000, "The ground unit normal's Z component must be greater than this for nav areas to be generated.");
// src: str "nav_slope_tolerance" (dyninit rva 0x8e090)
static ConVar g_nav_slope_tolerance("nav_slope_tolerance", "0.1", 0x4000, "The ground unit normal's Z component must be this close to the nav area's Z component to be generated.");
// src: str "nav_displacement_test" (dyninit rva 0x8e0d0)
static ConVar g_nav_displacement_test("nav_displacement_test", "10000", 0x4000, "Checks for nodes embedded in displacements (useful for in-development maps)");
// src: str "nav_generate_fencetops" (dyninit rva 0x8e110)
static ConVar g_nav_generate_fencetops("nav_generate_fencetops", "1", 0x4000, "Autogenerate nav areas on fence and obstacle tops");
// src: str "nav_generate_fixup_jump_areas" (dyninit rva 0x8e150)
static ConVar g_nav_generate_fixup_jump_areas("nav_generate_fixup_jump_areas", "1", 0x4000, "Convert obsolete jump areas into 2-way connections");
// src: str "nav_generate_incremental_tolerance" (dyninit rva 0x8e1d0)
static ConVar g_nav_generate_incremental_tolerance("nav_generate_incremental_tolerance", "0", 0x4000, "Z tolerance for adding new nav areas.");
// src: str "nav_generate_compute_lighting" (dyninit rva 0x8e210)
static ConVar g_nav_generate_compute_lighting("nav_generate_compute_lighting", "0", 0x4000, "If true, compute lighting for this area.  Otherwise, just set to 1/2.");
// src: str "nav_area_max_size" (dyninit rva 0x8e250)
static ConVar g_nav_area_max_size("nav_area_max_size", "15", 0x4000, "Max area size created in nav generation");
// src: str "nav_area_res" (dyninit rva 0x8e2d0)
static ConVar g_nav_area_res("nav_area_res", "25.0", 0x4000, "Standard nav area minimum size");
// src: str "nav_snap_to_grid" (dyninit rva 0x8e310)
static ConVar g_nav_snap_to_grid("nav_snap_to_grid", "0", 0x4000, "Snap to the nav generation grid when creating new nav areas");
// src: str "nav_show_connectionblockers" (dyninit rva 0x8e390)
static ConVar g_nav_show_connectionblockers("nav_show_connectionblockers", "0", 0x4000, "Debug: Show connection blocker models.");
// src: str "mesh_calculate_curvature_smooth_pass_count" (dyninit rva 0x94220)
static ConVar g_mesh_calculate_curvature_smooth_pass_count("mesh_calculate_curvature_smooth_pass_count", "3", 0x4000, "");
// src: str "mesh_calculate_curvature_smooth_weight" (dyninit rva 0x94260)
static ConVar g_mesh_calculate_curvature_smooth_weight("mesh_calculate_curvature_smooth_weight", "1.0", 0x4000, "");
// src: str "nav_volume_debug" (dyninit rva 0x947f0)
static ConVar g_nav_volume_debug("nav_volume_debug", "0", 0x4000, "Draw or print debug information about nav volume queries.");
