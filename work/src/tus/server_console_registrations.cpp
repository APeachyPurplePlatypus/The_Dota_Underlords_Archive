// server.dll: console variables and commands, one static per file-scope initialiser of the module. Names, defaults, help texts and flags are the values each initialiser
// loads (src: str). The commands are named as the CON_COMMAND macro of the public tier1/convar.h names them (<command>_command).
#include "source2/tier1/convar.h"

void On_dac_ignore_staging_files_Changed(IConVar* var, const char* pOldValue, float flOldValue); // src: server.dll:0x95180; guess: name
void CC_save(const CCommandContext& context, const CCommand& command); // src: server.dll:0x7319a0; guess: name
void CC_save_watchclass(const CCommandContext& context, const CCommand& command); // src: server.dll:0x73ad90; guess: name
int save_watchclass_CompletionFunc(const char* partial, CUtlVector<CUtlString>& commands); // src: server.dll:0x73a830; guess: name
void CC_ents(const CCommandContext& context, const CCommand& command); // src: server.dll:0x7494b0; guess: name
int ents_CompletionFunc(const char* partial, CUtlVector<CUtlString>& commands); // src: server.dll:0x748e60; guess: name
void CC_give(const CCommandContext& context, const CCommand& command); // src: server.dll:0x7fef80; guess: name
int give_CompletionFunc(const char* partial, CUtlVector<CUtlString>& commands); // src: server.dll:0x7feba0; guess: name
void On_commentary_Changed(IConVar* var, const char* pOldValue, float flOldValue); // src: server.dll:0x80d2c0; guess: name
void On_mp_timelimit_Changed(IConVar* var, const char* pOldValue, float flOldValue); // src: server.dll:0x899580; guess: name
void CC_listRecentNPCSpeech(const CCommandContext& context, const CCommand& command); // src: server.dll:0x947750; guess: name
void load_master_item_schema(const CCommandContext& context, const CCommand& command); // src: server.dll:0x9bdf50
void CC_Nav_AnalyzeScripted(const CCommandContext& context, const CCommand& command); // src: server.dll:0x9e1f20

static ConVar achievement_debug("achievement_debug", "0", 0x6000, "Turn on achievement debug msgs."); // server.dll:0x1000
static ConVar dac_ignore_staging_files("dac_ignore_staging_files", "1", 0x2002, "Set to 1 to NOT load the *_staging files", On_dac_ignore_staging_files_Changed); // server.dll:0x15260
static ConVar mp_tournament("mp_tournament", "0", 0x2100); // server.dll:0x51000
static ConVar sv_alternateticks("sv_alternateticks", "0", 0x40, "If set, server only simulates entities on even numbered ticks.\n"); // server.dll:0x51620
static ConVar steamworks_sessionid_server("steamworks_sessionid_server", "0", 0x2010, "The server session ID for the new steamworks gamestats."); // server.dll:0x5f770
static ConCommand save_command("save", CC_save, "Save Game", 0x20000); // server.dll:0x62a90
static ConCommand save_watchclass_command("save_watchclass", CC_save_watchclass, "Restrict spew to entities with matching classname", 0x0, save_watchclass_CompletionFunc); // server.dll:0x62e60
static ConCommand ents_command("ents", CC_ents, "List server entities, sorted by spawn group", 0x4, ents_CompletionFunc); // server.dll:0x63120
static ConVar chet_debug_idle("chet_debug_idle", "0", 0x4082, "If set one, many debug prints to help track down the TLK_IDLE issue. Set two for super verbose info"); // server.dll:0x65380
static ConVar rr_thenany_score_slop("rr_thenany_score_slop", "0.0", 0x4080, "When computing respondents for a 'THEN ANY' rule, all rule-matching scores within this much of the best score will be considered."); // server.dll:0x65660
static ConVar sv_allchat("sv_allchat", "1", 0x100, "Players can receive all other players' text chat, no death restrictions"); // server.dll:0x67360
static ConVar tv_show_allchat("tv_show_allchat", "1", 0x80000); // server.dll:0x685c0
static ConCommand give_command("give", CC_give, "Give item to player.\n\tArguments: <item_name>", 0x10000000, give_CompletionFunc); // server.dll:0x68ad0
static ConVar commentary("commentary", "0", 0x1000080, "Desired commentary mode state.", On_commentary_Changed); // server.dll:0x695c0
static ConVar skill("skill", "1", 0x1008080, "Game skill level (1-3).", true, 1.0f, true, 3.0f); // server.dll:0x6f330
static ConVar tv_delay("tv_delay", "120", 0x0, "SourceTV broadcast delay in seconds", true, 0.0f, true, 360.0f); // server.dll:0x701c0
static ConVar sv_noclipaccelerate("sv_noclipaccelerate", "5", 0x2180); // server.dll:0x76800
static ConVar mp_chattime("mp_chattime", "10", 0x2000, "amount of time players can chat after the game is over", true, 1.0f, true, 120.0f); // server.dll:0x770a0
static ConVar mp_timelimit("mp_timelimit", "0", 0x2100, "game time per map in minutes", On_mp_timelimit_Changed); // server.dll:0x77110
static ConVar nextlevel("nextlevel", "", 0x104, "If set to a valid map name, will change to this map during the next changelevel"); // server.dll:0x772e0
static ConVar spec_freeze_traveltime("spec_freeze_traveltime", "0.4", 0x6000, "Time taken to zoom in to frame a target in observer freeze cam.", true, 0.01f, false, 0.0f); // server.dll:0x7b0b0
static ConVar sv_maxunlag("sv_maxunlag", "1.0", 0x2, "Maximum lag compensation in seconds", true, 0.0f, true, 1.0f); // server.dll:0x7bf70
static ConVar sv_unlag_debug("sv_unlag_debug", "0", 0x6); // server.dll:0x7c170
static ConCommand listRecentNPCSpeech_command("listRecentNPCSpeech", CC_listRecentNPCSpeech, "Displays a list of the last 5 lines of speech from NPCs.", 0x20004); // server.dll:0x806b0
static ConCommand load_master_item_schema_command("load_master_item_schema", load_master_item_schema, "Reloads the item master schema.", 0x4016); // server.dll:0x89e50
static ConVar gc_secret_key("gc_secret_key", "", 0x20, "Secret key for authenticating with the GC\n"); // server.dll:0x8a7a0
static ConCommand nav_analyze_scripted_command("nav_analyze_scripted", CC_Nav_AnalyzeScripted, "commandline hook to run a nav_analyze and then quit.", 0x4014); // server.dll:0x8be40
