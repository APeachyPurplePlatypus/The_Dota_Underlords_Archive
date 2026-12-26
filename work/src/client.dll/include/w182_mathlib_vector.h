#pragma once
// src: public/mathlib/vector.h (Source SDK Vector with its inline operators) for game code that does
//      not include the shared entity headers. The shared work/include/source2 Vector struct declares
//      no operators; this class keeps its layout (12 B) and adds the SDK inline members, so that
//      Vector temporaries, Cross() and the component-wise operator= compile as in the shipped code.
//      Like the SDK class it has an empty default constructor and no user copy constructor.
// Out-of-line mathlib functions: client.dll:0xadd1d0 VectorNormalize; vec3_origin at client.dll:0x111d0b0.

#include <math.h>

typedef float vec_t;

class Vector {
public:
    vec_t x, y, z;

    Vector() {}
    Vector(vec_t X, vec_t Y, vec_t Z) { x = X; y = Y; z = Z; }

    void Init(vec_t ix = 0.0f, vec_t iy = 0.0f, vec_t iz = 0.0f) { x = ix; y = iy; z = iz; }

    vec_t& operator[](int i) { return ((vec_t*)this)[i]; }
    vec_t operator[](int i) const { return ((vec_t*)this)[i]; }

    Vector& operator=(const Vector& vOther)
    {
        x = vOther.x;
        y = vOther.y;
        z = vOther.z;
        return *this;
    }

    Vector& operator+=(const Vector& v) { x += v.x; y += v.y; z += v.z; return *this; }
    Vector& operator-=(const Vector& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
    Vector& operator*=(float fl) { x *= fl; y *= fl; z *= fl; return *this; }

    Vector operator+(const Vector& v) const;
    Vector operator-(const Vector& v) const;
    Vector operator*(float fl) const;
    Vector Cross(const Vector& vOther) const;
    vec_t Dot(const Vector& vOther) const;
    vec_t Length() const;
    vec_t LengthSqr() const { return x * x + y * y + z * z; }
};
static_assert(sizeof(Vector) == 0x0c, "Vector size");

extern const Vector vec3_origin; // src: client.dll:0x111d0b0 (dynamically initialised const)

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

inline void VectorScale(const Vector& in, vec_t scale, Vector& result) { VectorMultiply(in, scale, result); }

inline void VectorCopy(const Vector& src, Vector& dst)
{
    dst.x = src.x;
    dst.y = src.y;
    dst.z = src.z;
}

inline void VectorMA(const Vector& start, float scale, const Vector& direction, Vector& dest)
{
    dest.x = start.x + scale * direction.x;
    dest.y = start.y + scale * direction.y;
    dest.z = start.z + scale * direction.z;
}

inline vec_t DotProduct(const Vector& a, const Vector& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

inline void CrossProduct(const Vector& a, const Vector& b, Vector& result)
{
    result.x = a.y * b.z - a.z * b.y;
    result.y = a.z * b.x - a.x * b.z;
    result.z = a.x * b.y - a.y * b.x;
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

inline Vector Vector::Cross(const Vector& vOther) const
{
    Vector res;
    CrossProduct(*this, vOther, res);
    return res;
}

inline vec_t Vector::Dot(const Vector& vOther) const { return DotProduct(*this, vOther); }

inline vec_t VectorLength(const Vector& v) { return (vec_t)sqrtf(v.x * v.x + v.y * v.y + v.z * v.z); }

inline vec_t Vector::Length() const { return VectorLength(*this); }

float VectorNormalize(Vector& v); // src: client.dll:0xadd1d0
