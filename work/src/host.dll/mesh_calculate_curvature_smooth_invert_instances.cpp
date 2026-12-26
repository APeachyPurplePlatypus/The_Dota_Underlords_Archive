// Per-instance registration objects of module host.dll (convar_help): one definition per shipped file-scope dynamic initializer.
// Names, default/help strings and flags are the values the initializer passes (src: str). Each object is built by the
// shared ConVar / ConCommand constructors (source2/concommand_base.h); callbacks are FUN_<rva>,
// DAT_<rva> are data objects whose contents are not recovered.

#include "source2/concommand_base.h"

// src: str "mesh_calculate_curvature_smooth_pass_count" (dyninit rva 0x3380)
static ConVar g_mesh_calculate_curvature_smooth_pass_count("mesh_calculate_curvature_smooth_pass_count", "3", 0x4000, "");
// src: str "mesh_calculate_curvature_smooth_weight" (dyninit rva 0x33c0)
static ConVar g_mesh_calculate_curvature_smooth_weight("mesh_calculate_curvature_smooth_weight", "1.0", 0x4000, "");
