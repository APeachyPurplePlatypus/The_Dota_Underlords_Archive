// Per-instance registration objects of module server.dll (convar_help): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>,
// DAT_<rva> are data objects whose contents are not recovered.

#include "source2/concommand_base.h"

// src: str "sv_radial_vis" (dyninit rva 0x25c0)
static ConVar g_sv_radial_vis("sv_radial_vis", "0", 0x0, "Use Radial vis for networking PVS checks.");
// src: str "sv_pvs_entity" (dyninit rva 0x2600)
static ConVar g_sv_pvs_entity("sv_pvs_entity", "-1", 0x0, "If set, only allows this ent index to network (other than players and things that force sending).");
// src: str "sv_pvs_random" (dyninit rva 0x2640)
static ConVar g_sv_pvs_random("sv_pvs_random", "0", 0x0, "If set, objects blink in/out of pvs randomly.");
// src: str "sv_pvs_max_dist" (dyninit rva 0x2680)
static ConVar g_sv_pvs_max_dist("sv_pvs_max_dist", "0", 0x0, "Use normal PVS but with a capped range for networking PVS checks.");
// src: str "dac_neutral_percentage_bonus_per_standing" (dyninit rva 0x15e30)
static ConVar g_dac_neutral_percentage_bonus_per_standing("dac_neutral_percentage_bonus_per_standing", "0", 0x0, "How much more % health and damage do neutrals do for each standing over 8th (0 for 8th, 1x for 7th, 2x for 6th, 3x for 5th, etc.");
// src: str "dac_replay_upload_script" (dyninit rva 0x36ee0)
static ConVar g_dac_replay_upload_script("dac_replay_upload_script", "upload_replay.py", 0x0, "Name of the script used to upload replay files");
// src: str "dac_replay_upload_enabled" (dyninit rva 0x36f20)
static ConVar g_dac_replay_upload_enabled("dac_replay_upload_enabled", "1", 0x0, "Used to control if replay uploading is enabled");
// src: str "dac_replay_recording_enabled" (dyninit rva 0x36f60)
static ConVar g_dac_replay_recording_enabled("dac_replay_recording_enabled", "0", 0x0, "Used to control if replay is recorded or not");
// src: str "dac_prioritize_closer_enemies_percentage" (dyninit rva 0x373a0)
static ConVar g_dac_prioritize_closer_enemies_percentage("dac_prioritize_closer_enemies_percentage", "100", 0x0, "Percentage chance a unit will attack the closest possible unit");
// src: str "dac_unit_gate_walk_movement_speed" (dyninit rva 0x37ad0)
static ConVar g_dac_unit_gate_walk_movement_speed("dac_unit_gate_walk_movement_speed", "300.0", 0x0, "Override unit movement speed.  if -1, will use units ideal speed");
// src: str "dac_unit_gate_walk_movement_duration" (dyninit rva 0x37b10)
static ConVar g_dac_unit_gate_walk_movement_duration("dac_unit_gate_walk_movement_duration", "3.0", 0x0, "Total time to allow for units to get through the gate");
// src: str "dac_unit_gate_walk_movement_gate_destination_y_pos" (dyninit rva 0x37b50)
static ConVar g_dac_unit_gate_walk_movement_gate_destination_y_pos("dac_unit_gate_walk_movement_gate_destination_y_pos", "460", 0x0, "What world position to move to prior to pathing");
// src: str "dac_unit_gate_walk_movement_initial_walk_distance" (dyninit rva 0x37b90)
static ConVar g_dac_unit_gate_walk_movement_initial_walk_distance("dac_unit_gate_walk_movement_initial_walk_distance", "700", 0x0, "How far behind the gate to spawn the units");
// src: str "phys_active" (dyninit rva 0x57150)
static ConVar g_phys_active("phys_active", "1", 0x0, "Whether PLAYER physics is actively simulated (ie. noclip)");
// src: str "fog_volume_debug" (dyninit rva 0x5fce0)
static ConVar g_fog_volume_debug("fog_volume_debug", "0", 0x0, "If enabled, prints diagnostic information about the current fog volume");
// src: str "rr_discrepancycheck" (dyninit rva 0x60ca0)
static ConVar g_rr_discrepancycheck("rr_discrepancycheck", "0", 0x0, "Set 0 to disable the [RESPONSELIB] warning messages.");
// src: str "screenmessage_notifytime" (dyninit rva 0x62290)
static ConVar g_screenmessage_notifytime("screenmessage_notifytime", "8", 0x0, "How long to display screen message text");
// src: str "save_history_count" (dyninit rva 0x624e0)
static ConVar g_save_history_count("save_history_count", "1", 0x0, "Keep this many old copies in history of autosaves and quicksaves.");
// src: str "save_screenshot" (dyninit rva 0x62560)
static ConVar g_save_screenshot("save_screenshot", "2", 0x0, "0 = none, 1 = non-autosave, 2 = always");
// src: str "net_showevents" (dyninit rva 0x63290)
static ConVar g_net_showevents("net_showevents", "0", 0x0, "Dump game events to console (1=client only, 2=all).");
// src: str "net_showeventlisteners" (dyninit rva 0x632d0)
static ConVar g_net_showeventlisteners("net_showeventlisteners", "0", 0x0, "Show listening addition/removals");
// src: str "ai_show_hull_attacks" (dyninit rva 0x65fe0)
static ConVar g_ai_show_hull_attacks("ai_show_hull_attacks", "0", 0x0, "Show AI hull traces for melee attacks. 1 = show them for attacks, 2 = show them for tests.");
// src: str "ai_expression_optimization" (dyninit rva 0x67270)
static ConVar g_ai_expression_optimization("ai_expression_optimization", "0", 0x0, "Disable npc background expressions when you can't see them.");
// src: str "ai_expression_frametime" (dyninit rva 0x672b0)
static ConVar g_ai_expression_frametime("ai_expression_frametime", "0.05", 0x0, "Maximum frametime to still play background expressions.");
// src: str "commentary_available" (dyninit rva 0x69300)
static ConVar g_commentary_available("commentary_available", "0", 0x0, "Automatically set by the game when a commentary file is available for the current map.");
// src: str "ent_steadystate_delay" (dyninit rva 0x6f270)
static ConVar g_ent_steadystate_delay("ent_steadystate_delay", "5", 0x0, "Time in seconds without network state changes until an entity is considered for trickle updates");
// src: str "ent_steadystate_cooldown" (dyninit rva 0x6f2f0)
static ConVar g_ent_steadystate_cooldown("ent_steadystate_cooldown", "5.0", 0x0, "Time in seconds after player state changes before steady state changes can occur.");
// src: str "sv_shared_team_pvs" (dyninit rva 0x6f570)
static ConVar g_sv_shared_team_pvs("sv_shared_team_pvs", "0", 0x0, "PVS is shared between teams");
// src: str "gamestats_file_output_directory" (dyninit rva 0x6f9b0)
static ConVar g_gamestats_file_output_directory("gamestats_file_output_directory", "", 0x0, "When -gamestatsfileoutputonly is specified, file will be emitted here instead of to modpath\n");
// src: str "tv_allow_static_shots" (dyninit rva 0x70220)
static ConVar g_tv_allow_static_shots("tv_allow_static_shots", "1", 0x0, "Auto director uses fixed level cameras for shots");
// src: str "tv_allow_camera_man" (dyninit rva 0x70260)
static ConVar g_tv_allow_camera_man("tv_allow_camera_man", "1", 0x0, "Auto director allows spectators to become camera man");
// src: str "tv_log_director_events" (dyninit rva 0x702a0)
static ConVar g_tv_log_director_events("tv_log_director_events", "0", 0x0, "Log game events being considered by the director");
// src: str "debug_touchlinks" (dyninit rva 0x79b00)
static ConVar g_debug_touchlinks("debug_touchlinks", "0", 0x0, "Spew touch link activity");
// src: str "ent_steadystate_interval" (dyninit rva 0x7b320)
static ConVar g_ent_steadystate_interval("ent_steadystate_interval", "0.1", 0x0, "Rate at which entities can be trickled to players");
// src: str "ent_steadystate_batchsize" (dyninit rva 0x7b360)
static ConVar g_ent_steadystate_batchsize("ent_steadystate_batchsize", "20", 0x0, "Max number of entities to transmit to player");
// src: str "sv_clockcorrection_msecs" (dyninit rva 0x7b900)
static ConVar g_sv_clockcorrection_msecs("sv_clockcorrection_msecs", "60", 0x0, "The server tries to keep each player's m_nTickBase withing this many msecs of the server absolute tickcount");
// src: str "scene_forcecombined" (dyninit rva 0x80260)
static ConVar g_scene_forcecombined("scene_forcecombined", "0", 0x0, "When playing back, force use of combined .wav files even in english.");
// src: str "scene_maxcaptionradius" (dyninit rva 0x802a0)
static ConVar g_scene_maxcaptionradius("scene_maxcaptionradius", "1200", 0x0, "Only show closed captions if recipient is within this many units of speaking actor (0==disabled).");
// src: str "scene_clientplayback" (dyninit rva 0x802e0)
static ConVar g_scene_clientplayback("scene_clientplayback", "1", 0x0, "Play all vcds on the clients.");
// src: str "cc_norepeat" (dyninit rva 0x82980)
static ConVar g_cc_norepeat("cc_norepeat", "5", 0x0, "In multiplayer games, don't repeat captions more often than this many seconds.");
// src: str "sv_strict_notarget" (dyninit rva 0x87b90)
static ConVar g_sv_strict_notarget("sv_strict_notarget", "0", 0x0, "If set, notarget will cause entities to never think they are in the pvs");
// src: str "mp_tournament_whitelist" (dyninit rva 0x89fe0)
static ConVar g_mp_tournament_whitelist("mp_tournament_whitelist", "item_whitelist.txt", 0x0, "Specifies the item whitelist file to use.");
// src: str "entity_log_load_unserialize" (dyninit rva 0x92eb0)
static ConVar g_entity_log_load_unserialize("entity_log_load_unserialize", "0", 0x0, "Output unserialization of entities on map load. 0 - off, 1 - client/server, 2 - server, 3 - client");
