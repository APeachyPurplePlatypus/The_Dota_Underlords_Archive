// src: RTTI CNavPoly, server.dll:0xbb26f0 (781 B, 5 chunks); guess: name UpdateBounds
// Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include.

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include <float.h>

#include "source2/mathlib/vector_inlines.h"
#include "source2/navlib_volumes.h"

static inline void AddPointToBounds(const Vector& v, Vector& mins, Vector& maxs) {
    for (int i = 0; i < 3; ++i) {
        vec_t val = v[i];
        if (val < mins[i])
            mins[i] = val;
        if (val > maxs[i])
            maxs[i] = val;
    }
}

struct CNavPolyTriangleIterator {
    const CNavPoly* m_pPoly;
    int m_nIndex;
    Vector m_v0;
    Vector m_v1;
    Vector m_v2;

    static inline Vector GetVertex(const CNavPoly* pPoly, int nIndex) {
        return pPoly->m_aVerts[nIndex];
    }

    int Prev(int i) const {
        int n = m_pPoly->m_nVertCount;
        int d = i - 1;
        return (d + n) % n;
    }

    explicit CNavPolyTriangleIterator(const CNavPoly* pPoly) : m_pPoly(pPoly) {
        m_nIndex = Prev(0);
        m_v0 = GetVertex(pPoly, 0);
        m_v1 = GetVertex(pPoly, m_nIndex);
        m_v2 = GetVertex(pPoly, Prev(m_nIndex));
    }

    bool IsValid() const { return m_nIndex != 1; }

    void Next() {
        if (m_nIndex != 1) {
            m_nIndex = Prev(m_nIndex);
            m_v1 = GetVertex(m_pPoly, m_nIndex);
            m_v2 = GetVertex(m_pPoly, Prev(m_nIndex));
        }
    }
};

void CNavPoly::UpdateBounds() {
    ComputeCenter();

    m_vBoundsMin.Init(FLT_MAX, FLT_MAX, FLT_MAX);
    m_vBoundsMax.Init(-FLT_MAX, -FLT_MAX, -FLT_MAX);
    for (int i = 0; i < m_nVertCount; ++i) {
        AddPointToBounds(CNavPolyTriangleIterator::GetVertex(this, i), m_vBoundsMin, m_vBoundsMax);
    }

    m_flArea = 0.0f;
    for (CNavPolyTriangleIterator it(this); it.IsValid(); it.Next()) {
        Vector e1 = it.m_v1 - it.m_v0;
        Vector e2 = it.m_v2 - it.m_v0;
        Vector vCross;
        CrossProduct(e1, e2, vCross);
        m_flArea += vCross.Length() * 0.5f;
    }

    ComputePlane();

    float flMaxZ = -FLT_MAX;
    float flMinZ = FLT_MAX;
    for (int i = 0; i < m_nVertCount; ++i) {
        float flZ = m_aVerts[i].z;
        if (flZ > flMaxZ) flMaxZ = flZ;
        if (flZ < flMinZ) flMinZ = flZ;
    }
    m_nFlags = (m_nFlags & ~1u) | (((flMaxZ - flMinZ) < 0.05f) ? 1u : 0u);
}
