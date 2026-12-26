// Per-instance registration objects of module server.dll (convar): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>.

#include "source2/concommand_base.h"

// src: str "r_light_flickering_enabled" (dyninit rva 0x2280)
static ConVar g_r_light_flickering_enabled("r_light_flickering_enabled", "1", 0x2000);
// src: str "r_mixed_shadows_fade_out_time" (dyninit rva 0x22c0)
static ConVar g_r_mixed_shadows_fade_out_time("r_mixed_shadows_fade_out_time", "0.5", 0x2000);
// src: str "r_mixed_shadows_fade_in_time" (dyninit rva 0x2300)
static ConVar g_r_mixed_shadows_fade_in_time("r_mixed_shadows_fade_in_time", "0.5", 0x2000);
// src: str "dac_underlord_alt_voice" (dyninit rva 0x3cdf0)
static ConVar g_dac_underlord_alt_voice("dac_underlord_alt_voice", "0", 0x2000);
// src: str "hl2_episodic" (dyninit rva 0x51140)
static ConVar g_hl2_episodic("hl2_episodic", "0", 0x2000);
// src: str "ai_shot_bias_min" (dyninit rva 0x511e0)
static ConVar g_ai_shot_bias_min("ai_shot_bias_min", "-1.0", 0x2000);
// src: str "ai_shot_bias_max" (dyninit rva 0x51220)
static ConVar g_ai_shot_bias_max("ai_shot_bias_max", "1.0", 0x2000);
// src: str "sv_script_think_interval" (dyninit rva 0x51310)
static ConVar g_sv_script_think_interval("sv_script_think_interval", "0.1", 0x2000);
// src: str "vprof_scope_entity_thinks" (dyninit rva 0x51350)
static ConVar g_vprof_scope_entity_thinks("vprof_scope_entity_thinks", "0", 0x2000);
// src: str "animgraph_trace_ignore_prop_physics" (dyninit rva 0x56310)
static ConVar g_animgraph_trace_ignore_prop_physics("animgraph_trace_ignore_prop_physics", "1.0", 0x2000);
// src: str "lightquery_key_light_max_traces_per_frame" (dyninit rva 0x570d0)
static ConVar g_lightquery_key_light_max_traces_per_frame("lightquery_key_light_max_traces_per_frame", "1", 0x2000);
// src: str "phys_show_stats" (dyninit rva 0x57290)
static ConVar g_phys_show_stats("phys_show_stats", "0", 0x2000);
// src: str "phys_continuous_kinematic_update" (dyninit rva 0x574b0)
static ConVar g_phys_continuous_kinematic_update("phys_continuous_kinematic_update", "0", 0x2000);
// src: str "phys_log_updaters_include" (dyninit rva 0x575c0)
static ConVar g_phys_log_updaters_include("phys_log_updaters_include", "limbs", 0x2000);
// src: str "phys_log_updaters_exclude" (dyninit rva 0x57600)
static ConVar g_phys_log_updaters_exclude("phys_log_updaters_exclude", "weapon pistol rifle survivor common_male", 0x2000);
// src: str "phys_log_updaters" (dyninit rva 0x57640)
static ConVar g_phys_log_updaters("phys_log_updaters", "0", 0x2000);
// src: str "sos_debug_emit" (dyninit rva 0x57db0)
static ConVar g_sos_debug_emit("sos_debug_emit", "0", 0x2000);
// src: str "break_damage_inherit_scale" (dyninit rva 0x60820)
static ConVar g_break_damage_inherit_scale("break_damage_inherit_scale", "1", 0x2000);
// src: str "break_invulnerable_spawn_duration" (dyninit rva 0x60860)
static ConVar g_break_invulnerable_spawn_duration("break_invulnerable_spawn_duration", "0.5", 0x2000);
// src: str "animgraph_debug_tags" (dyninit rva 0x61060)
static ConVar g_animgraph_debug_tags("animgraph_debug_tags", "0", 0x2000);
// src: str "footstep_debug" (dyninit rva 0x610a0)
static ConVar g_footstep_debug("footstep_debug", "0", 0x2000);
// src: str "footstep_force_volume" (dyninit rva 0x610e0)
static ConVar g_footstep_force_volume("footstep_force_volume", "-1", 0x2000);
// src: str "animgraph_debug_variables" (dyninit rva 0x61120)
static ConVar g_animgraph_debug_variables("animgraph_debug_variables", "0", 0x2000);
// src: str "ik_abs_origin_height_spring_strength_default" (dyninit rva 0x61550)
static ConVar g_ik_abs_origin_height_spring_strength_default("ik_abs_origin_height_spring_strength_default", "500", 0x2000);
// src: str "ai_sequence_debug" (dyninit rva 0x617a0)
static ConVar g_ai_sequence_debug("ai_sequence_debug", "0", 0x2000);
// src: str "r_cacheSequenceData" (dyninit rva 0x618d0)
static ConVar g_r_cacheSequenceData("r_cacheSequenceData", "1", 0x2000);
// src: str "save_spew" (dyninit rva 0x62640)
static ConVar g_save_spew("save_spew", "0", 0x2000);
// src: str "test_restoreonnewmodel" (dyninit rva 0x642f0)
static ConVar g_test_restoreonnewmodel("test_restoreonnewmodel", "0", 0x2000);
// src: str "anim_disable" (dyninit rva 0x64370)
static ConVar g_anim_disable("anim_disable", "0", 0x2000);
// src: str "cloth_iv_store_back" (dyninit rva 0x64440)
static ConVar g_cloth_iv_store_back("cloth_iv_store_back", "0", 0x2000);
// src: str "skel_debug" (dyninit rva 0x64480)
static ConVar g_skel_debug("skel_debug", "", 0x2000);
// src: str "phys_traceline_radius" (dyninit rva 0x64b30)
static ConVar g_phys_traceline_radius("phys_traceline_radius", "0", 0x2000);
// src: str "debug_shared_random" (dyninit rva 0x64bc0)
static ConVar g_debug_shared_random("debug_shared_random", "0", 0x2000);
// src: str "ai_LOS_mode" (dyninit rva 0x66a40)
static ConVar g_ai_LOS_mode("ai_LOS_mode", "0", 0x2000);
// src: str "vr_throw_velocity_scale" (dyninit rva 0x676c0)
static ConVar g_vr_throw_velocity_scale("vr_throw_velocity_scale", "1.6", 0x2000);
// src: str "vr_throw_ang_scale" (dyninit rva 0x67700)
static ConVar g_vr_throw_ang_scale("vr_throw_ang_scale", "1", 0x2000);
// src: str "vm_debug" (dyninit rva 0x678d0)
static ConVar g_vm_debug("vm_debug", "0", 0x2000);
// src: str "vm_fade" (dyninit rva 0x67910)
static ConVar g_vm_fade("vm_fade", "1", 0x2000);
// src: str "vr_haptics_debug_fire" (dyninit rva 0x6a1e0)
static ConVar g_vr_haptics_debug_fire("vr_haptics_debug_fire", "0", 0x2000);
// src: str "vr_haptics_single_pulse_duration_min" (dyninit rva 0x6a220)
static ConVar g_vr_haptics_single_pulse_duration_min("vr_haptics_single_pulse_duration_min", "0.011f", 0x2000);
// src: str "vr_haptics_single_pulse_duration_max" (dyninit rva 0x6a260)
static ConVar g_vr_haptics_single_pulse_duration_max("vr_haptics_single_pulse_duration_max", "0.07f", 0x2000);
// src: str "vr_haptics_single_frame_frequency" (dyninit rva 0x6a2a0)
static ConVar g_vr_haptics_single_frame_frequency("vr_haptics_single_frame_frequency", "1.0f", 0x2000);
// src: str "vr_interaction_debug" (dyninit rva 0x6aa70)
static ConVar g_vr_interaction_debug("vr_interaction_debug", "0", 0x2000);
// src: str "vr_interaction_dist_search" (dyninit rva 0x6aab0)
static ConVar g_vr_interaction_dist_search("vr_interaction_dist_search", "8", 0x2000);
// src: str "vr_interaction_dist_start" (dyninit rva 0x6aaf0)
static ConVar g_vr_interaction_dist_start("vr_interaction_dist_start", "5", 0x2000);
// src: str "vr_interaction_dist_break" (dyninit rva 0x6ab30)
static ConVar g_vr_interaction_dist_break("vr_interaction_dist_break", "5", 0x2000);
// src: str "vr_interaction_anglediff" (dyninit rva 0x6ab70)
static ConVar g_vr_interaction_anglediff("vr_interaction_anglediff", "35", 0x2000);
// src: str "vr_interaction_deltaspeed" (dyninit rva 0x6abb0)
static ConVar g_vr_interaction_deltaspeed("vr_interaction_deltaspeed", "5", 0x2000);
// src: str "move_fall_sound_z" (dyninit rva 0x6f6a0)
static ConVar g_move_fall_sound_z("move_fall_sound_z", "-30.0", 0x2000);
// src: str "g_Language" (dyninit rva 0x6f7e0)
static ConVar g_g_Language("g_Language", "0", 0x2000);
// src: str "ragdoll_debug_item_detachment" (dyninit rva 0x7a0f0)
static ConVar g_ragdoll_debug_item_detachment("ragdoll_debug_item_detachment", "0", 0x2000);
// src: str "ragdoll_scale_sleep_tolerance" (dyninit rva 0x7a130)
static ConVar g_ragdoll_scale_sleep_tolerance("ragdoll_scale_sleep_tolerance", "1", 0x2000);
// src: str "ragdoll_override_root_orientation" (dyninit rva 0x7a170)
static ConVar g_ragdoll_override_root_orientation("ragdoll_override_root_orientation", "1", 0x2000);
// src: str "sv_regeneration_wait_time" (dyninit rva 0x7b160)
static ConVar g_sv_regeneration_wait_time("sv_regeneration_wait_time", "1.0", 0x2000);
// src: str "sv_remapper_range_multiplier" (dyninit rva 0x7d3b0)
static ConVar g_sv_remapper_range_multiplier("sv_remapper_range_multiplier", "1.0", 0x2000);
// src: str "sv_player_search_range" (dyninit rva 0x7d3f0)
static ConVar g_sv_player_search_range("sv_player_search_range", "64", 0x2000);
// src: str "sv_remapper_loopsoundfix" (dyninit rva 0x7d430)
static ConVar g_sv_remapper_loopsoundfix("sv_remapper_loopsoundfix", "0", 0x2000);
// src: str "vr_hmd_tracking_passthrough" (dyninit rva 0x7ddb0)
static ConVar g_vr_hmd_tracking_passthrough("vr_hmd_tracking_passthrough", "0", 0x2000);
// src: str "vr_world_scale" (dyninit rva 0x7ddf0)
static ConVar g_vr_world_scale("vr_world_scale", "1.0", 0x2000);
// src: str "vr_always_teleport_player" (dyninit rva 0x7de30)
static ConVar g_vr_always_teleport_player("vr_always_teleport_player", "1", 0x2000);
// src: str "vr_proto_overlay" (dyninit rva 0x7df30)
static ConVar g_vr_proto_overlay("vr_proto_overlay", "1", 0x2000);
// src: str "vr_panel_view_focus_max_distance" (dyninit rva 0x7df70)
static ConVar g_vr_panel_view_focus_max_distance("vr_panel_view_focus_max_distance", "200", 0x2000);
// src: str "vr_hand_model" (dyninit rva 0x7e0c0)
static ConVar g_vr_hand_model("vr_hand_model", "1", 0x2000);
// src: str "vr_hand_use_compression_locally" (dyninit rva 0x7e190)
static ConVar g_vr_hand_use_compression_locally("vr_hand_use_compression_locally", "0", 0x2000);
// src: str "vr_hand_debug" (dyninit rva 0x7e1d0)
static ConVar g_vr_hand_debug("vr_hand_debug", "0", 0x2000);
// src: str "vr_hand_disable_item_pickup_events" (dyninit rva 0x7e210)
static ConVar g_vr_hand_disable_item_pickup_events("vr_hand_disable_item_pickup_events", "0", 0x2000);
// src: str "vr_hand_knuckles_use_grip" (dyninit rva 0x7e250)
static ConVar g_vr_hand_knuckles_use_grip("vr_hand_knuckles_use_grip", "1", 0x2000);
// src: str "vr_throw_calculation_debug" (dyninit rva 0x7e290)
static ConVar g_vr_throw_calculation_debug("vr_throw_calculation_debug", "0", 0x2000);
// src: str "vr_throw_velocity_type" (dyninit rva 0x7e2d0)
static ConVar g_vr_throw_velocity_type("vr_throw_velocity_type", "0", 0x2000);
// src: str "vr_handinfo_history_ignore_size" (dyninit rva 0x7e310)
static ConVar g_vr_handinfo_history_ignore_size("vr_handinfo_history_ignore_size", "3", 0x2000);
// src: str "vr_handinfo_history_size" (dyninit rva 0x7e350)
static ConVar g_vr_handinfo_history_size("vr_handinfo_history_size", "5", 0x2000);
// src: str "vr_shake_gesture_speed" (dyninit rva 0x7e3d0)
static ConVar g_vr_shake_gesture_speed("vr_shake_gesture_speed", "5", 0x2000);
// src: str "vr_throw_wmr_velocity_scale" (dyninit rva 0x7e410)
static ConVar g_vr_throw_wmr_velocity_scale("vr_throw_wmr_velocity_scale", "1.0f", 0x2000);
// src: str "vr_haptic_pulse_light" (dyninit rva 0x7e490)
static ConVar g_vr_haptic_pulse_light("vr_haptic_pulse_light", "0.05f", 0x2000);
// src: str "vr_haptic_pulse_medium" (dyninit rva 0x7e4d0)
static ConVar g_vr_haptic_pulse_medium("vr_haptic_pulse_medium", "0.40f", 0x2000);
// src: str "vr_haptic_pulse_strong" (dyninit rva 0x7e510)
static ConVar g_vr_haptic_pulse_strong("vr_haptic_pulse_strong", "0.75f", 0x2000);
// src: str "phys_ragdoll_force_magnitude" (dyninit rva 0x7f850)
static ConVar g_phys_ragdoll_force_magnitude("phys_ragdoll_force_magnitude", "0.3", 0x2000);
// src: str "g_ragdoll_maxcount" (dyninit rva 0x80000)
static ConVar g_g_ragdoll_maxcount("g_ragdoll_maxcount", "5", 0x2000);
// src: str "g_ragdoll_important_maxcount" (dyninit rva 0x80110)
static ConVar g_g_ragdoll_important_maxcount("g_ragdoll_important_maxcount", "2", 0x2000);
// src: str "snd_opvar_set_point_update_interval" (dyninit rva 0x81ee0)
static ConVar g_snd_opvar_set_point_update_interval("snd_opvar_set_point_update_interval", ".2", 0x2000);
// src: str "snd_steamaudio_dynamicpathing_max_samples" (dyninit rva 0x81f20)
static ConVar g_snd_steamaudio_dynamicpathing_max_samples("snd_steamaudio_dynamicpathing_max_samples", "16", 0x2000);
// src: str "phys_pushscale" (dyninit rva 0x84b10)
static ConVar g_phys_pushscale("phys_pushscale", "1", 0x2000);
// src: str "vr_debug_velocity" (dyninit rva 0x84d30)
static ConVar g_vr_debug_velocity("vr_debug_velocity", "0", 0x2000);
// src: str "vr_track_lost_hand_bug_debug" (dyninit rva 0x84d70)
static ConVar g_vr_track_lost_hand_bug_debug("vr_track_lost_hand_bug_debug", "0", 0x2000);
// src: str "population_distribution_debug" (dyninit rva 0x8f810)
static ConVar g_population_distribution_debug("population_distribution_debug", "0", 0x2000);
