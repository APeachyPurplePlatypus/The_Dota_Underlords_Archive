// Per-instance registration objects of module client.dll (convar_help): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>,
// DAT_<rva> are data objects whose contents are not recovered.

#include "source2/concommand_base.h"

// src: str "cl_panel_freeze_time_after_press" (dyninit rva 0x17e0)
static ConVar g_cl_panel_freeze_time_after_press("cl_panel_freeze_time_after_press", "0.5", 0x0, "time to freeze mouse/pointer motion after a mouse button press");
// src: str "dac_client_solo_mm_keep_alive_check_s" (dyninit rva 0xa120)
static ConVar g_dac_client_solo_mm_keep_alive_check_s("dac_client_solo_mm_keep_alive_check_s", "45", 0x0, "Number of seconds between checking to make sure that the client is still in MM");
// src: str "friend_menu_group_party_members" (dyninit rva 0xcab0)
static ConVar g_friend_menu_group_party_members("friend_menu_group_party_members", "1", 0x0, "Controls whether or not the friend list has grouping for party members or not");
// src: str "dac_force_mobile_ui" (dyninit rva 0x13f00)
static ConVar g_dac_force_mobile_ui("dac_force_mobile_ui", "0", 0x0, "simulate mobile UI");
// src: str "cl_pred_error_verbose" (dyninit rva 0x2dfe0)
static ConVar g_cl_pred_error_verbose("cl_pred_error_verbose", "0", 0x0, "Show more field info when spewing prediction errors.");
// src: str "r_deferred_simple_light" (dyninit rva 0x2eb50)
static ConVar g_r_deferred_simple_light("r_deferred_simple_light", "1", 0x0, "0=off, 1=on, 2=debug visualization");
// src: str "cl_burninggibs" (dyninit rva 0x2f4a0)
static ConVar g_cl_burninggibs("cl_burninggibs", "0", 0x0, "A burning player that gibs has burning gibs.");
// src: str "voice_vox_current_peak" (dyninit rva 0x34c90)
static ConVar g_voice_vox_current_peak("voice_vox_current_peak", "0", 0x0, "Current peak value (out of 64k) of the incoming voice stream");
// src: str "dac_debug_particle_attachment_lookups" (dyninit rva 0x38d60)
static ConVar g_dac_debug_particle_attachment_lookups("dac_debug_particle_attachment_lookups", "0", 0x0, "Turn this on to see all the particle attachment points we tried to look up on the client.");
// src: str "cl_screenmessage_notifytime" (dyninit rva 0x399e0)
static ConVar g_cl_screenmessage_notifytime("cl_screenmessage_notifytime", "8", 0x0, "How long to display screen message text");
// src: str "cl_net_showevents" (dyninit rva 0x3a930)
static ConVar g_cl_net_showevents("cl_net_showevents", "0", 0x0, "Dump game events to console (1=client only, 2=all).");
// src: str "cl_net_showeventlisteners" (dyninit rva 0x3a970)
static ConVar g_cl_net_showeventlisteners("cl_net_showeventlisteners", "0", 0x0, "Show listening addition/removals");
// src: str "r_depth_of_field" (dyninit rva 0x3ca60)
static ConVar g_r_depth_of_field("r_depth_of_field", "1", 0x0, "0 = off, 1 = Infinity Ward GPU Gems 3 ch 28, 2 = Gustafsson 2018 Reference, 3 = Gustafsson 2018 Precomputed Coc, 4 = Gustafsson 2018 Precomputed Coc and Depth");
// src: str "mp_usehwmmodels" (dyninit rva 0x3f660)
static ConVar g_mp_usehwmmodels("mp_usehwmmodels", "0", 0x0, "Enable the use of the hw morph models. (-1 = never, 1 = always, 0 = based upon GPU)");
// src: str "cl_debug_player_use" (dyninit rva 0x3f760)
static ConVar g_cl_debug_player_use("cl_debug_player_use", "0", 0x0, "Visualizes +use logic for the given range. Green cross=trace success, Red cross=trace too far, Green box=radius success");
// src: str "cl_interp_threadmodeticks" (dyninit rva 0x40340)
static ConVar g_cl_interp_threadmodeticks("cl_interp_threadmodeticks", "0", 0x0, "Additional interpolation ticks to use when interpolating with threaded engine mode set.");
// src: str "cl_update_spatial_entities_before_latchwork" (dyninit rva 0x40380)
static ConVar g_cl_update_spatial_entities_before_latchwork("cl_update_spatial_entities_before_latchwork", "1", 0x0, "Update spatial partition entities before we do latch work. Overcomes a potential deadlock in IK, but convared so we can test perf implications.");
// src: str "cl_interp_npcs" (dyninit rva 0x40480)
static ConVar g_cl_interp_npcs("cl_interp_npcs", "0.0", 0x0, "Interpolate NPC positions starting this many seconds in past (or cl_interp, if greater)");
// src: str "cl_interp_animationvars" (dyninit rva 0x40810)
static ConVar g_cl_interp_animationvars("cl_interp_animationvars", "1", 0x0, "Interpolate LATCH_ANIMATION_BIT vars if interpolation interval is greater than simulation interval");
// src: str "cl_interp_simulationvars" (dyninit rva 0x40850)
static ConVar g_cl_interp_simulationvars("cl_interp_simulationvars", "1", 0x0, "Interpolate LATCH_SIMULATION_BIT vars if interpolation interval is greater than animation interval");
// src: str "phonemedelay" (dyninit rva 0x40c80)
static ConVar g_phonemedelay("phonemedelay", "0", 0x0, "Phoneme delay to account for sound system latency.");
// src: str "phonemefilter" (dyninit rva 0x40cc0)
static ConVar g_phonemefilter("phonemefilter", "0.08", 0x0, "Time duration of box filter to pass over phonemes.");
// src: str "flex_rules" (dyninit rva 0x40d00)
static ConVar g_flex_rules("flex_rules", "1", 0x0, "Allow flex animation rules to run.");
// src: str "blink_duration" (dyninit rva 0x40d40)
static ConVar g_blink_duration("blink_duration", "0.5", 0x0, "How many seconds an eye blink will last.");
// src: str "flex_smooth" (dyninit rva 0x40d80)
static ConVar g_flex_smooth("flex_smooth", "1", 0x0, "Applies smoothing/decay curve to flex animation controller changes.");
// src: str "phonemesnap" (dyninit rva 0x41200)
static ConVar g_phonemesnap("phonemesnap", "2", 0x0, "Lod at level at which visemes stops always considering two phonemes, regardless of duration.");
// src: str "cl_customsounds" (dyninit rva 0x41430)
static ConVar g_cl_customsounds("cl_customsounds", "0", 0x0, "Enable customized player sound playback");
// src: str "spec_track" (dyninit rva 0x41470)
static ConVar g_spec_track("spec_track", "0", 0x0, "Tracks an entity in spec mode");
// src: str "cl_smooth" (dyninit rva 0x415e0)
static ConVar g_cl_smooth("cl_smooth", "1", 0x0, "Smooth view/eye origin after prediction errors");
// src: str "mat_colcorrection_disableentities" (dyninit rva 0x42420)
static ConVar g_mat_colcorrection_disableentities("mat_colcorrection_disableentities", "0", 0x0, "Disable map color-correction entities");
// src: str "gameinstructor_start_sound_cooldown" (dyninit rva 0x43690)
static ConVar g_gameinstructor_start_sound_cooldown("gameinstructor_start_sound_cooldown", "4.0", 0x0, "Number of seconds forced between similar lesson start sounds.");
// src: str "rope_collide" (dyninit rva 0x44ba0)
static ConVar g_rope_collide("rope_collide", "1", 0x0, "Collide rope with the world");
// src: str "rope_smooth" (dyninit rva 0x44be0)
static ConVar g_rope_smooth("rope_smooth", "1", 0x0, "Do an antialiasing effect on ropes");
// src: str "rope_smooth_enlarge" (dyninit rva 0x44c20)
static ConVar g_rope_smooth_enlarge("rope_smooth_enlarge", "1.4", 0x0, "How much to enlarge ropes in screen space for antialiasing effect");
// src: str "rope_smooth_minwidth" (dyninit rva 0x44c60)
static ConVar g_rope_smooth_minwidth("rope_smooth_minwidth", "0.3", 0x0, "When using smoothing, this is the min screenspace width it lets a rope shrink to");
// src: str "rope_smooth_minalpha" (dyninit rva 0x44ca0)
static ConVar g_rope_smooth_minalpha("rope_smooth_minalpha", "0.2", 0x0, "Alpha for rope antialiasing effect");
// src: str "rope_smooth_maxalpha" (dyninit rva 0x44d20)
static ConVar g_rope_smooth_maxalpha("rope_smooth_maxalpha", "0.5", 0x0, "Alpha for rope antialiasing effect");
// src: str "rope_wind_dist" (dyninit rva 0x44e20)
static ConVar g_rope_wind_dist("rope_wind_dist", "1000", 0x0, "Don't use CPU applying small wind gusts to ropes when they're past this distance.");
// src: str "rope_averagelight" (dyninit rva 0x44e60)
static ConVar g_rope_averagelight("rope_averagelight", "1", 0x0, "Makes ropes use average of cubemap lighting instead of max intensity.");
// src: str "cl_sceneentity_debug" (dyninit rva 0x45150)
static ConVar g_cl_sceneentity_debug("cl_sceneentity_debug", "0", 0x0, "Display all thinking scene entities and its data.");
// src: str "mp_usehwmvcds" (dyninit rva 0x45220)
static ConVar g_mp_usehwmvcds("mp_usehwmvcds", "0", 0x0, "Enable the use of the hw morph vcd(s). (-1 = never, 1 = always, 0 = based upon GPU)");
// src: str "scene_vcdautosave" (dyninit rva 0x45260)
static ConVar g_scene_vcdautosave("scene_vcdautosave", "0", 0x0, "Create a savegame before VCD playback");
// src: str "freecamera_fog_start" (dyninit rva 0x46140)
static ConVar g_freecamera_fog_start("freecamera_fog_start", "1800", 0x0, "Fog start for Free Camera.");
// src: str "freecamera_fog_end" (dyninit rva 0x46180)
static ConVar g_freecamera_fog_end("freecamera_fog_end", "2500", 0x0, "Fog end for Free Camera.");
// src: str "freecamera_zfar" (dyninit rva 0x461c0)
static ConVar g_freecamera_zfar("freecamera_zfar", "4500", 0x0, "Fog start for Free Camera.");
// src: str "freecamera_rotation_mulitplier" (dyninit rva 0x46200)
static ConVar g_freecamera_rotation_mulitplier("freecamera_rotation_mulitplier", "10", 0x0, "Tweak this parameter to adjust Free Camera mouse rotation.");
// src: str "freecamera_max_speed" (dyninit rva 0x46240)
static ConVar g_freecamera_max_speed("freecamera_max_speed", "500", 0x0, "Tweak this parameter to adjust Free Camera movement max speed.");
// src: str "freecamera_accel" (dyninit rva 0x46280)
static ConVar g_freecamera_accel("freecamera_accel", "5", 0x0, "Tweak this parameter to adjust Free Camera movement acceleration.");
// src: str "cl_spectator_interp_ratio" (dyninit rva 0x467e0)
static ConVar g_cl_spectator_interp_ratio("cl_spectator_interp_ratio", "2.0", 0x0, "When connected to hltv or playing a demo, adjust the interp time by this ratio.");
// src: str "showparticlecounts" (dyninit rva 0x46940)
static ConVar g_showparticlecounts("showparticlecounts", "0", 0x0, "Display number of particles drawn per frame");
// src: str "stats_highlight_interval" (dyninit rva 0x46a00)
static ConVar g_stats_highlight_interval("stats_highlight_interval", "10", 0x0, "Interval between hightlight screens in the transition stats panel");
// src: str "versus_stats_highlight_interval" (dyninit rva 0x46a40)
static ConVar g_versus_stats_highlight_interval("versus_stats_highlight_interval", "5", 0x0, "Interval between hightlight screens in the transition stats panel for versus mode");
// src: str "cl_ShowBoneSetupEnts" (dyninit rva 0x46bb0)
static ConVar g_cl_ShowBoneSetupEnts("cl_ShowBoneSetupEnts", "0", 0x0, "Show which entities are having their bones setup each frame.");
// src: str "dota_stencil_glows" (dyninit rva 0x46ea0)
static ConVar g_dota_stencil_glows("dota_stencil_glows", "1", 0x0, "Enable stencil of glows.");
// src: str "cpu_level" (dyninit rva 0x46f10)
static ConVar g_cpu_level("cpu_level", "2", 0x0, "CPU Level - Default: High");
// src: str "gpu_level" (dyninit rva 0x46f50)
static ConVar g_gpu_level("gpu_level", "3", 0x0, "GPU Level - Default: High");
// src: str "mem_level" (dyninit rva 0x46f90)
static ConVar g_mem_level("mem_level", "2", 0x0, "Memory Level - Default: High");
// src: str "gpu_mem_level" (dyninit rva 0x46fd0)
static ConVar g_gpu_mem_level("gpu_mem_level", "2", 0x0, "Memory Level - Default: High");
// src: str "cl_dormant_spew" (dyninit rva 0x47080)
static ConVar g_cl_dormant_spew("cl_dormant_spew", "0", 0x0, "Spew state on when client entities become dormant or active.");
// src: str "cl_showtextmsg" (dyninit rva 0x47160)
static ConVar g_cl_showtextmsg("cl_showtextmsg", "1", 0x0, "Enable/disable text messages printing on the screen.");
// src: str "thirdperson_platformer" (dyninit rva 0x47a50)
static ConVar g_thirdperson_platformer("thirdperson_platformer", "0", 0x0, "Player will aim in the direction they are moving.");
// src: str "thirdperson_screenspace" (dyninit rva 0x47a90)
static ConVar g_thirdperson_screenspace("thirdperson_screenspace", "0", 0x0, "Movement will be relative to the camera, eg: left means screen-left");
// src: str "cl_lagcomp_errorcheck" (dyninit rva 0x47b10)
static ConVar g_cl_lagcomp_errorcheck("cl_lagcomp_errorcheck", "0", 0x0, "Player index of other player to check for position errors.");
// src: str "joy_autosprint" (dyninit rva 0x4ab20)
static ConVar g_joy_autosprint("joy_autosprint", "0", 0x0, "Automatically sprint when moving with an analog joystick");
// src: str "joy_xcontroller_cfg_loaded" (dyninit rva 0x4ac30)
static ConVar g_joy_xcontroller_cfg_loaded("joy_xcontroller_cfg_loaded", "0", 0x0, "If 0, the 360controller.cfg file will be executed on startup & option changes.");
// src: str "r_propsmaxdist" (dyninit rva 0x51700)
static ConVar g_r_propsmaxdist("r_propsmaxdist", "1200", 0x0, "Maximum visible distance");
// src: str "cl_showerror" (dyninit rva 0x529c0)
static ConVar g_cl_showerror("cl_showerror", "0", 0x0, "Show prediction errors, 2 for above plus detailed field deltas.");
// src: str "cl_pred_optimize" (dyninit rva 0x52a80)
static ConVar g_cl_pred_optimize("cl_pred_optimize", "2", 0x0, "Optimize for not copying data if didn't receive a network update (1), and also for not repredicting if there were no errors (2).");
// src: str "net_showusercmd" (dyninit rva 0x56ff0)
static ConVar g_net_showusercmd("net_showusercmd", "0", 0x0, "Show user command encoding");
// src: str "zoom_sensitivity_ratio" (dyninit rva 0x57030)
static ConVar g_zoom_sensitivity_ratio("zoom_sensitivity_ratio", "1.0", 0x0, "Additional mouse sensitivity scale factor applied when FOV is zoomed in.");
// src: str "cl_demoviewoverride" (dyninit rva 0x57360)
static ConVar g_cl_demoviewoverride("cl_demoviewoverride", "0", 0x0, "Override view during demo playback");
// src: str "cl_demo_view_offset_left" (dyninit rva 0x573a0)
static ConVar g_cl_demo_view_offset_left("cl_demo_view_offset_left", "0", 0x0, "View offset during demo playback (+/- 1.25 is a good default for human average left/right eye offset)");
// src: str "cl_demo_steadycam_enable" (dyninit rva 0x57620)
static ConVar g_cl_demo_steadycam_enable("cl_demo_steadycam_enable", "0", 0x0, "Stabilize camera orientation/position during demo playback.  1 == remove roll, 2 == steadycam");
// src: str "cl_demo_steadycam_radius" (dyninit rva 0x57660)
static ConVar g_cl_demo_steadycam_radius("cl_demo_steadycam_radius", "16", 0x0, "if camera moves this much from last anchor update anchor");
// src: str "cl_demo_steadycam_deflection" (dyninit rva 0x576a0)
static ConVar g_cl_demo_steadycam_deflection("cl_demo_steadycam_deflection", "5", 0x0, "if camera orientation changes this much update orientation");
// src: str "cl_demo_steadycam_blendframes" (dyninit rva 0x576e0)
static ConVar g_cl_demo_steadycam_blendframes("cl_demo_steadycam_blendframes", "5", 0x0, "blend over this many frames");
// src: str "shake_show" (dyninit rva 0x578c0)
static ConVar g_shake_show("shake_show", "0", 0x0, "Displays a list of the active screen shakes.");
// src: str "mat_drawTexture" (dyninit rva 0x57ea0)
static ConVar g_mat_drawTexture("mat_drawTexture", "", 0x0, "Enable debug view texture");
// src: str "mat_drawTextureScale" (dyninit rva 0x57ee0)
static ConVar g_mat_drawTextureScale("mat_drawTextureScale", "1.0", 0x0, "Debug view texture scale");
// src: str "mat_debug_postprocessing_effects" (dyninit rva 0x580c0)
static ConVar g_mat_debug_postprocessing_effects("mat_debug_postprocessing_effects", "0", 0x0, "0 = off, 1 = show post-processing passes in quadrants of the screen, 2 = only apply post-processing to the centre of the screen");
// src: str "r_WaterDrawRefraction" (dyninit rva 0x58f10)
static ConVar g_r_WaterDrawRefraction("r_WaterDrawRefraction", "1", 0x0, "Enable water refraction");
// src: str "r_WaterDrawReflection" (dyninit rva 0x58f50)
static ConVar g_r_WaterDrawReflection("r_WaterDrawReflection", "1", 0x0, "Enable water reflection");
// src: str "r_ForceWaterLeaf" (dyninit rva 0x58f90)
static ConVar g_r_ForceWaterLeaf("r_ForceWaterLeaf", "1", 0x0, "Enable for optimization to water - considers view in leaf under water for purposes of culling");
// src: str "voice_head_icon_size" (dyninit rva 0x592a0)
static ConVar g_voice_head_icon_size("voice_head_icon_size", "6", 0x0, "Size of voice icon over player heads in inches");
// src: str "voice_head_icon_height" (dyninit rva 0x592e0)
static ConVar g_voice_head_icon_height("voice_head_icon_height", "20", 0x0, "Voice icons are this many inches over player eye positions");
// src: str "voice_local_icon" (dyninit rva 0x59320)
static ConVar g_voice_local_icon("voice_local_icon", "0", 0x0, "Draw local player's voice icon");
// src: str "voice_all_icons" (dyninit rva 0x59360)
static ConVar g_voice_all_icons("voice_all_icons", "0", 0x0, "Draw all players' voice icons");
// src: str "cc_captiontrace" (dyninit rva 0x59d60)
static ConVar g_cc_captiontrace("cc_captiontrace", "1", 0x0, "Show missing closecaptions (0 = no, 1 = devconsole, 2 = show in hud)");
// src: str "cc_vr_debug" (dyninit rva 0x59e60)
static ConVar g_cc_vr_debug("cc_vr_debug", "0", 0x0, "Debug visualization of VR closed caption placement");
// src: str "cc_vr_depth_test" (dyninit rva 0x59ea0)
static ConVar g_cc_vr_depth_test("cc_vr_depth_test", "0", 0x0, "Have closed caption Panorama panel perform depth testing against the scene");
// src: str "cc_vr_forward_offset" (dyninit rva 0x59ee0)
static ConVar g_cc_vr_forward_offset("cc_vr_forward_offset", "30.0f", 0x0, "Subtitle offset distance (forward, in front of player)");
// src: str "cc_vr_vertical_offset" (dyninit rva 0x59f20)
static ConVar g_cc_vr_vertical_offset("cc_vr_vertical_offset", "-6.0f", 0x0, "Subtitle vertical offset distance (positive is up)");
// src: str "cc_vr_epsilon" (dyninit rva 0x59f60)
static ConVar g_cc_vr_epsilon("cc_vr_epsilon", "4.0f", 0x0, "Epsilon to trigger movement of VR subtitle panel in world space");
// src: str "cc_vr_caption_catchup_interval" (dyninit rva 0x59fa0)
static ConVar g_cc_vr_caption_catchup_interval("cc_vr_caption_catchup_interval", "0.3", 0x0, "Duration it takes for attached caption to ideal point");
// src: str "cc_vr_caption_movement_speed" (dyninit rva 0x59fe0)
static ConVar g_cc_vr_caption_movement_speed("cc_vr_caption_movement_speed", "30", 0x0, "Caption movement speed (units per second)");
// src: str "cc_vr_panel_width" (dyninit rva 0x5a020)
static ConVar g_cc_vr_panel_width("cc_vr_panel_width", "20", 0x0, "Width of closed caption Panorama panel");
// src: str "cc_vr_panel_height" (dyninit rva 0x5a060)
static ConVar g_cc_vr_panel_height("cc_vr_panel_height", "22", 0x0, "Height of closed caption Panorama panel");
// src: str "cc_minvisibleitems" (dyninit rva 0x5a2b0)
static ConVar g_cc_minvisibleitems("cc_minvisibleitems", "1", 0x0, "Minimum number of caption items to show.");
// src: str "cc_sentencecaptionnorepeat" (dyninit rva 0x5a2f0)
static ConVar g_cc_sentencecaptionnorepeat("cc_sentencecaptionnorepeat", "4", 0x0, "How often a sentence can repeat.");
// src: str "cl_jiggle_bone_sanity" (dyninit rva 0x5a9a0)
static ConVar g_cl_jiggle_bone_sanity("cl_jiggle_bone_sanity", "1", 0x0, "Prevent jiggle bones from pointing directly away from their target in case of numerical instability.");
// src: str "r_RainParticleDensity" (dyninit rva 0x5a9f0)
static ConVar g_r_RainParticleDensity("r_RainParticleDensity", "1", 0x0, "Density of Particle Rain 0-1");
// src: str "r_RainAllowInSplitScreen" (dyninit rva 0x5aa30)
static ConVar g_r_RainAllowInSplitScreen("r_RainAllowInSplitScreen", "0", 0x0, "Allows rain in splitscreen");
// src: str "fx_glass_velocity_cap" (dyninit rva 0x5c720)
static ConVar g_fx_glass_velocity_cap("fx_glass_velocity_cap", "0", 0x0, "Maximum downwards speed of shattered glass particles");
// src: str "entity_log_load_unserialize" (dyninit rva 0x632f0)
static ConVar g_entity_log_load_unserialize("entity_log_load_unserialize", "0", 0x0, "Output unserialization of entities on map load. 0 - off, 1 - client/server, 2 - server, 3 - client");
