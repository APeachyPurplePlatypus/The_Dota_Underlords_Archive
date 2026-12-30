// src: server.dll:0x814c60 (442 B, 3 chunks: 0x814c60, 0x814ca4, 0x814dd4);
//      public Source SDK game/server/ndebugoverlay.cpp NDebugOverlay::Cross3D.
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define GAME_DLL
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include <stdint.h>

#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_nav_colors.h"

namespace NDebugOverlay {

// server.dll:0x814c60 (442 B, 3 chunks: 0x814c60, 0x814ca4, 0x814dd4)
void Cross3D(const Vector& position, float size, int r, int g, int b, bool noDepthTest, float flDuration) {
    Line(position + Vector(size, 0, 0), position - Vector(size, 0, 0), r, g, b, noDepthTest, flDuration);
    Line(position + Vector(0, size, 0), position - Vector(0, size, 0), r, g, b, noDepthTest, flDuration);
    Line(position + Vector(0, 0, size), position - Vector(0, 0, size), r, g, b, noDepthTest, flDuration);
}

} // namespace NDebugOverlay
