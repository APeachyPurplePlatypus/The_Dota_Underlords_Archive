#pragma once
// src: public/mathlib/vector.h + public/mathlib/mathlib.h (public Source SDK; hl2sdk-dota copy in work/cal/g2/ext):
// the inline free helpers over Vector / QAngle and the Vector members whose SDK bodies use them. SDK text; the
// debug-only CHECK_VALID / Assert lines are not repeated; FastSqrt is the SDK's SSE form (public/mathlib/math_pfns.h).
// Opt-in companion of mathlib/vector.h (which every unit gets): include it in units that use these helpers or
// Vector's binary operators / Length / Dot / Cross. Older sources that define the same helpers privately must drop
// their copies when they start including this file.

#include <math.h>
#include <xmmintrin.h>

#include "vector.h"

// src: public/mathlib/math_pfns.h
inline float FastSqrt(float x)
{
    __m128 root = _mm_sqrt_ss(_mm_load_ss(&x));
    return *(reinterpret_cast<float*>(&root));
}

inline void VectorClear(Vector& a)
{
    a.x = a.y = a.z = 0.0f;
}

inline void VectorCopy(const Vector& src, Vector& dst)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

inline void VectorAdd(const Vector& a, const Vector& b, Vector& c)
{
    c.x = a.x + b.x;
    c.y = a.y + b.y;
    c.z = a.z + b.z;
}

inline void VectorSubtract(const Vector& a, const Vector& b, Vector& c)
{
    c.x = a.x - b.x;
    c.y = a.y - b.y;
    c.z = a.z - b.z;
}

inline void VectorMultiply(const Vector& a, vec_t b, Vector& c)
{
    c.x = a.x * b;
    c.y = a.y * b;
    c.z = a.z * b;
}

inline void VectorMultiply(const Vector& a, const Vector& b, Vector& c)
{
    c.x = a.x * b.x;
    c.y = a.y * b.y;
    c.z = a.z * b.z;
}

// for backwards compatability
inline void VectorScale(const Vector& in, vec_t scale, Vector& result)
{
    VectorMultiply(in, scale, result);
}

inline void VectorDivide(const Vector& a, vec_t b, Vector& c)
{
    vec_t oob = 1.0f / b;
    c.x = a.x * oob;
    c.y = a.y * oob;
    c.z = a.z * oob;
}

inline void VectorDivide(const Vector& a, const Vector& b, Vector& c)
{
    c.x = a.x / b.x;
    c.y = a.y / b.y;
    c.z = a.z / b.z;
}

inline void VectorLerp(const Vector& src1, const Vector& src2, vec_t t, Vector& dest)
{
    dest.x = src1.x + (src2.x - src1.x) * t;
    dest.y = src1.y + (src2.y - src1.y) * t;
    dest.z = src1.z + (src2.z - src1.z) * t;
}

// src: public/mathlib/mathlib.h VectorMAInline / VectorMA
inline void VectorMA(const Vector& start, float scale, const Vector& direction, Vector& dest)
{
    dest.x = start.x + direction.x * scale;
    dest.y = start.y + direction.y * scale;
    dest.z = start.z + direction.z * scale;
}

inline vec_t DotProduct(const Vector& a, const Vector& b)
{
    return (a.x * b.x + a.y * b.y + a.z * b.z);
}

// for backwards compatability
inline vec_t Vector::Dot(const Vector& vOther) const
{
    return DotProduct(*this, vOther);
}

inline void CrossProduct(const Vector& a, const Vector& b, Vector& result)
{
    result.x = a.y * b.z - a.z * b.y;
    result.y = a.z * b.x - a.x * b.z;
    result.z = a.x * b.y - a.y * b.x;
}

inline vec_t VectorLength(const Vector& v)
{
    return (vec_t)FastSqrt(v.x * v.x + v.y * v.y + v.z * v.z);
}

inline vec_t Vector::Length(void) const
{
    return VectorLength(*this);
}

inline vec_t Vector::DistTo(const Vector& vOther) const
{
    Vector delta;
    VectorSubtract(*this, vOther, delta);
    return delta.Length();
}

inline Vector Vector::operator+(const Vector& v) const
{
    Vector res;
    VectorAdd(*this, v, res);
    return res;
}

inline Vector Vector::operator-(const Vector& v) const
{
    Vector res;
    VectorSubtract(*this, v, res);
    return res;
}

inline Vector Vector::operator*(float fl) const
{
    Vector res;
    VectorMultiply(*this, fl, res);
    return res;
}

inline Vector Vector::operator*(const Vector& v) const
{
    Vector res;
    VectorMultiply(*this, v, res);
    return res;
}

inline Vector Vector::operator/(float fl) const
{
    Vector res;
    VectorDivide(*this, fl, res);
    return res;
}

inline Vector Vector::operator/(const Vector& v) const
{
    Vector res;
    VectorDivide(*this, v, res);
    return res;
}

inline Vector operator*(float fl, const Vector& v)
{
    return v * fl;
}

inline Vector Vector::Cross(const Vector& vOther) const
{
    Vector res;
    CrossProduct(*this, vOther, res);
    return res;
}

inline vec_t Vector::Length2D(void) const
{
    return (vec_t)FastSqrt(x * x + y * y);
}

float VectorNormalize(Vector& v); // src: mathlib.lib, client.dll:0xadd1d0 / server.dll:0xb8f280 (out of line in this build)

inline vec_t Vector::NormalizeInPlace()
{
    return VectorNormalize(*this);
}

inline void VectorCopy(const QAngle& src, QAngle& dst)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

inline void VectorAdd(const QAngle& a, const QAngle& b, QAngle& result)
{
    result.x = a.x + b.x;
    result.y = a.y + b.y;
    result.z = a.z + b.z;
}

inline void VectorMA(const QAngle& start, float scale, const QAngle& direction, QAngle& dest)
{
    dest.x = start.x + scale * direction.x;
    dest.y = start.y + scale * direction.y;
    dest.z = start.z + scale * direction.z;
}
