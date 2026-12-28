// src: public Source SDK mathlib/mathlib_base.cpp CalcDistanceToLineSegment (server.dll:0xb89fa0, client.dll:0xad6c60)
#include <math.h>
#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"

// server.dll:0xb89fa0, client.dll:0xad6c60
float CalcDistanceToLineSegment(const Vector& P, const Vector& vLineA, const Vector& vLineB, float* t) {
    Vector vDir = vLineB - vLineA;
    float flLenSqr = DotProduct(vDir, vDir);
    float flT;
    if (flLenSqr < 1e-5f) {
        flT = 0.0f;
    } else {
        flT = (DotProduct(vDir, P) - DotProduct(vDir, vLineA)) / flLenSqr;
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
    Vector vClosest = vLineA + vDir * flT;
    return (P - vClosest).Length();
}
