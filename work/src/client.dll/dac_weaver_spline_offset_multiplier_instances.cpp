// Per-instance registration objects of module client.dll (convar_help): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>,
// DAT_<rva> are data objects whose contents are not recovered.

#include "source2/concommand_base.h"

// src: str "panorama_async_compute_mipgen" (dyninit rva 0x1a50)
static ConVar g_panorama_async_compute_mipgen("panorama_async_compute_mipgen", "1", 0x2, "use asynchronous compute for mipmap generation.");
// src: str "dcg_fake_market_price" (dyninit rva 0xa550)
static ConVar g_dcg_fake_market_price("dcg_fake_market_price", "0", 0x2, "Show fake market prices for items");
// src: str "dac_use_test_store" (dyninit rva 0xa590)
static ConVar g_dac_use_test_store("dac_use_test_store", "0", 0x2, "Use the test store for the purchase path");
// src: str "dac_event_fake_no_data" (dyninit rva 0xab50)
static ConVar g_dac_event_fake_no_data("dac_event_fake_no_data", "0", 0x2, "convar override to fake having no data for testing connect messaging");
// src: str "dev_hold_match_intro" (dyninit rva 0x145d0)
static ConVar g_dev_hold_match_intro("dev_hold_match_intro", "0", 0x2, "Force match intro to hold");
// src: str "dev_fake_mmr_change" (dyninit rva 0x14650)
static ConVar g_dev_fake_mmr_change("dev_fake_mmr_change", "0", 0x2, "Force match intro to hold");
// src: str "dev_match_intro_randomize_eliminations" (dyninit rva 0x14690)
static ConVar g_dev_match_intro_randomize_eliminations("dev_match_intro_randomize_eliminations", "0", 0x2, "Randomly show eliminated panels");
// src: str "party_test_force_team" (dyninit rva 0x15b30)
static ConVar g_party_test_force_team("party_test_force_team", "0", 0x2, "When set, this will hide the party code in the client");
// src: str "party_test_force_team_name" (dyninit rva 0x15b70)
static ConVar g_party_test_force_team_name("party_test_force_team_name", "Test Team Name", 0x2, "The team name to use for testing");
// src: str "party_test_force_games_to_rename" (dyninit rva 0x15bb0)
static ConVar g_party_test_force_games_to_rename("party_test_force_games_to_rename", "0", 0x2, "Number of games required to unlock naming of the team");
// src: str "party_test_force_rename_cooldown" (dyninit rva 0x15bf0)
static ConVar g_party_test_force_rename_cooldown("party_test_force_rename_cooldown", "0", 0x2, "Number of games required to cool down renaming");
// src: str "party_test_force_mmr_level" (dyninit rva 0x15c30)
static ConVar g_party_test_force_mmr_level("party_test_force_mmr_level", "Test team MMR level", 0x2, "The mmr level to use for testing");
// src: str "party_test_force_games_played" (dyninit rva 0x15c70)
static ConVar g_party_test_force_games_played("party_test_force_games_played", "3", 0x2, "The games played to use for testing");
// src: str "party_test_force_leaderboard_place" (dyninit rva 0x15cb0)
static ConVar g_party_test_force_leaderboard_place("party_test_force_leaderboard_place", "0", 0x2, "The leaderboard position played to use for testing");
// src: str "dac_portrait_hot_reload" (dyninit rva 0x1fd40)
static ConVar g_dac_portrait_hot_reload("dac_portrait_hot_reload", "0", 0x2, "Set to 1 to hot reload the portraits file every time it's needed. Useful for tweaking portrait cameras.");
// src: str "cl_skip_update_animations" (dyninit rva 0x305e0)
static ConVar g_cl_skip_update_animations("cl_skip_update_animations", "0", 0x2, "Enable to skip game animations");
// src: str "dac_mainmenu_camera_look_distance" (dyninit rva 0x32d80)
static ConVar g_dac_mainmenu_camera_look_distance("dac_mainmenu_camera_look_distance", "1000", 0x2, "Distance in front of main menu camera to rotate around.");
// src: str "dac_mainmenu_camera_move_speed" (dyninit rva 0x32dc0)
static ConVar g_dac_mainmenu_camera_move_speed("dac_mainmenu_camera_move_speed", "0.25", 0x2, "Speed at which main menu camera wanders around.");
// src: str "dac_mainmenu_camera_move_amplitude" (dyninit rva 0x32e00)
static ConVar g_dac_mainmenu_camera_move_amplitude("dac_mainmenu_camera_move_amplitude", "5", 0x2, "Amplitude of the wandering on main menu camera.");
// src: str "dac_gameplay_camera_min_combat_length_for_motion" (dyninit rva 0x32e40)
static ConVar g_dac_gameplay_camera_min_combat_length_for_motion("dac_gameplay_camera_min_combat_length_for_motion", "20", 0x2, "Combat must last this long for the end of combat camera motion to occur.");
// src: str "dac_gameplay_camera_min_solitary_alive_for_motion" (dyninit rva 0x32e80)
static ConVar g_dac_gameplay_camera_min_solitary_alive_for_motion("dac_gameplay_camera_min_solitary_alive_for_motion", "2", 0x2, "The final death must be alone for this duration for combat camera motion to occur.");
// src: str "dac_gameplay_camera_dynamic_duration" (dyninit rva 0x32f00)
static ConVar g_dac_gameplay_camera_dynamic_duration("dac_gameplay_camera_dynamic_duration", "1.5", 0x2, "Duration at the end of combat when the camera moves.");
// src: str "dac_gameplay_camera_max_dynamic_duration" (dyninit rva 0x32f40)
static ConVar g_dac_gameplay_camera_max_dynamic_duration("dac_gameplay_camera_max_dynamic_duration", "5", 0x2, "Maximum duration at the end of combat when the camera moves.");
// src: str "dac_gameplay_camera_motion_preroll" (dyninit rva 0x32f80)
static ConVar g_dac_gameplay_camera_motion_preroll("dac_gameplay_camera_motion_preroll", "1", 0x2, "Preroll time ahead of the action when camera motion starts.");
// src: str "dac_max_reconnect_time_secs" (dyninit rva 0x33ae0)
static ConVar g_dac_max_reconnect_time_secs("dac_max_reconnect_time_secs", "7200", 0x2, "Max time to attempt a reconnect after a crash.");
// src: str "dac_combat_resolution_framing_duration" (dyninit rva 0x36af0)
static ConVar g_dac_combat_resolution_framing_duration("dac_combat_resolution_framing_duration", "10", 0x2, "Time at end of combat where the camera tries to tightly frame the action.");
// src: str "fairy_shadow_realm_overlay_enabled" (dyninit rva 0x3cba0)
static ConVar g_fairy_shadow_realm_overlay_enabled("fairy_shadow_realm_overlay_enabled", "1", 0x2, "Fairy Shadow Realm Overlay Effect");
// src: str "cl_pred_checkstuck" (dyninit rva 0x4e0d0)
static ConVar g_cl_pred_checkstuck("cl_pred_checkstuck", "0", 0x2, "Perform the additional 'stuck' traces on the client side during prediction.");
// src: str "fx_drawmetalspark" (dyninit rva 0x5b540)
static ConVar g_fx_drawmetalspark("fx_drawmetalspark", "1", 0x2, "Draw metal spark effects.");
