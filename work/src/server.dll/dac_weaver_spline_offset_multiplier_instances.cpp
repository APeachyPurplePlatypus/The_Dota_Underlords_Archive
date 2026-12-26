// Per-instance registration objects of module server.dll (convar_help): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>,
// DAT_<rva> are data objects whose contents are not recovered.

#include "source2/concommand_base.h"

// src: str "dac_void_spirit_final_state_duration" (dyninit rva 0xe410)
static ConVar g_dac_void_spirit_final_state_duration("dac_void_spirit_final_state_duration", "0.6", 0x2, "Length of the final state of the dissimilate where void spirit animates out of the portal");
// src: str "dac_extra_damage_timer" (dyninit rva 0x14f90)
static ConVar g_dac_extra_damage_timer("dac_extra_damage_timer", "50", 0x2, "The time at which extra damage etc ramps to maximum.");
// src: str "dac_extra_damage_amount" (dyninit rva 0x14fd0)
static ConVar g_dac_extra_damage_amount("dac_extra_damage_amount", "0", 0x2, "The maximum extra damage pct taken when the timer completes.");
// src: str "dac_extra_damage_bias" (dyninit rva 0x15010)
static ConVar g_dac_extra_damage_bias("dac_extra_damage_bias", "0.05", 0x2, "The shape of the extra damage curve.");
// src: str "dac_health_mod" (dyninit rva 0x15050)
static ConVar g_dac_health_mod("dac_health_mod", "0", 0x2, "By how much to modify the unit's health");
// src: str "dac_heal_dampening" (dyninit rva 0x15090)
static ConVar g_dac_heal_dampening("dac_heal_dampening", "50", 0x2, "The maximum amount healing is dampened by when the extra damage timer completes.");
// src: str "dac_heal_dampening_bias" (dyninit rva 0x150d0)
static ConVar g_dac_heal_dampening_bias("dac_heal_dampening_bias", "0.35", 0x2, "The shape of the healing dampening curve.");
// src: str "dac_minimum_preparing_duration" (dyninit rva 0x152b0)
static ConVar g_dac_minimum_preparing_duration("dac_minimum_preparing_duration", "0.0", 0x2, "Minimum time to spend in preparing phase (useful for testing what happens when not everyone is connected yet");
// src: str "dac_connection_time_duration" (dyninit rva 0x152f0)
static ConVar g_dac_connection_time_duration("dac_connection_time_duration", "30", 0x2, "How long to wait for players to connect.");
// src: str "dac_precombat_time_duration" (dyninit rva 0x15330)
static ConVar g_dac_precombat_time_duration("dac_precombat_time_duration", "0.01", 0x2, "Duration after the preparing round, before combat where we show the vs screen.");
// src: str "dac_min_combat_round_duration" (dyninit rva 0x15370)
static ConVar g_dac_min_combat_round_duration("dac_min_combat_round_duration", "3", 0x2, "Shortest time we'll let a combat round simulate for.");
// src: str "dac_post_combat_notification_time" (dyninit rva 0x153b0)
static ConVar g_dac_post_combat_notification_time("dac_post_combat_notification_time", "4.4", 0x2, "Duration from end of combat to start showing banners.");
// src: str "dac_post_round_time_item_selection_duration" (dyninit rva 0x153f0)
static ConVar g_dac_post_round_time_item_selection_duration("dac_post_round_time_item_selection_duration", "15", 0x2, "Duration of the post-combat phase after an item granting wave.");
// src: str "dac_post_round_time_underlord_selection_duration" (dyninit rva 0x15430)
static ConVar g_dac_post_round_time_underlord_selection_duration("dac_post_round_time_underlord_selection_duration", "15", 0x2, "Duration of the post-combat phase in which the user chooses an underlord.");
// src: str "dac_post_game_time_duration" (dyninit rva 0x15470)
static ConVar g_dac_post_game_time_duration("dac_post_game_time_duration", "10", 0x2, "Duration after a winner is declared before the server shuts down.");
// src: str "dac_post_combat_wait" (dyninit rva 0x154b0)
static ConVar g_dac_post_combat_wait("dac_post_combat_wait", "2.0", 0x2, "Duration of how long to wait after a combat has ended.");
// src: str "dac_post_combat_wait_max" (dyninit rva 0x154f0)
static ConVar g_dac_post_combat_wait_max("dac_post_combat_wait_max", "5.0", 0x2, "Max time to wait after combat has ended and after dac_post_combat_wait to wait for projectiles/modifiers to clear up.");
// src: str "dac_single_human_dedicated_server_disconnect_timeout_s" (dyninit rva 0x15530)
static ConVar g_dac_single_human_dedicated_server_disconnect_timeout_s("dac_single_human_dedicated_server_disconnect_timeout_s", "1800", 0x2, "How long we wait while there's a disconnected player before ending the game.");
// src: str "dac_fakeplayers" (dyninit rva 0x15570)
static ConVar g_dac_fakeplayers("dac_fakeplayers", "500", 0x2, "Add this many fake players, clamped by the game mode player limits.");
// src: str "dac_combat_debugging" (dyninit rva 0x155b0)
static ConVar g_dac_combat_debugging("dac_combat_debugging", "0", 0x2, "Force the game into a neverending combat phase.");
// src: str "dac_units_cost_gold" (dyninit rva 0x155f0)
static ConVar g_dac_units_cost_gold("dac_units_cost_gold", "1", 0x2, "Set to true to make heroes cost something instead of nothing");
// src: str "dac_enforce_unit_limit" (dyninit rva 0x15630)
static ConVar g_dac_enforce_unit_limit("dac_enforce_unit_limit", "1", 0x2, "Set to true to enforce a maximum number of units on the board at combat start");
// src: str "dac_force_draft_pool_to_hero_id" (dyninit rva 0x15670)
static ConVar g_dac_force_draft_pool_to_hero_id("dac_force_draft_pool_to_hero_id", "0", 0x2, "Makes all heroes in the pool the ID of the hero you pass - only works at game startup when the pool is initialized.");
// src: str "dac_force_player_shop_to_hero_id" (dyninit rva 0x156b0)
static ConVar g_dac_force_player_shop_to_hero_id("dac_force_player_shop_to_hero_id", "0", 0x2, "Makes all heroes in the player's shop whichever hero ID you pass");
// src: str "dac_force_all_units_to_type" (dyninit rva 0x156f0)
static ConVar g_dac_force_all_units_to_type("dac_force_all_units_to_type", "0", 0x2, "Makes all heroes be of the same type (warrior, elf, etc)");
// src: str "dac_shop_units_totally_random" (dyninit rva 0x15730)
static ConVar g_dac_shop_units_totally_random("dac_shop_units_totally_random", "0", 0x2, "Ignores draft pools and draft tiers when rolling a shop, just picks five completely random units each time for wider unit coverage");
// src: str "dac_fake_click_map_props" (dyninit rva 0x15770)
static ConVar g_dac_fake_click_map_props("dac_fake_click_map_props", "0", 0x2, "Auto-clicks props that have been clicked at least once, every 2 seconds");
// src: str "dac_bot_match_player_slot" (dyninit rva 0x157f0)
static ConVar g_dac_bot_match_player_slot("dac_bot_match_player_slot", "0", 0x2, "Forces the player to take a slot other than 1 for a bot match for testing");
// src: str "dac_bot_cheat_win" (dyninit rva 0x15830)
static ConVar g_dac_bot_cheat_win("dac_bot_cheat_win", "0", 0x2, "Win the game at the end of the next combat (local bot match only).");
// src: str "dac_bot_test_environment_duration" (dyninit rva 0x15870)
static ConVar g_dac_bot_test_environment_duration("dac_bot_test_environment_duration", "0.5", 0x2, "When in a bot testing environment, this is what it will use to control timing. Set this to < 0 to disable");
// src: str "dac_local_player_bot_driven" (dyninit rva 0x158b0)
static ConVar g_dac_local_player_bot_driven("dac_local_player_bot_driven", "0", 0x2, "If set for a local bot match, the human player will be controlled by a bot of the given type (while the human retains control as well).");
// src: str "dac_wait_for_bot_battles" (dyninit rva 0x158f0)
static ConVar g_dac_wait_for_bot_battles("dac_wait_for_bot_battles", "0", 0x2, "If set then we will treat bot combats like human combats and wait for them to complete.");
// src: str "dac_dump_combat_protobufs" (dyninit rva 0x159b0)
static ConVar g_dac_dump_combat_protobufs("dac_dump_combat_protobufs", "0", 0x2, "If true, we dump each combat's Protobuf (in text representation) to disk (next to the autosave file).");
// src: str "dac_dump_combat_details" (dyninit rva 0x159f0)
static ConVar g_dac_dump_combat_details("dac_dump_combat_details", "0", 0x2, "If true, we dump a bunch of combat details to disk (next to the autosave file).");
// src: str "dac_combat_details_row_breakpoint_hex" (dyninit rva 0x15a30)
static ConVar g_dac_combat_details_row_breakpoint_hex("dac_combat_details_row_breakpoint_hex", "0", 0x2, "If non-zero, we'll break when logging (dac_dump_combat_details) when we hit this specific row.");
// src: str "replay_file_path" (dyninit rva 0x15a70)
static ConVar g_replay_file_path("replay_file_path", "replays/", 0x2, "The directory that replays should be placed into");
// src: str "replay_record" (dyninit rva 0x15ab0)
static ConVar g_replay_record("replay_record", "1", 0x2, "Whether or not replay recording is enabled");
// src: str "dac_test_local_duos_message" (dyninit rva 0x15bb0)
static ConVar g_dac_test_local_duos_message("dac_test_local_duos_message", "0", 0x2, "Set to 1 in local duos bot game to send messages back to player");
// src: str "dac_test_mass_conservation" (dyninit rva 0x15bf0)
static ConVar g_dac_test_mass_conservation("dac_test_mass_conservation", "0", 0x2, "Set to 1 in to test if mass is correctly conserved.");
// src: str "dac_shop_max_retries_base" (dyninit rva 0x15c30)
static ConVar g_dac_shop_max_retries_base("dac_shop_max_retries_base", "5", 0x2, "How many units we get from the shop trying to get 'good' ones for this player before we give up the first time after we buy a unit.");
// src: str "dac_shop_max_retries" (dyninit rva 0x15c70)
static ConVar g_dac_shop_max_retries("dac_shop_max_retries", "10", 0x2, "Max retries");
// src: str "dac_shop_max_retries_increment" (dyninit rva 0x15cb0)
static ConVar g_dac_shop_max_retries_increment("dac_shop_max_retries_increment", "1", 0x2, "How many units we get from the shop trying to get 'good' ones for every roll that you don't buy a unit.");
// src: str "dac_shop_good_matches" (dyninit rva 0x15cf0)
static ConVar g_dac_shop_good_matches("dac_shop_good_matches", "1", 0x2, "How many 'good' units do we require for it to be a good shop.");
// src: str "dac_shop_good_score" (dyninit rva 0x15d30)
static ConVar g_dac_shop_good_score("dac_shop_good_score", "1", 0x2, "What's a score that qualifies the unit as 'good'.");
// src: str "dac_fake_bans" (dyninit rva 0x15d70)
static ConVar g_dac_fake_bans("dac_fake_bans", "0", 0x2, "Ban some heroes for testing");
// src: str "dac_dev_challenge" (dyninit rva 0x15db0)
static ConVar g_dac_dev_challenge("dac_dev_challenge", "0", 0x2, "Set this as your challenge id to test the server logic");
// src: str "dac_duos_pair_initial_health" (dyninit rva 0x16380)
static ConVar g_dac_duos_pair_initial_health("dac_duos_pair_initial_health", "100", 0x2, "The initial health value for each pair.");
// src: str "dac_duos_playing_preparing_extra_duration" (dyninit rva 0x163c0)
static ConVar g_dac_duos_playing_preparing_extra_duration("dac_duos_playing_preparing_extra_duration", "5", 0x2, "Extra duration we add to Playing Preparing on top of what Normal already does.");
// src: str "dac_normal_player_initial_health" (dyninit rva 0x16400)
static ConVar g_dac_normal_player_initial_health("dac_normal_player_initial_health", "100", 0x2, "The initial health value for each player.");
// src: str "dac_normal_intro_ready_duration" (dyninit rva 0x16440)
static ConVar g_dac_normal_intro_ready_duration("dac_normal_intro_ready_duration", "8", 0x2, "Intro time after everyone loads and before the first round starts");
// src: str "dac_normal_playing_preparing_duration_initial" (dyninit rva 0x16480)
static ConVar g_dac_normal_playing_preparing_duration_initial("dac_normal_playing_preparing_duration_initial", "22", 0x2, "Duration of Playing Preparing before each of the first three rounds of combat.");
// src: str "dac_normal_preparing_initial_cutoff_round" (dyninit rva 0x164c0)
static ConVar g_dac_normal_preparing_initial_cutoff_round("dac_normal_preparing_initial_cutoff_round", "3", 0x2, "Which round to switch preparing over to the normal duration");
// src: str "dac_normal_round_one_prepare_time" (dyninit rva 0x16500)
static ConVar g_dac_normal_round_one_prepare_time("dac_normal_round_one_prepare_time", "30", 0x2, "Preparing Time for the first round.");
// src: str "dac_normal_late_game_cutoff_round" (dyninit rva 0x16540)
static ConVar g_dac_normal_late_game_cutoff_round("dac_normal_late_game_cutoff_round", "16", 0x2, "Which round to switch timers over to the 'late game' duration");
// src: str "dac_normal_playing_preparing_duration" (dyninit rva 0x16580)
static ConVar g_dac_normal_playing_preparing_duration("dac_normal_playing_preparing_duration", "20", 0x2, "Duration of Playing Preparing in normal rounds.");
// src: str "dac_normal_playing_preparing_duration_late_game" (dyninit rva 0x165c0)
static ConVar g_dac_normal_playing_preparing_duration_late_game("dac_normal_playing_preparing_duration_late_game", "25", 0x2, "How long to be in the preparing state after dac_normal_late_game_cutoff_round");
// src: str "dac_normal_in_combat_delay_duration" (dyninit rva 0x16600)
static ConVar g_dac_normal_in_combat_delay_duration("dac_normal_in_combat_delay_duration", "4.0", 0x2, "Time to wait prior to combat starting (before modifiers are added, but after units have spawned).");
// src: str "dac_normal_max_combat_round_duration" (dyninit rva 0x16640)
static ConVar g_dac_normal_max_combat_round_duration("dac_normal_max_combat_round_duration", "75", 0x2, "Longest time we'll let a combat round simulate for.");
// src: str "dac_normal_has_neutral_rounds" (dyninit rva 0x16680)
static ConVar g_dac_normal_has_neutral_rounds("dac_normal_has_neutral_rounds", "1", 0x2, "Disable in order to prevent neutral waves from spawning, and play a regular combat round instead.");
// src: str "dac_normal_force_neutral_wave" (dyninit rva 0x166c0)
static ConVar g_dac_normal_force_neutral_wave("dac_normal_force_neutral_wave", "0", 0x2, "If > 0, always spawn the wave for the specified round number");
// src: str "dac_normal_enable_mirror_battles" (dyninit rva 0x16700)
static ConVar g_dac_normal_enable_mirror_battles("dac_normal_enable_mirror_battles", "1", 0x2, "If set, we run battles symmetrically.");
// src: str "dac_normal_combat_wait_duration_padding_seconds" (dyninit rva 0x16740)
static ConVar g_dac_normal_combat_wait_duration_padding_seconds("dac_normal_combat_wait_duration_padding_seconds", "4", 0x2, "Time added to the longest combat (used for determining combat wait time). This allows the slowest combat player(s) to still have a few seconds of board manipulation.");
// src: str "dac_normal_combat_wait_duration_padding_seconds_late_game" (dyninit rva 0x16780)
static ConVar g_dac_normal_combat_wait_duration_padding_seconds_late_game("dac_normal_combat_wait_duration_padding_seconds_late_game", "6", 0x2, "Time added to the end of combat during late game rounds");
// src: str "dac_normal_constant_experience_purchase_gold_cost" (dyninit rva 0x167c0)
static ConVar g_dac_normal_constant_experience_purchase_gold_cost("dac_normal_constant_experience_purchase_gold_cost", "5", 0x2, "(Set before starting match) Determines the gold cost to purchase one chunk of experience.");
// src: str "dac_normal_constant_experience_purchase_amount" (dyninit rva 0x16800)
static ConVar g_dac_normal_constant_experience_purchase_amount("dac_normal_constant_experience_purchase_amount", "5", 0x2, "(Set before starting match) How much experience gained per chunk purchased.");
// src: str "dac_normal_underlord_select_round" (dyninit rva 0x16840)
static ConVar g_dac_normal_underlord_select_round("dac_normal_underlord_select_round", "9", 0x2, "(Set before starting match) What round do you select your underlord in normal-derived games\?");
// src: str "dac_puzzle_default_max_combat_round_duration" (dyninit rva 0x16880)
static ConVar g_dac_puzzle_default_max_combat_round_duration("dac_puzzle_default_max_combat_round_duration", "120", 0x2, "Default for the longest time we'll let a combat round simulate for.");
// src: str "dac_sandbox_max_combat_round_duration" (dyninit rva 0x168c0)
static ConVar g_dac_sandbox_max_combat_round_duration("dac_sandbox_max_combat_round_duration", "60", 0x2, "Longest time we'll let a combat round simulate for.");
// src: str "dac_sandbox_combat_padding_duration" (dyninit rva 0x16900)
static ConVar g_dac_sandbox_combat_padding_duration("dac_sandbox_combat_padding_duration", "-5.0", 0x2, "How much time to leave after combat has completed (for things like victory animations)");
// src: str "dac_streetfight_max_combat_round_duration" (dyninit rva 0x16940)
static ConVar g_dac_streetfight_max_combat_round_duration("dac_streetfight_max_combat_round_duration", "75", 0x2, "Longest time we'll let a combat round simulate for.");
// src: str "dac_streetfight_early_preparing_duration" (dyninit rva 0x16980)
static ConVar g_dac_streetfight_early_preparing_duration("dac_streetfight_early_preparing_duration", "60", 0x2, "Prepare Phase duration in Streetfight in early rounds.");
// src: str "dac_streetfight_preparing_duration" (dyninit rva 0x169c0)
static ConVar g_dac_streetfight_preparing_duration("dac_streetfight_preparing_duration", "60", 0x2, "Prepare Phase duration in Streetfight.");
// src: str "dac_tpa_rounds" (dyninit rva 0x16a00)
static ConVar g_dac_tpa_rounds("dac_tpa_rounds", "40", 0x2, "GM_TPA: Number of rounds in one game.");
// src: str "dac_tpa_playing_preparing_duration" (dyninit rva 0x16a40)
static ConVar g_dac_tpa_playing_preparing_duration("dac_tpa_playing_preparing_duration", "30", 0x2, "GM_TPA: Time before each round's combat starts.");
// src: str "dac_tpa_max_combat_round_duration" (dyninit rva 0x16a80)
static ConVar g_dac_tpa_max_combat_round_duration("dac_tpa_max_combat_round_duration", "60", 0x2, "GM_TPA: Longest time we'll let a combat round simulate for.");
// src: str "dac_tpa_initial_health" (dyninit rva 0x16ac0)
static ConVar g_dac_tpa_initial_health("dac_tpa_initial_health", "5", 0x2, "GM_TPA: The initial health value for each player.");
// src: str "dac_tpa_initial_xp" (dyninit rva 0x16b00)
static ConVar g_dac_tpa_initial_xp("dac_tpa_initial_xp", "4", 0x2, "GM_TPA: The initial experience given to the player.");
// src: str "dac_tpa_initial_gold" (dyninit rva 0x16b40)
static ConVar g_dac_tpa_initial_gold("dac_tpa_initial_gold", "19", 0x2, "GM_TPA: The initial gold given to the player.");
// src: str "dac_turbo_max_combat_round_duration" (dyninit rva 0x16b80)
static ConVar g_dac_turbo_max_combat_round_duration("dac_turbo_max_combat_round_duration", "55", 0x2, "Longest time we'll let a combat round simulate for.");
// src: str "dac_turbo_early_preparing_duration" (dyninit rva 0x16bc0)
static ConVar g_dac_turbo_early_preparing_duration("dac_turbo_early_preparing_duration", "25", 0x2, "Prepare Phase duration in Turbo in early rounds.");
// src: str "dac_turbo_preparing_duration" (dyninit rva 0x16c00)
static ConVar g_dac_turbo_preparing_duration("dac_turbo_preparing_duration", "30", 0x2, "Prepare Phase duration in Turbo.");
// src: str "dac_turbo_increased_damage_for_all_max_time" (dyninit rva 0x16c40)
static ConVar g_dac_turbo_increased_damage_for_all_max_time("dac_turbo_increased_damage_for_all_max_time", "25", 0x2, "Damage reaches extra pct at the end of this time - should be shorter than the max round duration.");
// src: str "dac_turbo_increased_damage_for_all_damage" (dyninit rva 0x16c80)
static ConVar g_dac_turbo_increased_damage_for_all_damage("dac_turbo_increased_damage_for_all_damage", "100", 0x2, "Max extra damage pct when extra-damage timer elapses.");
// src: str "dac_turbo_increased_damage_for_all_bias" (dyninit rva 0x16cc0)
static ConVar g_dac_turbo_increased_damage_for_all_bias("dac_turbo_increased_damage_for_all_bias", "0.05", 0x2, "Shape for the extra-damage curve.");
// src: str "dac_turbo_decreased_healing_amount" (dyninit rva 0x16d00)
static ConVar g_dac_turbo_decreased_healing_amount("dac_turbo_decreased_healing_amount", "75", 0x2, "Amount by which healing is dampened at the end of the timer.");
// src: str "dac_turbo_decreased_healing_bias" (dyninit rva 0x16d40)
static ConVar g_dac_turbo_decreased_healing_bias("dac_turbo_decreased_healing_bias", "0.15", 0x2, "Shape of the healing dampening curve.");
// src: str "dac_turbo_max_health_mod" (dyninit rva 0x16d80)
static ConVar g_dac_turbo_max_health_mod("dac_turbo_max_health_mod", "0", 0x2, "By how much to modify the unit's health.");
// src: str "dac_autorun_bot_game" (dyninit rva 0x36b10)
static ConVar g_dac_autorun_bot_game("dac_autorun_bot_game", "0", 0x2, "Set to 1 to continuously run fast all-bot games.");
// src: str "dac_autorun_bot_game_count" (dyninit rva 0x36b50)
static ConVar g_dac_autorun_bot_game_count("dac_autorun_bot_game_count", "0", 0x2, "Number of autorun bot games to run before exiting.");
// src: str "dac_autorun_bot_game_ml_gen" (dyninit rva 0x36b90)
static ConVar g_dac_autorun_bot_game_ml_gen("dac_autorun_bot_game_ml_gen", "", 0x2, "The current generation that's being run.");
// src: str "dac_autorun_bot_game_ml_game_series" (dyninit rva 0x36bd0)
static ConVar g_dac_autorun_bot_game_ml_game_series("dac_autorun_bot_game_ml_game_series", "", 0x2, "The game series within a generation that's being run.");
// src: str "dac_autorun_bot_game_ml_model" (dyninit rva 0x36c10)
static ConVar g_dac_autorun_bot_game_ml_model("dac_autorun_bot_game_ml_model", "", 0x2, "The model name to use when running the AI");
// src: str "dac_autorun_bot_game_ml_model_previous" (dyninit rva 0x36c50)
static ConVar g_dac_autorun_bot_game_ml_model_previous("dac_autorun_bot_game_ml_model_previous", "", 0x2, "The model name to use when comparing the AI against a previous version.");
// src: str "dac_autorun_bot_game_ml_temperature" (dyninit rva 0x36c90)
static ConVar g_dac_autorun_bot_game_ml_temperature("dac_autorun_bot_game_ml_temperature", "1", 0x2, "The temperature to use for softmax during inference. (0.1 is 'only use best option', 1 is 'weighted random', 100 is 'totally random'");
// src: str "dac_autorun_bot_game_ml_random_action" (dyninit rva 0x36cd0)
static ConVar g_dac_autorun_bot_game_ml_random_action("dac_autorun_bot_game_ml_random_action", "0.0", 0x2, "1.0 - always take random actions, 0.1 - take random actions 10% of the time");
// src: str "dac_autorun_bot_game_ml_random_action_variance" (dyninit rva 0x36d10)
static ConVar g_dac_autorun_bot_game_ml_random_action_variance("dac_autorun_bot_game_ml_random_action_variance", "50", 0x2, "Percent of the time the bot won't take a specific per-player-slot action, in order to force some more variance in their actions");
// src: str "dac_spirit_brothers_synergy_duration" (dyninit rva 0x3d660)
static ConVar g_dac_spirit_brothers_synergy_duration("dac_spirit_brothers_synergy_duration", "2.75", 0x2, "Length of the spirit brothers alliance effect");
// src: str "dac_spirit_brothers_synergy_initial_delay" (dyninit rva 0x3d6a0)
static ConVar g_dac_spirit_brothers_synergy_initial_delay("dac_spirit_brothers_synergy_initial_delay", "0.9", 0x2, "Initial delay before the first explosion in the spirit brother alliance effect");
// src: str "dac_spirit_brothers_synergy_explosion_delay" (dyninit rva 0x3d6e0)
static ConVar g_dac_spirit_brothers_synergy_explosion_delay("dac_spirit_brothers_synergy_explosion_delay", "0.5", 0x2, "Delay between explosions in the spirit brother alliance effect");
// src: str "dac_spirit_brothers_synergy_unit_test_radius" (dyninit rva 0x3d720)
static ConVar g_dac_spirit_brothers_synergy_unit_test_radius("dac_spirit_brothers_synergy_unit_test_radius", "48", 0x2, "test radius of the enemy units - used when checking the triangle edges vs. the units");
// src: str "dac_spirit_brothers_synergy_charge_delay" (dyninit rva 0x3d760)
static ConVar g_dac_spirit_brothers_synergy_charge_delay("dac_spirit_brothers_synergy_charge_delay", "0.5", 0x2, "delay that happens after the hero gets charged and before it checks to do the move");
// src: str "dac_spirit_brothers_synergy_jump_delay" (dyninit rva 0x3d7a0)
static ConVar g_dac_spirit_brothers_synergy_jump_delay("dac_spirit_brothers_synergy_jump_delay", "0.25", 0x2, "delay that happens when the spirits teleport - this is the assassin modifier delay");
// src: str "dac_spirit_brothers_synergy_slow_units_outside_triangle" (dyninit rva 0x3d7e0)
static ConVar g_dac_spirit_brothers_synergy_slow_units_outside_triangle("dac_spirit_brothers_synergy_slow_units_outside_triangle", "0", 0x2, "units outside the triangle get massively slowed");
// src: str "dac_void_synergy_interval_time" (dyninit rva 0x3daf0)
static ConVar g_dac_void_synergy_interval_time("dac_void_synergy_interval_time", "0.5", 0x2, "Time between void synergy creating new void zones");
// src: str "dac_void_synergy_tile_duration" (dyninit rva 0x3db30)
static ConVar g_dac_void_synergy_tile_duration("dac_void_synergy_tile_duration", "1.5", 0x2, "Lifetime of each void tile");
// src: str "sv_skip_update_animations" (dyninit rva 0x61890)
static ConVar g_sv_skip_update_animations("sv_skip_update_animations", "0", 0x2, "Enable to skip game animations");
// src: str "sv_usestepsimulation" (dyninit rva 0x79d10)
static ConVar g_sv_usestepsimulation("sv_usestepsimulation", "0", 0x2, "use old stepsimulation system.");
// src: str "sv_unlag" (dyninit rva 0x7bf30)
static ConVar g_sv_unlag("sv_unlag", "1", 0x2, "Enables player lag compensation");
// src: str "sv_lagflushbonecache" (dyninit rva 0x7bfe0)
static ConVar g_sv_lagflushbonecache("sv_lagflushbonecache", "1", 0x2, "Flushes entity bone cache on lag compensation");
// src: str "sv_unlag_fixstuck" (dyninit rva 0x7c0a0)
static ConVar g_sv_unlag_fixstuck("sv_unlag_fixstuck", "0", 0x2, "Disallow backtracking a player for lag compensation if it will cause them to become stuck");
// src: str "sv_lagpushticks" (dyninit rva 0x7c0e0)
static ConVar g_sv_lagpushticks("sv_lagpushticks", "0", 0x2, "Push computed lag compensation amount by this many ticks.");
// src: str "dac_weaver_spline_offset_multiplier" (dyninit rva 0xb4f0)
static ConVar g_dac_weaver_spline_offset_multiplier("dac_weaver_spline_offset_multiplier", "3.0", 0x2, "Multiplied by the perpendicular vector to offset the first and last points of the spline");
