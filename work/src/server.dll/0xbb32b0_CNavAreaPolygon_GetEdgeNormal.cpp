// src: guess - compute outward unit normal of a nav area polygon edge (server.dll:0xbb32b0)
#include <stddef.h>
#include <stdint.h>
#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"

inline Vector VectorNormalizedSafe(const Vector& v, const Vector& vDefault) {
    Vector vOut = v;
    return (VectorNormalize(vOut) != 0.0f) ? vOut : vDefault;
}

struct CNavAreaPolygon {
    uint64_t m_nId;             // +0x00
    Vector m_vCorners[5];       // +0x08..+0x44
    Vector m_vNormal;           // +0x44..+0x50
    Vector m_vMins;             // +0x50..+0x5c
    Vector m_vMaxs;             // +0x5c..+0x68
    uint32_t m_nFlags;          // +0x68
    int8_t m_nCornerCount;      // +0x6c

    Vector GetEdgeNormal(int iEdge) const;
};
static_assert(offsetof(CNavAreaPolygon, m_vCorners) == 0x08, "CNavAreaPolygon::m_vCorners");
static_assert(offsetof(CNavAreaPolygon, m_vNormal) == 0x44, "CNavAreaPolygon::m_vNormal");
static_assert(offsetof(CNavAreaPolygon, m_nCornerCount) == 0x6c, "CNavAreaPolygon::m_nCornerCount");

// server.dll:0xbb32b0
Vector CNavAreaPolygon::GetEdgeNormal(int iEdge) const {
    Vector vNext = m_vCorners[(iEdge + 1) % m_nCornerCount];
    Vector vCur = m_vCorners[iEdge];
    Vector vEdge = vCur - vNext;
    Vector vNormal;
    CrossProduct(m_vNormal, vEdge, vNormal);
    Vector vFallback;
    vFallback.x = 1.0f;
    vFallback.y = 0.0f;
    vFallback.z = 0.0f;
    return VectorNormalizedSafe(vNormal, vFallback);
}
