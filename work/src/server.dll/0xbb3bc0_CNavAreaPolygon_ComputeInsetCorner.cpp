// src: guess - compute inset polygon corner along inward edge-normal bisector (server.dll:0xbb3bc0, calls 0xbb32b0 GetEdgeNormal & 0xb8f280 VectorNormalize)
// Area: tier1 | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include <stddef.h>
#include <stdint.h>
#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"

struct CNavAreaPolygon {
    uint64_t m_nId;             // +0x00
    Vector m_vCorners[4];       // +0x08..+0x38
    Vector m_vCenter;           // +0x38..+0x44
    Vector m_vNormal;           // +0x44..+0x50
    Vector m_vMins;             // +0x50..+0x5c
    Vector m_vMaxs;             // +0x5c..+0x68
    float m_flArea;             // +0x68
    int8_t m_nCornerCount;      // +0x6c

    Vector GetEdgeNormal(int iEdge) const;
    Vector ComputeInsetCorner(int iCorner, float flInset) const;
};
static_assert(offsetof(CNavAreaPolygon, m_vCorners) == 0x08, "CNavAreaPolygon::m_vCorners");
static_assert(offsetof(CNavAreaPolygon, m_vCenter) == 0x38, "CNavAreaPolygon::m_vCenter");
static_assert(offsetof(CNavAreaPolygon, m_nCornerCount) == 0x6c, "CNavAreaPolygon::m_nCornerCount");

inline Vector VectorNormalized(const Vector& v) {
    Vector vOut = v;
    VectorNormalize(vOut);
    return vOut;
}

// server.dll:0xbb3bc0 (416 B)
Vector CNavAreaPolygon::ComputeInsetCorner(int iCorner, float flInset) const {
    int iPrev = (iCorner - 1 + m_nCornerCount) % m_nCornerCount;
    Vector vPrev;
    vPrev = GetEdgeNormal(iPrev);
    vPrev += GetEdgeNormal(iCorner);
    Vector vCorner = m_vCorners[iCorner];

    Vector vDir = VectorNormalized(Vector(-vPrev.x, -vPrev.y, -vPrev.z));

    Vector vCenter = m_vCenter;
    float flDot = DotProduct(vCenter - vCorner, vDir);
    if (flDot < 0.0f) {
        flDot = 0.0f;
    }
    float flMaxDist = flDot - 1.0f;
    if (flMaxDist < 0.0f) {
        flMaxDist = 0.0f;
    }
    float flDist = (flMaxDist < flInset) ? flMaxDist : flInset;
    return vCorner + vDir * flDist;
}
