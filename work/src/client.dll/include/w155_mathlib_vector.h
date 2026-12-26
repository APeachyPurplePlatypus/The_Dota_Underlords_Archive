#pragma once
// src: mathlib vector.h (Source SDK Vector with its inline operators; the shared
// work/include/source2 Vector struct declares no operators, so game code that
// indexes components (normal[2]) or uses Vector arithmetic is written against this one)

class Vector {
public:
    float x, y, z;

    Vector() {}
    Vector(float X, float Y, float Z) { x = X; y = Y; z = Z; }

    float& operator[](int i) { return ((float*)this)[i]; }
    float operator[](int i) const { return ((float*)this)[i]; }

    Vector& operator-=(const Vector& v) { x -= v.x; y -= v.y; z -= v.z; return *this; }
    Vector operator*(float fl) const { return Vector(x * fl, y * fl, z * fl); }
};
static_assert(sizeof(Vector) == 0x0c, "Vector size");

inline float DotProduct(const Vector& a, const Vector& b) { return a.x * b.x + a.y * b.y + a.z * b.z; }

#ifndef MIN
#define MIN(a, b) (((a) < (b)) ? (a) : (b)) // src: tier0 basetypes.h
#endif
