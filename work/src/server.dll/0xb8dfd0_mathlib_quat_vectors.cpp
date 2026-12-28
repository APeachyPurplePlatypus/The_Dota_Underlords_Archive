// Source 2 mathlib QuaternionVectors (extracts forward/left/up basis vectors from a quaternion).
// src: public/mathlib/mathlib.h, mathlib/mathlib_base.cpp;
//      server.dll:0xb8dfd0 / client.dll:0xadc0f0 (363 B, exact twin).

#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/mathlib_types.h"

// server.dll:0xb8dfd0 (363 B), client.dll:0xadc0f0 (363 B)
void QuaternionVectors(const Quaternion& q, Vector* pForward, Vector* pLeft, Vector* pUp) {
    *pForward = Vector(1.0f - 2.0f * q.y * q.y - 2.0f * q.z * q.z,
                       2.0f * q.w * q.z + 2.0f * q.x * q.y,
                       2.0f * q.x * q.z - 2.0f * q.w * q.y);
    *pLeft = Vector(2.0f * q.x * q.y - 2.0f * q.w * q.z,
                    1.0f - 2.0f * q.x * q.x - 2.0f * q.z * q.z,
                    2.0f * q.y * q.z + 2.0f * q.w * q.x);
    *pUp = Vector(2.0f * q.x * q.z + 2.0f * q.w * q.y,
                  2.0f * q.y * q.z - 2.0f * q.w * q.x,
                  1.0f - 2.0f * q.x * q.x - 2.0f * q.y * q.y);
}
