// src: guess - TraceBoundarySegList (server.dll:0xbc7ed0, 891 B, 5-chunk);
//      navlib boundary segment trace loop sibling of server.dll:0xbc8850 (NavBoundarySegTraceLambda).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <float.h>
#include <math.h>
#include "source2/mathlib/vector.h"
#include "source2/mathlib/vector_inlines.h"

struct Vector2D {
    Vector2D() {}
    Vector2D(float X, float Y) : x(X), y(Y) {}
    Vector2D(const Vector2D& vOther) : x(vOther.x), y(vOther.y) {}

    float Length() const { return FastSqrt(x * x + y * y); }
    Vector2D operator-(const Vector2D& v) const { return Vector2D(x - v.x, y - v.y); }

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

static inline float DotProduct2D(const Vector2D& a, const Vector2D& b) {
    return a.x * b.x + a.y * b.y;
}

static inline float Min(float a, float b) {
    return a < b ? a : b;
}

static inline float Max(float a, float b) {
    return a > b ? a : b;
}

bool IntersectLine2D(const Line2D_t& lineA, const Line2D_t& lineB, float* pOutS, float* pOutT); // src: server.dll:0x98f050
float CalcDistanceToLineSegment2D(const Vector2D& P, const Vector2D& vLineA, const Vector2D& vLineB, float* t); // src: server.dll:0xb89eb0
float SweepCircleAgainstLineSegment2D(const Vector2D& vStart, const Vector2D& vEnd, const Vector2D& segA, const Vector2D& segB, float flRadius); // src: server.dll:0xbc8250
Vector2D IntersectLineSegments2D(const Vector2D& a0, const Vector2D& a1, const Vector2D& b0, const Vector2D& b1); // src: server.dll:0xbc6b00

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

// src: guess - server.dll:0xbc7ed0
float TraceBoundarySegList(
    int nSegCount,
    const NavBoundarySeg_t* pSegs,
    const Vector2D& vStart,
    const Vector2D& vEnd,
    float flRadius,
    int* pOutHitIndex,
    bool bSwept)
{
    float flBestFraction = 1.0f;
    int nHitIndex = -1;

    for (int i = 0; i < nSegCount; ++i) {
        const Vector2D& vSegStart = AsVector2D(pSegs[i].m_vStart);
        const Vector2D& vSegEnd = AsVector2D(pSegs[i].m_vEnd);

        if (CalcDistBetweenLineSegments2D(vStart, vEnd, vSegStart, vSegEnd) >= flRadius)
            continue;

        Vector2D vMove = vEnd - vStart;
        Vector2D vEdgeNormal(vSegStart.y - vSegEnd.y, vSegEnd.x - vSegStart.x);
        if (DotProduct2D(vEdgeNormal, vMove) < 0.0f)
            continue;

        if (CalcDistanceToLineSegment2D(vStart, vSegStart, vSegEnd, nullptr) <= flRadius) {
            nHitIndex = i;
            flBestFraction = 0.0f;
            i = nSegCount;
            continue;
        }

        float flFraction;
        if (bSwept) {
            flFraction = SweepCircleAgainstLineSegment2D(vStart, vEnd, vSegStart, vSegEnd, flRadius);
        } else {
            float flMoveLen = (vEnd - vStart).Length();
            Vector2D vHit = IntersectLineSegments2D(vStart, vEnd, vSegStart, vSegEnd);
            flFraction = (vStart - vHit).Length() / Max(flMoveLen, FLT_EPSILON);
        }

        if (flFraction < flBestFraction) {
            nHitIndex = i;
            flBestFraction = flFraction;
        }
    }

    if (pOutHitIndex) {
        *pOutHitIndex = nHitIndex;
    }
    return flBestFraction;
}
