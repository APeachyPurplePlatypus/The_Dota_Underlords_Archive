// src: public Source SDK mathlib/mathlib_base.cpp CalcDistanceToLineSegment2D (server.dll:0xb89eb0)
#include <math.h>
#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"

// server.dll:0xb89eb0
float CalcDistanceToLineSegment2D(const Vector2D& P, const Vector2D& vLineA, const Vector2D& vLineB, float* t) {
    Vector2D vDir = { vLineB.x - vLineA.x, vLineB.y - vLineA.y };
    float flLenSqr = vDir.x * vDir.x + vDir.y * vDir.y;
    float flT;
    if (flLenSqr < 1e-5f) {
        flT = 0.0f;
    } else {
        flT = ((vDir.x * P.x + vDir.y * P.y) - (vDir.x * vLineA.x + vDir.y * vLineA.y)) / flLenSqr;
    }
    if (flT < 0.0f) {
        flT = 0.0f;
    }
    if (flT > 1.0f) {
        flT = 1.0f;
    }
    if (t) {
        *t = flT;
    }
    Vector2D vClosest = { vLineA.x + vDir.x * flT, vLineA.y + vDir.y * flT };
    Vector2D vDiff = { P.x - vClosest.x, P.y - vClosest.y };
    return FastSqrt(vDiff.x * vDiff.x + vDiff.y * vDiff.y);
}
