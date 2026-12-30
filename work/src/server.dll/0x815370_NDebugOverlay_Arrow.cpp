// src: server.dll:0x815370 (1405 B, 1 chunk); public Source SDK game/server/ndebugoverlay.cpp
//      (generalized HorzArrow/VertArrow taking an explicit up vector; called by CPath::Draw @ 0xa2f5a7 and 0xa2fda7).
// guess: function name (NDebugOverlay::Arrow).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define GAME_DLL
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include <stdint.h>

#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/server_nav_colors.h"

// server.dll:0x815370 (1405 B, 1 chunk)
// Note: shipped server.dll:0x815370 ignores noDepthTest and passes true to Line/Triangle
// (cf. HorzArrow @ 0x814e20, which reads [rbp+0xb8] despite all 3 callers also passing true).
void NDebugOverlay::Arrow(const Vector& startPos, const Vector& endPos, const Vector& up, float width, int r, int g, int b, int a, bool /*noDepthTest*/, float flDuration) {
    Vector lineDir = endPos - startPos;
    VectorNormalize(lineDir);

    Vector sideDir;
    float radius = width / 2.0f;
    CrossProduct(lineDir, up, sideDir);

    Vector p1 = startPos - sideDir * radius;
    Vector p2 = endPos - lineDir * width - sideDir * radius;
    Vector p3 = endPos - lineDir * width - sideDir * width;
    Vector p4 = endPos;
    Vector p5 = endPos - lineDir * width + sideDir * width;
    Vector p6 = endPos - lineDir * width + sideDir * radius;
    Vector p7 = startPos + sideDir * radius;

    NDebugOverlay::Line(p1, p2, r, g, b, true, flDuration);
    NDebugOverlay::Line(p2, p3, r, g, b, true, flDuration);
    NDebugOverlay::Line(p3, p4, r, g, b, true, flDuration);
    NDebugOverlay::Line(p4, p5, r, g, b, true, flDuration);
    NDebugOverlay::Line(p5, p6, r, g, b, true, flDuration);
    NDebugOverlay::Line(p6, p7, r, g, b, true, flDuration);

    if (a > 0) {
        NDebugOverlay::Triangle(p5, p4, p3, r, g, b, a, true, flDuration);
        NDebugOverlay::Triangle(p1, p7, p6, r, g, b, a, true, flDuration);
        NDebugOverlay::Triangle(p6, p2, p1, r, g, b, a, true, flDuration);
        NDebugOverlay::Triangle(p3, p4, p5, r, g, b, a, true, flDuration);
        NDebugOverlay::Triangle(p6, p7, p1, r, g, b, a, true, flDuration);
        NDebugOverlay::Triangle(p1, p2, p6, r, g, b, a, true, flDuration);
    }
}
