// src: guess - compute clamped 2D line-segment crossing point on nav portal edge (server.dll:0xbb13c0)
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#include <stdint.h>
#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"

struct Line2D_t {
    Vector2D m_vOrigin;
    Vector2D m_vDelta;
};

bool IntersectInfiniteLines2D(const Line2D_t& lineA, const Line2D_t& lineB, float* pOutS, float* pOutT); // src: server.dll:0x98f050
void CalcClosestPointOnLineSegment(const Vector& P, const Vector& vLineA, const Vector& vLineB, Vector& vClosest, float* t); // src: server.dll:0xb89a20

struct NavPortalSegment {
    Vector m_vStart;
    Vector m_vEnd;

    Vector ComputeCrossingPoint(const Vector& vFrom, const Vector& vTo) const;
};

// server.dll:0xbb13c0
Vector NavPortalSegment::ComputeCrossingPoint(const Vector& vFrom, const Vector& vTo) const {
    Line2D_t rayPath;
    rayPath.m_vOrigin.x = vFrom.x;
    rayPath.m_vOrigin.y = vFrom.y;
    rayPath.m_vDelta.x = vTo.x - vFrom.x;
    rayPath.m_vDelta.y = vTo.y - vFrom.y;

    Line2D_t rayPortal;
    rayPortal.m_vOrigin.y = m_vStart.y;
    rayPortal.m_vOrigin.x = m_vStart.x;
    rayPortal.m_vDelta.x = m_vEnd.x - m_vStart.x;
    rayPortal.m_vDelta.y = m_vEnd.y - m_vStart.y;

    float flS, flT;
    if (!IntersectInfiniteLines2D(rayPath, rayPortal, &flS, &flT)) {
        Vector vClosest;
        CalcClosestPointOnLineSegment(vTo, m_vStart, m_vEnd, vClosest, nullptr);
        return vClosest;
    }

    if (flS < 0.0f) {
        Vector vClosest;
        CalcClosestPointOnLineSegment(vFrom, m_vStart, m_vEnd, vClosest, nullptr);
        return vClosest;
    }

    float flClampedT = flT;
    if (flClampedT < 0.1f) {
        flClampedT = 0.1f;
    } else if (flClampedT > 0.9f) {
        flClampedT = 0.9f;
    }

    return Vector(
        m_vStart.x + rayPortal.m_vDelta.x * flClampedT,
        m_vStart.y + rayPortal.m_vDelta.y * flClampedT,
        m_vStart.z + (m_vEnd.z - m_vStart.z) * flClampedT);
}
