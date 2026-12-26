// FUN_003340 (host.dll): file-scope dynamic initializer. Constructs one static
// registration object (flags 0x4000, help text), then tail-calls atexit with its
// destructor.
// src: str "mesh_calculate_curvature_smooth_invert"
//
//   constructor  FUN_002a26c0  (this, name, data, flags = 0x4000, help)
//   destructor   FUN_002cc7f0  (registered through atexit, FUN_002a85b4)

#include "source2/concommand_base.h"

// .rdata objects (types and contents not recovered).
extern const char g_diffcheck_common_data[];
extern const char g_mesh_calculate_curvature_smooth_invert_help[];

static ConVar g_mesh_calculate_curvature_smooth_invert("mesh_calculate_curvature_smooth_invert", g_diffcheck_common_data, 0x4000, g_mesh_calculate_curvature_smooth_invert_help);
