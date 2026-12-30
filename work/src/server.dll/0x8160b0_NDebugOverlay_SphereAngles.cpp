// src: server.dll:0x8160b0 (333 B, 1 chunk); public Source SDK game/shared/debugoverlay_shared.cpp
//      NDebugOverlay::Sphere (QAngle overload; 3 orthogonal Circle calls via 0x815ea0).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define GAME_DLL
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include <stdint.h>

#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/mathlib_vecmat.h"
#include "source2/server_nav_colors.h"

namespace NDebugOverlay {

// server.dll:0x8160b0 (333 B, 1 chunk)
// Note: shipped server.dll:0x8160b0 ignores r/g/b/a/bNoDepthTest and passes (0, 255, 0, 0, false) to Circle.
void Sphere(const Vector& vCenter, const QAngle& angles, float flRadius, int /*r*/, int /*g*/, int /*b*/, int /*a*/, bool /*bNoDepthTest*/, float flDuration) {
    matrix3x4_t xform;
    AngleMatrix(angles, vCenter, xform);

    Vector xAxis(xform[0][0], xform[1][0], xform[2][0]);
    Vector yAxis(xform[0][1], xform[1][1], xform[2][1]);
    Vector zAxis(xform[0][2], xform[1][2], xform[2][2]);

    Circle(vCenter, xAxis, yAxis, flRadius, 0, 255, 0, 0, false, flDuration);
    Circle(vCenter, yAxis, zAxis, flRadius, 0, 255, 0, 0, false, flDuration);
    Circle(vCenter, xAxis, zAxis, flRadius, 0, 255, 0, 0, false, flDuration);
}
} // namespace NDebugOverlay
