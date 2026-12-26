#pragma once
// src: Source SDK public/mathlib/vector.h inline helpers (DotProduct, VectorSubtract, VectorMA, VectorLength,
//      VectorCopy) written over the shared POD Vector, which declares no operators of its own.
// FastSqrt is the SSE scalar square root (sqrtss) the shipped code uses for vector lengths.

#include <xmmintrin.h>

#include "../../../include/source2/server_entities.h"

// src: server.dll:0xb8f280, client.dll:0xadd2c0 (mathlib VectorNormalize; returns the old length)
float VectorNormalize(Vector& v);

inline float FastSqrt(float x) {
    return _mm_cvtss_f32(_mm_sqrt_ss(_mm_set_ss(x)));
}

inline float DotProduct(const Vector& a, const Vector& b) {
    return a.x * b.x + a.y * b.y + a.z * b.z;
}

inline void CrossProduct(const Vector& a, const Vector& b, Vector& result) {
    result.x = a.y * b.z - a.z * b.y;
    result.y = a.z * b.x - a.x * b.z;
    result.z = a.x * b.y - a.y * b.x;
}

inline void VectorSubtract(const Vector& a, const Vector& b, Vector& c) {
    c.x = a.x - b.x;
    c.y = a.y - b.y;
    c.z = a.z - b.z;
}

inline void VectorMA(const Vector& start, float scale, const Vector& direction, Vector& dest) {
    dest.x = start.x + scale * direction.x;
    dest.y = start.y + scale * direction.y;
    dest.z = start.z + scale * direction.z;
}

inline float VectorLength(const Vector& v) {
    return FastSqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

// Vector::DistTo
inline float VectorDistance(const Vector& a, const Vector& b) {
    Vector delta;
    VectorSubtract(a, b, delta);
    return VectorLength(delta);
}
