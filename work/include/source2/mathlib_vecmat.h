#pragma once
// Source 2 mathlib vector/matrix rotation, transform, quaternion, and random sphere declarations.
// src: public/mathlib/mathlib.h, mathlib/mathlib_base.cpp;
//      imp:tier0.dll!V_atan2f, imp:tier0.dll!V_sincosf, imp:tier0.dll!V_powf,
//      imp:tier0.dll!V_acosf, imp:vstdlib.dll!RandomFloat;
//      server.dll:0xb88b30 / client.dll:0xad58f0 (AngleQuaternion(QAngle), 307 B),
//      server.dll:0xb88c70 / client.dll:0xad5a30 (AngleQuaternion(RadianEuler), 307 B),
//      client.dll:0xadaeb0 (QuaternionAlign, 298 B),
//      client.dll:0xadba40 (QuaternionMult, 294 B),
//      server.dll:0xb8e260 / client.dll:0xadc380 (RandomVectorInUnitSphere, 279 B),
//      server.dll:0xb8f050 / client.dll:0xadcde0 (VectorAngles, 249 B),
//      server.dll:0xb8f150 / client.dll:0xadcee0 (VectorIRotate, 134 B),
//      server.dll:0xb8f3e0 / client.dll:0xadd4e0 (VectorRotate, 134 B),
//      server.dll:0xb8f470 / client.dll:0xadd570 (VectorTransform, 149 B).
// Canonical recipe: 14.29.30037 --profile valve -- /fp:fast.

#include "source2/mathlib_types.h"

extern "C" {
__declspec(dllimport) float V_atan2f(float y, float x);              // src: imp:tier0.dll!V_atan2f
__declspec(dllimport) void V_sincosf(float x, float* s, float* c);   // src: imp:tier0.dll!V_sincosf
__declspec(dllimport) float V_powf(float x, float y);                // src: imp:tier0.dll!V_powf
__declspec(dllimport) float V_acosf(float x);                        // src: imp:tier0.dll!V_acosf
__declspec(dllimport) float RandomFloat(float flMinVal, float flMaxVal); // src: imp:vstdlib.dll!RandomFloat
}

void AngleQuaternion(const QAngle& angles, Quaternion& outQuat);
void AngleQuaternion(const RadianEuler& angles, Quaternion& outQuat);
void AngleMatrix(const QAngle& angles, const Vector& position, matrix3x4_t& matrix); // src: public/mathlib/mathlib.h, server.dll:0xb889b0
bool operator==(const QAngle& a, const QAngle& b); // src: client.dll:0x08f040
void QuaternionSlerp(const Quaternion& start, const Quaternion& end, float fraction, Quaternion& result); // src: client.dll:0xadbeb0
void QuaternionAngles(const Quaternion& rotation, QAngle& angles); // src: client.dll:0xadafe0
void QuaternionAlign(const Quaternion& p, const Quaternion& q, Quaternion& qt);
void QuaternionMult(const Quaternion& p, const Quaternion& q, Quaternion& qt);
Vector RandomVectorInUnitSphere();
void VectorAngles(const Vector& forward, QAngle& angles);
void VectorIRotate(const Vector* __restrict in1, const matrix3x4_t& __restrict in2, Vector* __restrict out);
void VectorRotate(const Vector* __restrict in1, const matrix3x4_t& __restrict in2, Vector* __restrict out);
void VectorTransform(const Vector* __restrict in1, const matrix3x4_t& __restrict in2, Vector* __restrict out);
void VectorVectors(const Vector& forward, Vector& right, Vector& up); // src: public/mathlib/mathlib.h, server.dll:0xb8f510
