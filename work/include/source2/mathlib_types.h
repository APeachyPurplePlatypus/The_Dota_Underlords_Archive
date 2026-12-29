#pragma once
// Shared Source 2 mathlib core value types (Vector, Vector2D, QAngle, RadianEuler, Quaternion, matrix3x4_t, Frustum_t).
// src: str "C:\buildworker\dac_rel_win64\build\src\mathlib\mathlib.cpp", RTTI VMatrix / Quaternion / Vector

#include <stdint.h>
#include <xmmintrin.h>

// src: RTTI Vector2D (public/mathlib/vector2d.h)
// Define SOURCE2_MATHLIB_SDK_VECTOR2D_CTORS before first inclusion to opt into the public SDK constructors
// (changes MSVC x64 free-function return ABI to hidden return pointer, matching public/mathlib/vector2d.h).
struct Vector2D {
    float x, y;

#ifdef SOURCE2_MATHLIB_SDK_VECTOR2D_CTORS
    Vector2D() {}
    Vector2D(float X, float Y) : x(X), y(Y) {}

    Vector2D& operator+=(const Vector2D& v) {
        x += v.x;
        y += v.y;
        return *this;
    }

    Vector2D operator*(float fl) const {
        return Vector2D(x * fl, y * fl);
    }
#endif
};

// class Vector / class QAngle: ONE definition for the whole tree, in mathlib/vector.h (SDK member functions). The entity
// headers (client_entities.h, pulled in by server_entities.h) include the same file; a translation unit that defines
// SOURCE2_ENTITY_MATH_TYPES_DEFINED (older convention: "the entity headers already gave me Vector / QAngle") still
// skips the include here, as for tier1/kv3.h.
// Vector::operator= (SDK: user-provided, member-wise) and the SDK constructors are compiled in when
// SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN / SOURCE2_MATHLIB_SDK_VECTOR_CTORS are defined before the first inclusion (the
// entity headers define both). Library units that include only this header leave them off for now: with both on,
// 3 of the 760 rows in this header's closure stop matching (RandomVectorInUnitSphere x2 in
// work/src/tus/mathlib_vecmat.cpp, CNavVolumeAll::Draw in work/src/tus/navlib_ext.cpp; work/cal/lib2/dc_mt_*.log,
// re-measured 2026-11-29: work/cal/cl1/dep_assign.json). Those two sources build their vectors with private
// static helpers over the plain struct; they have to be rewritten on mathlib/vector_inlines.h before the macros
// can go. mathlib_base.cpp needs operator= (Spline_Normalize expanded in server.dll:0xb8a6f0 / 0xb8bc20).
#ifndef SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "mathlib/vector.h"
#endif // SOURCE2_ENTITY_MATH_TYPES_DEFINED

class Quaternion;

// src: RTTI RadianEuler; members as in the public Source SDK mathlib/vector.h
struct RadianEuler {
    float x, y, z;

    RadianEuler() {}
    RadianEuler(float X, float Y, float Z) { x = X; y = Y; z = Z; }
    RadianEuler(const QAngle& angles);

    void Init(float ix = 0.0f, float iy = 0.0f, float iz = 0.0f) { x = ix; y = iy; z = iz; }
};

// src: RTTI CUtlVector<Quaternion, CUtlMemory<Quaternion, int>> (ODR-identical with predictioncopy.h); members as in the
//      public Source SDK mathlib/vector.h
class Quaternion {
public:
    float x, y, z, w;

    Quaternion() {}
    Quaternion(float ix, float iy, float iz, float iw) : x(ix), y(iy), z(iz), w(iw) {}
    Quaternion(const RadianEuler& angle);
};
static_assert(sizeof(Quaternion) == 16, "Quaternion size");

void AngleQuaternion(const RadianEuler& angles, Quaternion& outQuat); // mathlib_vecmat.h

inline Quaternion::Quaternion(const RadianEuler& angle) {
    AngleQuaternion(angle, *this);
}

inline RadianEuler::RadianEuler(const QAngle& angles) {
    // The SDK writes angles.z * 3.14159265358979323846f / 180.f; CBaseAnimating::Teleport (server.dll:0x6f8ae0) has one factor.
    const float flRadiansPerDegree = 3.14159265358979323846f / 180.0f;
    Init(angles.z * flRadiansPerDegree, angles.x * flRadiansPerDegree, angles.y * flRadiansPerDegree);
}

// src: RTTI matrix3x4_t (public/mathlib/mathlib.h, 3x4 row-major float matrix)
struct matrix3x4_t {
    matrix3x4_t() {} // public Source SDK mathlib.h; server.dll:0xa2490 builds a static array of four behind a guard
    float m_flMatVal[3][4];
    float* operator[](int i) { return m_flMatVal[i]; }
    const float* operator[](int i) const { return m_flMatVal[i]; }
};
static_assert(sizeof(matrix3x4_t) == 0x30, "matrix3x4_t size");

// src: server.dll:0xb88540, client.dll:0xad5360 (Frustum_t::Frustum_t zeroes 0x140 B = 2 x 10 __m128 SIMD plane blocks)
struct FourPlanes_t {
    __m128 m_vNormalX;
    __m128 m_vNormalY;
    __m128 m_vNormalZ;
    __m128 m_vDist;
    __m128 m_vSignX;
    __m128 m_vSignY;
    __m128 m_vSignZ;
    __m128 m_vAbsNormalX;
    __m128 m_vAbsNormalY;
    __m128 m_vAbsNormalZ;
};
static_assert(sizeof(FourPlanes_t) == 0xa0, "FourPlanes_t size");

// src: server.dll:0xb88540, 0xb8b650, 0xb8e9e0; client.dll:0xad5360
struct Frustum_t {
    FourPlanes_t m_Planes[2];
    Frustum_t();
};
static_assert(sizeof(Frustum_t) == 0x140, "Frustum_t size");

// src: server.dll:0xb8f280, client.dll:0xadd2c0 (mathlib VectorNormalize)
extern float VectorNormalize(Vector& v);
