// Per-instance registration objects of module server.dll (convar): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>.

#include "source2/concommand_base.h"

// src: str "dac_ability_no_cooldown" (dyninit rva 0x3610)
static ConVar g_dac_ability_no_cooldown("dac_ability_no_cooldown", "0", 0x4000);
// src: str "dac_ability_no_mana" (dyninit rva 0x3650)
static ConVar g_dac_ability_no_mana("dac_ability_no_mana", "0", 0x4000);
// src: str "dac_ability_no_hype" (dyninit rva 0x3690)
static ConVar g_dac_ability_no_hype("dac_ability_no_hype", "0", 0x4000);
// src: str "ent_text_no_name_really_i_mean_it" (dyninit rva 0x51450)
static ConVar g_ent_text_no_name_really_i_mean_it("ent_text_no_name_really_i_mean_it", "0", 0x4000);
// src: str "sv_lightquery_debug" (dyninit rva 0x56fd0)
static ConVar g_sv_lightquery_debug("sv_lightquery_debug", "0", 0x4000);
// src: str "sv_phys_stop_at_collision" (dyninit rva 0x571d0)
static ConVar g_sv_phys_stop_at_collision("sv_phys_stop_at_collision", "", 0x4000);
// src: str "snd_sos_opvar_debug" (dyninit rva 0x57c90)
static ConVar g_snd_sos_opvar_debug("snd_sos_opvar_debug", "0", 0x4000);
// src: str "sv_ent_showonlyattachment" (dyninit rva 0x622d0)
static ConVar g_sv_ent_showonlyattachment("sv_ent_showonlyattachment", "", 0x4000);
// src: str "display_game_events" (dyninit rva 0x63310)
static ConVar g_display_game_events("display_game_events", "0", 0x4000);
// src: str "sv_ent_showonlyhitbox" (dyninit rva 0x644c0)
static ConVar g_sv_ent_showonlyhitbox("sv_ent_showonlyhitbox", "-1", 0x4000);
// src: str "player_debug_off_nav" (dyninit rva 0x65f60)
static ConVar g_player_debug_off_nav("player_debug_off_nav", "0", 0x4000);
// src: str "ai_debug_off_nav" (dyninit rva 0x65fa0)
static ConVar g_ai_debug_off_nav("ai_debug_off_nav", "0", 0x4000);
// src: str "hl_dissolve_all_dropped_weapons" (dyninit rva 0x66060)
static ConVar g_hl_dissolve_all_dropped_weapons("hl_dissolve_all_dropped_weapons", "0", 0x4000);
// src: str "noclip_fixup" (dyninit rva 0x68c60)
static ConVar g_noclip_fixup("noclip_fixup", "1", 0x4000);
// src: str "debug_visibility_monitor" (dyninit rva 0x6a810)
static ConVar g_debug_visibility_monitor("debug_visibility_monitor", "0", 0x4000);
// src: str "vismon_poll_frequency" (dyninit rva 0x6a850)
static ConVar g_vismon_poll_frequency("vismon_poll_frequency", ".5", 0x4000);
// src: str "vismon_trace_limit" (dyninit rva 0x6a890)
static ConVar g_vismon_trace_limit("vismon_trace_limit", "12", 0x4000);
// src: str "sv_player_stuck_tolerance" (dyninit rva 0x6f760)
static ConVar g_sv_player_stuck_tolerance("sv_player_stuck_tolerance", "10", 0x4000);
// src: str "vis_force" (dyninit rva 0x7b880)
static ConVar g_vis_force("vis_force", "0", 0x4000);
// src: str "voice_player_speaking_delay_threshold" (dyninit rva 0x7c360)
static ConVar g_voice_player_speaking_delay_threshold("voice_player_speaking_delay_threshold", "0.5f", 0x4000);
// src: str "template_debug" (dyninit rva 0x7d360)
static ConVar g_template_debug("template_debug", "0", 0x4000);
// src: str "g_debug_angularsensor" (dyninit rva 0x7d820)
static ConVar g_g_debug_angularsensor("g_debug_angularsensor", "0", 0x4000);
// src: str "snd_occlusion_debug" (dyninit rva 0x81dc0)
static ConVar g_snd_occlusion_debug("snd_occlusion_debug", "0", 0x4000);
// src: str "snd_sos_show_server_xmit" (dyninit rva 0x828c0)
static ConVar g_snd_sos_show_server_xmit("snd_sos_show_server_xmit", "0", 0x4000);
// src: str "sv_sync_anims_spawn" (dyninit rva 0x87b30)
static ConVar g_sv_sync_anims_spawn("sv_sync_anims_spawn", "0", 0x4000);
// src: str "nav_potentially_visible_dot_tolerance" (dyninit rva 0x8a820)
static ConVar g_nav_potentially_visible_dot_tolerance("nav_potentially_visible_dot_tolerance", "0.98", 0x4000);
// src: str "nav_draw_area_filled" (dyninit rva 0x8c240)
static ConVar g_nav_draw_area_filled("nav_draw_area_filled", "0", 0x4000);
// src: str "nav_draw_area_ztest" (dyninit rva 0x8c280)
static ConVar g_nav_draw_area_ztest("nav_draw_area_ztest", "0", 0x4000);
// src: str "nav_draw_blocked" (dyninit rva 0x8c2c0)
static ConVar g_nav_draw_blocked("nav_draw_blocked", "1", 0x4000);
// src: str "nav_draw_blocked_connections" (dyninit rva 0x8c300)
static ConVar g_nav_draw_blocked_connections("nav_draw_blocked_connections", "0", 0x4000);
// src: str "nav_draw_connected_area_radius" (dyninit rva 0x8c340)
static ConVar g_nav_draw_connected_area_radius("nav_draw_connected_area_radius", "1000", 0x4000);
// src: str "nav_draw_hull_support" (dyninit rva 0x8c380)
static ConVar g_nav_draw_hull_support("nav_draw_hull_support", "0", 0x4000);
// src: str "nav_draw_connections" (dyninit rva 0x8c3c0)
static ConVar g_nav_draw_connections("nav_draw_connections", "0", 0x4000);
// src: str "nav_draw_indices" (dyninit rva 0x8c400)
static ConVar g_nav_draw_indices("nav_draw_indices", "0", 0x4000);
// src: str "nav_draw_inset_margin" (dyninit rva 0x8c440)
static ConVar g_nav_draw_inset_margin("nav_draw_inset_margin", "0.2", 0x4000);
// src: str "nav_draw_should_be_destroyed" (dyninit rva 0x8c480)
static ConVar g_nav_draw_should_be_destroyed("nav_draw_should_be_destroyed", "0", 0x4000);
// src: str "nav_draw_show_light_intensity" (dyninit rva 0x8c4c0)
static ConVar g_nav_draw_show_light_intensity("nav_draw_show_light_intensity", "0", 0x4000);
// src: str "nav_draw_split_by_obstacle_mgr" (dyninit rva 0x8c500)
static ConVar g_nav_draw_split_by_obstacle_mgr("nav_draw_split_by_obstacle_mgr", "0", 0x4000);
// src: str "nav_draw_vert_hotspots" (dyninit rva 0x8c540)
static ConVar g_nav_draw_vert_hotspots("nav_draw_vert_hotspots", "0", 0x4000);
// src: str "nav_draw_area_vert_order" (dyninit rva 0x8c580)
static ConVar g_nav_draw_area_vert_order("nav_draw_area_vert_order", "0", 0x4000);
// src: str "nav_draw_externally_allocated" (dyninit rva 0x8c5c0)
static ConVar g_nav_draw_externally_allocated("nav_draw_externally_allocated", "0", 0x4000);
// src: str "nav_draw_area_ground" (dyninit rva 0x8c600)
static ConVar g_nav_draw_area_ground("nav_draw_area_ground", "0", 0x4000);
// src: str "nav_show_compass" (dyninit rva 0x8ca00)
static ConVar g_nav_show_compass("nav_show_compass", "0", 0x4000);
// src: str "nav_genrt_no_split" (dyninit rva 0x8df10)
static ConVar g_nav_genrt_no_split("nav_genrt_no_split", "0", 0x4000);
// src: str "nav_genrt_no_splice" (dyninit rva 0x8df50)
static ConVar g_nav_genrt_no_splice("nav_genrt_no_splice", "0", 0x4000);
// src: str "nav_genrt_step" (dyninit rva 0x8df90)
static ConVar g_nav_genrt_step("nav_genrt_step", "-1", 0x4000);
// src: str "nav_genrt_debug" (dyninit rva 0x8dfd0)
static ConVar g_nav_genrt_debug("nav_genrt_debug", "0", 0x4000);
// src: str "nav_generate_incremental_range" (dyninit rva 0x8e190)
static ConVar g_nav_generate_incremental_range("nav_generate_incremental_range", "2000", 0x4000);
// src: str "nav_coplanar_slope_limit" (dyninit rva 0x8e350)
static ConVar g_nav_coplanar_slope_limit("nav_coplanar_slope_limit", "0.99", 0x4000);
// src: str "nav_show_nodes" (dyninit rva 0x8e500)
static ConVar g_nav_show_nodes("nav_show_nodes", "0", 0x4000);
// src: str "nav_show_node_id" (dyninit rva 0x8e540)
static ConVar g_nav_show_node_id("nav_show_node_id", "0", 0x4000);
// src: str "nav_test_node" (dyninit rva 0x8e580)
static ConVar g_nav_test_node("nav_test_node", "0", 0x4000);
// src: str "nav_test_node_crouch" (dyninit rva 0x8e5c0)
static ConVar g_nav_test_node_crouch("nav_test_node_crouch", "0", 0x4000);
// src: str "nav_test_node_crouch_dir" (dyninit rva 0x8e600)
static ConVar g_nav_test_node_crouch_dir("nav_test_node_crouch_dir", "4", 0x4000);
// src: str "nav_show_node_grid" (dyninit rva 0x8e640)
static ConVar g_nav_show_node_grid("nav_show_node_grid", "0", 0x4000);
// src: str "nav_obstruction_draw" (dyninit rva 0x8e680)
static ConVar g_nav_obstruction_draw("nav_obstruction_draw", "0", 0x4000);
// src: str "nav_obstruction_draw_dist" (dyninit rva 0x8e6c0)
static ConVar g_nav_obstruction_draw_dist("nav_obstruction_draw_dist", "-1.0", 0x4000);
// src: str "nav_obstruction_draw_fail_block" (dyninit rva 0x8e700)
static ConVar g_nav_obstruction_draw_fail_block("nav_obstruction_draw_fail_block", "0", 0x4000);
// src: str "nav_debug_blocked" (dyninit rva 0x8e740)
static ConVar g_nav_debug_blocked("nav_debug_blocked", "0", 0x4000);
// src: str "nav_obstacle_stats" (dyninit rva 0x8e780)
static ConVar g_nav_obstacle_stats("nav_obstacle_stats", "0", 0x4000);
// src: str "nav_obstacle_validate" (dyninit rva 0x8e7c0)
static ConVar g_nav_obstacle_validate("nav_obstacle_validate", "0", 0x4000);
// src: str "nav_obstacle_genrt" (dyninit rva 0x8e800)
static ConVar g_nav_obstacle_genrt("nav_obstacle_genrt", "0", 0x4000);
// src: str "nav_obstacle_use_split2" (dyninit rva 0x8e840)
static ConVar g_nav_obstacle_use_split2("nav_obstacle_use_split2", "1", 0x4000);
// src: str "nav_obstacle_keep_inside_poly" (dyninit rva 0x8e880)
static ConVar g_nav_obstacle_keep_inside_poly("nav_obstacle_keep_inside_poly", "1", 0x4000);
// src: str "nav_obstruction_draw_change" (dyninit rva 0x8e8d0)
static ConVar g_nav_obstruction_draw_change("nav_obstruction_draw_change", "0", 0x4000);
// src: str "nav_avoid_obstacles" (dyninit rva 0x8e910)
static ConVar g_nav_avoid_obstacles("nav_avoid_obstacles", "1", 0x4000);
// src: str "nav_path_draw_arrow" (dyninit rva 0x8e950)
static ConVar g_nav_path_draw_arrow("nav_path_draw_arrow", "1", 0x4000);
// src: str "nav_path_draw_tick" (dyninit rva 0x8e990)
static ConVar g_nav_path_draw_tick("nav_path_draw_tick", "0", 0x4000);
// src: str "nav_path_draw_areas" (dyninit rva 0x8e9d0)
static ConVar g_nav_path_draw_areas("nav_path_draw_areas", "0", 0x4000);
// src: str "nav_path_draw_connected_areas" (dyninit rva 0x8ea10)
static ConVar g_nav_path_draw_connected_areas("nav_path_draw_connected_areas", "0", 0x4000);
// src: str "nav_path_draw_ground_segments" (dyninit rva 0x8ea50)
static ConVar g_nav_path_draw_ground_segments("nav_path_draw_ground_segments", "1", 0x4000);
// src: str "nav_path_draw_ladder_segments" (dyninit rva 0x8ea90)
static ConVar g_nav_path_draw_ladder_segments("nav_path_draw_ladder_segments", "1", 0x4000);
// src: str "nav_path_draw_jump_segments" (dyninit rva 0x8ead0)
static ConVar g_nav_path_draw_jump_segments("nav_path_draw_jump_segments", "1", 0x4000);
// src: str "nav_path_debug_jump_segments" (dyninit rva 0x8eb10)
static ConVar g_nav_path_debug_jump_segments("nav_path_debug_jump_segments", "0", 0x4000);
// src: str "nav_path_draw_climb_segments" (dyninit rva 0x8eb50)
static ConVar g_nav_path_draw_climb_segments("nav_path_draw_climb_segments", "1", 0x4000);
// src: str "nav_path_debug_compute_with_open_goal" (dyninit rva 0x8eb90)
static ConVar g_nav_path_debug_compute_with_open_goal("nav_path_debug_compute_with_open_goal", "0", 0x4000);
// src: str "nav_path_fixup_gap_segments" (dyninit rva 0x8ebd0)
static ConVar g_nav_path_fixup_gap_segments("nav_path_fixup_gap_segments", "0", 0x4000);
// src: str "nav_path_record_enable" (dyninit rva 0x8ec10)
static ConVar g_nav_path_record_enable("nav_path_record_enable", "1", 0x4000);
// src: str "nav_path_record_draw_last_fail" (dyninit rva 0x8ec50)
static ConVar g_nav_path_record_draw_last_fail("nav_path_record_draw_last_fail", "0", 0x4000);
// src: str "nav_path_optimize_enable" (dyninit rva 0x8ec90)
static ConVar g_nav_path_optimize_enable("nav_path_optimize_enable", "1", 0x4000);
// src: str "nav_path_fixup_climb_up_segments" (dyninit rva 0x8ecd0)
static ConVar g_nav_path_fixup_climb_up_segments("nav_path_fixup_climb_up_segments", "0", 0x4000);
// src: str "nav_path_optimize_portal_positions" (dyninit rva 0x8ed10)
static ConVar g_nav_path_optimize_portal_positions("nav_path_optimize_portal_positions", "1", 0x4000);
// src: str "nav_path_optimizer_debug" (dyninit rva 0x8ed50)
static ConVar g_nav_path_optimizer_debug("nav_path_optimizer_debug", "0", 0x4000);
// src: str "nav_path_jump_process_debug" (dyninit rva 0x8ed90)
static ConVar g_nav_path_jump_process_debug("nav_path_jump_process_debug", "0", 0x4000);
// src: str "nav_path_debug" (dyninit rva 0x8edd0)
static ConVar g_nav_path_debug("nav_path_debug", "0", 0x4000);
// src: str "nav_smooth_enable" (dyninit rva 0x8ee10)
static ConVar g_nav_smooth_enable("nav_smooth_enable", "1", 0x4000);
// src: str "nav_smooth_use_opt" (dyninit rva 0x8ee50)
static ConVar g_nav_smooth_use_opt("nav_smooth_use_opt", "1", 0x4000);
// src: str "nav_smooth_separating_dist_override" (dyninit rva 0x8ee90)
static ConVar g_nav_smooth_separating_dist_override("nav_smooth_separating_dist_override", "0", 0x4000);
// src: str "nav_smooth_calc_z" (dyninit rva 0x8eed0)
static ConVar g_nav_smooth_calc_z("nav_smooth_calc_z", "1", 0x4000);
// src: str "nav_smooth_constrain_results" (dyninit rva 0x8ef10)
static ConVar g_nav_smooth_constrain_results("nav_smooth_constrain_results", "1", 0x4000);
// src: str "nav_smooth_constrain_results_relax" (dyninit rva 0x8ef50)
static ConVar g_nav_smooth_constrain_results_relax("nav_smooth_constrain_results_relax", "0.006f", 0x4000);
// src: str "nav_smooth_constrain_spring" (dyninit rva 0x8ef90)
static ConVar g_nav_smooth_constrain_spring("nav_smooth_constrain_spring", "2", 0x4000);
// src: str "nav_smooth_constrain_spring_relax" (dyninit rva 0x8efd0)
static ConVar g_nav_smooth_constrain_spring_relax("nav_smooth_constrain_spring_relax", "0.01f", 0x4000);
// src: str "nav_smooth_draw_calc" (dyninit rva 0x8f010)
static ConVar g_nav_smooth_draw_calc("nav_smooth_draw_calc", "0", 0x4000);
// src: str "nav_smooth_draw_boundary" (dyninit rva 0x8f050)
static ConVar g_nav_smooth_draw_boundary("nav_smooth_draw_boundary", "0", 0x4000);
// src: str "nav_smooth_draw_constraint_spline" (dyninit rva 0x8f090)
static ConVar g_nav_smooth_draw_constraint_spline("nav_smooth_draw_constraint_spline", "0", 0x4000);
// src: str "nav_smooth_draw_constraint_spring" (dyninit rva 0x8f0d0)
static ConVar g_nav_smooth_draw_constraint_spring("nav_smooth_draw_constraint_spring", "0", 0x4000);
// src: str "nav_smooth_draw_speed" (dyninit rva 0x8f110)
static ConVar g_nav_smooth_draw_speed("nav_smooth_draw_speed", "0", 0x4000);
// src: str "nav_smooth_draw_accel" (dyninit rva 0x8f150)
static ConVar g_nav_smooth_draw_accel("nav_smooth_draw_accel", "0", 0x4000);
// src: str "nav_smooth_spring_const_override" (dyninit rva 0x8f190)
static ConVar g_nav_smooth_spring_const_override("nav_smooth_spring_const_override", "-1.0", 0x4000);
// src: str "nav_smooth_spring_tension_max_override" (dyninit rva 0x8f1d0)
static ConVar g_nav_smooth_spring_tension_max_override("nav_smooth_spring_tension_max_override", "-1.0", 0x4000);
// src: str "nav_smooth_spring_forward_dist_base" (dyninit rva 0x8f210)
static ConVar g_nav_smooth_spring_forward_dist_base("nav_smooth_spring_forward_dist_base", "50.0", 0x4000);
// src: str "nav_smooth_spring_forward_dist_time_limit" (dyninit rva 0x8f250)
static ConVar g_nav_smooth_spring_forward_dist_time_limit("nav_smooth_spring_forward_dist_time_limit", "1.0", 0x4000);
// src: str "nav_smooth_spring_factor_dist" (dyninit rva 0x8f290)
static ConVar g_nav_smooth_spring_factor_dist("nav_smooth_spring_factor_dist", "0.0f", 0x4000);
// src: str "nav_smooth_spring_factor_deriv" (dyninit rva 0x8f2d0)
static ConVar g_nav_smooth_spring_factor_deriv("nav_smooth_spring_factor_deriv", "0.0f", 0x4000);
// src: str "nav_smooth_spring_factor_speed" (dyninit rva 0x8f310)
static ConVar g_nav_smooth_spring_factor_speed("nav_smooth_spring_factor_speed", "0.0f", 0x4000);
// src: str "nav_smooth_spring_max_dist" (dyninit rva 0x8f350)
static ConVar g_nav_smooth_spring_max_dist("nav_smooth_spring_max_dist", "36.0f", 0x4000);
// src: str "nav_pathfind_debug_log" (dyninit rva 0x8f690)
static ConVar g_nav_pathfind_debug_log("nav_pathfind_debug_log", "0", 0x4000);
// src: str "nav_pathfind_debug_draw" (dyninit rva 0x8f6d0)
static ConVar g_nav_pathfind_debug_draw("nav_pathfind_debug_draw", "0", 0x4000);
// src: str "nav_pathfind_debug_draw_errors" (dyninit rva 0x8f710)
static ConVar g_nav_pathfind_debug_draw_errors("nav_pathfind_debug_draw_errors", "0", 0x4000);
// src: str "nav_pathfind_debug_draw_costs" (dyninit rva 0x8f750)
static ConVar g_nav_pathfind_debug_draw_costs("nav_pathfind_debug_draw_costs", "0", 0x4000);
// src: str "nav_pathfind_debug_draw_total_costs" (dyninit rva 0x8f790)
static ConVar g_nav_pathfind_debug_draw_total_costs("nav_pathfind_debug_draw_total_costs", "0", 0x4000);
// src: str "nav_pathfind_inadmissable_heuristic_factor" (dyninit rva 0x8f7d0)
static ConVar g_nav_pathfind_inadmissable_heuristic_factor("nav_pathfind_inadmissable_heuristic_factor", "1.0", 0x4000);
// src: str "nav_bfs_debug" (dyninit rva 0x8f850)
static ConVar g_nav_bfs_debug("nav_bfs_debug", "0", 0x4000);
