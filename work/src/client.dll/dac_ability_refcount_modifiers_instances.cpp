// Per-instance registration objects of module client.dll (convar): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>.

#include "source2/concommand_base.h"

// src: str "dac_edit_all_underlords" (dyninit rva 0x9170)
static ConVar g_dac_edit_all_underlords("dac_edit_all_underlords", "0", 0x4000);
// src: str "dac_selected_underlord_force_none" (dyninit rva 0xac10)
static ConVar g_dac_selected_underlord_force_none("dac_selected_underlord_force_none", "0", 0x4000);
// src: str "cl_ent_text_no_name_really_i_mean_it" (dyninit rva 0x21430)
static ConVar g_cl_ent_text_no_name_really_i_mean_it("cl_ent_text_no_name_really_i_mean_it", "0", 0x4000);
// src: str "cl_lightquery_debug" (dyninit rva 0x276c0)
static ConVar g_cl_lightquery_debug("cl_lightquery_debug", "0", 0x4000);
// src: str "cl_phys_stop_at_collision" (dyninit rva 0x27880)
static ConVar g_cl_phys_stop_at_collision("cl_phys_stop_at_collision", "", 0x4000);
// src: str "snd_sos_opvar_debug" (dyninit rva 0x28570)
static ConVar g_snd_sos_opvar_debug("snd_sos_opvar_debug", "0", 0x4000);
// src: str "cl_disable_ragdolls" (dyninit rva 0x2fad0)
static ConVar g_cl_disable_ragdolls("cl_disable_ragdolls", "0", 0x4000);
// src: str "default_fov" (dyninit rva 0x35970)
static ConVar g_default_fov("default_fov", "60", 0x4000);
// src: str "dac_spoof_player_slot" (dyninit rva 0x35e20)
static ConVar g_dac_spoof_player_slot("dac_spoof_player_slot", "0", 0x4000);
// src: str "cl_ent_showonlyattachment" (dyninit rva 0x39a20)
static ConVar g_cl_ent_showonlyattachment("cl_ent_showonlyattachment", "", 0x4000);
// src: str "rpg_particle_camera_cull_distance" (dyninit rva 0x39f70)
static ConVar g_rpg_particle_camera_cull_distance("rpg_particle_camera_cull_distance", "3200", 0x4000);
// src: str "rpg_particle_off_camera_simrate" (dyninit rva 0x39fb0)
static ConVar g_rpg_particle_off_camera_simrate("rpg_particle_off_camera_simrate", ".3333", 0x4000);
// src: str "cl_display_game_events" (dyninit rva 0x3a9b0)
static ConVar g_cl_display_game_events("cl_display_game_events", "0", 0x4000);
// src: str "r_dota_tools_full_renderer" (dyninit rva 0x3c5d0)
static ConVar g_r_dota_tools_full_renderer("r_dota_tools_full_renderer", "1", 0x4000);
// src: str "r_dota_clouds" (dyninit rva 0x3c690)
static ConVar g_r_dota_clouds("r_dota_clouds", "1", 0x4000);
// src: str "r_dota_draw_world_texture_blend" (dyninit rva 0x3c6d0)
static ConVar g_r_dota_draw_world_texture_blend("r_dota_draw_world_texture_blend", "2", 0x4000);
// src: str "r_dota_water_reflection" (dyninit rva 0x3c710)
static ConVar g_r_dota_water_reflection("r_dota_water_reflection", "1", 0x4000);
// src: str "r_dota_water_refraction" (dyninit rva 0x3c750)
static ConVar g_r_dota_water_refraction("r_dota_water_refraction", "1", 0x4000);
// src: str "r_dota_framebuffer_refraction" (dyninit rva 0x3c790)
static ConVar g_r_dota_framebuffer_refraction("r_dota_framebuffer_refraction", "1", 0x4000);
// src: str "r_dota_white_skybox" (dyninit rva 0x3c7d0)
static ConVar g_r_dota_white_skybox("r_dota_white_skybox", "0", 0x4000);
// src: str "r_dota_debug_reflection_rects" (dyninit rva 0x3c810)
static ConVar g_r_dota_debug_reflection_rects("r_dota_debug_reflection_rects", "0", 0x4000);
// src: str "r_dota_unseen_fow" (dyninit rva 0x3c850)
static ConVar g_r_dota_unseen_fow("r_dota_unseen_fow", "1", 0x4000);
// src: str "r_allow_refracted_particles" (dyninit rva 0x3ce80)
static ConVar g_r_allow_refracted_particles("r_allow_refracted_particles", "1", 0x4000);
// src: str "r_allow_all_objects_to_refract" (dyninit rva 0x3cec0)
static ConVar g_r_allow_all_objects_to_refract("r_allow_all_objects_to_refract", "0", 0x4000);
// src: str "r_dota_shadows" (dyninit rva 0x3d220)
static ConVar g_r_dota_shadows("r_dota_shadows", "1", 0x4000);
// src: str "r_dota_shadows_debug" (dyninit rva 0x3d260)
static ConVar g_r_dota_shadows_debug("r_dota_shadows_debug", "0", 0x4000);
// src: str "r_dota_draw_overlays" (dyninit rva 0x3d2e0)
static ConVar g_r_dota_draw_overlays("r_dota_draw_overlays", "1", 0x4000);
// src: str "r_dota_draw_water" (dyninit rva 0x3d320)
static ConVar g_r_dota_draw_water("r_dota_draw_water", "1", 0x4000);
// src: str "r_dota_reflection_min_far_plane" (dyninit rva 0x3d360)
static ConVar g_r_dota_reflection_min_far_plane("r_dota_reflection_min_far_plane", "5000.0", 0x4000);
// src: str "r_dota_depthbias" (dyninit rva 0x3d4a0)
static ConVar g_r_dota_depthbias("r_dota_depthbias", "0.001", 0x4000);
// src: str "r_dota_slopescaledepthbias" (dyninit rva 0x3d4e0)
static ConVar g_r_dota_slopescaledepthbias("r_dota_slopescaledepthbias", "4.5", 0x4000);
// src: str "r_dota_ultra_slopescaledepthbias" (dyninit rva 0x3d520)
static ConVar g_r_dota_ultra_slopescaledepthbias("r_dota_ultra_slopescaledepthbias", "4.5", 0x4000);
// src: str "cl_ent_showonlyhitbox" (dyninit rva 0x3df70)
static ConVar g_cl_ent_showonlyhitbox("cl_ent_showonlyhitbox", "-1", 0x4000);
// src: str "r_drawrenderboxes" (dyninit rva 0x40570)
static ConVar g_r_drawrenderboxes("r_drawrenderboxes", "0", 0x4000);
// src: str "cl_eye_occlusion_debug" (dyninit rva 0x40e40)
static ConVar g_cl_eye_occlusion_debug("cl_eye_occlusion_debug", "0", 0x4000);
// src: str "cl_debug_flex_shader_constants" (dyninit rva 0x40e80)
static ConVar g_cl_debug_flex_shader_constants("cl_debug_flex_shader_constants", "0", 0x4000);
// src: str "vr_lesson_highlight_override_enabled" (dyninit rva 0x41330)
static ConVar g_vr_lesson_highlight_override_enabled("vr_lesson_highlight_override_enabled", "0", 0x4000);
// src: str "vr_lesson_highlight_override_pos_x" (dyninit rva 0x41370)
static ConVar g_vr_lesson_highlight_override_pos_x("vr_lesson_highlight_override_pos_x", "0", 0x4000);
// src: str "vr_lesson_highlight_override_pos_y" (dyninit rva 0x413b0)
static ConVar g_vr_lesson_highlight_override_pos_y("vr_lesson_highlight_override_pos_y", "0", 0x4000);
// src: str "vr_lesson_highlight_override_pos_z" (dyninit rva 0x413f0)
static ConVar g_vr_lesson_highlight_override_pos_z("vr_lesson_highlight_override_pos_z", "0", 0x4000);
// src: str "g_debug_ragdoll_visualize" (dyninit rva 0x42360)
static ConVar g_g_debug_ragdoll_visualize("g_debug_ragdoll_visualize", "0", 0x4000);
// src: str "hlvr_combine_barrier_cell_spacing" (dyninit rva 0x43100)
static ConVar g_hlvr_combine_barrier_cell_spacing("hlvr_combine_barrier_cell_spacing", "6", 0x4000);
// src: str "mat_fullbright" (dyninit rva 0x44d60)
static ConVar g_mat_fullbright("mat_fullbright", "0", 0x4000);
// src: str "r_drawropes" (dyninit rva 0x44da0)
static ConVar g_r_drawropes("r_drawropes", "1", 0x4000);
// src: str "r_drawsprites" (dyninit rva 0x45930)
static ConVar g_r_drawsprites("r_drawsprites", "1", 0x4000);
// src: str "mat_stub" (dyninit rva 0x471e0)
static ConVar g_mat_stub("mat_stub", "0", 0x4000);
// src: str "cl_pitchdown" (dyninit rva 0x47800)
static ConVar g_cl_pitchdown("cl_pitchdown", "89", 0x4000);
// src: str "cl_pitchup" (dyninit rva 0x47840)
static ConVar g_cl_pitchup("cl_pitchup", "89", 0x4000);
// src: str "cl_upspeed" (dyninit rva 0x47880)
static ConVar g_cl_upspeed("cl_upspeed", "320", 0x4000);
// src: str "cl_sidespeed" (dyninit rva 0x478c0)
static ConVar g_cl_sidespeed("cl_sidespeed", "450", 0x4000);
// src: str "cl_forwardspeed" (dyninit rva 0x47900)
static ConVar g_cl_forwardspeed("cl_forwardspeed", "450", 0x4000);
// src: str "cl_backspeed" (dyninit rva 0x47940)
static ConVar g_cl_backspeed("cl_backspeed", "450", 0x4000);
// src: str "cl_stuff_keys" (dyninit rva 0x489b0)
static ConVar g_cl_stuff_keys("cl_stuff_keys", "0", 0x4000);
// src: str "r_swingflashlight" (dyninit rva 0x4c670)
static ConVar g_r_swingflashlight("r_swingflashlight", "1", 0x4000);
// src: str "r_flashlightlockposition" (dyninit rva 0x4c6b0)
static ConVar g_r_flashlightlockposition("r_flashlightlockposition", "0", 0x4000);
// src: str "r_flashlightvisualizetrace" (dyninit rva 0x4c930)
static ConVar g_r_flashlightvisualizetrace("r_flashlightvisualizetrace", "0", 0x4000);
// src: str "r_flashlightambient" (dyninit rva 0x4c970)
static ConVar g_r_flashlightambient("r_flashlightambient", "0.0", 0x4000);
// src: str "r_flashlightshadowatten" (dyninit rva 0x4c9b0)
static ConVar g_r_flashlightshadowatten("r_flashlightshadowatten", "0.35", 0x4000);
// src: str "r_flashlightladderdist" (dyninit rva 0x4c9f0)
static ConVar g_r_flashlightladderdist("r_flashlightladderdist", "40.0", 0x4000);
// src: str "r_flashlightnearoffsetscale" (dyninit rva 0x4cb30)
static ConVar g_r_flashlightnearoffsetscale("r_flashlightnearoffsetscale", "1.0", 0x4000);
// src: str "r_flashlighttracedistcutoff" (dyninit rva 0x4cb70)
static ConVar g_r_flashlighttracedistcutoff("r_flashlighttracedistcutoff", "128", 0x4000);
// src: str "r_flashlightbacktraceoffset" (dyninit rva 0x4cbb0)
static ConVar g_r_flashlightbacktraceoffset("r_flashlightbacktraceoffset", "0.4", 0x4000);
// src: str "r_flashlighttracedistwatercutoff" (dyninit rva 0x4cbf0)
static ConVar g_r_flashlighttracedistwatercutoff("r_flashlighttracedistwatercutoff", "80", 0x4000);
// src: str "r_flashlightmuzzleflashfov" (dyninit rva 0x4cc30)
static ConVar g_r_flashlightmuzzleflashfov("r_flashlightmuzzleflashfov", "120", 0x4000);
// src: str "r_drawtracers" (dyninit rva 0x4d9a0)
static ConVar g_r_drawtracers("r_drawtracers", "1", 0x4000);
// src: str "snd_occlusion_debug" (dyninit rva 0x55780)
static ConVar g_snd_occlusion_debug("snd_occlusion_debug", "0", 0x4000);
// src: str "snd_sos_show_client_xmit" (dyninit rva 0x563f0)
static ConVar g_snd_sos_show_client_xmit("snd_sos_show_client_xmit", "0", 0x4000);
// src: str "viewmodel_fov" (dyninit rva 0x57070)
static ConVar g_viewmodel_fov("viewmodel_fov", "54", 0x4000);
// src: str "cl_leveloverview" (dyninit rva 0x57160)
static ConVar g_cl_leveloverview("cl_leveloverview", "0", 0x4000);
// src: str "r_updaterefracttexture" (dyninit rva 0x579c0)
static ConVar g_r_updaterefracttexture("r_updaterefracttexture", "1", 0x4000);
// src: str "mat_showwatertextures" (dyninit rva 0x57c60)
static ConVar g_mat_showwatertextures("mat_showwatertextures", "0", 0x4000);
// src: str "mat_showframebuffertexture" (dyninit rva 0x57ce0)
static ConVar g_mat_showframebuffertexture("mat_showframebuffertexture", "0", 0x4000);
// src: str "mat_showcamerarendertarget" (dyninit rva 0x57d60)
static ConVar g_mat_showcamerarendertarget("mat_showcamerarendertarget", "0", 0x4000);
// src: str "mat_camerarendertargetoverlaysize" (dyninit rva 0x57da0)
static ConVar g_mat_camerarendertargetoverlaysize("mat_camerarendertargetoverlaysize", "128", 0x4000);
// src: str "mat_hsv" (dyninit rva 0x57de0)
static ConVar g_mat_hsv("mat_hsv", "0", 0x4000);
// src: str "mat_yuv" (dyninit rva 0x57e20)
static ConVar g_mat_yuv("mat_yuv", "0", 0x4000);
// src: str "mat_wireframe" (dyninit rva 0x57f20)
static ConVar g_mat_wireframe("mat_wireframe", "0", 0x4000);
// src: str "mat_bloomamount_rate" (dyninit rva 0x58080)
static ConVar g_mat_bloomamount_rate("mat_bloomamount_rate", "0.05f", 0x4000);
// src: str "mat_hdr_uncapexposure" (dyninit rva 0x58140)
static ConVar g_mat_hdr_uncapexposure("mat_hdr_uncapexposure", "0", 0x4000);
// src: str "mat_force_bloom" (dyninit rva 0x58180)
static ConVar g_mat_force_bloom("mat_force_bloom", "0", 0x4000);
// src: str "mat_debug_bloom" (dyninit rva 0x58200)
static ConVar g_mat_debug_bloom("mat_debug_bloom", "0", 0x4000);
// src: str "mat_accelerate_adjust_exposure_down" (dyninit rva 0x58280)
static ConVar g_mat_accelerate_adjust_exposure_down("mat_accelerate_adjust_exposure_down", "3.0", 0x4000);
// src: str "mat_exposure_center_region_x" (dyninit rva 0x58340)
static ConVar g_mat_exposure_center_region_x("mat_exposure_center_region_x", "0.9", 0x4000);
// src: str "mat_exposure_center_region_y" (dyninit rva 0x58380)
static ConVar g_mat_exposure_center_region_y("mat_exposure_center_region_y", "0.85", 0x4000);
// src: str "fog_start" (dyninit rva 0x58b90)
static ConVar g_fog_start("fog_start", "-1", 0x4000);
// src: str "fog_end" (dyninit rva 0x58bd0)
static ConVar g_fog_end("fog_end", "-1", 0x4000);
// src: str "fog_color" (dyninit rva 0x58c10)
static ConVar g_fog_color("fog_color", "-1 -1 -1", 0x4000);
// src: str "fog_startskybox" (dyninit rva 0x58c90)
static ConVar g_fog_startskybox("fog_startskybox", "-1", 0x4000);
// src: str "fog_endskybox" (dyninit rva 0x58cd0)
static ConVar g_fog_endskybox("fog_endskybox", "-1", 0x4000);
// src: str "fog_maxdensityskybox" (dyninit rva 0x58d10)
static ConVar g_fog_maxdensityskybox("fog_maxdensityskybox", "-1", 0x4000);
// src: str "fog_colorskybox" (dyninit rva 0x58d50)
static ConVar g_fog_colorskybox("fog_colorskybox", "-1 -1 -1", 0x4000);
// src: str "fog_enableskybox" (dyninit rva 0x58d90)
static ConVar g_fog_enableskybox("fog_enableskybox", "1", 0x4000);
// src: str "fog_maxdensity" (dyninit rva 0x58dd0)
static ConVar g_fog_maxdensity("fog_maxdensity", "-1", 0x4000);
// src: str "fog_hdrcolorscale" (dyninit rva 0x58e10)
static ConVar g_fog_hdrcolorscale("fog_hdrcolorscale", "-1", 0x4000);
// src: str "fog_hdrcolorscaleskybox" (dyninit rva 0x58e50)
static ConVar g_fog_hdrcolorscaleskybox("fog_hdrcolorscaleskybox", "-1", 0x4000);
// src: str "r_debugcheapwater" (dyninit rva 0x58e90)
static ConVar g_r_debugcheapwater("r_debugcheapwater", "0", 0x4000);
// src: str "mat_drawwater" (dyninit rva 0x58fd0)
static ConVar g_mat_drawwater("mat_drawwater", "1", 0x4000);
// src: str "r_eyewaterepsilon" (dyninit rva 0x59090)
static ConVar g_r_eyewaterepsilon("r_eyewaterepsilon", "7.0f", 0x4000);
// src: str "cl_jiggle_bone_invert" (dyninit rva 0x5a960)
static ConVar g_cl_jiggle_bone_invert("cl_jiggle_bone_invert", "0", 0x4000);
// src: str "dota_debug_global_light" (dyninit rva 0x62320)
static ConVar g_dota_debug_global_light("dota_debug_global_light", "0", 0x4000);
// src: str "dota_tod_transition_speed" (dyninit rva 0x62640)
static ConVar g_dota_tod_transition_speed("dota_tod_transition_speed", "1.0", 0x4000);
// src: str "dota_tod_slow_transition_speed" (dyninit rva 0x62680)
static ConVar g_dota_tod_slow_transition_speed("dota_tod_slow_transition_speed", "0.2", 0x4000);
// src: str "dota_height_fog_scale" (dyninit rva 0x626c0)
static ConVar g_dota_height_fog_scale("dota_height_fog_scale", "1.0", 0x4000);
