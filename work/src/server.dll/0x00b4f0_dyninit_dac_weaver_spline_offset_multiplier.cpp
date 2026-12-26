// FUN_00b4f0 (server.dll): file-scope dynamic initializer. Constructs one static
// registration object (name, default "3.0", flags 2, help text), then tail-calls
// atexit with its destructor.
// src: str "dac_weaver_spline_offset_multiplier"
//
//   constructor  FUN_00bdad60  (this, name, default, flags = 2, help)
//   destructor   FUN_00c39b10  (registered through atexit, FUN_00c01700)

#include "source2/concommand_base.h"

static ConVar g_dac_weaver_spline_offset_multiplier("dac_weaver_spline_offset_multiplier", "3.0", 2, "Multiplied by the perpendicular vector to offset the first and last points of the spline");
