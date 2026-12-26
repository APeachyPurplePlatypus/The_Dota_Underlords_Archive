// Per-instance registration objects of module server.dll (concmd): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>.

#include "source2/concommand_base.h"

void FUN_00095180(const CCommandContext& context, const CCommand& command);
void FUN_001a42d0(const CCommandContext& context, const CCommand& command);
void FUN_001a4380(const CCommandContext& context, const CCommand& command);
void FUN_001a43e0(const CCommandContext& context, const CCommand& command);
void FUN_001cbf60(const CCommandContext& context, const CCommand& command);
void FUN_002a85c0(const CCommandContext& context, const CCommand& command);
void FUN_002acc50(const CCommandContext& context, const CCommand& command);
void FUN_002ad070(const CCommandContext& context, const CCommand& command);
void FUN_0031ff20(const CCommandContext& context, const CCommand& command);
void FUN_0031ffd0(const CCommandContext& context, const CCommand& command);
void FUN_00320120(const CCommandContext& context, const CCommand& command);
void FUN_003201e0(const CCommandContext& context, const CCommand& command);
void FUN_00322900(const CCommandContext& context, const CCommand& command);
void FUN_003ff660(const CCommandContext& context, const CCommand& command);
void FUN_003ff690(const CCommandContext& context, const CCommand& command);
void FUN_003ffd90(const CCommandContext& context, const CCommand& command);
void FUN_003fff80(const CCommandContext& context, const CCommand& command);
void FUN_00400170(const CCommandContext& context, const CCommand& command);
void FUN_00400c30(const CCommandContext& context, const CCommand& command);
void FUN_00400da0(const CCommandContext& context, const CCommand& command);
void FUN_00400f10(const CCommandContext& context, const CCommand& command);
void FUN_004010f0(const CCommandContext& context, const CCommand& command);
void FUN_0040e890(const CCommandContext& context, const CCommand& command);
void FUN_006ec490(const CCommandContext& context, const CCommand& command);
void FUN_006ec4e0(const CCommandContext& context, const CCommand& command);
void FUN_00731b50(const CCommandContext& context, const CCommand& command);
void FUN_00731be0(const CCommandContext& context, const CCommand& command);
void FUN_00731c70(const CCommandContext& context, const CCommand& command);
void FUN_00731cd0(const CCommandContext& context, const CCommand& command);
void FUN_00731d40(const CCommandContext& context, const CCommand& command);
void FUN_0073ae90(const CCommandContext& context, const CCommand& command);
void FUN_007dc7c0(const CCommandContext& context, const CCommand& command);
void FUN_007ffd10(const CCommandContext& context, const CCommand& command);
void FUN_0081c0b0(const CCommandContext& context, const CCommand& command);
void FUN_0081c170(const CCommandContext& context, const CCommand& command);
void FUN_00861f80(const CCommandContext& context, const CCommand& command);
void FUN_00865110(const CCommandContext& context, const CCommand& command);
void FUN_00867b20(const CCommandContext& context, const CCommand& command);
void FUN_0086e210(const CCommandContext& context, const CCommand& command);
void FUN_008b15d0(const CCommandContext& context, const CCommand& command);
void FUN_008f35b0(const CCommandContext& context, const CCommand& command);
void FUN_00916c20(const CCommandContext& context, const CCommand& command);
void FUN_0092bab0(const CCommandContext& context, const CCommand& command);
void FUN_0092d2f0(const CCommandContext& context, const CCommand& command);
void FUN_009478a0(const CCommandContext& context, const CCommand& command);
void FUN_00956ac0(const CCommandContext& context, const CCommand& command);
void FUN_009607e0(const CCommandContext& context, const CCommand& command);
void FUN_0098c4f0(const CCommandContext& context, const CCommand& command);
void FUN_009dc8b0(const CCommandContext& context, const CCommand& command);
void FUN_00a04480(const CCommandContext& context, const CCommand& command);

// src: str "dac_kill_player_next_combat" (dyninit rva 0x15f60)
static ConCommand g_dac_kill_player_next_combat("dac_kill_player_next_combat", FUN_001a4380, "Next combat, the player will take 100 damage", 0x0, nullptr);
// src: str "dac_injure_player" (dyninit rva 0x15fb0)
static ConCommand g_dac_injure_player("dac_injure_player", FUN_001a43e0, "Reduce the health of a player by..", 0x0, nullptr);
// src: str "dac_status" (dyninit rva 0x16170)
static ConCommand g_dac_status("dac_status", FUN_001cbf60, "Dumps the current state of the match to the console", 0x0, nullptr);
// src: str "dump_modifier_list" (dyninit rva 0x36e10)
static ConCommand g_dump_modifier_list("dump_modifier_list", FUN_002a85c0, "Dumps all modifiers that exist in the game", 0x0, nullptr);
// src: str "dac_server_msg_report" (dyninit rva 0x36fe0)
static ConCommand g_dac_server_msg_report("dac_server_msg_report", FUN_002acc50, "Lists all the stats regarding the raw network sends for the current game", 0x0, nullptr);
// src: str "dac_server_net_buffer_report" (dyninit rva 0x37030)
static ConCommand g_dac_server_net_buffer_report("dac_server_net_buffer_report", FUN_002ad070, "Lists all the stats regarding the net buffers associated with this game", 0x0, nullptr);
// src: str "server_gc_status" (dyninit rva 0x3cad0)
static ConCommand g_server_gc_status("server_gc_status", FUN_0031ff20, "Check status of connection to the GC", 0x0, nullptr);
// src: str "server_dump_lobby" (dyninit rva 0x3cb20)
static ConCommand g_server_dump_lobby("server_dump_lobby", FUN_0031ffd0, "Prints server lobby object", 0x0, nullptr);
// src: str "server_dump_state" (dyninit rva 0x3cb70)
static ConCommand g_server_dump_state("server_dump_state", FUN_00320120, "Prints current server state", 0x0, nullptr);
// src: str "server_test_crash" (dyninit rva 0x3cbc0)
static ConCommand g_server_test_crash("server_test_crash", FUN_003201e0, "Crashes the server to test crash detection and minidumps", 0x0, nullptr);
// src: str "server_dump_signout" (dyninit rva 0x3cd10)
static ConCommand g_server_dump_signout("server_dump_signout", FUN_00322900, "Dumps informaiton about the current signout system", 0x0, nullptr);
// src: str "phys_dump_intersection_controller" (dyninit rva 0x576d0)
static ConCommand g_phys_dump_intersection_controller("phys_dump_intersection_controller", FUN_003ff660, "Dump intersection controller status", 0x0, nullptr);
// src: str "phys_list" (dyninit rva 0x57720)
static ConCommand g_phys_list("phys_list", FUN_003ff690, "List all physics component contents of every entity in the game;\n    -stream [1|0] : initiate|terminate streaming to physics debugger\n    -allents: include non-physical entities\n    -classes: print class names\n    -sdk    : Rubikon build\n    -world  : current state of the world\n    -world -touch: list body pairs (bodies in contact)\n    -world -save <name>: save world to a file\n    -world -mem: memory dump\n    -world -snapshots: Start/Stop dumping snapshots of the world into the current directory\n    -world -profiletraces: ProfileRecordedTraces\n    -world -agg: current aggregate data registry (loaded resources)\n", 0x0, nullptr);
// src: str "phys_sleep" (dyninit rva 0x57770)
static ConCommand g_phys_sleep("phys_sleep", FUN_003ffd90, "Put all physics in all the worlds to sleep", 0x0, nullptr);
// src: str "phys_wakeup" (dyninit rva 0x577c0)
static ConCommand g_phys_wakeup("phys_wakeup", FUN_003fff80, "Wake all physics objects in the Main physics up", 0x0, nullptr);
// src: str "ray_bench" (dyninit rva 0x57810)
static ConCommand g_ray_bench("ray_bench", FUN_00400170, "Load the rays and run the benchmark", 0x0, nullptr);
// src: str "physics_highlight_active" (dyninit rva 0x57870)
static ConCommand g_physics_highlight_active("physics_highlight_active", FUN_00400c30, "Turns on the absbox for all active physics objects.\n  0 : un-highlight.\n", 0x0, nullptr);
// src: str "physics_report_active" (dyninit rva 0x578c0)
static ConCommand g_physics_report_active("physics_report_active", FUN_00400da0, "Lists all active physics objects\n  -more : extra info\n", 0x0, nullptr);
// src: str "physics_add_test" (dyninit rva 0x57920)
static ConCommand g_physics_add_test("physics_add_test", FUN_00400f10, "add test object", 0x0, nullptr);
// src: str "physics_remove_test" (dyninit rva 0x57970)
static ConCommand g_physics_remove_test("physics_remove_test", FUN_004010f0, "remove test object", 0x0, nullptr);
// src: str "script_help2" (dyninit rva 0x58780)
static ConCommand g_script_help2("script_help2", FUN_0040e890, "Output help for script functions suitable for auto-completion", 0x0, nullptr);
// src: str "rr_findrules" (dyninit rva 0x60fb0)
static ConCommand g_rr_findrules("rr_findrules", FUN_006ec490, "Search and list rules by substring.", 0x0, nullptr);
// src: str "rr_findrules_verbose" (dyninit rva 0x61000)
static ConCommand g_rr_findrules_verbose("rr_findrules_verbose", FUN_006ec4e0, "Search and list rules by substring.", 0x0, nullptr);
// src: str "autosavedangerous" (dyninit rva 0x62ae0)
static ConCommand g_autosavedangerous("autosavedangerous", FUN_00731b50, "AutoSaveDangerous", 0x0, nullptr);
// src: str "autosave" (dyninit rva 0x62b30)
static ConCommand g_autosave("autosave", FUN_00731be0, "Autosave", 0x0, nullptr);
// src: str "autosavedangerousissafe" (dyninit rva 0x62b80)
static ConCommand g_autosavedangerousissafe("autosavedangerousissafe", FUN_00731c70, "", 0x0, nullptr);
// src: str "save_finish_async" (dyninit rva 0x62bd0)
static ConCommand g_save_finish_async("save_finish_async", FUN_00731cd0, "", 0x0, nullptr);
// src: str "save_showelapsedtime" (dyninit rva 0x62c20)
static ConCommand g_save_showelapsedtime("save_showelapsedtime", FUN_00731d40, "display up-to-date elapsed play time", 0x0, nullptr);
// src: str "save_watchentity" (dyninit rva 0x62eb0)
static ConCommand g_save_watchentity("save_watchentity", FUN_0073ae90, "Restrict spew to entity index", 0x0, nullptr);
// src: str "ent_cancelpendingentfires" (dyninit rva 0x66b90)
static ConCommand g_ent_cancelpendingentfires("ent_cancelpendingentfires", FUN_007dc7c0, "Cancels all ent_fire created outputs that are currently waiting for their delay to expire.", 0x0, nullptr);
// src: str "use" (dyninit rva 0x68c10)
static ConCommand g_use("use", FUN_007ffd10, "Use a particular weapon\t\nArguments: <weapon_name>", 0x0, nullptr);
// src: str "dbghist_addline" (dyninit rva 0x6ae40)
static ConCommand g_dbghist_addline("dbghist_addline", FUN_0081c0b0, "Add a line to the debug history. Format: <category id> <line>", 0x0, nullptr);
// src: str "dbghist_dump" (dyninit rva 0x6ae90)
static ConCommand g_dbghist_dump("dbghist_dump", FUN_0081c170, "Dump the debug history to the console. Format: <category id>\n    Categories:\n     0: Entity I/O\n     1: AI Decisions\n     2: Scene Print\n     3: Alyx Blind\n     4: Log of damage done to player\n\t 5: Player Teleport\n", 0x0, nullptr);
// src: str "_resetgamestats" (dyninit rva 0x6f9f0)
static ConCommand g__resetgamestats("_resetgamestats", FUN_00861f80, "Erases current game stats and writes out a blank stats file", 0x0, nullptr);
// src: str "dump_globals" (dyninit rva 0x6fe80)
static ConCommand g_dump_globals("dump_globals", FUN_00865110, "Dump all global entities/states", 0x0, nullptr);
// src: str "sv_clearhinthistory" (dyninit rva 0x70160)
static ConCommand g_sv_clearhinthistory("sv_clearhinthistory", FUN_00867b20, "Clear memory of server side hints displayed to the player.", 0x0, nullptr);
// src: str "tv_msg" (dyninit rva 0x70350)
static ConCommand g_tv_msg("tv_msg", FUN_0086e210, "Send a screen message to all clients.", 0x0, nullptr);
// src: str "physics_debug_entity" (dyninit rva 0x79830)
static ConCommand g_physics_debug_entity("physics_debug_entity", FUN_008b15d0, "Dumps debug info for an entity", 0x0, nullptr);
// src: str "mp_disable_autokick" (dyninit rva 0x7bbb0)
static ConCommand g_mp_disable_autokick("mp_disable_autokick", FUN_008f35b0, "Prevents a userid from being auto-kicked", 0x0, nullptr);
// src: str "vr_swap_logical_hands" (dyninit rva 0x7e050)
static ConCommand g_vr_swap_logical_hands("vr_swap_logical_hands", FUN_00916c20, "Swaps which hand is considered 'primary' and 'secondary' (ie. dominant/off-hand)", 0x0, nullptr);
// src: str "ent_characterize" (dyninit rva 0x7f720)
static ConCommand g_ent_characterize("ent_characterize", FUN_0092bab0, "Spew PVS debug info for entity", 0x0, nullptr);
// src: str "sv_querycache_stats" (dyninit rva 0x7f800)
static ConCommand g_sv_querycache_stats("sv_querycache_stats", FUN_0092d2f0, "Display status of the query cache (client only)", 0x0, nullptr);
// src: str "scene_flush" (dyninit rva 0x80700)
static ConCommand g_scene_flush("scene_flush", FUN_009478a0, "Flush all .vcds from the cache and reload from disk.", 0x0, nullptr);
// src: str "sv_save_session_persisters" (dyninit rva 0x81930)
static ConCommand g_sv_save_session_persisters("sv_save_session_persisters", FUN_00095180, "Saves session persister data immediately.", 0x0, nullptr);
// src: str "report_soundpatch" (dyninit rva 0x83050)
static ConCommand g_report_soundpatch("report_soundpatch", FUN_00956ac0, "reports sound patch count", 0x0, nullptr);
// src: str "soundscape_flush" (dyninit rva 0x841c0)
static ConCommand g_soundscape_flush("soundscape_flush", FUN_009607e0, "Flushes the server & client side soundscapes", 0x0, nullptr);
// src: str "server_game_time" (dyninit rva 0x87be0)
static ConCommand g_server_game_time("server_game_time", FUN_0098c4f0, "Gives the game time in seconds (server's curtime)", 0x0, nullptr);
// src: str "sv_dev_simulate_gcdown" (dyninit rva 0x8a750)
static ConCommand g_sv_dev_simulate_gcdown("sv_dev_simulate_gcdown", FUN_009dc8b0, "<state> Turn on/off simulated GC communications failure (GC is down in a way that we know it is down)", 0x0, nullptr);
// src: str "nav_switch" (dyninit rva 0x8dec0)
static ConCommand g_nav_switch("nav_switch", FUN_00a04480, "Switches to navmesh for the specified spawngroup", 0x0, nullptr);
// src: str "dac_kill_player" (dyninit rva 0x15f10)
static ConCommand g_dac_kill_player("dac_kill_player", FUN_001a42d0, "Set the health of a player to 0.", 0x0, nullptr);
