// src: guess - CalcPathSegmentDistances (server.dll:0xbc6880, 625 B, 3-chunk);
//      navlib path segment distance computation sibling of server.dll:0xbc7ed0 (TraceBoundarySegList).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <float.h>
#include "source2/mathlib/vector.h"

struct Vector2D {
    Vector2D() {}
    Vector2D(float X, float Y) : x(X), y(Y) {}
    Vector2D(const Vector2D& vOther) : x(vOther.x), y(vOther.y) {}

    float x, y;
};

struct NavBoundarySeg_t {
    Vector m_vStart;
    Vector m_vEnd;
};

struct Line2D_t {
    Line2D_t(const Vector2D& vStart, const Vector2D& vEnd) {
        m_vOrigin.x = vStart.x;
        m_vOrigin.y = vStart.y;
        m_vDelta.x = vEnd.x - vStart.x;
        m_vDelta.y = vEnd.y - vStart.y;
    }

    Vector2D m_vOrigin;
    Vector2D m_vDelta;
};

static inline const Vector2D& AsVector2D(const Vector& v) {
    return reinterpret_cast<const Vector2D&>(v);
}

static inline float Min(float a, float b) {
    return a < b ? a : b;
}

bool IntersectLine2D(const Line2D_t& lineA, const Line2D_t& lineB, float* pOutS, float* pOutT); // src: server.dll:0x98f050
float CalcDistanceToLineSegment2D(const Vector2D& P, const Vector2D& vLineA, const Vector2D& vLineB, float* t); // src: server.dll:0xb89eb0

static inline float CalcDistBetweenLineSegments2D(const Vector2D& a0, const Vector2D& a1, const Vector2D& b0, const Vector2D& b1) {
    float s, t;
    if (IntersectLine2D(Line2D_t(a0, a1), Line2D_t(b0, b1), &s, &t) && s >= 0.0f && s <= 1.0f && t >= 0.0f && t <= 1.0f) {
        return 0.0f;
    }

    float d0 = CalcDistanceToLineSegment2D(b0, a0, a1, nullptr);
    float d1 = CalcDistanceToLineSegment2D(b1, a0, a1, nullptr);
    float d2 = CalcDistanceToLineSegment2D(a0, b0, b1, nullptr);
    float d3 = CalcDistanceToLineSegment2D(a1, b0, b1, nullptr);
    return Min(Min(d3, d2), Min(d1, d0));
}

// src: guess - server.dll:0xbc6880
void CalcPathSegmentDistances(
    int nSegCount,
    const NavBoundarySeg_t* pSegs,
    int nPathVertCount,
    const Vector* pPathVerts,
    float* pOutDists)
{
    for (int i = 0; i < nPathVertCount - 1; ++i) {
        float flMinDist = FLT_MAX;
        for (int j = 0; j < nSegCount; ++j) {
            float flDist = CalcDistBetweenLineSegments2D(
                AsVector2D(pPathVerts[i]),
                AsVector2D(pPathVerts[i + 1]),
                AsVector2D(pSegs[j].m_vStart),
                AsVector2D(pSegs[j].m_vEnd));
            flMinDist = Min(flDist, flMinDist);
        }
        pOutDists[i] = flMinDist;
    }
}
