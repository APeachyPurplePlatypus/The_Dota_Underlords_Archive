// Per-instance registration objects of module client.dll (convar_help): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>,
// DAT_<rva> are data objects whose contents are not recovered.

#include "source2/concommand_base.h"

// src: str "env_clock_timescale" (dyninit rva 0x21ab0)
static ConVar g_env_clock_timescale("env_clock_timescale", "1.0", 0x2002, "Speed up or slow down the env_clock rate");
// src: str "timeofday_thinkinterval" (dyninit rva 0x231a0)
static ConVar g_timeofday_thinkinterval("timeofday_thinkinterval", "1.0", 0x2002, "How often should we run the Think() function for CEnvTimeOfDay2\?");
// src: str "sv_pushaway_clientside_size" (dyninit rva 0x2f3a0)
static ConVar g_sv_pushaway_clientside_size("sv_pushaway_clientside_size", "15", 0x2002, "Minimum size of pushback objects");
// src: str "cl_anim_sequence_transitioner" (dyninit rva 0x30070)
static ConVar g_cl_anim_sequence_transitioner("cl_anim_sequence_transitioner", "1", 0x2002, "Enable animation sequence transitioner.");
// src: str "animgraph_enable" (dyninit rva 0x300b0)
static ConVar g_animgraph_enable("animgraph_enable", "1", 0x2002, "Enable animation graph");
// src: str "animgraph_update" (dyninit rva 0x300f0)
static ConVar g_animgraph_update("animgraph_update", "1", 0x2002, "Update the animation graph");
// src: str "anim_state_graph_test" (dyninit rva 0x30340)
static ConVar g_anim_state_graph_test("anim_state_graph_test", "1", 0x2002, "Enable new style animation transition graph system.");
// src: str "ik_decay_hip_offset_after_x_seconds" (dyninit rva 0x303c0)
static ConVar g_ik_decay_hip_offset_after_x_seconds("ik_decay_hip_offset_after_x_seconds", "0.2", 0x2002, "");
// src: str "npc_height_adjust" (dyninit rva 0x30660)
static ConVar g_npc_height_adjust("npc_height_adjust", "1", 0x2002, "Enable test mode for ik height adjustment");
// src: str "force_npc_height" (dyninit rva 0x306a0)
static ConVar g_force_npc_height("force_npc_height", "-1", 0x2002, "Force the height to something.  -1 to ignore");
// src: str "anim_noposeparameters" (dyninit rva 0x30bb0)
static ConVar g_anim_noposeparameters("anim_noposeparameters", "0", 0x2002, "If set, all pose parameters on client/server are forced to neutral value");
// src: str "replay_pause" (dyninit rva 0x34950)
static ConVar g_replay_pause("replay_pause", "0", 0x2002, "When set, the replay will stop advancing");
// src: str "replay_single_step" (dyninit rva 0x34990)
static ConVar g_replay_single_step("replay_single_step", "0", 0x2002, "When set, the replay will advance one command and then reset this convar");
// src: str "replay_time_scale" (dyninit rva 0x349d0)
static ConVar g_replay_time_scale("replay_time_scale", "1.0", 0x2002, "Controls the rate of replay playback when playing back at normal time");
// src: str "replay_max_time_interval_ms" (dyninit rva 0x34a10)
static ConVar g_replay_max_time_interval_ms("replay_max_time_interval_ms", "0", 0x2002, "When set, the maximum delay between two updates will be set to this value");
// src: str "cv_collect_assert_stack_for_gc" (dyninit rva 0x37190)
static ConVar g_cv_collect_assert_stack_for_gc("cv_collect_assert_stack_for_gc", "0", 0x2002, "When enabled and collecting asserts for the GC, this will generate stacks for the asserts");
// src: str "dev_fake_mmr_level_score" (dyninit rva 0x37260)
static ConVar g_dev_fake_mmr_level_score("dev_fake_mmr_level_score", "-1", 0x2002, "If >= 0, fake MMR level score.");
// src: str "dev_fake_turbo_mmr_level_score" (dyninit rva 0x372a0)
static ConVar g_dev_fake_turbo_mmr_level_score("dev_fake_turbo_mmr_level_score", "-1", 0x2002, "If >= 0, fake turbo MMR level score.");
// src: str "ik_debug_groundtraces" (dyninit rva 0x3d930)
static ConVar g_ik_debug_groundtraces("ik_debug_groundtraces", "0", 0x2002, "Show IK trace related details");
// src: str "ik_debug_adjusted_groundheight" (dyninit rva 0x3d970)
static ConVar g_ik_debug_adjusted_groundheight("ik_debug_adjusted_groundheight", "0", 0x2002, "Show the floor height that we'd adjust based on ground IK rules.");
// src: str "skeleton_instance_lod_optimization" (dyninit rva 0x3deb0)
static ConVar g_skeleton_instance_lod_optimization("skeleton_instance_lod_optimization", "0", 0x2002, "Compute LOD mask internally like since 2016, i.e. force all LOD groups' bones to compute");
// src: str "mp_feetyawrate" (dyninit rva 0x3efb0)
static ConVar g_mp_feetyawrate("mp_feetyawrate", "180", 0x2002, "How many degrees per second that we can turn our feet or upper body.");
// src: str "mp_facefronttime" (dyninit rva 0x3f030)
static ConVar g_mp_facefronttime("mp_facefronttime", "2", 0x2002, "After this amount of time of standing in place but aiming to one side, go ahead and move feet to face upper body.");
// src: str "mp_ik" (dyninit rva 0x3f070)
static ConVar g_mp_ik("mp_ik", "1", 0x2002, "Use IK on in-place turns.");
// src: str "sv_maxvelocity" (dyninit rva 0x50850)
static ConVar g_sv_maxvelocity("sv_maxvelocity", "3500", 0x2002, "Maximum speed any ballistically moving object is allowed to attain per axis.");
// src: str "sv_backspeed" (dyninit rva 0x50910)
static ConVar g_sv_backspeed("sv_backspeed", "0.6", 0x2002, "How much to slow down backwards motion");
// src: str "sv_waterdist" (dyninit rva 0x50950)
static ConVar g_sv_waterdist("sv_waterdist", "12", 0x2002, "Vertical view fixup when eyes are near water plane.");
// src: str "sv_pushaway_force" (dyninit rva 0x50d60)
static ConVar g_sv_pushaway_force("sv_pushaway_force", "300000", 0x2002, "How hard physics objects are pushed away from the players on the server.");
// src: str "sv_pushaway_min_player_speed" (dyninit rva 0x50da0)
static ConVar g_sv_pushaway_min_player_speed("sv_pushaway_min_player_speed", "75", 0x2002, "If a player is moving slower than this, don't push away physics objects (enables ducking behind things).");
// src: str "sv_pushaway_max_force" (dyninit rva 0x50de0)
static ConVar g_sv_pushaway_max_force("sv_pushaway_max_force", "2000", 0x2002, "Maximum amount of force applied to physics objects by players.");
// src: str "sv_pushaway_clientside" (dyninit rva 0x50e20)
static ConVar g_sv_pushaway_clientside("sv_pushaway_clientside", "0", 0x2002, "Clientside physics push away (0=off, 1=only localplayer, 1=all players)");
// src: str "item_quality_chance_unique" (dyninit rva 0x5f670)
static ConVar g_item_quality_chance_unique("item_quality_chance_unique", "0.1", 0x2002, "Percentage chance that a random item is unique.");
// src: str "item_quality_chance_rare" (dyninit rva 0x5f6b0)
static ConVar g_item_quality_chance_rare("item_quality_chance_rare", "0.5", 0x2002, "Percentage chance that a random item is a rare.");
// src: str "item_quality_chance_common" (dyninit rva 0x5f6f0)
static ConVar g_item_quality_chance_common("item_quality_chance_common", "1.0", 0x2002, "Percentage chance that a random item is common.");
