#pragma once
// A transform from the origin and the angles of an entity, as the server code expands it at each use: the same instructions in
// CBaseAnimating::Activate (server.dll:0x6f2efd..0x6f2f73) and in 0x7b5f45..0x7b5fd1.
#include <xmmintrin.h>

#include "mathlib_vecmat.h"
#include "mathlib/transform_simd.h"

// guess: names
inline void SetOrientation(CTransform& transform, const Quaternion& orientation) {
    transform.m_orientation.m_Value = _mm_setr_ps(orientation.x, orientation.y, orientation.z, orientation.w);
}

inline void SetTransform(CTransform& transform, const Vector& vecOrigin, const QAngle& angles) {
    transform.m_vPosition.m_Value = _mm_set_ps(0.0f, vecOrigin.z, vecOrigin.y, vecOrigin.x);
    SetOrientation(transform, Quaternion(RadianEuler(angles)));
}
