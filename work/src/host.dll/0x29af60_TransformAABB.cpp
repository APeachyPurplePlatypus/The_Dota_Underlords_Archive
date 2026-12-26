// src: mathlib/mathlib_base.cpp TransformAABB (host.dll:0x29af60, 537 B; follows MathLib_Init 0x29ad30 in the
//      host mathlib object). Public Source SDK signature and body (localCenter / localExtents / DotProductAbs).
// Canonical recipe: engine area (14.29.30037 --profile valve -- /d2OptimizeMagicStatics- /fp:fast /Iwork/include).
// /fp:fast is required: the shipped code re-associates DotProduct(in, row) + row[3] as (a + b) + (c + row[3]).
// Note: the shipped TU is mathlib_base.cpp, where the out-of-line VectorTransform (see work/src/tus/mathlib_vecmat.cpp,
//       server.dll:0xb8f470) is defined in the same file and inlined here. That TU is recorded by another worker, so the
//       vector helpers below are written as the inline vector.h / mathlib.h forms; the VectorTransform overload taking
//       references is the body of the same-TU function (provisional until TransformAABB joins the mathlib_base TU).
#include "source2/mathlib_types.h"
#include <math.h>

// src: public/mathlib/vector.h (inline)
inline void VectorAdd(const Vector& a, const Vector& b, Vector& c) {
    c.x = a.x + b.x;
    c.y = a.y + b.y;
    c.z = a.z + b.z;
}

// src: public/mathlib/vector.h (inline)
inline void VectorSubtract(const Vector& a, const Vector& b, Vector& c) {
    c.x = a.x - b.x;
    c.y = a.y - b.y;
    c.z = a.z - b.z;
}

// src: public/mathlib/mathlib.h (inline)
inline float DotProduct(const Vector& a, const float* b) {
    return a.x * b[0] + a.y * b[1] + a.z * b[2];
}

// src: public/mathlib/mathlib.h (inline)
inline float DotProductAbs(const Vector& v0, const float* v1) {
    return fabsf(v0.x * v1[0]) + fabsf(v0.y * v1[1]) + fabsf(v0.z * v1[2]);
}

// src: mathlib/mathlib_base.cpp VectorTransform (same-TU definition, inlined into TransformAABB)
inline void VectorTransform(const Vector& in1, const matrix3x4_t& in2, Vector& out) {
    out.x = DotProduct(in1, in2[0]) + in2[0][3];
    out.y = DotProduct(in1, in2[1]) + in2[1][3];
    out.z = DotProduct(in1, in2[2]) + in2[2][3];
}

// Transforms an axis-aligned bounding box by a matrix and returns the axis-aligned bounds of the result.
void TransformAABB(const matrix3x4_t& transform, const Vector& vecMinsIn, const Vector& vecMaxsIn, Vector& vecMinsOut,
                   Vector& vecMaxsOut) { // src: host.dll:0x29af60 (537 B)
    Vector localCenter;
    VectorAdd(vecMinsIn, vecMaxsIn, localCenter);
    localCenter.x *= 0.5f;
    localCenter.y *= 0.5f;
    localCenter.z *= 0.5f;

    Vector localExtents;
    VectorSubtract(vecMaxsIn, localCenter, localExtents);

    Vector worldCenter;
    VectorTransform(localCenter, transform, worldCenter);

    Vector worldExtents;
    worldExtents.x = DotProductAbs(localExtents, transform[0]);
    worldExtents.y = DotProductAbs(localExtents, transform[1]);
    worldExtents.z = DotProductAbs(localExtents, transform[2]);

    VectorSubtract(worldCenter, worldExtents, vecMinsOut);
    VectorAdd(worldCenter, worldExtents, vecMaxsOut);
}
