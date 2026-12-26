// src: guess - compute closest points and 2D distance between two nav polygon edges (server.dll:0xbb2290)
#include <stdint.h>
#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"

extern void CalcClosestPointOnLineSegments(
    const Vector& a0, const Vector& a1,
    const Vector& b0, const Vector& b1,
    Vector& ptA, Vector& ptB,
    float* pT1, float* pT2); // src: server.dll:0xbc9780

struct NavPolygon {
    uint64_t m_nId;           // +0x00
    Vector m_Verts[8];        // +0x08..+0x68
    uint32_t m_nFlags;        // +0x68
    int8_t m_nVertCount;      // +0x6c

    Vector GetVertex(int i) const { return m_Verts[i]; }
};

struct EdgeClosestResult {
    Vector m_vPointB;   // +0x00
    Vector m_vPointA;   // +0x0c
    float m_flDist2D;   // +0x18
};

static inline float Dist2D(const Vector& a, const Vector& b) {
    float dx = a.x - b.x;
    float dy = a.y - b.y;
    return FastSqrt(dy * dy + dx * dx);
}

// server.dll:0xbb2290
void ComputeEdgeClosestPoints(const NavPolygon* pPolyA, const NavPolygon* pPolyB, int edgeA, int edgeB, EdgeClosestResult* pOut) {
    Vector a0 = pPolyA->GetVertex(edgeA);
    Vector a1 = pPolyA->GetVertex((edgeA + 1) % pPolyA->m_nVertCount);
    Vector b0 = pPolyB->GetVertex(edgeB);
    Vector b1 = pPolyB->GetVertex((edgeB + 1) % pPolyB->m_nVertCount);
    CalcClosestPointOnLineSegments(a0, a1, b0, b1, pOut->m_vPointA, pOut->m_vPointB, nullptr, nullptr);
    pOut->m_flDist2D = Dist2D(pOut->m_vPointB, pOut->m_vPointA);
}
