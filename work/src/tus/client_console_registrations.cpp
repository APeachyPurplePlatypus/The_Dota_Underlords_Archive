// client.dll: console variables and commands, one static per file-scope initialiser of the module. Names, defaults, help texts and flags are the values each initialiser
// loads (src: str). The commands are named as the CON_COMMAND macro of the public tier1/convar.h names them (<command>_command).
#include "source2/tier1/convar.h"

void On_dac_show_localization_errors_Changed(IConVar* var, const char* pOldValue, float flOldValue); // src: client.dll:0x178b20; guess: name
void OnIgnoreStagingFilesChanged(IConVar* var, const char* pOldValue, float flOldValue); // src: client.dll:0x69ae60
void ConCmd_ar_fade_in(const CCommandContext& context, const CCommand& command); // src: client.dll:0x748ee0
void CC_playsoundscape(const CCommandContext& context, const CCommand& command); // src: client.dll:0x809480; guess: name
int playsoundscape_CompletionFunc(const char* partial, CUtlVector<CUtlString>& commands); // src: client.dll:0x809230; guess: name
void ConCmd_vr_haptics_play_effect_number(const CCommandContext& context, const CCommand& command); // src: client.dll:0x83a750
void CC_econ_show_items_with_tag(const CCommandContext& context, const CCommand& command); // src: client.dll:0x919df0; guess: name

static ConVar dac_show_localization_errors("dac_show_localization_errors", "1", 0x2, "", On_dac_show_localization_errors_Changed); // client.dll:0x13de0
static ConVar sv_alternateticks("sv_alternateticks", "0", 0x40, "If set, server only simulates entities on even numbered ticks.\n"); // client.dll:0x21600
static ConVar dac_debug_simplify_view("dac_debug_simplify_view", "0", 0xa); // client.dll:0x36bb0
static ConVar dac_ignore_staging_files("dac_ignore_staging_files", "1", 0x2002, "Set to 1 to NOT load the *_staging files", OnIgnoreStagingFilesChanged); // client.dll:0x37720
static ConVar dac_keybindings_cloud_disable("dac_keybindings_cloud_disable", "1", 0x1); // client.dll:0x38550
static ConCommand ar_fade_in_command("ar_fade_in", ConCmd_ar_fade_in, "Fade In AR", 0x10); // client.dll:0x3bf10
static ConVar spec_freeze_traveltime("spec_freeze_traveltime", "0.4", 0x6000, "Time taken to zoom in to frame a target in observer freeze cam.", true, 0.01f, false, 0.0f); // client.dll:0x416d0
static ConCommand playsoundscape_command("playsoundscape", CC_playsoundscape, "Forces a soundscape to play", 0x4000, playsoundscape_CompletionFunc); // client.dll:0x457f0
static ConCommand vr_haptics_play_effect_number_command("vr_haptics_play_effect_number", ConCmd_vr_haptics_play_effect_number, "Plays a specified haptic effect by index (vr_haptics_list_effects)", 0x4008); // client.dll:0x4bb60
static ConVar mp_chattime("mp_chattime", "10", 0x2000, "amount of time players can chat after the game is over", true, 1.0f, true, 120.0f); // client.dll:0x50cb0
static ConCommand econ_show_items_with_tag_command("econ_show_items_with_tag", CC_econ_show_items_with_tag, "Lists the item definitions that have a specified tag.", 0x8); // client.dll:0x5f750
static ConVar store_version("store_version", "1", 0x98, "Which version of the store to display."); // client.dll:0x5f7e0
