// Per-instance registration objects of module client.dll (convar): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>.

#include "source2/concommand_base.h"

// src: str "dac_streetfight_item_count_region1" (dyninit rva 0x5310)
static ConVar g_dac_streetfight_item_count_region1("dac_streetfight_item_count_region1", "0", 0x80);
// src: str "dac_streetfight_item_count_region2" (dyninit rva 0x5350)
static ConVar g_dac_streetfight_item_count_region2("dac_streetfight_item_count_region2", "0", 0x80);
// src: str "dac_streetfight_item_count_region3" (dyninit rva 0x5390)
static ConVar g_dac_streetfight_item_count_region3("dac_streetfight_item_count_region3", "0", 0x80);
// src: str "dac_streetfight_item_count_region4" (dyninit rva 0x53d0)
static ConVar g_dac_streetfight_item_count_region4("dac_streetfight_item_count_region4", "0", 0x80);
// src: str "dac_selected_underlord_backup" (dyninit rva 0xabd0)
static ConVar g_dac_selected_underlord_backup("dac_selected_underlord_backup", "1", 0x80);
// src: str "dac_active_challenge_slot_id" (dyninit rva 0xac50)
static ConVar g_dac_active_challenge_slot_id("dac_active_challenge_slot_id", "0", 0x80);
// src: str "dac_synergies_hide_partial_during_combat" (dyninit rva 0x11060)
static ConVar g_dac_synergies_hide_partial_during_combat("dac_synergies_hide_partial_during_combat", "0", 0x80);
// src: str "enable_boneflex" (dyninit rva 0x2fb10)
static ConVar g_enable_boneflex("enable_boneflex", "1", 0x80);
// src: str "muzzleflash_light" (dyninit rva 0x2ff90)
static ConVar g_muzzleflash_light("muzzleflash_light", "1", 0x80);
// src: str "dac_acknowledged_steam_announcement_gid" (dyninit rva 0x342f0)
static ConVar g_dac_acknowledged_steam_announcement_gid("dac_acknowledged_steam_announcement_gid", "0", 0x80);
// src: str "dac_haptic_rumble_enable" (dyninit rva 0x34f50)
static ConVar g_dac_haptic_rumble_enable("dac_haptic_rumble_enable", "1", 0x80);
// src: str "dac_auto_deploy_units" (dyninit rva 0x35050)
static ConVar g_dac_auto_deploy_units("dac_auto_deploy_units", "1", 0x80);
// src: str "dac_tap_move" (dyninit rva 0x35190)
static ConVar g_dac_tap_move("dac_tap_move", "0", 0x80);
// src: str "dac_show_recommended_units_to_place" (dyninit rva 0x36c70)
static ConVar g_dac_show_recommended_units_to_place("dac_show_recommended_units_to_place", "1", 0x80);
// src: str "dac_colourblind_mode" (dyninit rva 0x37930)
static ConVar g_dac_colourblind_mode("dac_colourblind_mode", "0", 0x80);
// src: str "dac_hp_draw_unit_icon" (dyninit rva 0x37fb0)
static ConVar g_dac_hp_draw_unit_icon("dac_hp_draw_unit_icon", "1", 0x80);
// src: str "dac_play_combat_speech" (dyninit rva 0x39170)
static ConVar g_dac_play_combat_speech("dac_play_combat_speech", "1", 0x80);
// src: str "r_dota_refract_heroes" (dyninit rva 0x3ce40)
static ConVar g_r_dota_refract_heroes("r_dota_refract_heroes", "0", 0x80);
// src: str "lookstrafe" (dyninit rva 0x47980)
static ConVar g_lookstrafe("lookstrafe", "0", 0x80);
// src: str "cam_snapto" (dyninit rva 0x49ac0)
static ConVar g_cam_snapto("cam_snapto", "0", 0x80);
// src: str "cam_idealyaw" (dyninit rva 0x49b80)
static ConVar g_cam_idealyaw("cam_idealyaw", "0", 0x80);
// src: str "cam_idealpitch" (dyninit rva 0x49bc0)
static ConVar g_cam_idealpitch("cam_idealpitch", "0", 0x80);
// src: str "cam_idealdist" (dyninit rva 0x49c00)
static ConVar g_cam_idealdist("cam_idealdist", "150", 0x80);
// src: str "c_maxpitch" (dyninit rva 0x49cc0)
static ConVar g_c_maxpitch("c_maxpitch", "90", 0x80);
// src: str "c_minpitch" (dyninit rva 0x49d00)
static ConVar g_c_minpitch("c_minpitch", "0", 0x80);
// src: str "c_maxyaw" (dyninit rva 0x49d40)
static ConVar g_c_maxyaw("c_maxyaw", "135", 0x80);
// src: str "c_minyaw" (dyninit rva 0x49d80)
static ConVar g_c_minyaw("c_minyaw", "-135", 0x80);
// src: str "c_maxdistance" (dyninit rva 0x49dc0)
static ConVar g_c_maxdistance("c_maxdistance", "200", 0x80);
// src: str "c_mindistance" (dyninit rva 0x49e00)
static ConVar g_c_mindistance("c_mindistance", "30", 0x80);
// src: str "c_orthowidth" (dyninit rva 0x49e40)
static ConVar g_c_orthowidth("c_orthowidth", "100", 0x80);
// src: str "c_orthoheight" (dyninit rva 0x49e80)
static ConVar g_c_orthoheight("c_orthoheight", "100", 0x80);
// src: str "c_thirdpersonshoulder" (dyninit rva 0x49ec0)
static ConVar g_c_thirdpersonshoulder("c_thirdpersonshoulder", "false", 0x80);
// src: str "c_thirdpersonshoulderoffset" (dyninit rva 0x49f00)
static ConVar g_c_thirdpersonshoulderoffset("c_thirdpersonshoulderoffset", "20.0", 0x80);
// src: str "c_thirdpersonshoulderdist" (dyninit rva 0x49f40)
static ConVar g_c_thirdpersonshoulderdist("c_thirdpersonshoulderdist", "40.0", 0x80);
// src: str "c_thirdpersonshoulderheight" (dyninit rva 0x49f80)
static ConVar g_c_thirdpersonshoulderheight("c_thirdpersonshoulderheight", "5.0", 0x80);
// src: str "c_thirdpersonshoulderaimdist" (dyninit rva 0x49fc0)
static ConVar g_c_thirdpersonshoulderaimdist("c_thirdpersonshoulderaimdist", "120.0", 0x80);
// src: str "joy_name" (dyninit rva 0x4a660)
static ConVar g_joy_name("joy_name", "joystick", 0x80);
// src: str "joy_advanced" (dyninit rva 0x4a6a0)
static ConVar g_joy_advanced("joy_advanced", "0", 0x80);
// src: str "joy_advaxisx" (dyninit rva 0x4a6e0)
static ConVar g_joy_advaxisx("joy_advaxisx", "0", 0x80);
// src: str "joy_advaxisy" (dyninit rva 0x4a720)
static ConVar g_joy_advaxisy("joy_advaxisy", "0", 0x80);
// src: str "joy_advaxisz" (dyninit rva 0x4a760)
static ConVar g_joy_advaxisz("joy_advaxisz", "0", 0x80);
// src: str "joy_advaxisr" (dyninit rva 0x4a7a0)
static ConVar g_joy_advaxisr("joy_advaxisr", "0", 0x80);
// src: str "joy_advaxisu" (dyninit rva 0x4a7e0)
static ConVar g_joy_advaxisu("joy_advaxisu", "0", 0x80);
// src: str "joy_advaxisv" (dyninit rva 0x4a820)
static ConVar g_joy_advaxisv("joy_advaxisv", "0", 0x80);
// src: str "joy_forwardthreshold" (dyninit rva 0x4a860)
static ConVar g_joy_forwardthreshold("joy_forwardthreshold", "0.15", 0x80);
// src: str "joy_sidethreshold" (dyninit rva 0x4a8a0)
static ConVar g_joy_sidethreshold("joy_sidethreshold", "0.15", 0x80);
// src: str "joy_pitchthreshold" (dyninit rva 0x4a8e0)
static ConVar g_joy_pitchthreshold("joy_pitchthreshold", "0.15", 0x80);
// src: str "joy_yawthreshold" (dyninit rva 0x4a920)
static ConVar g_joy_yawthreshold("joy_yawthreshold", "0.15", 0x80);
// src: str "joy_forwardsensitivity" (dyninit rva 0x4a960)
static ConVar g_joy_forwardsensitivity("joy_forwardsensitivity", "-1", 0x80);
// src: str "joy_sidesensitivity" (dyninit rva 0x4a9a0)
static ConVar g_joy_sidesensitivity("joy_sidesensitivity", "1", 0x80);
// src: str "joy_display_input" (dyninit rva 0x502b0)
static ConVar g_joy_display_input("joy_display_input", "0", 0x80);
// src: str "vr_fakemove_speed" (dyninit rva 0x518e0)
static ConVar g_vr_fakemove_speed("vr_fakemove_speed", "10.0", 0x80);
// src: str "vr_fakemove_mlook_speed" (dyninit rva 0x51920)
static ConVar g_vr_fakemove_mlook_speed("vr_fakemove_mlook_speed", "0.10", 0x80);
// src: str "vr_chaperone_min_x" (dyninit rva 0x52e80)
static ConVar g_vr_chaperone_min_x("vr_chaperone_min_x", "-64.0", 0x80);
// src: str "vr_chaperone_min_y" (dyninit rva 0x52ec0)
static ConVar g_vr_chaperone_min_y("vr_chaperone_min_y", "-112.0", 0x80);
// src: str "vr_chaperone_min_z" (dyninit rva 0x52f00)
static ConVar g_vr_chaperone_min_z("vr_chaperone_min_z", "0.0", 0x80);
// src: str "vr_chaperone_max_x" (dyninit rva 0x52f40)
static ConVar g_vr_chaperone_max_x("vr_chaperone_max_x", "87.0", 0x80);
// src: str "vr_chaperone_max_y" (dyninit rva 0x52f80)
static ConVar g_vr_chaperone_max_y("vr_chaperone_max_y", "100.0", 0x80);
// src: str "vr_chaperone_max_z" (dyninit rva 0x52fc0)
static ConVar g_vr_chaperone_max_z("vr_chaperone_max_z", "105.0", 0x80);
// src: str "vr_chaperone_fade_dist" (dyninit rva 0x53000)
static ConVar g_vr_chaperone_fade_dist("vr_chaperone_fade_dist", "30.0", 0x80);
// src: str "hud_fastswitch" (dyninit rva 0x59600)
static ConVar g_hud_fastswitch("hud_fastswitch", "0", 0x80);
