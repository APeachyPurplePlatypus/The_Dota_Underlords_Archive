// src: guess - closest point on triangle (Christer Ericson ClosestPtPointTriangle, collisionutils.cpp)
//      server.dll:0x990fc0 (1120 B, single chunk)

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include "source2/mathlib_vector_inlines.h"

Vector ClosestPointOnTriangle(const Vector& p, const Vector& a, const Vector& b, const Vector& c)
{
    Vector ab = b - a;
    Vector ac = c - a;
    Vector ap = p - a;
    float d1 = DotProduct(ab, ap);
    float d2 = DotProduct(ac, ap);
    if (d1 <= 0.0f && d2 <= 0.0f) {
        return a;
    }

    Vector bp = p - b;
    float d3 = DotProduct(ab, bp);
    float d4 = DotProduct(ac, bp);
    if (d3 >= 0.0f && d4 <= d3) {
        return b;
    }

    float vc = d1 * d4 - d3 * d2;
    if (vc <= 0.0f && d1 >= 0.0f && d3 <= 0.0f) {
        float v = d1 / (d1 - d3);
        return a + v * ab;
    }

    Vector cp = p - c;
    float d5 = DotProduct(ab, cp);
    float d6 = DotProduct(ac, cp);
    if (d6 >= 0.0f && d5 <= d6) {
        return c;
    }

    float vb = d5 * d2 - d1 * d6;
    if (vb <= 0.0f && d2 >= 0.0f && d6 <= 0.0f) {
        float w = d2 / (d2 - d6);
        return a + w * ac;
    }

    float va = d3 * d6 - d5 * d4;
    if (va <= 0.0f && (d4 - d3) >= 0.0f && (d5 - d6) >= 0.0f) {
        float w = (d4 - d3) / ((d4 - d3) + (d5 - d6));
        return b + w * (c - b);
    }

    float denom = 1.0f / (va + vb + vc);
    float v = vb * denom;
    float w = vc * denom;
    return a + ab * v + ac * w;
}
