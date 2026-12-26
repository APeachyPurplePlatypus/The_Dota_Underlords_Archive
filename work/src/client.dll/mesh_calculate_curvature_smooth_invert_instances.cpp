// Per-instance registration objects of module client.dll (convar_help): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>,
// DAT_<rva> are data objects whose contents are not recovered.

#include "source2/concommand_base.h"

// src: str "cl_ent_show_contexts" (dyninit rva 0x21470)
static ConVar g_cl_ent_show_contexts("cl_ent_show_contexts", "0", 0x4000, "Show entity contexts in ent_text display");
// src: str "cl_ent_show_cloth" (dyninit rva 0x214b0)
static ConVar g_cl_ent_show_cloth("cl_ent_show_cloth", "1", 0x4000, "Show cloth debug info in ent_text display");
// src: str "cl_phys_enabled" (dyninit rva 0x27840)
static ConVar g_cl_phys_enabled("cl_phys_enabled", "1", 0x4000, "Enable all physics simulation");
// src: str "cl_phys_sleep_enable" (dyninit rva 0x278c0)
static ConVar g_cl_phys_sleep_enable("cl_phys_sleep_enable", "1", 0x4000, "Enable sleeping for dynamic physics bodies.");
// src: str "cl_phys_debug_callback_entities" (dyninit rva 0x27d30)
static ConVar g_cl_phys_debug_callback_entities("cl_phys_debug_callback_entities", "0", 0x4000, "Print all entities that get touch callbacks. Each entity is printed only once.");
// src: str "pwatchent" (dyninit rva 0x2e020)
static ConVar g_pwatchent("pwatchent", "-1", 0x4000, "Entity to watch for prediction system changes.");
// src: str "pwatchvar" (dyninit rva 0x2e060)
static ConVar g_pwatchvar("pwatchvar", "", 0x4000, "Entity variable to watch in prediction system for changes.");
// src: str "glow_outline_effect_enable" (dyninit rva 0x2f310)
static ConVar g_glow_outline_effect_enable("glow_outline_effect_enable", "1", 0x4000, "Enable entity outline glow effects.");
// src: str "glow_outline_width" (dyninit rva 0x2f350)
static ConVar g_glow_outline_width("glow_outline_width", "6.0f", 0x4000, "Width of glow outline effect in screen space.");
// src: str "r_dota_always_reflect_refract" (dyninit rva 0x3c9e0)
static ConVar g_r_dota_always_reflect_refract("r_dota_always_reflect_refract", "0", 0x4000, "1 = force setup of refrect / refact pipelines even when using cheap water");
// src: str "fow_client_nofiltering" (dyninit rva 0x3cb20)
static ConVar g_fow_client_nofiltering("fow_client_nofiltering", "0", 0x4000, "0 = normal, 1 = off");
// src: str "fow_client_visibility" (dyninit rva 0x3cb60)
static ConVar g_fow_client_visibility("fow_client_visibility", "0", 0x4000, "0 = normal, 1 = off, 2 = never seen, 3 = seen");
// src: str "r_hero_debug_render_mode" (dyninit rva 0x3d460)
static ConVar g_r_hero_debug_render_mode("r_hero_debug_render_mode", "0", 0x4000, "Hero Debug Rendering: 0-off, 2-Grayscale full specular without normal maps, 3-Grayscale full specular with normal maps, 4-Grayscale with normal maps, 5-Desaturated, 6-Wireframe, 7-Shaded wireframe, 8-Wireframe overlay");
// src: str "r_dota_lowend_objects" (dyninit rva 0x3d660)
static ConVar g_r_dota_lowend_objects("r_dota_lowend_objects", "1", 0x4000, "0 = Force disable, 1 = use video settings, 2 = force enable");
// src: str "cl_skeleton_instance_smear_boneflags" (dyninit rva 0x3d9b0)
static ConVar g_cl_skeleton_instance_smear_boneflags("cl_skeleton_instance_smear_boneflags", "0", 0x4000, "Smear boneflags across the model.  Costs computation, but tests to make sure your bone flags are consistent.");
// src: str "cl_showanimstate" (dyninit rva 0x3eef0)
static ConVar g_cl_showanimstate("cl_showanimstate", "-1", 0x4000, "Show the (client) animation state for the specified entity (-1 for none).");
// src: str "cl_showanimstate_activities" (dyninit rva 0x3ef70)
static ConVar g_cl_showanimstate_activities("cl_showanimstate_activities", "1", 0x4000, "Show activities in the (client) animation state display.");
// src: str "snd_spew_particle_sound_names" (dyninit rva 0x403c0)
static ConVar g_snd_spew_particle_sound_names("snd_spew_particle_sound_names", "0", 0x4000, "Display the names of sounds events fired from PlaySoundFromParticleEffectName.");
// src: str "report_cliententitysim" (dyninit rva 0x40400)
static ConVar g_report_cliententitysim("report_cliententitysim", "0", 0x4000, "List all clientside simulations and time - will report and turn itself off.");
// src: str "cl_extrapolate" (dyninit rva 0x40440)
static ConVar g_cl_extrapolate("cl_extrapolate", "1", 0x4000, "Enable/disable extrapolation if interpolation history runs out.");
// src: str "cl_interp_hermite" (dyninit rva 0x40a10)
static ConVar g_cl_interp_hermite("cl_interp_hermite", "1", 0x4000, "Set to zero do disable hermite interpolation.");
// src: str "cl_extrapolate_amount" (dyninit rva 0x40a50)
static ConVar g_cl_extrapolate_amount("cl_extrapolate_amount", "0.25", 0x4000, "Set how many seconds the client will extrapolate entities for.");
// src: str "spec_freeze_distance_min" (dyninit rva 0x41740)
static ConVar g_spec_freeze_distance_min("spec_freeze_distance_min", "96", 0x4000, "Minimum random distance from the target to stop when framing them in observer freeze cam.");
// src: str "spec_freeze_distance_max" (dyninit rva 0x41780)
static ConVar g_spec_freeze_distance_max("spec_freeze_distance_max", "200", 0x4000, "Maximum random distance from the target to stop when framing them in observer freeze cam.");
// src: str "mat_colcorrection_forceentitiesclientside" (dyninit rva 0x42460)
static ConVar g_mat_colcorrection_forceentitiesclientside("mat_colcorrection_forceentitiesclientside", "0", 0x4000, "Forces color correction entities to be updated on the client");
// src: str "gameinstructor_verbose" (dyninit rva 0x43580)
static ConVar g_gameinstructor_verbose("gameinstructor_verbose", "0", 0x4000, "Set to 1 for standard debugging or 2 (in combo with gameinstructor_verbose_lesson) to show update actions.");
// src: str "gameinstructor_verbose_lesson" (dyninit rva 0x435c0)
static ConVar g_gameinstructor_verbose_lesson("gameinstructor_verbose_lesson", "", 0x4000, "Display more verbose information for lessons have this name.");
// src: str "gameinstructor_find_errors" (dyninit rva 0x43600)
static ConVar g_gameinstructor_find_errors("gameinstructor_find_errors", "0", 0x4000, "Set to 1 and the game instructor will run EVERY scripted command to uncover errors.");
// src: str "soundscape_fadetime" (dyninit rva 0x456c0)
static ConVar g_soundscape_fadetime("soundscape_fadetime", "3.0", 0x4000, "Time to crossfade sound effects between soundscapes");
// src: str "soundscape_radius_debug" (dyninit rva 0x45740)
static ConVar g_soundscape_radius_debug("soundscape_radius_debug", "0", 0x4000, "Prints current volume of radius sounds");
// src: str "report_clientthinklist" (dyninit rva 0x474d0)
static ConVar g_report_clientthinklist("report_clientthinklist", "0", 0x4000, "List all clientside entities thinking and time - will report and turn itself off.");
// src: str "cam_showangles" (dyninit rva 0x49c80)
static ConVar g_cam_showangles("cam_showangles", "0", 0x4000, "When in thirdperson, print viewangles/idealangles/cameraoffsets to the console.");
// src: str "cl_drawhud" (dyninit rva 0x4b180)
static ConVar g_cl_drawhud("cl_drawhud", "1", 0x4000, "Enable the rendering of the hud");
// src: str "bot_mimic_spec_buttons" (dyninit rva 0x4b200)
static ConVar g_bot_mimic_spec_buttons("bot_mimic_spec_buttons", "1", 0x4000, "+attack, +jump etc are used for spectator control instead of being passed on to spectated bot");
// src: str "cl_glow_brightness" (dyninit rva 0x4b300)
static ConVar g_cl_glow_brightness("cl_glow_brightness", "1", 0x4000, "Brightness of player halos");
// src: str "cl_pdump" (dyninit rva 0x52a00)
static ConVar g_cl_pdump("cl_pdump", "-1", 0x4000, "Dump info about this entity to screen.");
// src: str "cl_pclass" (dyninit rva 0x52a40)
static ConVar g_cl_pclass("cl_pclass", "", 0x4000, "Dump entity by prediction classname.");
// src: str "cl_snd_new_visualize" (dyninit rva 0x563b0)
static ConVar g_cl_snd_new_visualize("cl_snd_new_visualize", "0", 0x4000, "Displays soundevent name played at it's 3d position");
// src: str "mat_viewportupscale" (dyninit rva 0x57120)
static ConVar g_mat_viewportupscale("mat_viewportupscale", "1", 0x4000, "Scale the viewport back up");
// src: str "r_mapextents" (dyninit rva 0x571a0)
static ConVar g_r_mapextents("r_mapextents", "16384", 0x4000, "Set the max dimension for the map.  This determines the far clipping plane");
// src: str "cl_camera_follow_bone_index" (dyninit rva 0x571e0)
static ConVar g_cl_camera_follow_bone_index("cl_camera_follow_bone_index", "-2", 0x4000, "Index of the bone to follow.  -2 == disabled.  -1 == root bone.  0+ is bone index.");
// src: str "gl_clear_randomcolor" (dyninit rva 0x57260)
static ConVar g_gl_clear_randomcolor("gl_clear_randomcolor", "0", 0x4000, "Clear the back buffer to random colors every frame. Helps spot open seams in geometry.");
// src: str "gl_clear_gray" (dyninit rva 0x572a0)
static ConVar g_gl_clear_gray("gl_clear_gray", "0", 0x4000, "Clear the back buffer to gray every frame.");
// src: str "r_nearz" (dyninit rva 0x572e0)
static ConVar g_r_nearz("r_nearz", "-1", 0x4000, "Override the near clipping plane. -1 means use the default.");
// src: str "r_farz" (dyninit rva 0x57320)
static ConVar g_r_farz("r_farz", "-1", 0x4000, "Override the far clipping plane. -1 means to use the value in env_fog_controller.");
// src: str "r_depthoverlay" (dyninit rva 0x57a00)
static ConVar g_r_depthoverlay("r_depthoverlay", "0", 0x4000, "Replaces opaque objects with their grayscaled depth values. r_showz_power scales the output.");
// src: str "cl_drawmaterial" (dyninit rva 0x57c20)
static ConVar g_cl_drawmaterial("cl_drawmaterial", "", 0x4000, "Draw a particular material over the frame");
// src: str "r_drawviewmodel" (dyninit rva 0x589d0)
static ConVar g_r_drawviewmodel("r_drawviewmodel", "1", 0x4000, "Render view model");
// src: str "fog_enable" (dyninit rva 0x58c50)
static ConVar g_fog_enable("fog_enable", "1", 0x4000, "Enable fog");
// src: str "hidehud" (dyninit rva 0x59c20)
static ConVar g_hidehud("hidehud", "0", 0x4000, "bitmask: 1=weapon selection, 2=flashlight, 4=all, 8=health, 16=player dead, 32=needssuit, 64=misc, 128=chat, 256=crosshair, 512=vehicle crosshair, 1024=in vehicle");
// src: str "cl_jiggle_bone_debug" (dyninit rva 0x5a8a0)
static ConVar g_cl_jiggle_bone_debug("cl_jiggle_bone_debug", "0", 0x4000, "Display physics-based 'jiggle bone' debugging information");
// src: str "cl_jiggle_bone_debug_yaw_constraints" (dyninit rva 0x5a8e0)
static ConVar g_cl_jiggle_bone_debug_yaw_constraints("cl_jiggle_bone_debug_yaw_constraints", "0", 0x4000, "Display physics-based 'jiggle bone' debugging information");
// src: str "cl_jiggle_bone_debug_pitch_constraints" (dyninit rva 0x5a920)
static ConVar g_cl_jiggle_bone_debug_pitch_constraints("cl_jiggle_bone_debug_pitch_constraints", "0", 0x4000, "Display physics-based 'jiggle bone' debugging information");
// src: str "r_debug_precipitation" (dyninit rva 0x5aa70)
static ConVar g_r_debug_precipitation("r_debug_precipitation", "0", 0x4000, "Show precipitation volumes");
// src: str "mesh_calculate_curvature_smooth_pass_count" (dyninit rva 0x73d30)
static ConVar g_mesh_calculate_curvature_smooth_pass_count("mesh_calculate_curvature_smooth_pass_count", "3", 0x4000, "");
// src: str "mesh_calculate_curvature_smooth_weight" (dyninit rva 0x73d70)
static ConVar g_mesh_calculate_curvature_smooth_weight("mesh_calculate_curvature_smooth_weight", "1.0", 0x4000, "");
