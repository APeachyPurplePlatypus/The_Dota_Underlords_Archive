// Per-instance registration objects of module client.dll (convar): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>.

#include "source2/concommand_base.h"

// src: str "ai_debug_shoot_positions" (dyninit rva 0x21280)
static ConVar g_ai_debug_shoot_positions("ai_debug_shoot_positions", "0", 0x6000);
// src: str "ai_disabled" (dyninit rva 0x212c0)
static ConVar g_ai_disabled("ai_disabled", "0", 0x6000);
// src: str "lightquery_debug_direct_lighting" (dyninit rva 0x27700)
static ConVar g_lightquery_debug_direct_lighting("lightquery_debug_direct_lighting", "1", 0x6000);
// src: str "lightquery_debug_indirect_lighting" (dyninit rva 0x27740)
static ConVar g_lightquery_debug_indirect_lighting("lightquery_debug_indirect_lighting", "1", 0x6000);
// src: str "phys_visualize_traces" (dyninit rva 0x3aad0)
static ConVar g_phys_visualize_traces("phys_visualize_traces", "0", 0x6000);
// src: str "phys_specialized_linear_sweep" (dyninit rva 0x3ab10)
static ConVar g_phys_specialized_linear_sweep("phys_specialized_linear_sweep", "1", 0x6000);
// src: str "phys_dynamic_scaling" (dyninit rva 0x3dc70)
static ConVar g_phys_dynamic_scaling("phys_dynamic_scaling", "1", 0x6000);
// src: str "player_use_radius" (dyninit rva 0x3f520)
static ConVar g_player_use_radius("player_use_radius", "80", 0x6000);
// src: str "player_incap_use_radius" (dyninit rva 0x3f560)
static ConVar g_player_incap_use_radius("player_incap_use_radius", "96", 0x6000);
// src: str "muzzle_flash_enable" (dyninit rva 0x3f620)
static ConVar g_muzzle_flash_enable("muzzle_flash_enable", "1", 0x6000);
// src: str "r_flashlightfov" (dyninit rva 0x4c6f0)
static ConVar g_r_flashlightfov("r_flashlightfov", "53.0", 0x6000);
// src: str "r_flashlightoffsetright" (dyninit rva 0x4c730)
static ConVar g_r_flashlightoffsetright("r_flashlightoffsetright", "5.0", 0x6000);
// src: str "r_flashlightoffsetup" (dyninit rva 0x4c770)
static ConVar g_r_flashlightoffsetup("r_flashlightoffsetup", "-5.0", 0x6000);
// src: str "r_flashlightoffsetforward" (dyninit rva 0x4c7b0)
static ConVar g_r_flashlightoffsetforward("r_flashlightoffsetforward", "0.0", 0x6000);
// src: str "r_flashlightnear" (dyninit rva 0x4c7f0)
static ConVar g_r_flashlightnear("r_flashlightnear", "4.0", 0x6000);
// src: str "r_flashlightfar" (dyninit rva 0x4c830)
static ConVar g_r_flashlightfar("r_flashlightfar", "1500.0", 0x6000);
// src: str "r_flashlightconstant" (dyninit rva 0x4c870)
static ConVar g_r_flashlightconstant("r_flashlightconstant", "0.0", 0x6000);
// src: str "r_flashlightquadratic" (dyninit rva 0x4c8b0)
static ConVar g_r_flashlightquadratic("r_flashlightquadratic", "0.0", 0x6000);
// src: str "r_flashlightbrightness" (dyninit rva 0x4c8f0)
static ConVar g_r_flashlightbrightness("r_flashlightbrightness", "1.0", 0x6000);
// src: str "r_flashlightlinear" (dyninit rva 0x4ca70)
static ConVar g_r_flashlightlinear("r_flashlightlinear", "100.0", 0x6000);
// src: str "r_muzzleflashlinear" (dyninit rva 0x4cab0)
static ConVar g_r_muzzleflashlinear("r_muzzleflashlinear", "0.05", 0x6000);
// src: str "r_muzzleflashbrightness" (dyninit rva 0x4caf0)
static ConVar g_r_muzzleflashbrightness("r_muzzleflashbrightness", "0.4", 0x6000);
// src: str "sv_footstepinterval" (dyninit rva 0x4d090)
static ConVar g_sv_footstepinterval("sv_footstepinterval", "0.22", 0x6000);
// src: str "glow_use_tolerance" (dyninit rva 0x4e4e0)
static ConVar g_glow_use_tolerance("glow_use_tolerance", "0.85", 0x6000);
// src: str "handforce_scale" (dyninit rva 0x51080)
static ConVar g_handforce_scale("handforce_scale", "1.5", 0x6000);
// src: str "handforce_inner" (dyninit rva 0x510c0)
static ConVar g_handforce_inner("handforce_inner", "1", 0x6000);
// src: str "handforce_outer" (dyninit rva 0x51100)
static ConVar g_handforce_outer("handforce_outer", "8", 0x6000);
// src: str "headforce_strength" (dyninit rva 0x51140)
static ConVar g_headforce_strength("headforce_strength", "10", 0x6000);
// src: str "headforce_inner" (dyninit rva 0x51180)
static ConVar g_headforce_inner("headforce_inner", "8", 0x6000);
// src: str "headforce_outer" (dyninit rva 0x511c0)
static ConVar g_headforce_outer("headforce_outer", "16", 0x6000);
// src: str "vr_tracked_objects_solid" (dyninit rva 0x52c60)
static ConVar g_vr_tracked_objects_solid("vr_tracked_objects_solid", "1", 0x6000);
// src: str "vr_hide_viewmodel" (dyninit rva 0x52ca0)
static ConVar g_vr_hide_viewmodel("vr_hide_viewmodel", "0", 0x6000);
// src: str "ragdoll_removal_debug" (dyninit rva 0x54900)
static ConVar g_ragdoll_removal_debug("ragdoll_removal_debug", "0", 0x6000);
// src: str "cl_ragdoll_lru_debug" (dyninit rva 0x54940)
static ConVar g_cl_ragdoll_lru_debug("cl_ragdoll_lru_debug", "0", 0x6000);
// src: str "snd_opvar_set_point_debug" (dyninit rva 0x55a90)
static ConVar g_snd_opvar_set_point_debug("snd_opvar_set_point_debug", "0", 0x6000);
// src: str "r_skymodel_moonboost" (dyninit rva 0x644e0)
static ConVar g_r_skymodel_moonboost("r_skymodel_moonboost", "150.0", 0x6000);
// src: str "r_skymodel_nightambient" (dyninit rva 0x64520)
static ConVar g_r_skymodel_nightambient("r_skymodel_nightambient", "0.01", 0x6000);
// src: str "r_skymodel_wavelength_b" (dyninit rva 0x64560)
static ConVar g_r_skymodel_wavelength_b("r_skymodel_wavelength_b", "440.0", 0x6000);
// src: str "r_skymodel_wavelength_g" (dyninit rva 0x645a0)
static ConVar g_r_skymodel_wavelength_g("r_skymodel_wavelength_g", "560.0", 0x6000);
// src: str "r_skymodel_wavelength_r" (dyninit rva 0x645e0)
static ConVar g_r_skymodel_wavelength_r("r_skymodel_wavelength_r", "600.0", 0x6000);
