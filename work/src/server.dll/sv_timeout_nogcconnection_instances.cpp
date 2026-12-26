// Per-instance registration objects of module server.dll (convar_help): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>,
// DAT_<rva> are data objects whose contents are not recovered.

#include "source2/concommand_base.h"

// src: str "sv_timeout_nommupdate" (dyninit rva 0x3c770)
static ConVar g_sv_timeout_nommupdate("sv_timeout_nommupdate", "30", 0x2000, "If the GC hasn't sent an idle keep alive from the match maker in this many minutes, the server will restart");
// src: str "sv_timeout_matchforming" (dyninit rva 0x3c7b0)
static ConVar g_sv_timeout_matchforming("sv_timeout_matchforming", "5", 0x2000, "The GC has told this server that it is providing it a match but the server hasn't received the lobby in this many minutes so it should restart");
// src: str "sv_timeout_matchactive" (dyninit rva 0x3c7f0)
static ConVar g_sv_timeout_matchactive("sv_timeout_matchactive", "1440", 0x2000, "To prevent zombie matches, if a match has been active longer than this many minutes, it should be timed out and the server restarted");
// src: str "sv_timeout_random_range" (dyninit rva 0x3c830)
static ConVar g_sv_timeout_random_range("sv_timeout_random_range", "180", 0x2000, "The number of seconds to randomize the timeouts to help avoid the risk of all servers restarting at the same time");
// src: str "sv_enable_ranked_and_league_match_clock" (dyninit rva 0x3c870)
static ConVar g_sv_enable_ranked_and_league_match_clock("sv_enable_ranked_and_league_match_clock", "1", 0x2000, "Turn on match clock in ranked");
// src: str "sv_enable_unranked_match_clock" (dyninit rva 0x3c8b0)
static ConVar g_sv_enable_unranked_match_clock("sv_enable_unranked_match_clock", "1", 0x2000, "Turn on match clock in unranked");
// src: str "sv_private_lobby_match_clock" (dyninit rva 0x3c8f0)
static ConVar g_sv_private_lobby_match_clock("sv_private_lobby_match_clock", "casual", 0x2000, "Which match clock to use for private matches (casual, competitive, or none)");
// src: str "props_break_max_pieces_perframe" (dyninit rva 0x607e0)
static ConVar g_props_break_max_pieces_perframe("props_break_max_pieces_perframe", "16", 0x2000, "Maximum prop breakable piece count per frame (-1 = model default)");
// src: str "rr_debugrule" (dyninit rva 0x60b20)
static ConVar g_rr_debugrule("rr_debugrule", "", 0x2000, "If set to the name of the rule, that rule's score will be shown whenever a concept is passed into the response rules system.");
// src: str "rr_dumpresponses" (dyninit rva 0x60b60)
static ConVar g_rr_dumpresponses("rr_dumpresponses", "0", 0x2000, "Dump all response_rules.txt and rules (requires restart)");
// src: str "rr_debugresponseconcept" (dyninit rva 0x60ba0)
static ConVar g_rr_debugresponseconcept("rr_debugresponseconcept", "", 0x2000, "If set, rr_debugresponseconcept will print only responses testing for the specified concept");
// src: str "rr_debugresponses" (dyninit rva 0x60be0)
static ConVar g_rr_debugresponses("rr_debugresponses", "0", 0x2000, "Show verbose matching output (1 for simple, 2 for rule scoring, 3 for noisy). If set to 4, it will only show response success/failure for npc_selected NPCs.");
// src: str "rr_debugclassname" (dyninit rva 0x60c20)
static ConVar g_rr_debugclassname("rr_debugclassname", "", 0x2000, "If set, rr_debugclassname will print only response tests where 'classname' corresponds to this variable. Use to filter for a specific character.");
// src: str "rr_dacmode" (dyninit rva 0x60c60)
static ConVar g_rr_dacmode("rr_dacmode", "0", 0x2000, "If set to 1, enable special functionality for DAC");
// src: str "sv_autosave" (dyninit rva 0x62520)
static ConVar g_sv_autosave("sv_autosave", "1", 0x2000, "Set to 1 to autosave game on level transition. Does not affect autosave triggers.");
// src: str "mp_feetyawrate_max" (dyninit rva 0x65930)
static ConVar g_mp_feetyawrate_max("mp_feetyawrate_max", "360", 0x2000, "How many degrees per second that we can turn our feet or upper body when we're outside the max body yaw.");
// src: str "vr_hand_left_attachment_rotation" (dyninit rva 0x65c90)
static ConVar g_vr_hand_left_attachment_rotation("vr_hand_left_attachment_rotation", "0 0 0", 0x2000, "Rotation offset from the base Attachment point (for testing)");
// src: str "vr_hand_right_attachment_offset" (dyninit rva 0x65cd0)
static ConVar g_vr_hand_right_attachment_offset("vr_hand_right_attachment_offset", "0 0 0", 0x2000, "Rotation offset from the base Attachment point (for testing)");
// src: str "sv_tracereffects_limit_general" (dyninit rva 0x664e0)
static ConVar g_sv_tracereffects_limit_general("sv_tracereffects_limit_general", "15", 0x2000, "Limits the number of visible tracers per frame");
// src: str "sv_debug_player_use" (dyninit rva 0x67740)
static ConVar g_sv_debug_player_use("sv_debug_player_use", "0", 0x2000, "Visualizes +use logic. Green cross=trace success, Red cross=trace too far, Green box=radius success");
// src: str "smoothstairs" (dyninit rva 0x677c0)
static ConVar g_smoothstairs("smoothstairs", "1", 0x2000, "Smooth player eye z coordinate when traversing stairs.");
// src: str "sv_client_min_interp_ratio" (dyninit rva 0x6f5e0)
static ConVar g_sv_client_min_interp_ratio("sv_client_min_interp_ratio", "-1", 0x2000, "This can be used to limit the value of cl_interp_ratio for connected clients (only while they are connected).\n              -1 = let clients set cl_interp_ratio to anything\n any other value = set minimum value for cl_interp_ratio");
// src: str "sv_client_max_interp_ratio" (dyninit rva 0x6f620)
static ConVar g_sv_client_max_interp_ratio("sv_client_max_interp_ratio", "5", 0x2000, "This can be used to limit the value of cl_interp_ratio for connected clients (only while they are connected). If sv_client_min_interp_ratio is -1, then this cvar has no effect.");
// src: str "mp_allowspectators" (dyninit rva 0x6fac0)
static ConVar g_mp_allowspectators("mp_allowspectators", "1.0", 0x2000, "toggles whether the server allows spectator mode or not");
// src: str "sv_turbophysics" (dyninit rva 0x774b0)
static ConVar g_sv_turbophysics("sv_turbophysics", "0", 0x2000, "Turns on turbo physics");
// src: str "ragdoll_prop_sleepaftertime" (dyninit rva 0x79fb0)
static ConVar g_ragdoll_prop_sleepaftertime("ragdoll_prop_sleepaftertime", "4", 0x2000, "After this many seconds of being basically stationary, the ragdoll will go to sleep.");
// src: str "ragdoll_prop_settle" (dyninit rva 0x79ff0)
static ConVar g_ragdoll_prop_settle("ragdoll_prop_settle", "1", 0x2000, "Enable more aggressive ragdoll settling");
// src: str "ragdoll_visualize_creation_skeleton" (dyninit rva 0x7a030)
static ConVar g_ragdoll_visualize_creation_skeleton("ragdoll_visualize_creation_skeleton", "0", 0x2000, "");
// src: str "ragdoll_visualize_targetpose" (dyninit rva 0x7a070)
static ConVar g_ragdoll_visualize_targetpose("ragdoll_visualize_targetpose", "0", 0x2000, "");
// src: str "ragdoll_validate_targetpose" (dyninit rva 0x7a0b0)
static ConVar g_ragdoll_validate_targetpose("ragdoll_validate_targetpose", "1", 0x2000, "");
// src: str "sv_bonus_challenge" (dyninit rva 0x7b120)
static ConVar g_sv_bonus_challenge("sv_bonus_challenge", "0", 0x2000, "Set to values other than 0 to select a bonus map challenge type.");
// src: str "vr_hand_velocity_window" (dyninit rva 0x7e390)
static ConVar g_vr_hand_velocity_window("vr_hand_velocity_window", "0.4f", 0x2000, "");
// src: str "vr_hand_left_offset_origin" (dyninit rva 0x7e560)
static ConVar g_vr_hand_left_offset_origin("vr_hand_left_offset_origin", "-4.88 0.56 -0.33", 0x2000, "HACK: Manual offset for windows MR controllers");
// src: str "vr_hand_right_offset_origin" (dyninit rva 0x7e5a0)
static ConVar g_vr_hand_right_offset_origin("vr_hand_right_offset_origin", "-4.88 -0.65 -0.36", 0x2000, "HACK: Manual offset for windows MR controllers");
// src: str "vr_hand_left_offset_angles" (dyninit rva 0x7e5e0)
static ConVar g_vr_hand_left_offset_angles("vr_hand_left_offset_angles", "44.43 -14.46 -7.10", 0x2000, "HACK: Manual offset for windows MR controllers");
// src: str "vr_hand_right_offset_angles" (dyninit rva 0x7e620)
static ConVar g_vr_hand_right_offset_angles("vr_hand_right_offset_angles", "45.12 11.40 4.16", 0x2000, "HACK: Manual offset for windows MR controllers");
// src: str "ragdoll_sleepaftertime" (dyninit rva 0x7f930)
static ConVar g_ragdoll_sleepaftertime("ragdoll_sleepaftertime", "5", 0x2000, "After this many seconds of being basically stationary, the ragdoll will go to sleep.");
// src: str "scene_print" (dyninit rva 0x80e20)
static ConVar g_scene_print("scene_print", "0", 0x2000, "When playing back a scene, print timing and event info to console.");
// src: str "scene_clientflex" (dyninit rva 0x80e60)
static ConVar g_scene_clientflex("scene_clientflex", "1", 0x2000, "Do client side flex animation.");
// src: str "sv_soundemitter_trace" (dyninit rva 0x82900)
static ConVar g_sv_soundemitter_trace("sv_soundemitter_trace", "-1", 0x2000, "Show all EmitSound calls including their symbolic name and the actual wave file they resolved to. (-1 = for nobody, 0 = for everybody, n = for one entity)\n");
// src: str "cc_showmissing" (dyninit rva 0x82940)
static ConVar g_cc_showmissing("cc_showmissing", "0", 0x2000, "Show missing closecaption entries.");
// src: str "soundpatch_captionlength" (dyninit rva 0x82cb0)
static ConVar g_soundpatch_captionlength("soundpatch_captionlength", "2.0", 0x2000, "How long looping soundpatch captions should display for.");
// src: str "nav_drag_selection_volume_zmax_offset" (dyninit rva 0x8cb40)
static ConVar g_nav_drag_selection_volume_zmax_offset("nav_drag_selection_volume_zmax_offset", "32", 0x2000, "The offset of the nav drag volume top from center");
// src: str "nav_drag_selection_volume_zmin_offset" (dyninit rva 0x8cb80)
static ConVar g_nav_drag_selection_volume_zmin_offset("nav_drag_selection_volume_zmin_offset", "32", 0x2000, "The offset of the nav drag volume bottom from center");
