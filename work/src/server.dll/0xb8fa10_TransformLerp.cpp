// src: Source 2 mathlib TransformLerp (server.dll:0xb8fa10, client.dll:0xadf8b0)
#include "source2/mathlib/transform_simd.h"

extern void QuaternionBlend(const QuaternionAligned& p, const QuaternionAligned& q, float t, QuaternionAligned& qt); // src: server.dll:0xb8d6a0, client.dll:0xadb480

// server.dll:0xb8fa10, client.dll:0xadf8b0
// guess: function name
void TransformLerp(const CTransform& t1, const CTransform& t2, float flPercent, CTransform& out) {
    QuaternionBlend(t1.m_orientation, t2.m_orientation, flPercent, out.m_orientation);
    float z2 = t2.m_vPosition.GetZ();
    float y2 = t2.m_vPosition.GetY();
    float x2 = t2.m_vPosition.GetX();
    float z1 = t1.m_vPosition.GetZ();
    float y1 = t1.m_vPosition.GetY();
    float x1 = t1.m_vPosition.GetX();
    float rx = x1 + (x2 - x1) * flPercent;
    float ry = y1 + (y2 - y1) * flPercent;
    float rz = z1 + (z2 - z1) * flPercent;
    out.m_vPosition.m_Value = _mm_set_ps(0.0f, rz, ry, rx);
}
