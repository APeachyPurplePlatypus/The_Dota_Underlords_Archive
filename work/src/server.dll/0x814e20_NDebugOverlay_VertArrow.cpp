// src: server.dll:0x814e20 (1354 B, 1 chunk); public Source SDK game/server/ndebugoverlay.cpp
//      NDebugOverlay::VertArrow (VectorVectors via server.dll:0xb8f510).
// Canonical recipe: area=game (`14.29.30148`, `--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define GAME_DLL
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include <stdint.h>

#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"
#include "source2/mathlib_vecmat.h"
#include "source2/server_nav_colors.h"

// server.dll:0x814e20 (1354 B, 1 chunk)
void NDebugOverlay::VertArrow(const Vector& startPos, const Vector& endPos, float width, int r, int g, int b, int a, bool noDepthTest, float flDuration) {
    Vector lineDir = endPos - startPos;
    VectorNormalize(lineDir);

    Vector upVec;
    Vector sideDir;
    float radius = width / 2.0f;
    VectorVectors(lineDir, sideDir, upVec);

    Vector p1 = startPos - upVec * radius;
    Vector p2 = endPos - lineDir * width - upVec * radius;
    Vector p3 = endPos - lineDir * width - upVec * width;
    Vector p4 = endPos;
    Vector p5 = endPos - lineDir * width + upVec * width;
    Vector p6 = endPos - lineDir * width + upVec * radius;
    Vector p7 = startPos + upVec * radius;

    NDebugOverlay::Line(p1, p2, r, g, b, noDepthTest, flDuration);
    NDebugOverlay::Line(p2, p3, r, g, b, noDepthTest, flDuration);
    NDebugOverlay::Line(p3, p4, r, g, b, noDepthTest, flDuration);
    NDebugOverlay::Line(p4, p5, r, g, b, noDepthTest, flDuration);
    NDebugOverlay::Line(p5, p6, r, g, b, noDepthTest, flDuration);
    NDebugOverlay::Line(p6, p7, r, g, b, noDepthTest, flDuration);

    if (a > 0) {
        NDebugOverlay::Triangle(p5, p4, p3, r, g, b, a, noDepthTest, flDuration);
        NDebugOverlay::Triangle(p1, p7, p6, r, g, b, a, noDepthTest, flDuration);
        NDebugOverlay::Triangle(p6, p2, p1, r, g, b, a, noDepthTest, flDuration);
        NDebugOverlay::Triangle(p3, p4, p5, r, g, b, a, noDepthTest, flDuration);
        NDebugOverlay::Triangle(p6, p7, p1, r, g, b, a, noDepthTest, flDuration);
        NDebugOverlay::Triangle(p1, p2, p6, r, g, b, a, noDepthTest, flDuration);
    }
}
