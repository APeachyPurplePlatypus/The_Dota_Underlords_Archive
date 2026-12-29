// src: disasm (server.dll:0xb0f440 / client.dll:0xa43c10, 182 B; parametric 2D cubic Bezier evaluation,
//      adjacent to EvalCubicBezier at server.dll:0xb0f500 / client.dll:0xa43cd0)
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_MATHLIB_SDK_VECTOR2D_CTORS
#include "source2/mathlib_types.h"

// src: guess - server.dll:0xb0f440 / client.dll:0xa43c10 (evaluates parametric 2D cubic Bezier curve at parameter t)
Vector2D EvalCubicBezierParametric(float t, const Vector2D& p0, const Vector2D& p1, const Vector2D& p2, const Vector2D& p3) {
    float u = 1.0f - t;
    float t2 = t * t;
    float u2 = u * u;
    float t3 = t2 * t;
    float u3 = u2 * u;
    float b1 = 3.0f * u2 * t;
    float b2 = 3.0f * u * t2;

    Vector2D res = p0 * u3;
    res += p1 * b1;
    res += p2 * b2;
    res += p3 * t3;
    return res;
}
