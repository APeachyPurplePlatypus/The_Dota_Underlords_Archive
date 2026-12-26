// src: RTTI std::_Func_impl_no_alloc<<lambda_...>,void,int,NavBoundarySeg_t const &>
//      (vtable at server.dll:0xc7a0f8, slot 2 _Do_call; server.dll:0xbc8850, 367 B; client.dll twin).
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include

#include <float.h>
#include <functional>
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

static inline const Vector2D& AsVector2D(const Vector& v) {
    return reinterpret_cast<const Vector2D&>(v);
}

static inline float DotProduct2D(const Vector2D& a, const Vector2D& b) {
    return a.x * b.x + a.y * b.y;
}

static inline float Max(float a, float b) {
    return a > b ? a : b;
}

float CalcDistBetweenLineSegments2D(const Vector2D& a0, const Vector2D& a1, const Vector2D& b0, const Vector2D& b1);
float CalcDistanceToLineSegment2D(const Vector2D& P, const Vector2D& vLineA, const Vector2D& vLineB, float* t);
float SweepCircleAgainstLineSegment2D(const Vector2D& vStart, const Vector2D& vEnd, const Vector2D& segA, const Vector2D& segB, float flRadius);
Vector2D IntersectLineSegments2D(const Vector2D& a0, const Vector2D& a1, const Vector2D& b0, const Vector2D& b1);

// src: guess - builds the std::function callback passed to boundary segment traversal
std::function<void(int, const NavBoundarySeg_t&)> MakeNavBoundarySegTraceCallback(
    const Vector2D& vStart,
    const Vector2D& vEnd,
    float flRadius,
    float& flBestFraction,
    int& nHitIndex,
    bool bSwept)
{
    return [vStart, vEnd, flRadius, &flBestFraction, &nHitIndex, bSwept](int nIndex, const NavBoundarySeg_t& seg) {
        const Vector2D& vSegStart = AsVector2D(seg.m_vStart);
        const Vector2D& vSegEnd = AsVector2D(seg.m_vEnd);
        if (CalcDistBetweenLineSegments2D(vStart, vEnd, vSegStart, vSegEnd) >= flRadius)
            return;

        Vector2D vMove = vEnd - vStart;
        Vector2D vEdgeNormal(vSegStart.y - vSegEnd.y, vSegEnd.x - vSegStart.x);
        if (DotProduct2D(vEdgeNormal, vMove) < 0.0f)
            return;

        if (CalcDistanceToLineSegment2D(vStart, vSegStart, vSegEnd, nullptr) <= flRadius) {
            nHitIndex = nIndex;
            flBestFraction = 0.0f;
            return;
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
            nHitIndex = nIndex;
            flBestFraction = flFraction;
        }
    };
}
