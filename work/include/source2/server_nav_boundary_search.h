#pragma once
// Navmesh nearby-area breadth-first search helpers.
// src: server.dll:0xa3e100 (CollectAreasNearSegment, encloses 0xa4c390 and 0xa4c5c0).
// Struct and free-function names below are guesses unless noted from RTTI or public SDK.

#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/nav_breadth_first_search.h"
#include "source2/tier1/utlvector.h"

// src: server.dll:0xa4c390, 0xbc7ed0 (2D parametric line origin + delta); guess: name
struct NavLine2D_t {
    NavLine2D_t(const Vector2D& vStart, const Vector2D& vEnd) {
        m_vOrigin.x = vStart.x;
        m_vOrigin.y = vStart.y;
        m_vDelta.x = vEnd.x - vStart.x;
        m_vDelta.y = vEnd.y - vStart.y;
    }

    Vector2D m_vOrigin; // +0x00
    Vector2D m_vDelta;  // +0x08
};
static_assert(sizeof(NavLine2D_t) == 0x10, "NavLine2D_t size");

// src: public Source SDK mathlib/mathlib_base.cpp (server.dll:0xb89eb0)
float CalcDistanceToLineSegment2D(const Vector2D& P, const Vector2D& vLineA, const Vector2D& vLineB, float* t);
// src: server.dll:0xa3e100 (encloses 0xa4c390 and 0xa4c5c0); guess: name
int CollectAreasNearSegment(
    CNavArea* pStartArea,
    const Vector2D& vSegA,
    const Vector2D& vSegB,
    float flMaxDist,
    CPathCostBase* pPathCost,
    CUtlVector<CNavArea*>* pOutAreas);

inline const Vector2D& NavVecAs2D(const Vector& v) {
    return reinterpret_cast<const Vector2D&>(v);
}

inline bool IntersectNavLine2D(const NavLine2D_t& lineA, const NavLine2D_t& lineB, float* pOutS, float* pOutT) {
    float denom = lineA.m_vDelta.x * lineB.m_vDelta.y - lineA.m_vDelta.y * lineB.m_vDelta.x;
    if (fabsf(denom) < 1e-6f)
        return false;
    float s = ((lineB.m_vOrigin.x - lineA.m_vOrigin.x) * lineB.m_vDelta.y +
               (lineA.m_vOrigin.y - lineB.m_vOrigin.y) * lineB.m_vDelta.x) / denom;
    float t;
    if (fabsf(lineB.m_vDelta.x) > fabsf(lineB.m_vDelta.y)) {
        t = (lineA.m_vDelta.x * s + (lineA.m_vOrigin.x - lineB.m_vOrigin.x)) / lineB.m_vDelta.x;
    } else {
        t = (lineA.m_vDelta.y * s + (lineA.m_vOrigin.y - lineB.m_vOrigin.y)) / lineB.m_vDelta.y;
    }
    *pOutS = s;
    *pOutT = t;
    return true;
}

inline float CalcDistBetweenNavSegments2D(const Vector2D& a0, const Vector2D& a1, const Vector2D& b0, const Vector2D& b1) {
    float s, t;
    if (IntersectNavLine2D(NavLine2D_t(a0, a1), NavLine2D_t(b0, b1), &s, &t) &&
        s >= 0.0f && s <= 1.0f && t >= 0.0f && t <= 1.0f) {
        return 0.0f;
    }

    float d0 = CalcDistanceToLineSegment2D(b0, a0, a1, nullptr);
    float d1 = CalcDistanceToLineSegment2D(b1, a0, a1, nullptr);
    float d2 = CalcDistanceToLineSegment2D(a0, b0, b1, nullptr);
    float d3 = CalcDistanceToLineSegment2D(a1, b0, b1, nullptr);
    return Min(Min(d3, d2), Min(d1, d0));
}
