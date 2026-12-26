// Per-instance registration objects of module client.dll (convar_help): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>,
// DAT_<rva> are data objects whose contents are not recovered.

#include "source2/concommand_base.h"

// src: str "vr_hud_dist" (dyninit rva 0x1f40)
static ConVar g_vr_hud_dist("vr_hud_dist", "24", 0x2000, "distance from the player to the hud");
// src: str "vr_text_hmdattach_offset" (dyninit rva 0x29e0)
static ConVar g_vr_text_hmdattach_offset("vr_text_hmdattach_offset", "15 0 0", 0x2000, "");
// src: str "vr_text_handattach_offset" (dyninit rva 0x2a20)
static ConVar g_vr_text_handattach_offset("vr_text_handattach_offset", "0 0 8", 0x2000, "");
// src: str "props_break_max_pieces_perframe" (dyninit rva 0x2f3e0)
static ConVar g_props_break_max_pieces_perframe("props_break_max_pieces_perframe", "16", 0x2000, "Maximum prop breakable piece count per frame (-1 = model default)");
// src: str "rr_debugrule" (dyninit rva 0x2f500)
static ConVar g_rr_debugrule("rr_debugrule", "", 0x2000, "If set to the name of the rule, that rule's score will be shown whenever a concept is passed into the response rules system.");
// src: str "rr_dumpresponses" (dyninit rva 0x2f540)
static ConVar g_rr_dumpresponses("rr_dumpresponses", "0", 0x2000, "Dump all response_rules.txt and rules (requires restart)");
// src: str "rr_debugresponseconcept" (dyninit rva 0x2f580)
static ConVar g_rr_debugresponseconcept("rr_debugresponseconcept", "", 0x2000, "If set, rr_debugresponseconcept will print only responses testing for the specified concept");
// src: str "rr_debugresponses" (dyninit rva 0x2f5c0)
static ConVar g_rr_debugresponses("rr_debugresponses", "0", 0x2000, "Show verbose matching output (1 for simple, 2 for rule scoring, 3 for noisy). If set to 4, it will only show response success/failure for npc_selected NPCs.");
// src: str "rr_debugclassname" (dyninit rva 0x2f600)
static ConVar g_rr_debugclassname("rr_debugclassname", "", 0x2000, "If set, rr_debugclassname will print only response tests where 'classname' corresponds to this variable. Use to filter for a specific character.");
// src: str "rr_dacmode" (dyninit rva 0x2f640)
static ConVar g_rr_dacmode("rr_dacmode", "0", 0x2000, "If set to 1, enable special functionality for DAC");
// src: str "mp_feetyawrate_max" (dyninit rva 0x3eff0)
static ConVar g_mp_feetyawrate_max("mp_feetyawrate_max", "360", 0x2000, "How many degrees per second that we can turn our feet or upper body when we're outside the max body yaw.");
// src: str "vr_hand_left_attachment_rotation" (dyninit rva 0x3f150)
static ConVar g_vr_hand_left_attachment_rotation("vr_hand_left_attachment_rotation", "0 0 0", 0x2000, "Rotation offset from the base Attachment point (for testing)");
// src: str "vr_hand_right_attachment_offset" (dyninit rva 0x3f190)
static ConVar g_vr_hand_right_attachment_offset("vr_hand_right_attachment_offset", "0 0 0", 0x2000, "Rotation offset from the base Attachment point (for testing)");
// src: str "sv_tracereffects_limit_general" (dyninit rva 0x3f240)
static ConVar g_sv_tracereffects_limit_general("sv_tracereffects_limit_general", "15", 0x2000, "Limits the number of visible tracers per frame");
// src: str "sv_debug_player_use" (dyninit rva 0x3f720)
static ConVar g_sv_debug_player_use("sv_debug_player_use", "0", 0x2000, "Visualizes +use logic. Green cross=trace success, Red cross=trace too far, Green box=radius success");
// src: str "smoothstairs" (dyninit rva 0x3f7e0)
static ConVar g_smoothstairs("smoothstairs", "1", 0x2000, "Smooth player eye z coordinate when traversing stairs.");
// src: str "mp_forcecamera" (dyninit rva 0x4e2a0)
static ConVar g_mp_forcecamera("mp_forcecamera", "0", 0x2000, "Restricts spectator modes for dead players");
// src: str "mp_allowspectators" (dyninit rva 0x4e2e0)
static ConVar g_mp_allowspectators("mp_allowspectators", "1.0", 0x2000, "toggles whether the server allows spectator mode or not");
// src: str "sv_turbophysics" (dyninit rva 0x50ee0)
static ConVar g_sv_turbophysics("sv_turbophysics", "0", 0x2000, "Turns on turbo physics");
// src: str "vr_hand_velocity_window" (dyninit rva 0x54000)
static ConVar g_vr_hand_velocity_window("vr_hand_velocity_window", "0.4f", 0x2000, "");
// src: str "ragdoll_sleepaftertime" (dyninit rva 0x546e0)
static ConVar g_ragdoll_sleepaftertime("ragdoll_sleepaftertime", "5", 0x2000, "After this many seconds of being basically stationary, the ragdoll will go to sleep.");
// src: str "scene_print" (dyninit rva 0x54b10)
static ConVar g_scene_print("scene_print", "0", 0x2000, "When playing back a scene, print timing and event info to console.");
// src: str "scene_clientflex" (dyninit rva 0x54b50)
static ConVar g_scene_clientflex("scene_clientflex", "1", 0x2000, "Do client side flex animation.");
// src: str "sv_soundemitter_trace" (dyninit rva 0x56430)
static ConVar g_sv_soundemitter_trace("sv_soundemitter_trace", "-1", 0x2000, "Show all EmitSound calls including their symbolic name and the actual wave file they resolved to. (-1 = for nobody, 0 = for everybody, n = for one entity)\n");
// src: str "cc_showmissing" (dyninit rva 0x56470)
static ConVar g_cc_showmissing("cc_showmissing", "0", 0x2000, "Show missing closecaption entries.");
// src: str "soundpatch_captionlength" (dyninit rva 0x56500)
static ConVar g_soundpatch_captionlength("soundpatch_captionlength", "2.0", 0x2000, "How long looping soundpatch captions should display for.");
