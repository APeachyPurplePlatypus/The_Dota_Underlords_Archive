// Per-instance registration objects of module server.dll: each static is constructed from (name, default value string, flags = 0)
// and registered for destruction through atexit. One definition per shipped file-scope dynamic initializer; the
// name and default value are the .rdata strings the initializer loads (src: str).
// Each object is built by the shared ConVar constructor (source2/concommand_base.h).

#include "source2/concommand_base.h"

// src: str "dac_ability_void_spirit_dissimilate_radius_adjust" (dyninit rva 0x36d0)
static ConVar g_dac_ability_void_spirit_dissimilate_radius_adjust("dac_ability_void_spirit_dissimilate_radius_adjust", "0.8", 0);
// src: str "dac_ability_void_spirit_dissimilate_exit_animation_duration" (dyninit rva 0x3710)
static ConVar g_dac_ability_void_spirit_dissimilate_exit_animation_duration("dac_ability_void_spirit_dissimilate_exit_animation_duration", "0.25", 0);
// src: str "fake_synergy_buff" (dyninit rva 0x16030)
static ConVar g_fake_synergy_buff("fake_synergy_buff", "", 0);
// src: str "dac_spiderling_spawn_radius" (dyninit rva 0x1fc40)
static ConVar g_dac_spiderling_spawn_radius("dac_spiderling_spawn_radius", "64", 0);
// src: str "dac_server_network_sendbuffersize" (dyninit rva 0x36fa0)
static ConVar g_dac_server_network_sendbuffersize("dac_server_network_sendbuffersize", "1500000", 0);
// src: str "dota_random_strength" (dyninit rva 0x373f0)
static ConVar g_dota_random_strength("dota_random_strength", "0.35", 0);
// src: str "dac_pathfind_draw_cells" (dyninit rva 0x38710)
static ConVar g_dac_pathfind_draw_cells("dac_pathfind_draw_cells", "0", 0);
// src: str "dac_pathfind_enable_cache" (dyninit rva 0x38750)
static ConVar g_dac_pathfind_enable_cache("dac_pathfind_enable_cache", "1", 0);
// src: str "dac_bot_momma_eeb_cheats" (dyninit rva 0x388e0)
static ConVar g_dac_bot_momma_eeb_cheats("dac_bot_momma_eeb_cheats", "10", 0);
// src: str "server_signout_backoff_min" (dyninit rva 0x3cc50)
static ConVar g_server_signout_backoff_min("server_signout_backoff_min", "1", 0);
// src: str "server_signout_backoff_max" (dyninit rva 0x3cc90)
static ConVar g_server_signout_backoff_max("server_signout_backoff_max", "40", 0);
// src: str "server_signout_backoff_scale_s" (dyninit rva 0x3ccd0)
static ConVar g_server_signout_backoff_scale_s("server_signout_backoff_scale_s", "10", 0);
// src: str "ent_debugkeys" (dyninit rva 0x51180)
static ConVar g_ent_debugkeys("ent_debugkeys", "", 0);
// src: str "vprof_think_limit" (dyninit rva 0x51390)
static ConVar g_vprof_think_limit("vprof_think_limit", "0", 0);
// src: str "debug_overlay_fullposition" (dyninit rva 0x51410)
static ConVar g_debug_overlay_fullposition("debug_overlay_fullposition", "0", 0);
// src: str "sv_massreport" (dyninit rva 0x56490)
static ConVar g_sv_massreport("sv_massreport", "0", 0);
// src: str "sv_phys_animated_hierarchy" (dyninit rva 0x57250)
static ConVar g_sv_phys_animated_hierarchy("sv_phys_animated_hierarchy", "1", 0);
// src: str "sv_phys_visualize_awake" (dyninit rva 0x57540)
static ConVar g_sv_phys_visualize_awake("sv_phys_visualize_awake", "0", 0);
// src: str "sv_hitbox_debug" (dyninit rva 0x57680)
static ConVar g_sv_hitbox_debug("sv_hitbox_debug", "0", 0);
// src: str "script_break_in_native_debugger_on_error" (dyninit rva 0x57ff0)
static ConVar g_script_break_in_native_debugger_on_error("script_break_in_native_debugger_on_error", "0", 0);
// src: str "script_attach_debugger_at_startup" (dyninit rva 0x58030)
static ConVar g_script_attach_debugger_at_startup("script_attach_debugger_at_startup", "0", 0);
// src: str "sv_anim_queue_changes" (dyninit rva 0x615e0)
static ConVar g_sv_anim_queue_changes("sv_anim_queue_changes", "1", 0);
// src: str "sv_sequence_debug" (dyninit rva 0x61620)
static ConVar g_sv_sequence_debug("sv_sequence_debug", "-1", 0);
// src: str "sv_sequence_debug2" (dyninit rva 0x61660)
static ConVar g_sv_sequence_debug2("sv_sequence_debug2", "-1", 0);
// src: str "sv_sequence_model_substring" (dyninit rva 0x616a0)
static ConVar g_sv_sequence_model_substring("sv_sequence_model_substring", "", 0);
// src: str "sv_sequence_debug_verbose" (dyninit rva 0x61a50)
static ConVar g_sv_sequence_debug_verbose("sv_sequence_debug_verbose", "1", 0);
// src: str "breakable_multiplayer" (dyninit rva 0x61fd0)
static ConVar g_breakable_multiplayer("breakable_multiplayer", "1", 0);
// src: str "func_breakdmg_bullet" (dyninit rva 0x62010)
static ConVar g_func_breakdmg_bullet("func_breakdmg_bullet", "0.5", 0);
// src: str "func_breakdmg_club" (dyninit rva 0x62050)
static ConVar g_func_breakdmg_club("func_breakdmg_club", "1.5", 0);
// src: str "func_breakdmg_explosive" (dyninit rva 0x62090)
static ConVar g_func_breakdmg_explosive("func_breakdmg_explosive", "1.25", 0);
// src: str "ent_joint_axis_size" (dyninit rva 0x62170)
static ConVar g_ent_joint_axis_size("ent_joint_axis_size", "4", 0);
// src: str "ent_joint_names" (dyninit rva 0x621b0)
static ConVar g_ent_joint_names("ent_joint_names", "1", 0);
// src: str "ent_joint_only_ik_joints" (dyninit rva 0x621f0)
static ConVar g_ent_joint_only_ik_joints("ent_joint_only_ik_joints", "0", 0);
// src: str "ent_skeleton_only_ik_joints" (dyninit rva 0x62230)
static ConVar g_ent_skeleton_only_ik_joints("ent_skeleton_only_ik_joints", "0", 0);
// src: str "save_async" (dyninit rva 0x624a0)
static ConVar g_save_async("save_async", "1", 0);
// src: str "hitbox_lerp" (dyninit rva 0x64330)
static ConVar g_hitbox_lerp("hitbox_lerp", "0", 0);
// src: str "ai_debug_speech" (dyninit rva 0x65530)
static ConVar g_ai_debug_speech("ai_debug_speech", "0", 0);
// src: str "ai_use_visibility_cache" (dyninit rva 0x66020)
static ConVar g_ai_use_visibility_cache("ai_use_visibility_cache", "1", 0);
// src: str "ai_force_serverside_ragdoll" (dyninit rva 0x660a0)
static ConVar g_ai_force_serverside_ragdoll("ai_force_serverside_ragdoll", "0", 0);
// src: str "phys_stressbodyweights" (dyninit rva 0x66200)
static ConVar g_phys_stressbodyweights("phys_stressbodyweights", "5.0", 0);
// src: str "phys_impactforcescale" (dyninit rva 0x66240)
static ConVar g_phys_impactforcescale("phys_impactforcescale", "1.0", 0);
// src: str "phys_upimpactforcescale" (dyninit rva 0x66280)
static ConVar g_phys_upimpactforcescale("phys_upimpactforcescale", "0.375", 0);
// src: str "target_scan_use_query_cache" (dyninit rva 0x662c0)
static ConVar g_target_scan_use_query_cache("target_scan_use_query_cache", "1", 0);
// src: str "weapon_showproficiency" (dyninit rva 0x66370)
static ConVar g_weapon_showproficiency("weapon_showproficiency", "0", 0);
// src: str "sk_crowbar_lead_time" (dyninit rva 0x663b0)
static ConVar g_sk_crowbar_lead_time("sk_crowbar_lead_time", "0.9", 0);
// src: str "weapon_debug_muzzles" (dyninit rva 0x663f0)
static ConVar g_weapon_debug_muzzles("weapon_debug_muzzles", "0", 0);
// src: str "sv_script_profile" (dyninit rva 0x66650)
static ConVar g_sv_script_profile("sv_script_profile", "0", 0);
// src: str "use_new_damage_system" (dyninit rva 0x66870)
static ConVar g_use_new_damage_system("use_new_damage_system", "0", 0);
// src: str "ai_debug_ragdoll_magnets" (dyninit rva 0x6a7c0)
static ConVar g_ai_debug_ragdoll_magnets("ai_debug_ragdoll_magnets", "0", 0);
// src: str "flex_cycler_think_interval" (dyninit rva 0x6d620)
static ConVar g_flex_cycler_think_interval("flex_cycler_think_interval", "0.0", 0);
// src: str "flex_expression" (dyninit rva 0x6d660)
static ConVar g_flex_expression("flex_expression", "-", 0);
// src: str "flex_talk" (dyninit rva 0x6d6a0)
static ConVar g_flex_talk("flex_talk", "0", 0);
// src: str "func_break_reduction_factor" (dyninit rva 0x6df60)
static ConVar g_func_break_reduction_factor("func_break_reduction_factor", ".5", 0);
// src: str "displaysoundlist" (dyninit rva 0x6ea50)
static ConVar g_displaysoundlist("displaysoundlist", "0", 0);
// src: str "servercfgfile" (dyninit rva 0x6eae0)
static ConVar g_servercfgfile("servercfgfile", "server.cfg", 0);
// src: str "lservercfgfile" (dyninit rva 0x6eb20)
static ConVar g_lservercfgfile("lservercfgfile", "listenserver.cfg", 0);
// src: str "mp_teamoverride" (dyninit rva 0x6ee20)
static ConVar g_mp_teamoverride("mp_teamoverride", "1", 0);
// src: str "mp_defaultteam" (dyninit rva 0x6ee60)
static ConVar g_mp_defaultteam("mp_defaultteam", "0", 0);
// src: str "ent_steadystate_enable" (dyninit rva 0x6f2b0)
static ConVar g_ent_steadystate_enable("ent_steadystate_enable", "1", 0);
// src: str "net_debug_to_file" (dyninit rva 0x6f3b0)
static ConVar g_net_debug_to_file("net_debug_to_file", "0", 0);
// src: str "dispcoll_drawplane" (dyninit rva 0x6f660)
static ConVar g_dispcoll_drawplane("dispcoll_drawplane", "0", 0);
// src: str "pickup_check_period" (dyninit rva 0x70570)
static ConVar g_pickup_check_period("pickup_check_period", "0.25", 0);
// src: str "markup_volume_ref_cone_angle" (dyninit rva 0x753f0)
static ConVar g_markup_volume_ref_cone_angle("markup_volume_ref_cone_angle", "135.0f", 0);
// src: str "debug_materialmodifycontrol" (dyninit rva 0x75a70)
static ConVar g_debug_materialmodifycontrol("debug_materialmodifycontrol", "0", 0);
// src: str "collision_shake_amp" (dyninit rva 0x79880)
static ConVar g_collision_shake_amp("collision_shake_amp", "0.2", 0);
// src: str "collision_shake_freq" (dyninit rva 0x798c0)
static ConVar g_collision_shake_freq("collision_shake_freq", "0.5", 0);
// src: str "collision_shake_time" (dyninit rva 0x79900)
static ConVar g_collision_shake_time("collision_shake_time", "0.5", 0);
// src: str "crowbar_impact_damage_scale" (dyninit rva 0x79940)
static ConVar g_crowbar_impact_damage_scale("crowbar_impact_damage_scale", "1.0", 0);
// src: str "crowbar_impact_damage_mass" (dyninit rva 0x79980)
static ConVar g_crowbar_impact_damage_mass("crowbar_impact_damage_mass", "8.0", 0);
// src: str "npc_vphysics" (dyninit rva 0x79c80)
static ConVar g_npc_vphysics("npc_vphysics", "0", 0);
// src: str "vprof_scope_entity_gamephys" (dyninit rva 0x79cd0)
static ConVar g_vprof_scope_entity_gamephys("vprof_scope_entity_gamephys", "0", 0);
// src: str "debug_physimpact" (dyninit rva 0x7a5b0)
static ConVar g_debug_physimpact("debug_physimpact", "0", 0);
// src: str "phys_explode_new" (dyninit rva 0x7a6b0)
static ConVar g_phys_explode_new("phys_explode_new", "0", 0);
// src: str "autoaim_max_dist" (dyninit rva 0x7aff0)
static ConVar g_autoaim_max_dist("autoaim_max_dist", "2160", 0);
// src: str "autoaim_max_deflect" (dyninit rva 0x7b030)
static ConVar g_autoaim_max_deflect("autoaim_max_deflect", "0.99", 0);
// src: str "player_old_armor" (dyninit rva 0x7b1e0)
static ConVar g_player_old_armor("player_old_armor", "0", 0);
// src: str "physicsshadowupdate_render" (dyninit rva 0x7b2a0)
static ConVar g_physicsshadowupdate_render("physicsshadowupdate_render", "0", 0);
// src: str "sk_player_head" (dyninit rva 0x7b3a0)
static ConVar g_sk_player_head("sk_player_head", "2", 0);
// src: str "sk_player_chest" (dyninit rva 0x7b3e0)
static ConVar g_sk_player_chest("sk_player_chest", "1", 0);
// src: str "sk_player_stomach" (dyninit rva 0x7b420)
static ConVar g_sk_player_stomach("sk_player_stomach", "1", 0);
// src: str "sk_player_arm" (dyninit rva 0x7b460)
static ConVar g_sk_player_arm("sk_player_arm", "1", 0);
// src: str "sk_player_leg" (dyninit rva 0x7b4a0)
static ConVar g_sk_player_leg("sk_player_leg", "1", 0);
// src: str "xc_crouch_debounce" (dyninit rva 0x7b980)
static ConVar g_xc_crouch_debounce("xc_crouch_debounce", "0", 0);
// src: str "hack_no_hand_skeleton" (dyninit rva 0x7e450)
static ConVar g_hack_no_hand_skeleton("hack_no_hand_skeleton", "0", 0);
// src: str "phys_shoot_speed" (dyninit rva 0x7eee0)
static ConVar g_phys_shoot_speed("phys_shoot_speed", "250", 0);
// src: str "phys_shoot_torque" (dyninit rva 0x7ef20)
static ConVar g_phys_shoot_torque("phys_shoot_torque", "100000000", 0);
// src: str "snd_sos_debug_trigger_opvar" (dyninit rva 0x85120)
static ConVar g_snd_sos_debug_trigger_opvar("snd_sos_debug_trigger_opvar", "0", 0);
// src: str "voice_serverdebug" (dyninit rva 0x87c30)
static ConVar g_voice_serverdebug("voice_serverdebug", "0", 0);
// src: str "nav_test_pos_name" (dyninit rva 0x8d880)
static ConVar g_nav_test_pos_name("nav_test_pos_name", "", 0);
// src: str "nav_test_pos_place" (dyninit rva 0x8d8c0)
static ConVar g_nav_test_pos_place("nav_test_pos_place", "-1", 0);
// src: str "nav_generate_no_restart" (dyninit rva 0x8e290)
static ConVar g_nav_generate_no_restart("nav_generate_no_restart", "0", 0);
// src: str "nav_generate_remove_jump_areas" (dyninit rva 0x8e3d0)
static ConVar g_nav_generate_remove_jump_areas("nav_generate_remove_jump_areas", "1", 0);
// src: str "nav_smooth_spring_timestep_min" (dyninit rva 0x8f390)
static ConVar g_nav_smooth_spring_timestep_min("nav_smooth_spring_timestep_min", "0.1", 0);
// src: str "nav_smooth_spring_timestep_max" (dyninit rva 0x8f3d0)
static ConVar g_nav_smooth_spring_timestep_max("nav_smooth_spring_timestep_max", "1.0", 0);
// src: str "nav_smooth_spring_timestep_factor_speed" (dyninit rva 0x8f410)
static ConVar g_nav_smooth_spring_timestep_factor_speed("nav_smooth_spring_timestep_factor_speed", "100.0", 0);
// src: str "nav_smooth_spring_timestep_factor_accel" (dyninit rva 0x8f450)
static ConVar g_nav_smooth_spring_timestep_factor_accel("nav_smooth_spring_timestep_factor_accel", "100.0", 0);
// src: str "nav_search_lattice_progressive_scale" (dyninit rva 0x8f890)
static ConVar g_nav_search_lattice_progressive_scale("nav_search_lattice_progressive_scale", "1.7", 0);
// src: str "nav_search_lattice_initial_scale" (dyninit rva 0x8f8d0)
static ConVar g_nav_search_lattice_initial_scale("nav_search_lattice_initial_scale", "3.0", 0);
// src: str "npcsolve_path_lookahead_const" (dyninit rva 0x8f920)
static ConVar g_npcsolve_path_lookahead_const("npcsolve_path_lookahead_const", "4.0", 0);
// src: str "npcsolve_path_lookahead_dist" (dyninit rva 0x8f960)
static ConVar g_npcsolve_path_lookahead_dist("npcsolve_path_lookahead_dist", "100.0", 0);
// src: str "npcsolve_path_close_const" (dyninit rva 0x8f9a0)
static ConVar g_npcsolve_path_close_const("npcsolve_path_close_const", "0.0", 0);
// src: str "npcsolve_path_close_max_tension" (dyninit rva 0x8f9e0)
static ConVar g_npcsolve_path_close_max_tension("npcsolve_path_close_max_tension", "100.0", 0);
// src: str "npcsolve_path_vel_const" (dyninit rva 0x8fa20)
static ConVar g_npcsolve_path_vel_const("npcsolve_path_vel_const", "0.0", 0);
// src: str "npcsolve_attract_draw" (dyninit rva 0x8fa60)
static ConVar g_npcsolve_attract_draw("npcsolve_attract_draw", "0", 0);
// src: str "npcsolve_drag_linear" (dyninit rva 0x8faa0)
static ConVar g_npcsolve_drag_linear("npcsolve_drag_linear", "0.0", 0);
// src: str "npcsolve_constraint_npc" (dyninit rva 0x8fae0)
static ConVar g_npcsolve_constraint_npc("npcsolve_constraint_npc", "1", 0);
// src: str "npcsolve_constraint_nav" (dyninit rva 0x8fb20)
static ConVar g_npcsolve_constraint_nav("npcsolve_constraint_nav", "1", 0);
// src: str "npcsolve_separation" (dyninit rva 0x8fb60)
static ConVar g_npcsolve_separation("npcsolve_separation", "1", 0);
// src: str "npcsolve_separation_const" (dyninit rva 0x8fba0)
static ConVar g_npcsolve_separation_const("npcsolve_separation_const", "10000.0", 0);
// src: str "npcsolve_separation_dist" (dyninit rva 0x8fbe0)
static ConVar g_npcsolve_separation_dist("npcsolve_separation_dist", "5.0", 0);
// src: str "npcsolve_separation_r2" (dyninit rva 0x8fc20)
static ConVar g_npcsolve_separation_r2("npcsolve_separation_r2", "0", 0);
// src: str "npcsolve_separation_jitter" (dyninit rva 0x8fc60)
static ConVar g_npcsolve_separation_jitter("npcsolve_separation_jitter", "0", 0);
// src: str "npcsolve_separation_draw" (dyninit rva 0x8fca0)
static ConVar g_npcsolve_separation_draw("npcsolve_separation_draw", "0", 0);
// src: str "npcsolve_forward" (dyninit rva 0x8fce0)
static ConVar g_npcsolve_forward("npcsolve_forward", "1", 0);
// src: str "npcsolve_forward_const" (dyninit rva 0x8fd20)
static ConVar g_npcsolve_forward_const("npcsolve_forward_const", "30000.0", 0);
// src: str "npcsolve_forward_dist" (dyninit rva 0x8fd60)
static ConVar g_npcsolve_forward_dist("npcsolve_forward_dist", "200.0", 0);
// src: str "npcsolve_forward_margin" (dyninit rva 0x8fda0)
static ConVar g_npcsolve_forward_margin("npcsolve_forward_margin", "5.0", 0);
// src: str "navnetsolve_draw_tri" (dyninit rva 0x8fde0)
static ConVar g_navnetsolve_draw_tri("navnetsolve_draw_tri", "-1", 0);
// src: str "labelled_debug_helper_arc_segments" (dyninit rva 0x92570)
static ConVar g_labelled_debug_helper_arc_segments("labelled_debug_helper_arc_segments", "20", 0);
// src: str "labelled_debug_helper_enabled" (dyninit rva 0x925b0)
static ConVar g_labelled_debug_helper_enabled("labelled_debug_helper_enabled", "1", 0);
// src: str "labelled_debug_helper_scale" (dyninit rva 0x925f0)
static ConVar g_labelled_debug_helper_scale("labelled_debug_helper_scale", "1", 0);
// src: str "labelled_debug_helper_show_position" (dyninit rva 0x92630)
static ConVar g_labelled_debug_helper_show_position("labelled_debug_helper_show_position", "0", 0);
// src: str "labelled_debug_helper_show_text" (dyninit rva 0x92670)
static ConVar g_labelled_debug_helper_show_text("labelled_debug_helper_show_text", "1", 0);
// src: str "labelled_debug_helper_skeleton_show_bone_names" (dyninit rva 0x926b0)
static ConVar g_labelled_debug_helper_skeleton_show_bone_names("labelled_debug_helper_skeleton_show_bone_names", "1", 0);
// src: str "ik_debug_chain_to_filter_by" (dyninit rva 0x94f20)
static ConVar g_ik_debug_chain_to_filter_by("ik_debug_chain_to_filter_by", "", 0);
// src: str "ik_locks_acquire_threshold" (dyninit rva 0x94f60)
static ConVar g_ik_locks_acquire_threshold("ik_locks_acquire_threshold", "0.9", 0);
// src: str "ik_locks_release_threshold" (dyninit rva 0x94fa0)
static ConVar g_ik_locks_release_threshold("ik_locks_release_threshold", "0.1", 0);
// src: str "ik_ground_rule_normalspring_strength" (dyninit rva 0x94fe0)
static ConVar g_ik_ground_rule_normalspring_strength("ik_ground_rule_normalspring_strength", "10.0", 0);
// src: str "ik_ground_rule_zspring_strength" (dyninit rva 0x95020)
static ConVar g_ik_ground_rule_zspring_strength("ik_ground_rule_zspring_strength", "50.0", 0);
