// Source 2 mathlib quaternion multiplication TU (calls out-of-line QuaternionAlign in mathlib_vecmat.cpp).
// src: mathlib/mathlib_base.cpp;
//      client.dll:0xadba40 (QuaternionMult, 294 B, exact-refs via intra-PE QuaternionAlign).
// Canonical recipe: 14.29.30037 --profile valve -- /fp:fast.

#include "source2/mathlib_vecmat.h"

void QuaternionMult(const Quaternion& p, const Quaternion& q, Quaternion& qt) {
    if (&p == &qt) {
        Quaternion p2 = p;
        QuaternionMult(p2, q, qt);
    } else {
        Quaternion q2;
        QuaternionAlign(p, q, q2);
        qt.x = p.x * q2.w + p.y * q2.z - p.z * q2.y + p.w * q2.x;
        qt.y = -p.x * q2.z + p.y * q2.w + p.z * q2.x + p.w * q2.y;
        qt.z = p.x * q2.y - p.y * q2.x + p.z * q2.w + p.w * q2.z;
        qt.w = -p.x * q2.x - p.y * q2.y - p.z * q2.z + p.w * q2.w;
    }
}
