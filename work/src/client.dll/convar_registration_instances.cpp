// Per-instance registration objects of module client.dll: each static is constructed from (name, default value string, flags = 0)
// and registered for destruction through atexit. One definition per shipped file-scope dynamic initializer; the
// name and default value are the .rdata strings the initializer loads (src: str).
// Each object is built by the shared ConVar constructor (source2/concommand_base.h).

#include "source2/concommand_base.h"

// src: str "battlepass_bar_animate_duration" (dyninit rva 0x36b0)
static ConVar g_battlepass_bar_animate_duration("battlepass_bar_animate_duration", "3.0", 0);
// src: str "dac_challenge_map_z_offset" (dyninit rva 0x4c90)
static ConVar g_dac_challenge_map_z_offset("dac_challenge_map_z_offset", "10", 0);
// src: str "dac_challenge_map_building_offset_factor" (dyninit rva 0x4cd0)
static ConVar g_dac_challenge_map_building_offset_factor("dac_challenge_map_building_offset_factor", "0.01", 0);
// src: str "dac_challenge_map_building_anim_time" (dyninit rva 0x4d10)
static ConVar g_dac_challenge_map_building_anim_time("dac_challenge_map_building_anim_time", "2.0", 0);
// src: str "dac_challenge_map_neutral_zone_radius" (dyninit rva 0x4d50)
static ConVar g_dac_challenge_map_neutral_zone_radius("dac_challenge_map_neutral_zone_radius", "30", 0);
// src: str "dac_challenge_map_units_per_mousewheel" (dyninit rva 0x4d90)
static ConVar g_dac_challenge_map_units_per_mousewheel("dac_challenge_map_units_per_mousewheel", "3", 0);
// src: str "dac_challenge_map_show_all_buildings" (dyninit rva 0x4dd0)
static ConVar g_dac_challenge_map_show_all_buildings("dac_challenge_map_show_all_buildings", "0", 0);
// src: str "dac_challenge_map_particle_color_1" (dyninit rva 0x4e10)
static ConVar g_dac_challenge_map_particle_color_1("dac_challenge_map_particle_color_1", "252 95 95", 0);
// src: str "dac_challenge_map_particle_color_2" (dyninit rva 0x4e50)
static ConVar g_dac_challenge_map_particle_color_2("dac_challenge_map_particle_color_2", "223 155 255", 0);
// src: str "dac_challenge_map_particle_color_3" (dyninit rva 0x4e90)
static ConVar g_dac_challenge_map_particle_color_3("dac_challenge_map_particle_color_3", "255 200 141", 0);
// src: str "dac_challenge_map_particle_color_4" (dyninit rva 0x4ed0)
static ConVar g_dac_challenge_map_particle_color_4("dac_challenge_map_particle_color_4", "106 201 144", 0);
// src: str "dac_challenge_map_particle_color_5" (dyninit rva 0x4f10)
static ConVar g_dac_challenge_map_particle_color_5("dac_challenge_map_particle_color_5", "0 0 0", 0);
// src: str "dac_map_cursor_linear_friction" (dyninit rva 0x4f50)
static ConVar g_dac_map_cursor_linear_friction("dac_map_cursor_linear_friction", "3", 0);
// src: str "dac_map_cursor_constant_friction" (dyninit rva 0x4f90)
static ConVar g_dac_map_cursor_constant_friction("dac_map_cursor_constant_friction", "250", 0);
// src: str "dac_map_bevel_max_force" (dyninit rva 0x4fd0)
static ConVar g_dac_map_bevel_max_force("dac_map_bevel_max_force", "5000", 0);
// src: str "dac_map_square_bevel_size" (dyninit rva 0x5010)
static ConVar g_dac_map_square_bevel_size("dac_map_square_bevel_size", "16", 0);
// src: str "dac_map_zoom_levels" (dyninit rva 0x5050)
static ConVar g_dac_map_zoom_levels("dac_map_zoom_levels", "60", 0);
// src: str "dac_dof_crisp_range" (dyninit rva 0x50d0)
static ConVar g_dac_dof_crisp_range("dac_dof_crisp_range", "400", 0);
// src: str "dac_dof_blur_falloff_range" (dyninit rva 0x5110)
static ConVar g_dac_dof_blur_falloff_range("dac_dof_blur_falloff_range", "200", 0);
// src: str "dac_dof_world_cursor_influence" (dyninit rva 0x5150)
static ConVar g_dac_dof_world_cursor_influence("dac_dof_world_cursor_influence", "0.5", 0);
// src: str "dac_dof_near_blurry_angle" (dyninit rva 0x5190)
static ConVar g_dac_dof_near_blurry_angle("dac_dof_near_blurry_angle", "60", 0);
// src: str "dac_dof_near_crisp_angle" (dyninit rva 0x51d0)
static ConVar g_dac_dof_near_crisp_angle("dac_dof_near_crisp_angle", "30", 0);
// src: str "dac_dof_far_crisp_angle" (dyninit rva 0x5210)
static ConVar g_dac_dof_far_crisp_angle("dac_dof_far_crisp_angle", "-14.5", 0);
// src: str "dac_dof_far_blurry_angle" (dyninit rva 0x5250)
static ConVar g_dac_dof_far_blurry_angle("dac_dof_far_blurry_angle", "-28", 0);
// src: str "lines_z_height" (dyninit rva 0x5510)
static ConVar g_lines_z_height("lines_z_height", "9", 0);
// src: str "challenge_map_intro_post_movie_hold_time" (dyninit rva 0x5550)
static ConVar g_challenge_map_intro_post_movie_hold_time("challenge_map_intro_post_movie_hold_time", "1.5", 0);
// src: str "challenge_map_intro_post_movie_pre_popup_time" (dyninit rva 0x5590)
static ConVar g_challenge_map_intro_post_movie_pre_popup_time("challenge_map_intro_post_movie_pre_popup_time", "4", 0);
// src: str "dac_challenge_map_prestige_node" (dyninit rva 0x55d0)
static ConVar g_dac_challenge_map_prestige_node("dac_challenge_map_prestige_node", "0", 0);
// src: str "dac_banner_preview_spin_drag" (dyninit rva 0x6c90)
static ConVar g_dac_banner_preview_spin_drag("dac_banner_preview_spin_drag", "0.5", 0);
// src: str "dac_banner_preview_spin_wheel" (dyninit rva 0x6cd0)
static ConVar g_dac_banner_preview_spin_wheel("dac_banner_preview_spin_wheel", "10", 0);
// src: str "dac_banner_preview_spin_multitouch" (dyninit rva 0x6d10)
static ConVar g_dac_banner_preview_spin_multitouch("dac_banner_preview_spin_multitouch", "180", 0);
// src: str "dac_banner_preview_scale_multitouch" (dyninit rva 0x6d50)
static ConVar g_dac_banner_preview_scale_multitouch("dac_banner_preview_scale_multitouch", "10", 0);
// src: str "dac_banner_preview_pan_multitouch" (dyninit rva 0x6d90)
static ConVar g_dac_banner_preview_pan_multitouch("dac_banner_preview_pan_multitouch", "0.5", 0);
// src: str "dac_test_battle_pass_first_time" (dyninit rva 0x9060)
static ConVar g_dac_test_battle_pass_first_time("dac_test_battle_pass_first_time", "0", 0);
// src: str "dac_filter_full" (dyninit rva 0x95e0)
static ConVar g_dac_filter_full("dac_filter_full", "1", 0);
// src: str "dcg_unitchatwheel_enable_mouse_clamp" (dyninit rva 0xb4f0)
static ConVar g_dcg_unitchatwheel_enable_mouse_clamp("dcg_unitchatwheel_enable_mouse_clamp", "1", 0);
// src: str "dac_challenge_cooldown_override" (dyninit rva 0xbe00)
static ConVar g_dac_challenge_cooldown_override("dac_challenge_cooldown_override", "0", 0);
// src: str "dac_hud_outro_duration" (dyninit rva 0x10c10)
static ConVar g_dac_hud_outro_duration("dac_hud_outro_duration", "1.5", 0);
// src: str "dac_synergies_hide_bench_in_combat" (dyninit rva 0x11020)
static ConVar g_dac_synergies_hide_bench_in_combat("dac_synergies_hide_bench_in_combat", "1", 0);
// src: str "dac_item_selection_ui_particle_name" (dyninit rva 0x12160)
static ConVar g_dac_item_selection_ui_particle_name("dac_item_selection_ui_particle_name", "particles/ui/generic/ui_center_flash_flare.vpcf", 0);
// src: str "dac_fake_gc_connection_state" (dyninit rva 0x13c20)
static ConVar g_dac_fake_gc_connection_state("dac_fake_gc_connection_state", "-1", 0);
// src: str "dac_fake_gc_queue_pos" (dyninit rva 0x13c60)
static ConVar g_dac_fake_gc_queue_pos("dac_fake_gc_queue_pos", "-1", 0);
// src: str "dac_fake_gc_est_time" (dyninit rva 0x13ca0)
static ConVar g_dac_fake_gc_est_time("dac_fake_gc_est_time", "-1", 0);
// src: str "dac_force_panorama_login" (dyninit rva 0x13ce0)
static ConVar g_dac_force_panorama_login("dac_force_panorama_login", "1", 0);
// src: str "dac_force_web_login" (dyninit rva 0x13d20)
static ConVar g_dac_force_web_login("dac_force_web_login", "0", 0);
// src: str "dac_bot_match_game_mode" (dyninit rva 0x13d60)
static ConVar g_dac_bot_match_game_mode("dac_bot_match_game_mode", "1", 0);
// src: str "dac_safe_area_notch_threshold" (dyninit rva 0x13da0)
static ConVar g_dac_safe_area_notch_threshold("dac_safe_area_notch_threshold", "32.0", 0);
// src: str "dac_developer_mode" (dyninit rva 0x13e30)
static ConVar g_dac_developer_mode("dac_developer_mode", "0", 0);
// src: str "dac_offline_only" (dyninit rva 0x13e70)
static ConVar g_dac_offline_only("dac_offline_only", "0", 0);
// src: str "dac_duos_notification_hold_time" (dyninit rva 0x14e40)
static ConVar g_dac_duos_notification_hold_time("dac_duos_notification_hold_time", "5.5", 0);
// src: str "dac_notification_hold_time" (dyninit rva 0x15180)
static ConVar g_dac_notification_hold_time("dac_notification_hold_time", "5.5", 0);
// src: str "dac_notification_max" (dyninit rva 0x151c0)
static ConVar g_dac_notification_max("dac_notification_max", "3", 0);
// src: str "dac_notification_upvote_enabled" (dyninit rva 0x15200)
static ConVar g_dac_notification_upvote_enabled("dac_notification_upvote_enabled", "1", 0);
// src: str "dac_notification_yocomplete_force" (dyninit rva 0x15240)
static ConVar g_dac_notification_yocomplete_force("dac_notification_yocomplete_force", "0", 0);
// src: str "fake_streak_len" (dyninit rva 0x15280)
static ConVar g_fake_streak_len("fake_streak_len", "0", 0);
// src: str "battlepass_xp_progress_event_duration" (dyninit rva 0x163f0)
static ConVar g_battlepass_xp_progress_event_duration("battlepass_xp_progress_event_duration", "4.0", 0);
// src: str "dac_support_grant_backoff_duration_s" (dyninit rva 0x19510)
static ConVar g_dac_support_grant_backoff_duration_s("dac_support_grant_backoff_duration_s", "30", 0);
// src: str "dac_reward_preview_spin_drag" (dyninit rva 0x1a2c0)
static ConVar g_dac_reward_preview_spin_drag("dac_reward_preview_spin_drag", "0.5", 0);
// src: str "dac_reward_preview_spin_wheel" (dyninit rva 0x1a300)
static ConVar g_dac_reward_preview_spin_wheel("dac_reward_preview_spin_wheel", "10", 0);
// src: str "dac_reward_preview_spin_multitouch" (dyninit rva 0x1a340)
static ConVar g_dac_reward_preview_spin_multitouch("dac_reward_preview_spin_multitouch", "180", 0);
// src: str "dac_reward_preview_starting_yaw_velocity" (dyninit rva 0x1a380)
static ConVar g_dac_reward_preview_starting_yaw_velocity("dac_reward_preview_starting_yaw_velocity", "1750", 0);
// src: str "dac_reward_preview_pid_p_factor" (dyninit rva 0x1a3c0)
static ConVar g_dac_reward_preview_pid_p_factor("dac_reward_preview_pid_p_factor", "200.0", 0);
// src: str "dac_reward_preview_pid_i_factor" (dyninit rva 0x1a400)
static ConVar g_dac_reward_preview_pid_i_factor("dac_reward_preview_pid_i_factor", "1.0", 0);
// src: str "dac_reward_preview_pid_d_factor" (dyninit rva 0x1a440)
static ConVar g_dac_reward_preview_pid_d_factor("dac_reward_preview_pid_d_factor", "20", 0);
// src: str "dac_reward_preview_pid_linear_friction" (dyninit rva 0x1a480)
static ConVar g_dac_reward_preview_pid_linear_friction("dac_reward_preview_pid_linear_friction", "4", 0);
// src: str "dac_reward_preview_pid_constant_friction" (dyninit rva 0x1a4c0)
static ConVar g_dac_reward_preview_pid_constant_friction("dac_reward_preview_pid_constant_friction", "15", 0);
// src: str "dac_round_over_enabled" (dyninit rva 0x1a8d0)
static ConVar g_dac_round_over_enabled("dac_round_over_enabled", "1", 0);
// src: str "dac_round_over_round_reveal_time" (dyninit rva 0x1a910)
static ConVar g_dac_round_over_round_reveal_time("dac_round_over_round_reveal_time", "0.1", 0);
// src: str "dac_round_over_first_hero_time" (dyninit rva 0x1a950)
static ConVar g_dac_round_over_first_hero_time("dac_round_over_first_hero_time", "0.25", 0);
// src: str "dac_round_over_max_defeat_time" (dyninit rva 0x1a990)
static ConVar g_dac_round_over_max_defeat_time("dac_round_over_max_defeat_time", "1.5", 0);
// src: str "dac_round_over_max_defeat_banner_total_time" (dyninit rva 0x1a9d0)
static ConVar g_dac_round_over_max_defeat_banner_total_time("dac_round_over_max_defeat_banner_total_time", "3.0", 0);
// src: str "dac_round_over_last_hero" (dyninit rva 0x1aa10)
static ConVar g_dac_round_over_last_hero("dac_round_over_last_hero", "0.25", 0);
// src: str "dac_round_over_victory_banner_main_time" (dyninit rva 0x1aa50)
static ConVar g_dac_round_over_victory_banner_main_time("dac_round_over_victory_banner_main_time", "0.5", 0);
// src: str "dac_round_over_victory_banner_max_time" (dyninit rva 0x1aa90)
static ConVar g_dac_round_over_victory_banner_max_time("dac_round_over_victory_banner_max_time", "5.0", 0);
// src: str " dac_round_start_max_coin_tick_up_sounds " (dyninit rva 0x1ac10)
static ConVar g__dac_round_start_max_coin_tick_up_sounds_(" dac_round_start_max_coin_tick_up_sounds ", "15", 0);
// src: str "dac_save_shadows" (dyninit rva 0x1c3e0)
static ConVar g_dac_save_shadows("dac_save_shadows", "0", 0);
// src: str "dac_underlord_picker_outro_time" (dyninit rva 0x1eda0)
static ConVar g_dac_underlord_picker_outro_time("dac_underlord_picker_outro_time", "1.75", 0);
// src: str "dac_underlord_picker_no_input_time" (dyninit rva 0x1ede0)
static ConVar g_dac_underlord_picker_no_input_time("dac_underlord_picker_no_input_time", "1.0", 0);
// src: str "dac_vs_screen_hide_delay" (dyninit rva 0x200c0)
static ConVar g_dac_vs_screen_hide_delay("dac_vs_screen_hide_delay", "4.5", 0);
// src: str "cl_debug_overlay_fullposition" (dyninit rva 0x213f0)
static ConVar g_cl_debug_overlay_fullposition("cl_debug_overlay_fullposition", "0", 0);
// src: str "cl_massreport" (dyninit rva 0x26910)
static ConVar g_cl_massreport("cl_massreport", "0", 0);
// src: str "cl_phys_animated_hierarchy" (dyninit rva 0x27900)
static ConVar g_cl_phys_animated_hierarchy("cl_phys_animated_hierarchy", "1", 0);
// src: str "cl_phys_block_fraction" (dyninit rva 0x27980)
static ConVar g_cl_phys_block_fraction("cl_phys_block_fraction", "0.1", 0);
// src: str "cl_phys_block_dist" (dyninit rva 0x279c0)
static ConVar g_cl_phys_block_dist("cl_phys_block_dist", "1.0", 0);
// src: str "cloth_sim_on_tick" (dyninit rva 0x27a00)
static ConVar g_cloth_sim_on_tick("cloth_sim_on_tick", "1", 0);
// src: str "cloth_update_bones_on_ticks" (dyninit rva 0x27cb0)
static ConVar g_cloth_update_bones_on_ticks("cloth_update_bones_on_ticks", "1", 0);
// src: str "cl_phys_visualize_awake" (dyninit rva 0x27cf0)
static ConVar g_cl_phys_visualize_awake("cl_phys_visualize_awake", "0", 0);
// src: str "cl_hitbox_debug" (dyninit rva 0x27e30)
static ConVar g_cl_hitbox_debug("cl_hitbox_debug", "0", 0);
// src: str "r_strip_invisible_during_sceneobject_update" (dyninit rva 0x282e0)
static ConVar g_r_strip_invisible_during_sceneobject_update("r_strip_invisible_during_sceneobject_update", "0", 0);
// src: str "r_threaded_scene_object_update" (dyninit rva 0x28320)
static ConVar g_r_threaded_scene_object_update("r_threaded_scene_object_update", "1", 0);
// src: str "r_freeze_sceneobjects" (dyninit rva 0x28360)
static ConVar g_r_freeze_sceneobjects("r_freeze_sceneobjects", "0", 0);
// src: str "@panorama_early_anim_dispatch" (dyninit rva 0x283a0)
static ConVar g__panorama_early_anim_dispatch("@panorama_early_anim_dispatch", "1", 0);
// src: str "cl_script_break_in_native_debugger_on_error" (dyninit rva 0x288d0)
static ConVar g_cl_script_break_in_native_debugger_on_error("cl_script_break_in_native_debugger_on_error", "0", 0);
// src: str "cl_script_attach_debugger_at_startup" (dyninit rva 0x28910)
static ConVar g_cl_script_attach_debugger_at_startup("cl_script_attach_debugger_at_startup", "0", 0);
// src: str "cl_predictioncopy_runs" (dyninit rva 0x2e120)
static ConVar g_cl_predictioncopy_runs("cl_predictioncopy_runs", "1", 0);
// src: str "cl_globallight_freeze" (dyninit rva 0x2ee50)
static ConVar g_cl_globallight_freeze("cl_globallight_freeze", "0", 0);
// src: str "cl_globallight_expansion" (dyninit rva 0x2ee90)
static ConVar g_cl_globallight_expansion("cl_globallight_expansion", "200", 0);
// src: str "cl_globallight_debug" (dyninit rva 0x2eed0)
static ConVar g_cl_globallight_debug("cl_globallight_debug", "0", 0);
// src: str "cl_globallight_shadow_mode" (dyninit rva 0x2ef10)
static ConVar g_cl_globallight_shadow_mode("cl_globallight_shadow_mode", "2", 0);
// src: str "mat_slopescaledepthbias_shadowmap" (dyninit rva 0x2efd0)
static ConVar g_mat_slopescaledepthbias_shadowmap("mat_slopescaledepthbias_shadowmap", "4", 0);
// src: str "mat_depthbias_shadowmap" (dyninit rva 0x2f010)
static ConVar g_mat_depthbias_shadowmap("mat_depthbias_shadowmap", "0.0005", 0);
// src: str "cl_globallight_orig_calc_frustum" (dyninit rva 0x2f050)
static ConVar g_cl_globallight_orig_calc_frustum("cl_globallight_orig_calc_frustum", "1", 0);
// src: str "cl_globallight_world_bottom_height" (dyninit rva 0x2f090)
static ConVar g_cl_globallight_world_bottom_height("cl_globallight_world_bottom_height", "0", 0);
// src: str "cl_globallight_world_top_height" (dyninit rva 0x2f0d0)
static ConVar g_cl_globallight_world_top_height("cl_globallight_world_top_height", "4096", 0);
// src: str "cl_globallight_use_alt_focus_region" (dyninit rva 0x2f110)
static ConVar g_cl_globallight_use_alt_focus_region("cl_globallight_use_alt_focus_region", "0", 0);
// src: str "cl_globallight_slope_scale_depth_bias" (dyninit rva 0x2f150)
static ConVar g_cl_globallight_slope_scale_depth_bias("cl_globallight_slope_scale_depth_bias", "-999", 0);
// src: str "cl_globallight_depth_bias" (dyninit rva 0x2f190)
static ConVar g_cl_globallight_depth_bias("cl_globallight_depth_bias", "-999", 0);
// src: str "cl_globallight_use_shaadow_near_offset" (dyninit rva 0x2f1d0)
static ConVar g_cl_globallight_use_shaadow_near_offset("cl_globallight_use_shaadow_near_offset", "1", 0);
// src: str "cl_cameraoverride_fade_in_amount" (dyninit rva 0x2f210)
static ConVar g_cl_cameraoverride_fade_in_amount("cl_cameraoverride_fade_in_amount", "0.0", 0);
// src: str "cl_cameraoverride_shadow_depth_bias" (dyninit rva 0x2f250)
static ConVar g_cl_cameraoverride_shadow_depth_bias("cl_cameraoverride_shadow_depth_bias", "0.006", 0);
// src: str "cl_cameraoverride_shadow_end" (dyninit rva 0x2f290)
static ConVar g_cl_cameraoverride_shadow_end("cl_cameraoverride_shadow_end", "0.8", 0);
// src: str "cl_globallight_use_optimized_calc_frustum" (dyninit rva 0x2f2d0)
static ConVar g_cl_globallight_use_optimized_calc_frustum("cl_globallight_use_optimized_calc_frustum", "1", 0);
// src: str "cl_ejectbrass" (dyninit rva 0x2fb50)
static ConVar g_cl_ejectbrass("cl_ejectbrass", "1", 0);
// src: str "cl_ragdoll_reload" (dyninit rva 0x2ffd0)
static ConVar g_cl_ragdoll_reload("cl_ragdoll_reload", "0", 0);
// src: str "cl_ragdoll_default_scale" (dyninit rva 0x30010)
static ConVar g_cl_ragdoll_default_scale("cl_ragdoll_default_scale", "1.0", 0);
// src: str "cl_anim_queue_changes" (dyninit rva 0x30240)
static ConVar g_cl_anim_queue_changes("cl_anim_queue_changes", "1", 0);
// src: str "cl_sequence_debug" (dyninit rva 0x30280)
static ConVar g_cl_sequence_debug("cl_sequence_debug", "-1", 0);
// src: str "cl_sequence_debug2" (dyninit rva 0x302c0)
static ConVar g_cl_sequence_debug2("cl_sequence_debug2", "-1", 0);
// src: str "cl_sequence_model_substring" (dyninit rva 0x30300)
static ConVar g_cl_sequence_model_substring("cl_sequence_model_substring", "", 0);
// src: str "cl_sequence_debug_verbose" (dyninit rva 0x30910)
static ConVar g_cl_sequence_debug_verbose("cl_sequence_debug_verbose", "1", 0);
// src: str "dac_banner_base_itemdef" (dyninit rva 0x31220)
static ConVar g_dac_banner_base_itemdef("dac_banner_base_itemdef", "0", 0);
// src: str "dac_challenge_map_challenge_model_scale" (dyninit rva 0x317c0)
static ConVar g_dac_challenge_map_challenge_model_scale("dac_challenge_map_challenge_model_scale", "0.0", 0);
// src: str "hitbox_x" (dyninit rva 0x31800)
static ConVar g_hitbox_x("hitbox_x", "8", 0);
// src: str "hitbox_y" (dyninit rva 0x31840)
static ConVar g_hitbox_y("hitbox_y", "8", 0);
// src: str "hitbox_height" (dyninit rva 0x31880)
static ConVar g_hitbox_height("hitbox_height", "18", 0);
// src: str "prestige_hitbox_size" (dyninit rva 0x318c0)
static ConVar g_prestige_hitbox_size("prestige_hitbox_size", "16", 0);
// src: str "dac_challenge_map_claim_model_scale" (dyninit rva 0x31b60)
static ConVar g_dac_challenge_map_claim_model_scale("dac_challenge_map_claim_model_scale", "0.05", 0);
// src: str "dac_glow_color_selected_ally" (dyninit rva 0x32080)
static ConVar g_dac_glow_color_selected_ally("dac_glow_color_selected_ally", "0.649 0.649 0.876", 0);
// src: str "dac_glow_color_selected_enemy" (dyninit rva 0x320c0)
static ConVar g_dac_glow_color_selected_enemy("dac_glow_color_selected_enemy", "0.849 0.649 0.676", 0);
// src: str "dac_glow_color_hover_ally" (dyninit rva 0x32100)
static ConVar g_dac_glow_color_hover_ally("dac_glow_color_hover_ally", "0.849 0.849 0.976", 0);
// src: str "dac_glow_color_hover_enemy" (dyninit rva 0x32140)
static ConVar g_dac_glow_color_hover_enemy("dac_glow_color_hover_enemy", "0.949 0.849 0.876", 0);
// src: str "dac_glow_color_negative" (dyninit rva 0x32180)
static ConVar g_dac_glow_color_negative("dac_glow_color_negative", "1.0 0 0", 0);
// src: str "dac_unit_global_scale" (dyninit rva 0x321c0)
static ConVar g_dac_unit_global_scale("dac_unit_global_scale", "1.0", 0);
// src: str "dac_unit_bench_scale" (dyninit rva 0x32200)
static ConVar g_dac_unit_bench_scale("dac_unit_bench_scale", "0.75", 0);
// src: str "dac_health_bar_default_offset" (dyninit rva 0x32240)
static ConVar g_dac_health_bar_default_offset("dac_health_bar_default_offset", "30", 0);
// src: str "dac_bench_unit_angle" (dyninit rva 0x32280)
static ConVar g_dac_bench_unit_angle("dac_bench_unit_angle", "-58", 0);
// src: str "cl_model_scale_approach_speed" (dyninit rva 0x322c0)
static ConVar g_cl_model_scale_approach_speed("cl_model_scale_approach_speed", "0.2", 0);
// src: str "dac_gameplay_camera_max_accel" (dyninit rva 0x32fc0)
static ConVar g_dac_gameplay_camera_max_accel("dac_gameplay_camera_max_accel", "10", 0);
// src: str "dac_camera_default_blend_duration" (dyninit rva 0x33000)
static ConVar g_dac_camera_default_blend_duration("dac_camera_default_blend_duration", "4.75", 0);
// src: str "dac_gameplay_camera_mobile_touch_tilt" (dyninit rva 0x33040)
static ConVar g_dac_gameplay_camera_mobile_touch_tilt("dac_gameplay_camera_mobile_touch_tilt", "1", 0);
// src: str "dac_traveling_camera_pos_x" (dyninit rva 0x33080)
static ConVar g_dac_traveling_camera_pos_x("dac_traveling_camera_pos_x", "0", 0);
// src: str "dac_traveling_camera_pos_y" (dyninit rva 0x330c0)
static ConVar g_dac_traveling_camera_pos_y("dac_traveling_camera_pos_y", "-32", 0);
// src: str "dac_traveling_camera_pos_z" (dyninit rva 0x33100)
static ConVar g_dac_traveling_camera_pos_z("dac_traveling_camera_pos_z", "32", 0);
// src: str "dac_traveling_camera_blend_time" (dyninit rva 0x33140)
static ConVar g_dac_traveling_camera_blend_time("dac_traveling_camera_blend_time", ".5", 0);
// src: str "dac_gameplay_camera_lookat_x" (dyninit rva 0x33180)
static ConVar g_dac_gameplay_camera_lookat_x("dac_gameplay_camera_lookat_x", "0", 0);
// src: str "dac_gameplay_camera_lookat_y" (dyninit rva 0x331c0)
static ConVar g_dac_gameplay_camera_lookat_y("dac_gameplay_camera_lookat_y", "-210", 0);
// src: str "dac_gameplay_camera_lookat_z" (dyninit rva 0x33200)
static ConVar g_dac_gameplay_camera_lookat_z("dac_gameplay_camera_lookat_z", "64", 0);
// src: str "dac_gameplay_camera_yaw" (dyninit rva 0x332b0)
static ConVar g_dac_gameplay_camera_yaw("dac_gameplay_camera_yaw", "90", 0);
// src: str "dac_gameplay_camera_use_map_camera" (dyninit rva 0x33360)
static ConVar g_dac_gameplay_camera_use_map_camera("dac_gameplay_camera_use_map_camera", "1", 0);
// src: str "dac_gameplay_camera_fov_4x3" (dyninit rva 0x333a0)
static ConVar g_dac_gameplay_camera_fov_4x3("dac_gameplay_camera_fov_4x3", "96", 0);
// src: str "dac_gameplay_camera_fov" (dyninit rva 0x333e0)
static ConVar g_dac_gameplay_camera_fov("dac_gameplay_camera_fov", "90", 0);
// src: str "dac_gameplay_camera_4x3_dist" (dyninit rva 0x33420)
static ConVar g_dac_gameplay_camera_4x3_dist("dac_gameplay_camera_4x3_dist", "1.1", 0);
// src: str "dac_dof_near_blurry" (dyninit rva 0x33460)
static ConVar g_dac_dof_near_blurry("dac_dof_near_blurry", "250", 0);
// src: str "dac_dof_near_crisp" (dyninit rva 0x334a0)
static ConVar g_dac_dof_near_crisp("dac_dof_near_crisp", "550", 0);
// src: str "dac_dof_far_crisp" (dyninit rva 0x334e0)
static ConVar g_dac_dof_far_crisp("dac_dof_far_crisp", "1200", 0);
// src: str "dac_dof_far_blurry" (dyninit rva 0x33520)
static ConVar g_dac_dof_far_blurry("dac_dof_far_blurry", "1600", 0);
// src: str "dac_dof_tilt_to_ground" (dyninit rva 0x33560)
static ConVar g_dac_dof_tilt_to_ground("dac_dof_tilt_to_ground", "0.75", 0);
// src: str "dac_camera_mobile_variant_allowed" (dyninit rva 0x335a0)
static ConVar g_dac_camera_mobile_variant_allowed("dac_camera_mobile_variant_allowed", "1", 0);
// src: str "dac_x" (dyninit rva 0x335e0)
static ConVar g_dac_x("dac_x", "0", 0);
// src: str "dac_gameplay_camera_horizontal_multiplier" (dyninit rva 0x337e0)
static ConVar g_dac_gameplay_camera_horizontal_multiplier("dac_gameplay_camera_horizontal_multiplier", "1.25", 0);
// src: str "dac_gameplay_camera_vertical_multiplier" (dyninit rva 0x33820)
static ConVar g_dac_gameplay_camera_vertical_multiplier("dac_gameplay_camera_vertical_multiplier", "0.75", 0);
// src: str "dac_gameplay_camera_npc_fov" (dyninit rva 0x33860)
static ConVar g_dac_gameplay_camera_npc_fov("dac_gameplay_camera_npc_fov", "25", 0);
// src: str "dac_gameplay_camera_npc_inclination" (dyninit rva 0x338a0)
static ConVar g_dac_gameplay_camera_npc_inclination("dac_gameplay_camera_npc_inclination", "-15", 0);
// src: str "dac_gameplay_camera_npc_sq_distance_disable" (dyninit rva 0x338e0)
static ConVar g_dac_gameplay_camera_npc_sq_distance_disable("dac_gameplay_camera_npc_sq_distance_disable", "200", 0);
// src: str "dac_gameplay_camera_npc_horizontal_depth" (dyninit rva 0x33920)
static ConVar g_dac_gameplay_camera_npc_horizontal_depth("dac_gameplay_camera_npc_horizontal_depth", "1.0", 0);
// src: str "dac_haptic_rumble_test_strength" (dyninit rva 0x34f90)
static ConVar g_dac_haptic_rumble_test_strength("dac_haptic_rumble_test_strength", "0.2", 0);
// src: str "dac_haptic_rumble_test_duration_ms" (dyninit rva 0x34fd0)
static ConVar g_dac_haptic_rumble_test_duration_ms("dac_haptic_rumble_test_duration_ms", "50", 0);
// src: str "dac_item_direct_select_hotkeys_enabled" (dyninit rva 0x35010)
static ConVar g_dac_item_direct_select_hotkeys_enabled("dac_item_direct_select_hotkeys_enabled", "0", 0);
// src: str "dac_bench_unit_drag_distance" (dyninit rva 0x35330)
static ConVar g_dac_bench_unit_drag_distance("dac_bench_unit_drag_distance", "800", 0);
// src: str "dac_hp_test" (dyninit rva 0x37970)
static ConVar g_dac_hp_test("dac_hp_test", "0", 0);
// src: str "dac_hp_test_status" (dyninit rva 0x379b0)
static ConVar g_dac_hp_test_status("dac_hp_test_status", "-1", 0);
// src: str "dac_hp_test_crit" (dyninit rva 0x379f0)
static ConVar g_dac_hp_test_crit("dac_hp_test_crit", "0", 0);
// src: str "dac_hp_min_width" (dyninit rva 0x37a30)
static ConVar g_dac_hp_min_width("dac_hp_min_width", "29", 0);
// src: str "dac_hp_max_width" (dyninit rva 0x37a70)
static ConVar g_dac_hp_max_width("dac_hp_max_width", "104", 0);
// src: str "dac_hp_width_scale_k" (dyninit rva 0x37ab0)
static ConVar g_dac_hp_width_scale_k("dac_hp_width_scale_k", "0.08", 0);
// src: str "dac_hp_height" (dyninit rva 0x37af0)
static ConVar g_dac_hp_height("dac_hp_height", "8", 0);
// src: str "dac_hp_underlord_height" (dyninit rva 0x37b30)
static ConVar g_dac_hp_underlord_height("dac_hp_underlord_height", "11", 0);
// src: str "dac_hp_miniheight" (dyninit rva 0x37b70)
static ConVar g_dac_hp_miniheight("dac_hp_miniheight", "6", 0);
// src: str "dac_hp_offset" (dyninit rva 0x37bb0)
static ConVar g_dac_hp_offset("dac_hp_offset", "-4", 0);
// src: str "dac_hp_overlap_padding" (dyninit rva 0x37bf0)
static ConVar g_dac_hp_overlap_padding("dac_hp_overlap_padding", "3", 0);
// src: str "dac_hp_draw_ticks" (dyninit rva 0x37c30)
static ConVar g_dac_hp_draw_ticks("dac_hp_draw_ticks", "1", 0);
// src: str "dac_hp_tick_alpha" (dyninit rva 0x37c70)
static ConVar g_dac_hp_tick_alpha("dac_hp_tick_alpha", "1", 0);
// src: str "dac_hp_health_per_block" (dyninit rva 0x37cb0)
static ConVar g_dac_hp_health_per_block("dac_hp_health_per_block", "1000", 0);
// src: str "dac_hp_hype_tick_alpha" (dyninit rva 0x37cf0)
static ConVar g_dac_hp_hype_tick_alpha("dac_hp_hype_tick_alpha", "0.8", 0);
// src: str "dac_hp_manabar_offset" (dyninit rva 0x37d30)
static ConVar g_dac_hp_manabar_offset("dac_hp_manabar_offset", "0", 0);
// src: str "dac_hp_manabar_height" (dyninit rva 0x37d70)
static ConVar g_dac_hp_manabar_height("dac_hp_manabar_height", "6", 0);
// src: str "dac_hp_hypebar_height" (dyninit rva 0x37db0)
static ConVar g_dac_hp_hypebar_height("dac_hp_hypebar_height", "8", 0);
// src: str "dac_hp_hypebar_segments_equal_size" (dyninit rva 0x37df0)
static ConVar g_dac_hp_hypebar_segments_equal_size("dac_hp_hypebar_segments_equal_size", "1", 0);
// src: str "dac_hp_global_scale" (dyninit rva 0x37e30)
static ConVar g_dac_hp_global_scale("dac_hp_global_scale", "0.9", 0);
// src: str "dac_hp_icon_offset" (dyninit rva 0x37e70)
static ConVar g_dac_hp_icon_offset("dac_hp_icon_offset", "2", 0);
// src: str "dac_hp_icon_size" (dyninit rva 0x37eb0)
static ConVar g_dac_hp_icon_size("dac_hp_icon_size", "24", 0);
// src: str "dac_hp_crit_icon_width" (dyninit rva 0x37ef0)
static ConVar g_dac_hp_crit_icon_width("dac_hp_crit_icon_width", "24", 0);
// src: str "dac_hp_crit_icon_height" (dyninit rva 0x37f30)
static ConVar g_dac_hp_crit_icon_height("dac_hp_crit_icon_height", "24", 0);
// src: str "dac_hp_draw_status_icon" (dyninit rva 0x37f70)
static ConVar g_dac_hp_draw_status_icon("dac_hp_draw_status_icon", "1", 0);
// src: str "dac_hp_status_icon_size" (dyninit rva 0x37ff0)
static ConVar g_dac_hp_status_icon_size("dac_hp_status_icon_size", "36", 0);
// src: str "dac_hp_status_icon_offset" (dyninit rva 0x38030)
static ConVar g_dac_hp_status_icon_offset("dac_hp_status_icon_offset", "24", 0);
// src: str "dac_hp_status_icon_anim_amplitude" (dyninit rva 0x38070)
static ConVar g_dac_hp_status_icon_anim_amplitude("dac_hp_status_icon_anim_amplitude", "0.2", 0);
// src: str "dac_hp_status_icon_anim_period" (dyninit rva 0x380b0)
static ConVar g_dac_hp_status_icon_anim_period("dac_hp_status_icon_anim_period", "1.6", 0);
// src: str "dac_hp_star_size" (dyninit rva 0x380f0)
static ConVar g_dac_hp_star_size("dac_hp_star_size", "16", 0);
// src: str "dac_hp_star_offset" (dyninit rva 0x38130)
static ConVar g_dac_hp_star_offset("dac_hp_star_offset", "8", 0);
// src: str "dac_hp_star_spacing" (dyninit rva 0x38170)
static ConVar g_dac_hp_star_spacing("dac_hp_star_spacing", "2", 0);
// src: str "dac_hp_history_time" (dyninit rva 0x381b0)
static ConVar g_dac_hp_history_time("dac_hp_history_time", "0.6", 0);
// src: str "dac_hp_hurt_scale" (dyninit rva 0x381f0)
static ConVar g_dac_hp_hurt_scale("dac_hp_hurt_scale", "0.5", 0);
// src: str "dac_hp_heal_scale" (dyninit rva 0x38230)
static ConVar g_dac_hp_heal_scale("dac_hp_heal_scale", "0.5", 0);
// src: str "dac_hp_shadow_opacity" (dyninit rva 0x38270)
static ConVar g_dac_hp_shadow_opacity("dac_hp_shadow_opacity", "0.7", 0);
// src: str "dac_hp_shadow_size" (dyninit rva 0x382b0)
static ConVar g_dac_hp_shadow_size("dac_hp_shadow_size", "6.0", 0);
// src: str "dac_hp_death_fade_time" (dyninit rva 0x382f0)
static ConVar g_dac_hp_death_fade_time("dac_hp_death_fade_time", "0.5", 0);
// src: str "dac_hp_capsule_fade_ratio" (dyninit rva 0x38330)
static ConVar g_dac_hp_capsule_fade_ratio("dac_hp_capsule_fade_ratio", "0.5", 0);
// src: str "dac_hp_cast_flash_time" (dyninit rva 0x38370)
static ConVar g_dac_hp_cast_flash_time("dac_hp_cast_flash_time", "0.3", 0);
// src: str "dac_dump_keybindings" (dyninit rva 0x38510)
static ConVar g_dac_dump_keybindings("dac_dump_keybindings", "0", 0);
// src: str "dac_desat_enemy_particles" (dyninit rva 0x38da0)
static ConVar g_dac_desat_enemy_particles("dac_desat_enemy_particles", "0", 0);
// src: str "dac_gameplay_camera_max_iteration" (dyninit rva 0x39460)
static ConVar g_dac_gameplay_camera_max_iteration("dac_gameplay_camera_max_iteration", "10", 0);
// src: str "r_dota_height_fog_plane_height" (dyninit rva 0x397c0)
static ConVar g_r_dota_height_fog_plane_height("r_dota_height_fog_plane_height", "128.0", 0);
// src: str "r_dota_height_fog_exclusion_radius" (dyninit rva 0x39800)
static ConVar g_r_dota_height_fog_exclusion_radius("r_dota_height_fog_exclusion_radius", "2200.0", 0);
// src: str "r_dota_caustic_fog_exclusion_radius" (dyninit rva 0x39840)
static ConVar g_r_dota_caustic_fog_exclusion_radius("r_dota_caustic_fog_exclusion_radius", "3000.0", 0);
// src: str "r_dota_caustic_fog_plane_min" (dyninit rva 0x39880)
static ConVar g_r_dota_caustic_fog_plane_min("r_dota_caustic_fog_plane_min", "-128", 0);
// src: str "cl_ent_joint_axis_size" (dyninit rva 0x398c0)
static ConVar g_cl_ent_joint_axis_size("cl_ent_joint_axis_size", "4", 0);
// src: str "cl_ent_joint_names" (dyninit rva 0x39900)
static ConVar g_cl_ent_joint_names("cl_ent_joint_names", "1", 0);
// src: str "cl_ent_joint_only_ik_joints" (dyninit rva 0x39940)
static ConVar g_cl_ent_joint_only_ik_joints("cl_ent_joint_only_ik_joints", "0", 0);
// src: str "cl_ent_skeleton_only_ik_joints" (dyninit rva 0x39980)
static ConVar g_cl_ent_skeleton_only_ik_joints("cl_ent_skeleton_only_ik_joints", "0", 0);
// src: str "dota_portrait_animate" (dyninit rva 0x39b50)
static ConVar g_dota_portrait_animate("dota_portrait_animate", "1", 0);
// src: str "r_deferred_height_fog" (dyninit rva 0x39b90)
static ConVar g_r_deferred_height_fog("r_deferred_height_fog", "1", 0);
// src: str "r_deferred_specular_bloom" (dyninit rva 0x39bd0)
static ConVar g_r_deferred_specular_bloom("r_deferred_specular_bloom", "1", 0);
// src: str "r_deferred_specular" (dyninit rva 0x39c10)
static ConVar g_r_deferred_specular("r_deferred_specular", "1", 0);
// src: str "rpg_use_particle_fow" (dyninit rva 0x39f30)
static ConVar g_rpg_use_particle_fow("rpg_use_particle_fow", "1", 0);
// src: str "ent_revert_dormancy_change" (dyninit rva 0x3aed0)
static ConVar g_ent_revert_dormancy_change("ent_revert_dormancy_change", "0", 0);
// src: str "vr_screenshake_scale" (dyninit rva 0x3b270)
static ConVar g_vr_screenshake_scale("vr_screenshake_scale", "1.0", 0);
// src: str "r_draw3dskybox" (dyninit rva 0x3b550)
static ConVar g_r_draw3dskybox("r_draw3dskybox", "1", 0);
// src: str "r_dota_enable_postprocess" (dyninit rva 0x3b9d0)
static ConVar g_r_dota_enable_postprocess("r_dota_enable_postprocess", "0", 0);
// src: str "r_dota_enable_projected_decals" (dyninit rva 0x3ba10)
static ConVar g_r_dota_enable_projected_decals("r_dota_enable_projected_decals", "0", 0);
// src: str "r_dota_glow_outline_size" (dyninit rva 0x3ba50)
static ConVar g_r_dota_glow_outline_size("r_dota_glow_outline_size", "0", 0);
// src: str "r_dota_set_tiling_mode" (dyninit rva 0x3ba90)
static ConVar g_r_dota_set_tiling_mode("r_dota_set_tiling_mode", "0", 0);
// src: str "r_dac_portrait_outlines" (dyninit rva 0x3bdf0)
static ConVar g_r_dac_portrait_outlines("r_dac_portrait_outlines", "0", 0);
// src: str "r_dac_portrait_outline_color" (dyninit rva 0x3be30)
static ConVar g_r_dac_portrait_outline_color("r_dac_portrait_outline_color", "0 0 0", 0);
// src: str "r_dac_portrait_outline_size" (dyninit rva 0x3be70)
static ConVar g_r_dac_portrait_outline_size("r_dac_portrait_outline_size", "0.03", 0);
// src: str "r_dota_fxaa" (dyninit rva 0x3c610)
static ConVar g_r_dota_fxaa("r_dota_fxaa", "1", 0);
// src: str "r_dota_color_correction" (dyninit rva 0x3c650)
static ConVar g_r_dota_color_correction("r_dota_color_correction", "1", 0);
// src: str "r_dota_render_3d_skybox" (dyninit rva 0x3c890)
static ConVar g_r_dota_render_3d_skybox("r_dota_render_3d_skybox", "1", 0);
// src: str "r_dota_enabled_3d_skybox_postprocess" (dyninit rva 0x3c8d0)
static ConVar g_r_dota_enabled_3d_skybox_postprocess("r_dota_enabled_3d_skybox_postprocess", "1", 0);
// src: str "r_dota_allow_colorwarp" (dyninit rva 0x3c910)
static ConVar g_r_dota_allow_colorwarp("r_dota_allow_colorwarp", "1", 0);
// src: str "r_dota_local_light_compute" (dyninit rva 0x3c9a0)
static ConVar g_r_dota_local_light_compute("r_dota_local_light_compute", "0", 0);
// src: str "r_test_econ_item_isolate_view" (dyninit rva 0x3ca20)
static ConVar g_r_test_econ_item_isolate_view("r_test_econ_item_isolate_view", "0", 0);
// src: str "r_dof1_d0" (dyninit rva 0x3caa0)
static ConVar g_r_dof1_d0("r_dof1_d0", "0.2f", 0);
// src: str "r_dof1_d1" (dyninit rva 0x3cae0)
static ConVar g_r_dof1_d1("r_dof1_d1", "0.3f", 0);
// src: str "r_dota_shadows_scissor" (dyninit rva 0x3d2a0)
static ConVar g_r_dota_shadows_scissor("r_dota_shadows_scissor", "1", 0);
// src: str "r_dota_render_2d_skybox" (dyninit rva 0x3d560)
static ConVar g_r_dota_render_2d_skybox("r_dota_render_2d_skybox", "1", 0);
// src: str "r_dota_allow_wind_on_trees" (dyninit rva 0x3d5a0)
static ConVar g_r_dota_allow_wind_on_trees("r_dota_allow_wind_on_trees", "1", 0);
// src: str "r_dota_allow_parallax_mapping" (dyninit rva 0x3d5e0)
static ConVar g_r_dota_allow_parallax_mapping("r_dota_allow_parallax_mapping", "0", 0);
// src: str "r_dota_wind_min_high_freq_strength" (dyninit rva 0x3d620)
static ConVar g_r_dota_wind_min_high_freq_strength("r_dota_wind_min_high_freq_strength", "25.0", 0);
// src: str "r_skip_particle_light_bounds_in_forward" (dyninit rva 0x3d6a0)
static ConVar g_r_skip_particle_light_bounds_in_forward("r_skip_particle_light_bounds_in_forward", "1", 0);
// src: str "r_dac_shadow_focus_area_square_size" (dyninit rva 0x3d6e0)
static ConVar g_r_dac_shadow_focus_area_square_size("r_dac_shadow_focus_area_square_size", "680", 0);
// src: str "r_dac_particle_desat_color" (dyninit rva 0x3d720)
static ConVar g_r_dac_particle_desat_color("r_dac_particle_desat_color", "1 1 1", 0);
// src: str "r_dac_particle_desat_amount" (dyninit rva 0x3d760)
static ConVar g_r_dac_particle_desat_amount("r_dac_particle_desat_amount", "1", 0);
// src: str "cl_phys_networked_start_sleep" (dyninit rva 0x3d9f0)
static ConVar g_cl_phys_networked_start_sleep("cl_phys_networked_start_sleep", "0", 0);
// src: str "r_jiggle_bones" (dyninit rva 0x3dcf0)
static ConVar g_r_jiggle_bones("r_jiggle_bones", "1", 0);
// src: str "cloth_debug_draw" (dyninit rva 0x3dd30)
static ConVar g_cloth_debug_draw("cloth_debug_draw", "0", 0);
// src: str "cloth_update" (dyninit rva 0x3dd70)
static ConVar g_cloth_update("cloth_update", "1", 0);
// src: str "cloth_iv_dump" (dyninit rva 0x3ddb0)
static ConVar g_cloth_iv_dump("cloth_iv_dump", "4", 0);
// src: str "cl_tempragdoll_unragdoll_time" (dyninit rva 0x3fbb0)
static ConVar g_cl_tempragdoll_unragdoll_time("cl_tempragdoll_unragdoll_time", "0.5", 0);
// src: str "cl_tempragdoll_transition_time" (dyninit rva 0x3fbf0)
static ConVar g_cl_tempragdoll_transition_time("cl_tempragdoll_transition_time", "0.1", 0);
// src: str "cl_viewmodelsclonedasworld" (dyninit rva 0x40120)
static ConVar g_cl_viewmodelsclonedasworld("cl_viewmodelsclonedasworld", "1", 0);
// src: str "r_drawmodeldecals" (dyninit rva 0x40530)
static ConVar g_r_drawmodeldecals("r_drawmodeldecals", "1", 0);
// src: str "cl_parallel_frame_simulate" (dyninit rva 0x405b0)
static ConVar g_cl_parallel_frame_simulate("cl_parallel_frame_simulate", "0", 0);
// src: str "ent_test_interpolation" (dyninit rva 0x40730)
static ConVar g_ent_test_interpolation("ent_test_interpolation", "0", 0);
// src: str "iv_wrapped_parallel_latch" (dyninit rva 0x40890)
static ConVar g_iv_wrapped_parallel_latch("iv_wrapped_parallel_latch", "1", 0);
// src: str "iv_parallel_latch" (dyninit rva 0x408d0)
static ConVar g_iv_parallel_latch("iv_parallel_latch", "1", 0);
// src: str "iv_parallel_restore" (dyninit rva 0x40910)
static ConVar g_iv_parallel_restore("iv_parallel_restore", "0", 0);
// src: str "cl_viewtarget_clamp" (dyninit rva 0x40dc0)
static ConVar g_cl_viewtarget_clamp("cl_viewtarget_clamp", "1", 0);
// src: str "cl_enable_eye_occlusion" (dyninit rva 0x40e00)
static ConVar g_cl_enable_eye_occlusion("cl_enable_eye_occlusion", "1", 0);
// src: str "cl_eye_target_override" (dyninit rva 0x41240)
static ConVar g_cl_eye_target_override("cl_eye_target_override", "0 0 0", 0);
// src: str "cl_eye_yaw_multiplier" (dyninit rva 0x41280)
static ConVar g_cl_eye_yaw_multiplier("cl_eye_yaw_multiplier", "1.0", 0);
// src: str "cl_eye_sin_wave" (dyninit rva 0x412c0)
static ConVar g_cl_eye_sin_wave("cl_eye_sin_wave", "0", 0);
// src: str "vm_draw_always" (dyninit rva 0x421d0)
static ConVar g_vm_draw_always("vm_draw_always", "0", 0);
// src: str "vm_camera" (dyninit rva 0x42210)
static ConVar g_vm_camera("vm_camera", "1", 0);
// src: str "vm_camera_scale" (dyninit rva 0x42250)
static ConVar g_vm_camera_scale("vm_camera_scale", "1.0f", 0);
// src: str "vm_camera_no_roll" (dyninit rva 0x42290)
static ConVar g_vm_camera_no_roll("vm_camera_no_roll", "0", 0);
// src: str "vm_camera_interp_speed" (dyninit rva 0x422d0)
static ConVar g_vm_camera_interp_speed("vm_camera_interp_speed", "8.0", 0);
// src: str "ragdoll_impact_strength" (dyninit rva 0x42310)
static ConVar g_ragdoll_impact_strength("ragdoll_impact_strength", "500", 0);
// src: str "g_ragdoll_fadespeed" (dyninit rva 0x423a0)
static ConVar g_g_ragdoll_fadespeed("g_ragdoll_fadespeed", "600", 0);
// src: str "g_ragdoll_lvfadespeed" (dyninit rva 0x423e0)
static ConVar g_g_ragdoll_lvfadespeed("g_ragdoll_lvfadespeed", "100", 0);
// src: str "debug_materialmodifycontrol_client" (dyninit rva 0x43860)
static ConVar g_debug_materialmodifycontrol_client("debug_materialmodifycontrol_client", "0", 0);
// src: str "cl_voiceenabled" (dyninit rva 0x43f20)
static ConVar g_cl_voiceenabled("cl_voiceenabled", "1", 0);
// src: str "r_PhysPropStaticLighting" (dyninit rva 0x442b0)
static ConVar g_r_PhysPropStaticLighting("r_PhysPropStaticLighting", "1", 0);
// src: str "r_visualizeproplightcaching" (dyninit rva 0x442f0)
static ConVar g_r_visualizeproplightcaching("r_visualizeproplightcaching", "0", 0);
// src: str "cl_glow_physics_props" (dyninit rva 0x44330)
static ConVar g_cl_glow_physics_props("cl_glow_physics_props", "0", 0);
// src: str "allow_clientside_entities" (dyninit rva 0x444a0)
static ConVar g_allow_clientside_entities("allow_clientside_entities", "1", 0);
// src: str "dota_ambient_cloth" (dyninit rva 0x44570)
static ConVar g_dota_ambient_cloth("dota_ambient_cloth", "1", 0);
// src: str "rope_shake" (dyninit rva 0x44af0)
static ConVar g_rope_shake("rope_shake", "0", 0);
// src: str "rope_smooth_maxalphawidth" (dyninit rva 0x44ce0)
static ConVar g_rope_smooth_maxalphawidth("rope_smooth_maxalphawidth", "1.75", 0);
// src: str "r_ropetranslucent" (dyninit rva 0x44de0)
static ConVar g_r_ropetranslucent("r_ropetranslucent", "1", 0);
// src: str "rope_rendersolid" (dyninit rva 0x44ea0)
static ConVar g_rope_rendersolid("rope_rendersolid", "1", 0);
// src: str "rope_solid_minwidth" (dyninit rva 0x44ee0)
static ConVar g_rope_solid_minwidth("rope_solid_minwidth", "0.3", 0);
// src: str "rope_solid_maxwidth" (dyninit rva 0x44f20)
static ConVar g_rope_solid_maxwidth("rope_solid_maxwidth", "1", 0);
// src: str "rope_solid_minalpha" (dyninit rva 0x44f60)
static ConVar g_rope_solid_minalpha("rope_solid_minalpha", "0.0", 0);
// src: str "rope_solid_maxalpha" (dyninit rva 0x44fa0)
static ConVar g_rope_solid_maxalpha("rope_solid_maxalpha", "1", 0);
// src: str "soundscape_message" (dyninit rva 0x45700)
static ConVar g_soundscape_message("soundscape_message", "0", 0);
// src: str "cl_chat_active" (dyninit rva 0x471a0)
static ConVar g_cl_chat_active("cl_chat_active", "0", 0);
// src: str "cl_anglespeedkey" (dyninit rva 0x47740)
static ConVar g_cl_anglespeedkey("cl_anglespeedkey", "0.67", 0);
// src: str "cl_yawspeed" (dyninit rva 0x47780)
static ConVar g_cl_yawspeed("cl_yawspeed", "210", 0);
// src: str "cl_pitchspeed" (dyninit rva 0x477c0)
static ConVar g_cl_pitchspeed("cl_pitchspeed", "225", 0);
// src: str "cl_steamcontroller" (dyninit rva 0x479c0)
static ConVar g_cl_steamcontroller("cl_steamcontroller", "0", 0);
// src: str "dota_use_controller" (dyninit rva 0x48970)
static ConVar g_dota_use_controller("dota_use_controller", "0", 0);
// src: str "joy_variable_frametime" (dyninit rva 0x4a620)
static ConVar g_joy_variable_frametime("joy_variable_frametime", "1", 0);
// src: str "joy_response_move_vehicle" (dyninit rva 0x4aaa0)
static ConVar g_joy_response_move_vehicle("joy_response_move_vehicle", "6", 0);
// src: str "joy_lookspin_default" (dyninit rva 0x4aba0)
static ConVar g_joy_lookspin_default("joy_lookspin_default", "0.35", 0);
// src: str "cl_show_bounds_errors" (dyninit rva 0x4b440)
static ConVar g_cl_show_bounds_errors("cl_show_bounds_errors", "0", 0);
// src: str "mat_colcorrection_editor" (dyninit rva 0x4b4d0)
static ConVar g_mat_colcorrection_editor("mat_colcorrection_editor", "0", 0);
// src: str "vr_haptics_debug_log" (dyninit rva 0x4b630)
static ConVar g_vr_haptics_debug_log("vr_haptics_debug_log", "0", 0);
// src: str "vr_haptics_show_graph" (dyninit rva 0x4b670)
static ConVar g_vr_haptics_show_graph("vr_haptics_show_graph", "0", 0);
// src: str "vr_haptics_graph_duration" (dyninit rva 0x4b6b0)
static ConVar g_vr_haptics_graph_duration("vr_haptics_graph_duration", "3.0f", 0);
// src: str "vr_haptics_use_controller_action" (dyninit rva 0x4b6f0)
static ConVar g_vr_haptics_use_controller_action("vr_haptics_use_controller_action", "0", 0);
// src: str "vr_haptics_frequency_min" (dyninit rva 0x4b730)
static ConVar g_vr_haptics_frequency_min("vr_haptics_frequency_min", "0.0f", 0);
// src: str "vr_haptics_frequency_max" (dyninit rva 0x4b770)
static ConVar g_vr_haptics_frequency_max("vr_haptics_frequency_max", "100.0f", 0);
// src: str "vr_haptics_min_amplitude" (dyninit rva 0x4b7b0)
static ConVar g_vr_haptics_min_amplitude("vr_haptics_min_amplitude", "0.00f", 0);
// src: str "vr_haptics_max_amplitude" (dyninit rva 0x4b7f0)
static ConVar g_vr_haptics_max_amplitude("vr_haptics_max_amplitude", "1.0f", 0);
// src: str "vr_haptics_amplitude" (dyninit rva 0x4b830)
static ConVar g_vr_haptics_amplitude("vr_haptics_amplitude", "1.0f", 0);
// src: str "vr_haptics_min_input_percent" (dyninit rva 0x4b870)
static ConVar g_vr_haptics_min_input_percent("vr_haptics_min_input_percent", "0.3f", 0);
// src: str "vr_haptics_parse_length" (dyninit rva 0x4b8b0)
static ConVar g_vr_haptics_parse_length("vr_haptics_parse_length", "0.7f", 0);
// src: str "vr_haptics_min_input_intensity" (dyninit rva 0x4b8f0)
static ConVar g_vr_haptics_min_input_intensity("vr_haptics_min_input_intensity", "1000", 0);
// src: str "vr_haptics_max_audio_intensity" (dyninit rva 0x4b930)
static ConVar g_vr_haptics_max_audio_intensity("vr_haptics_max_audio_intensity", "30000", 0);
// src: str "vr_haptics_normalize_window_size" (dyninit rva 0x4b970)
static ConVar g_vr_haptics_normalize_window_size("vr_haptics_normalize_window_size", "3", 0);
// src: str "vr_haptics_disable" (dyninit rva 0x4b9b0)
static ConVar g_vr_haptics_disable("vr_haptics_disable", "0", 0);
// src: str "r_flashlight_topdown" (dyninit rva 0x4ca30)
static ConVar g_r_flashlight_topdown("r_flashlight_topdown", "0", 0);
// src: str "cl_flex_cycler_think_interval" (dyninit rva 0x4cc70)
static ConVar g_cl_flex_cycler_think_interval("cl_flex_cycler_think_interval", "0.0", 0);
// src: str "cl_flex_expression" (dyninit rva 0x4ccb0)
static ConVar g_cl_flex_expression("cl_flex_expression", "-", 0);
// src: str "cl_flex_talk" (dyninit rva 0x4ccf0)
static ConVar g_cl_flex_talk("cl_flex_talk", "0", 0);
// src: str "r_impacts_alt_orientation" (dyninit rva 0x4d780)
static ConVar g_r_impacts_alt_orientation("r_impacts_alt_orientation", "1", 0);
// src: str "r_impacts_decal_grazing_incidence_cutoff" (dyninit rva 0x4d7c0)
static ConVar g_r_impacts_decal_grazing_incidence_cutoff("r_impacts_decal_grazing_incidence_cutoff", "0.55", 0);
// src: str "r_impacts_decal_grazing_incidence_variance" (dyninit rva 0x4d800)
static ConVar g_r_impacts_decal_grazing_incidence_variance("r_impacts_decal_grazing_incidence_variance", "0.1", 0);
// src: str "r_drawtracers_firstperson" (dyninit rva 0x4d9e0)
static ConVar g_r_drawtracers_firstperson("r_drawtracers_firstperson", "1", 0);
// src: str "cl_show_splashes" (dyninit rva 0x4dc90)
static ConVar g_cl_show_splashes("cl_show_splashes", "1", 0);
// src: str "building_cubemaps" (dyninit rva 0x4e4a0)
static ConVar g_building_cubemaps("building_cubemaps", "0", 0);
// src: str "cl_vprof_scope_entity_gamephys" (dyninit rva 0x514e0)
static ConVar g_cl_vprof_scope_entity_gamephys("cl_vprof_scope_entity_gamephys", "0", 0);
// src: str "vr_chaperone_enable" (dyninit rva 0x52e00)
static ConVar g_vr_chaperone_enable("vr_chaperone_enable", "0", 0);
// src: str "vr_chaperone_hardbounds_disabled" (dyninit rva 0x52e40)
static ConVar g_vr_chaperone_hardbounds_disabled("vr_chaperone_hardbounds_disabled", "1", 0);
// src: str "vr_debug_overlay" (dyninit rva 0x53040)
static ConVar g_vr_debug_overlay("vr_debug_overlay", "0", 0);
// src: str "vr_fakebind_hand0_trigger_press" (dyninit rva 0x53080)
static ConVar g_vr_fakebind_hand0_trigger_press("vr_fakebind_hand0_trigger_press", "+use_hand0", 0);
// src: str "vr_fakebind_hand0_trigger_release" (dyninit rva 0x530c0)
static ConVar g_vr_fakebind_hand0_trigger_release("vr_fakebind_hand0_trigger_release", "", 0);
// src: str "vr_fakebind_hand1_trigger_press" (dyninit rva 0x53100)
static ConVar g_vr_fakebind_hand1_trigger_press("vr_fakebind_hand1_trigger_press", "+use_hand1", 0);
// src: str "vr_fakebind_hand1_trigger_release" (dyninit rva 0x53140)
static ConVar g_vr_fakebind_hand1_trigger_release("vr_fakebind_hand1_trigger_release", "", 0);
// src: str "vr_fakebind_hand0_gripanalog_press" (dyninit rva 0x53180)
static ConVar g_vr_fakebind_hand0_gripanalog_press("vr_fakebind_hand0_gripanalog_press", "+gripanalog_hand0", 0);
// src: str "vr_fakebind_hand0_gripanalog_release" (dyninit rva 0x531c0)
static ConVar g_vr_fakebind_hand0_gripanalog_release("vr_fakebind_hand0_gripanalog_release", "", 0);
// src: str "vr_fakebind_hand1_gripanalog_press" (dyninit rva 0x53200)
static ConVar g_vr_fakebind_hand1_gripanalog_press("vr_fakebind_hand1_gripanalog_press", "+gripanalog_hand1", 0);
// src: str "vr_fakebind_hand1_gripanalog_release" (dyninit rva 0x53240)
static ConVar g_vr_fakebind_hand1_gripanalog_release("vr_fakebind_hand1_gripanalog_release", "", 0);
// src: str "vr_fakebind_hand0_grip_press" (dyninit rva 0x53280)
static ConVar g_vr_fakebind_hand0_grip_press("vr_fakebind_hand0_grip_press", "+grip_hand0", 0);
// src: str "vr_fakebind_hand0_grip_release" (dyninit rva 0x532c0)
static ConVar g_vr_fakebind_hand0_grip_release("vr_fakebind_hand0_grip_release", "", 0);
// src: str "vr_fakebind_hand1_grip_press" (dyninit rva 0x53300)
static ConVar g_vr_fakebind_hand1_grip_press("vr_fakebind_hand1_grip_press", "+grip_hand1", 0);
// src: str "vr_fakebind_hand1_grip_release" (dyninit rva 0x53340)
static ConVar g_vr_fakebind_hand1_grip_release("vr_fakebind_hand1_grip_release", "", 0);
// src: str "vr_fakebind_hand0_pad_press" (dyninit rva 0x53380)
static ConVar g_vr_fakebind_hand0_pad_press("vr_fakebind_hand0_pad_press", "+pad_hand0", 0);
// src: str "vr_fakebind_hand0_pad_release" (dyninit rva 0x533c0)
static ConVar g_vr_fakebind_hand0_pad_release("vr_fakebind_hand0_pad_release", "", 0);
// src: str "vr_fakebind_hand1_pad_press" (dyninit rva 0x53400)
static ConVar g_vr_fakebind_hand1_pad_press("vr_fakebind_hand1_pad_press", "+pad_hand1", 0);
// src: str "vr_fakebind_hand1_pad_release" (dyninit rva 0x53440)
static ConVar g_vr_fakebind_hand1_pad_release("vr_fakebind_hand1_pad_release", "", 0);
// src: str "vr_fakebind_hand0_pad_touch_press" (dyninit rva 0x53480)
static ConVar g_vr_fakebind_hand0_pad_touch_press("vr_fakebind_hand0_pad_touch_press", "+pad_touch_hand0", 0);
// src: str "vr_fakebind_hand0_touch_pad_release" (dyninit rva 0x534c0)
static ConVar g_vr_fakebind_hand0_touch_pad_release("vr_fakebind_hand0_touch_pad_release", "", 0);
// src: str "vr_fakebind_hand1_touch_pad_press" (dyninit rva 0x53500)
static ConVar g_vr_fakebind_hand1_touch_pad_press("vr_fakebind_hand1_touch_pad_press", "+pad_touch_hand1", 0);
// src: str "vr_fakebind_hand1_touch_pad_release" (dyninit rva 0x53540)
static ConVar g_vr_fakebind_hand1_touch_pad_release("vr_fakebind_hand1_touch_pad_release", "", 0);
// src: str "vr_fakebind_hand0_pad_left_press" (dyninit rva 0x53580)
static ConVar g_vr_fakebind_hand0_pad_left_press("vr_fakebind_hand0_pad_left_press", "+pad_left_hand0", 0);
// src: str "vr_fakebind_hand0_pad_left_release" (dyninit rva 0x535c0)
static ConVar g_vr_fakebind_hand0_pad_left_release("vr_fakebind_hand0_pad_left_release", "", 0);
// src: str "vr_fakebind_hand1_pad_left_press" (dyninit rva 0x53600)
static ConVar g_vr_fakebind_hand1_pad_left_press("vr_fakebind_hand1_pad_left_press", "+pad_left_hand1", 0);
// src: str "vr_fakebind_hand1_pad_left_release" (dyninit rva 0x53640)
static ConVar g_vr_fakebind_hand1_pad_left_release("vr_fakebind_hand1_pad_left_release", "", 0);
// src: str "vr_fakebind_hand0_pad_right_press" (dyninit rva 0x53680)
static ConVar g_vr_fakebind_hand0_pad_right_press("vr_fakebind_hand0_pad_right_press", "+pad_right_hand0", 0);
// src: str "vr_fakebind_hand0_pad_right_release" (dyninit rva 0x536c0)
static ConVar g_vr_fakebind_hand0_pad_right_release("vr_fakebind_hand0_pad_right_release", "", 0);
// src: str "vr_fakebind_hand1_pad_right_press" (dyninit rva 0x53700)
static ConVar g_vr_fakebind_hand1_pad_right_press("vr_fakebind_hand1_pad_right_press", "+pad_right_hand1", 0);
// src: str "vr_fakebind_hand1_pad_right_release" (dyninit rva 0x53740)
static ConVar g_vr_fakebind_hand1_pad_right_release("vr_fakebind_hand1_pad_right_release", "", 0);
// src: str "vr_fakebind_hand0_pad_up_press" (dyninit rva 0x53780)
static ConVar g_vr_fakebind_hand0_pad_up_press("vr_fakebind_hand0_pad_up_press", "+pad_up_hand0", 0);
// src: str "vr_fakebind_hand0_pad_up_release" (dyninit rva 0x537c0)
static ConVar g_vr_fakebind_hand0_pad_up_release("vr_fakebind_hand0_pad_up_release", "", 0);
// src: str "vr_fakebind_hand1_pad_up_press" (dyninit rva 0x53800)
static ConVar g_vr_fakebind_hand1_pad_up_press("vr_fakebind_hand1_pad_up_press", "+pad_up_hand1", 0);
// src: str "vr_fakebind_hand1_pad_up_release" (dyninit rva 0x53840)
static ConVar g_vr_fakebind_hand1_pad_up_release("vr_fakebind_hand1_pad_up_release", "", 0);
// src: str "vr_fakebind_hand0_pad_down_press" (dyninit rva 0x53880)
static ConVar g_vr_fakebind_hand0_pad_down_press("vr_fakebind_hand0_pad_down_press", "+pad_down_hand0", 0);
// src: str "vr_fakebind_hand0_pad_down_release" (dyninit rva 0x538c0)
static ConVar g_vr_fakebind_hand0_pad_down_release("vr_fakebind_hand0_pad_down_release", "", 0);
// src: str "vr_fakebind_hand1_pad_down_press" (dyninit rva 0x53900)
static ConVar g_vr_fakebind_hand1_pad_down_press("vr_fakebind_hand1_pad_down_press", "+pad_down_hand0", 0);
// src: str "vr_fakebind_hand1_pad_down_release" (dyninit rva 0x53940)
static ConVar g_vr_fakebind_hand1_pad_down_release("vr_fakebind_hand1_pad_down_release", "", 0);
// src: str "vr_fakebind_hand0_menu_dn" (dyninit rva 0x53980)
static ConVar g_vr_fakebind_hand0_menu_dn("vr_fakebind_hand0_menu_dn", "vr_proto_menu 0", 0);
// src: str "vr_fakebind_hand0_menu_up" (dyninit rva 0x539c0)
static ConVar g_vr_fakebind_hand0_menu_up("vr_fakebind_hand0_menu_up", "", 0);
// src: str "vr_fakebind_hand1_menu_dn" (dyninit rva 0x53a00)
static ConVar g_vr_fakebind_hand1_menu_dn("vr_fakebind_hand1_menu_dn", "vr_proto_menu 1", 0);
// src: str "vr_fakebind_hand1_menu_up" (dyninit rva 0x53a40)
static ConVar g_vr_fakebind_hand1_menu_up("vr_fakebind_hand1_menu_up", "", 0);
// src: str "vr_fakebind_hand0_AX_dn" (dyninit rva 0x53a80)
static ConVar g_vr_fakebind_hand0_AX_dn("vr_fakebind_hand0_AX_dn", "hmd_anchor_rotate 90", 0);
// src: str "vr_fakebind_hand0_AX_up" (dyninit rva 0x53ac0)
static ConVar g_vr_fakebind_hand0_AX_up("vr_fakebind_hand0_AX_up", "", 0);
// src: str "vr_fakebind_hand1_AX_dn" (dyninit rva 0x53b00)
static ConVar g_vr_fakebind_hand1_AX_dn("vr_fakebind_hand1_AX_dn", "hmd_anchor_rotate -90", 0);
// src: str "vr_fakebind_hand1_AX_up" (dyninit rva 0x53b40)
static ConVar g_vr_fakebind_hand1_AX_up("vr_fakebind_hand1_AX_up", "", 0);
// src: str "vr_fakebind_quadrant_threshold" (dyninit rva 0x53b80)
static ConVar g_vr_fakebind_quadrant_threshold("vr_fakebind_quadrant_threshold", "0.6", 0);
// src: str "vr_fakebind_trigger_threshold" (dyninit rva 0x53bc0)
static ConVar g_vr_fakebind_trigger_threshold("vr_fakebind_trigger_threshold", "0.75", 0);
// src: str "vr_fakebind_force_threshold" (dyninit rva 0x53c00)
static ConVar g_vr_fakebind_force_threshold("vr_fakebind_force_threshold", "0.9", 0);
// src: str "vr_fakebind_spew_pad" (dyninit rva 0x53c40)
static ConVar g_vr_fakebind_spew_pad("vr_fakebind_spew_pad", "0", 0);
// src: str "gl_clear" (dyninit rva 0x57220)
static ConVar g_gl_clear("gl_clear", "1", 0);
// src: str "vr_hack_cont_rotx" (dyninit rva 0x573e0)
static ConVar g_vr_hack_cont_rotx("vr_hack_cont_rotx", "0", 0);
// src: str "vr_hack_cont_roty" (dyninit rva 0x57420)
static ConVar g_vr_hack_cont_roty("vr_hack_cont_roty", "90", 0);
// src: str "vr_hack_cont_rotz" (dyninit rva 0x57460)
static ConVar g_vr_hack_cont_rotz("vr_hack_cont_rotz", "180", 0);
// src: str "vr_hack_cont_prex" (dyninit rva 0x574a0)
static ConVar g_vr_hack_cont_prex("vr_hack_cont_prex", "0", 0);
// src: str "vr_hack_cont_prey" (dyninit rva 0x574e0)
static ConVar g_vr_hack_cont_prey("vr_hack_cont_prey", "0", 0);
// src: str "vr_hack_cont_prez" (dyninit rva 0x57520)
static ConVar g_vr_hack_cont_prez("vr_hack_cont_prez", "-2.9", 0);
// src: str "vr_hack_cont_postx" (dyninit rva 0x57560)
static ConVar g_vr_hack_cont_postx("vr_hack_cont_postx", "0", 0);
// src: str "vr_hack_cont_posty" (dyninit rva 0x575a0)
static ConVar g_vr_hack_cont_posty("vr_hack_cont_posty", "-0.5", 0);
// src: str "vr_hack_cont_postz" (dyninit rva 0x575e0)
static ConVar g_vr_hack_cont_postz("vr_hack_cont_postz", "0.5", 0);
// src: str "fade_debug_splitscreen_slot" (dyninit rva 0x57850)
static ConVar g_fade_debug_splitscreen_slot("fade_debug_splitscreen_slot", "-1", 0);
// src: str "mat_wateroverlaysize" (dyninit rva 0x57ca0)
static ConVar g_mat_wateroverlaysize("mat_wateroverlaysize", "128", 0);
// src: str "mat_framebuffercopyoverlaysize" (dyninit rva 0x57d20)
static ConVar g_mat_framebuffercopyoverlaysize("mat_framebuffercopyoverlaysize", "128", 0);
// src: str "mat_bloomscale" (dyninit rva 0x58000)
static ConVar g_mat_bloomscale("mat_bloomscale", "1", 0);
// src: str "mat_hdr_level" (dyninit rva 0x58040)
static ConVar g_mat_hdr_level("mat_hdr_level", "2", 0);
// src: str "mat_show_histogram" (dyninit rva 0x58100)
static ConVar g_mat_show_histogram("mat_show_histogram", "0", 0);
// src: str "mat_disable_bloom" (dyninit rva 0x581c0)
static ConVar g_mat_disable_bloom("mat_disable_bloom", "0", 0);
// src: str "mat_hdr_manual_tonemap_rate" (dyninit rva 0x582c0)
static ConVar g_mat_hdr_manual_tonemap_rate("mat_hdr_manual_tonemap_rate", "1.0", 0);
// src: str "mat_grain_enable" (dyninit rva 0x583c0)
static ConVar g_mat_grain_enable("mat_grain_enable", "0", 0);
// src: str "mat_local_contrast_enable" (dyninit rva 0x58400)
static ConVar g_mat_local_contrast_enable("mat_local_contrast_enable", "0", 0);
// src: str "mat_dump_rts" (dyninit rva 0x58590)
static ConVar g_mat_dump_rts("mat_dump_rts", "0", 0);
// src: str "mat_motion_blur_enabled" (dyninit rva 0x585d0)
static ConVar g_mat_motion_blur_enabled("mat_motion_blur_enabled", "1", 0);
// src: str "mat_motion_blur_forward_enabled" (dyninit rva 0x58610)
static ConVar g_mat_motion_blur_forward_enabled("mat_motion_blur_forward_enabled", "1", 0);
// src: str "mat_motion_blur_falling_min" (dyninit rva 0x58650)
static ConVar g_mat_motion_blur_falling_min("mat_motion_blur_falling_min", "10.0", 0);
// src: str "mat_motion_blur_falling_max" (dyninit rva 0x58690)
static ConVar g_mat_motion_blur_falling_max("mat_motion_blur_falling_max", "20.0", 0);
// src: str "mat_motion_blur_falling_intensity" (dyninit rva 0x586d0)
static ConVar g_mat_motion_blur_falling_intensity("mat_motion_blur_falling_intensity", "1.0", 0);
// src: str "mat_motion_blur_rotation_intensity" (dyninit rva 0x58710)
static ConVar g_mat_motion_blur_rotation_intensity("mat_motion_blur_rotation_intensity", "1.0", 0);
// src: str "mat_motion_blur_strength" (dyninit rva 0x58750)
static ConVar g_mat_motion_blur_strength("mat_motion_blur_strength", "1.0", 0);
// src: str "mat_dof_enabled" (dyninit rva 0x58790)
static ConVar g_mat_dof_enabled("mat_dof_enabled", "1", 0);
// src: str "mat_dof_override" (dyninit rva 0x587d0)
static ConVar g_mat_dof_override("mat_dof_override", "0", 0);
// src: str "mat_dof_near_blur_depth" (dyninit rva 0x58810)
static ConVar g_mat_dof_near_blur_depth("mat_dof_near_blur_depth", "20.0", 0);
// src: str "mat_dof_near_focus_depth" (dyninit rva 0x58850)
static ConVar g_mat_dof_near_focus_depth("mat_dof_near_focus_depth", "100.0", 0);
// src: str "mat_dof_far_focus_depth" (dyninit rva 0x58890)
static ConVar g_mat_dof_far_focus_depth("mat_dof_far_focus_depth", "250.0", 0);
// src: str "mat_dof_far_blur_depth" (dyninit rva 0x588d0)
static ConVar g_mat_dof_far_blur_depth("mat_dof_far_blur_depth", "1000.0", 0);
// src: str "mat_dof_near_blur_radius" (dyninit rva 0x58910)
static ConVar g_mat_dof_near_blur_radius("mat_dof_near_blur_radius", "10.0", 0);
// src: str "mat_dof_far_blur_radius" (dyninit rva 0x58950)
static ConVar g_mat_dof_far_blur_radius("mat_dof_far_blur_radius", "5.0", 0);
// src: str "mat_dof_quality" (dyninit rva 0x58990)
static ConVar g_mat_dof_quality("mat_dof_quality", "0", 0);
// src: str "r_screen_size_expansion" (dyninit rva 0x58a10)
static ConVar g_r_screen_size_expansion("r_screen_size_expansion", "0", 0);
// src: str "r_waterforcereflectentities" (dyninit rva 0x58ed0)
static ConVar g_r_waterforcereflectentities("r_waterforcereflectentities", "0", 0);
// src: str "mat_clipz" (dyninit rva 0x59010)
static ConVar g_mat_clipz("mat_clipz", "1", 0);
// src: str "cl_drawmonitors" (dyninit rva 0x59050)
static ConVar g_cl_drawmonitors("cl_drawmonitors", "1", 0);
// src: str "r_fade360style" (dyninit rva 0x590f0)
static ConVar g_r_fade360style("r_fade360style", "1", 0);
// src: str "voice_clientdebug" (dyninit rva 0x59260)
static ConVar g_voice_clientdebug("voice_clientdebug", "0", 0);
// src: str "hud_drawhistory_time" (dyninit rva 0x59550)
static ConVar g_hud_drawhistory_time("hud_drawhistory_time", "5", 0);
// src: str "r_decals" (dyninit rva 0x5b100)
static ConVar g_r_decals("r_decals", "2048", 0);
// src: str "cl_fasttempentcollision" (dyninit rva 0x5b2c0)
static ConVar g_cl_fasttempentcollision("cl_fasttempentcollision", "5", 0);
// src: str "cl_tracer_whiz_distance" (dyninit rva 0x5b500)
static ConVar g_cl_tracer_whiz_distance("cl_tracer_whiz_distance", "72", 0);
// src: str "dota_lightning_lerp_exponent" (dyninit rva 0x62360)
static ConVar g_dota_lightning_lerp_exponent("dota_lightning_lerp_exponent", "1.0", 0);
// src: str "dota_lightning_fixed_angle" (dyninit rva 0x623a0)
static ConVar g_dota_lightning_fixed_angle("dota_lightning_fixed_angle", "0", 0);
// src: str "labelled_debug_helper_arc_segments" (dyninit rva 0x62ae0)
static ConVar g_labelled_debug_helper_arc_segments("labelled_debug_helper_arc_segments", "20", 0);
// src: str "labelled_debug_helper_enabled" (dyninit rva 0x62b20)
static ConVar g_labelled_debug_helper_enabled("labelled_debug_helper_enabled", "1", 0);
// src: str "labelled_debug_helper_scale" (dyninit rva 0x62b60)
static ConVar g_labelled_debug_helper_scale("labelled_debug_helper_scale", "1", 0);
// src: str "labelled_debug_helper_show_position" (dyninit rva 0x62ba0)
static ConVar g_labelled_debug_helper_show_position("labelled_debug_helper_show_position", "0", 0);
// src: str "labelled_debug_helper_show_text" (dyninit rva 0x62be0)
static ConVar g_labelled_debug_helper_show_text("labelled_debug_helper_show_text", "1", 0);
// src: str "labelled_debug_helper_skeleton_show_bone_names" (dyninit rva 0x62c20)
static ConVar g_labelled_debug_helper_skeleton_show_bone_names("labelled_debug_helper_skeleton_show_bone_names", "1", 0);
// src: str "ik_debug_chain_to_filter_by" (dyninit rva 0x73960)
static ConVar g_ik_debug_chain_to_filter_by("ik_debug_chain_to_filter_by", "", 0);
// src: str "ik_locks_acquire_threshold" (dyninit rva 0x739a0)
static ConVar g_ik_locks_acquire_threshold("ik_locks_acquire_threshold", "0.9", 0);
// src: str "ik_locks_release_threshold" (dyninit rva 0x739e0)
static ConVar g_ik_locks_release_threshold("ik_locks_release_threshold", "0.1", 0);
// src: str "ik_ground_rule_normalspring_strength" (dyninit rva 0x73a20)
static ConVar g_ik_ground_rule_normalspring_strength("ik_ground_rule_normalspring_strength", "10.0", 0);
// src: str "ik_ground_rule_zspring_strength" (dyninit rva 0x73a60)
static ConVar g_ik_ground_rule_zspring_strength("ik_ground_rule_zspring_strength", "50.0", 0);
