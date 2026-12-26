// Per-instance registration objects of module server.dll (convar): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>.

#include "source2/concommand_base.h"

// src: str "ai_debug_shoot_positions" (dyninit rva 0x51260)
static ConVar g_ai_debug_shoot_positions("ai_debug_shoot_positions", "0", 0x6000);
// src: str "ai_disabled" (dyninit rva 0x512a0)
static ConVar g_ai_disabled("ai_disabled", "0", 0x6000);
// src: str "lightquery_debug_direct_lighting" (dyninit rva 0x57010)
static ConVar g_lightquery_debug_direct_lighting("lightquery_debug_direct_lighting", "1", 0x6000);
// src: str "lightquery_debug_indirect_lighting" (dyninit rva 0x57050)
static ConVar g_lightquery_debug_indirect_lighting("lightquery_debug_indirect_lighting", "1", 0x6000);
// src: str "phys_visualize_traces" (dyninit rva 0x63520)
static ConVar g_phys_visualize_traces("phys_visualize_traces", "0", 0x6000);
// src: str "phys_specialized_linear_sweep" (dyninit rva 0x63560)
static ConVar g_phys_specialized_linear_sweep("phys_specialized_linear_sweep", "1", 0x6000);
// src: str "phys_dynamic_scaling" (dyninit rva 0x642b0)
static ConVar g_phys_dynamic_scaling("phys_dynamic_scaling", "1", 0x6000);
// src: str "player_use_radius" (dyninit rva 0x67580)
static ConVar g_player_use_radius("player_use_radius", "80", 0x6000);
// src: str "player_incap_use_radius" (dyninit rva 0x675c0)
static ConVar g_player_incap_use_radius("player_incap_use_radius", "96", 0x6000);
// src: str "muzzle_flash_enable" (dyninit rva 0x67680)
static ConVar g_muzzle_flash_enable("muzzle_flash_enable", "1", 0x6000);
// src: str "sv_footstepinterval" (dyninit rva 0x6da40)
static ConVar g_sv_footstepinterval("sv_footstepinterval", "0.22", 0x6000);
// src: str "logic_npc_counter_debug" (dyninit rva 0x71c00)
static ConVar g_logic_npc_counter_debug("logic_npc_counter_debug", "0", 0x6000);
// src: str "handforce_scale" (dyninit rva 0x77970)
static ConVar g_handforce_scale("handforce_scale", "1.5", 0x6000);
// src: str "handforce_inner" (dyninit rva 0x779b0)
static ConVar g_handforce_inner("handforce_inner", "1", 0x6000);
// src: str "handforce_outer" (dyninit rva 0x779f0)
static ConVar g_handforce_outer("handforce_outer", "8", 0x6000);
// src: str "headforce_strength" (dyninit rva 0x77a30)
static ConVar g_headforce_strength("headforce_strength", "10", 0x6000);
// src: str "headforce_inner" (dyninit rva 0x77a70)
static ConVar g_headforce_inner("headforce_inner", "8", 0x6000);
// src: str "headforce_outer" (dyninit rva 0x77ab0)
static ConVar g_headforce_outer("headforce_outer", "16", 0x6000);
// src: str "sv_can_quit_from_script" (dyninit rva 0x7b1a0)
static ConVar g_sv_can_quit_from_script("sv_can_quit_from_script", "0", 0x6000);
// src: str "vr_tracked_objects_solid" (dyninit rva 0x7deb0)
static ConVar g_vr_tracked_objects_solid("vr_tracked_objects_solid", "1", 0x6000);
// src: str "vr_hide_viewmodel" (dyninit rva 0x7def0)
static ConVar g_vr_hide_viewmodel("vr_hide_viewmodel", "0", 0x6000);
// src: str "ragdoll_removal_debug" (dyninit rva 0x80040)
static ConVar g_ragdoll_removal_debug("ragdoll_removal_debug", "0", 0x6000);
// src: str "sv_ragdoll_lru_debug" (dyninit rva 0x80080)
static ConVar g_sv_ragdoll_lru_debug("sv_ragdoll_lru_debug", "0", 0x6000);
// src: str "snd_opvar_set_point_debug" (dyninit rva 0x81ea0)
static ConVar g_snd_opvar_set_point_debug("snd_opvar_set_point_debug", "0", 0x6000);
// src: str "r_skymodel_moonboost" (dyninit rva 0x93f00)
static ConVar g_r_skymodel_moonboost("r_skymodel_moonboost", "150.0", 0x6000);
// src: str "r_skymodel_nightambient" (dyninit rva 0x93f40)
static ConVar g_r_skymodel_nightambient("r_skymodel_nightambient", "0.01", 0x6000);
// src: str "r_skymodel_wavelength_b" (dyninit rva 0x93f80)
static ConVar g_r_skymodel_wavelength_b("r_skymodel_wavelength_b", "440.0", 0x6000);
// src: str "r_skymodel_wavelength_g" (dyninit rva 0x93fc0)
static ConVar g_r_skymodel_wavelength_g("r_skymodel_wavelength_g", "560.0", 0x6000);
// src: str "r_skymodel_wavelength_r" (dyninit rva 0x94000)
static ConVar g_r_skymodel_wavelength_r("r_skymodel_wavelength_r", "600.0", 0x6000);
