// Source 2 navlib CNavPoly triangle-fan geometry queries.
// src: RTTI (.?AVCNavPoly@@ in server.dll);
//      server.dll:0xbb1a50 (CNavPoly::GetDistSqrToPoint, 507 B, 3 chunks),
//      server.dll:0xbb1c50 (CNavPoly::ComputeCenter, 840 B, 3 chunks),
//      server.dll:0xbb2d90 (CNavPoly::GetClosestPoint, 561 B, 3 chunks).
// Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include.

#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include <float.h>

#include "source2/mathlib/vector_inlines.h"
#include "source2/navlib_poly_geometry.h"
#include "source2/navlib_volumes.h"

// src: server.dll:0xbb1a50, 0xbb1c50, 0xbb2d90, 0xbb26f0, 0xbb35d0, 0xbb44f0 (shared CNavPoly fan-triangulation iterator); guess: name
struct CNavPolyTriangleIterator {
    const CNavPoly* m_pPoly;
    int m_nIndex;
    Vector m_v0;
    Vector m_v1;
    Vector m_v2;

    static inline Vector GetVertex(const CNavPoly* pPoly, int nIndex) {
        return pPoly->m_aVerts[nIndex];
    }

    explicit CNavPolyTriangleIterator(const CNavPoly* pPoly) : m_pPoly(pPoly) {
        int n = pPoly->m_nVertCount;
        m_nIndex = (n - 1) % n;
        m_v0 = GetVertex(pPoly, 0);
        m_v1 = GetVertex(pPoly, m_nIndex);
        m_v2 = GetVertex(pPoly, (m_nIndex + n - 1) % n);
    }

    bool IsValid() const { return m_nIndex != 1; }

    void Next() {
        if (m_nIndex != 1) {
            int n = m_pPoly->m_nVertCount;
            m_nIndex = (m_nIndex + n - 1) % n;
            m_v1 = GetVertex(m_pPoly, m_nIndex);
            m_v2 = GetVertex(m_pPoly, (m_nIndex + n - 1) % n);
        }
    }
};

// src: server.dll:0xbb1a50 (507 B, 3 chunks); guess: name
float CNavPoly::GetDistSqrToPoint(const Vector& pos) const {
    float flBestDistSqr = FLT_MAX;
    for (CNavPolyTriangleIterator it(this); it.IsValid(); it.Next()) {
        Vector v0, v1, v2;
        v0 = it.m_v0;
        v1 = it.m_v1;
        v2 = it.m_v2;
        Vector vClosest = ClosestPointOnTriangle(pos, v0, v1, v2);
        Vector vDelta = pos - vClosest;
        float flDistSqr = vDelta.LengthSqr();
        if (flDistSqr < flBestDistSqr) {
            flBestDistSqr = flDistSqr;
        }
    }
    return flBestDistSqr;
}

// src: server.dll:0xbb1c50 (840 B, 3 chunks); guess: name
void CNavPoly::ComputeCenter() {
    m_center = vec3_origin;
    float flTotalArea = 0.0f;
    for (CNavPolyTriangleIterator it(this); it.IsValid(); it.Next()) {
        Vector e1 = it.m_v1 - it.m_v0;
        Vector e2 = it.m_v2 - it.m_v0;
        Vector vCross;
        CrossProduct(e1, e2, vCross);
        float flTriArea = FastSqrt(vCross.LengthSqr()) * 0.5f;
        Vector vTriCenter = (it.m_v1 + it.m_v0 + it.m_v2) * (1.0f / 3.0f);
        m_center += vTriCenter * flTriArea;
        flTotalArea += flTriArea;
    }
    if (flTotalArea > 1.0e-6f) {
        m_center /= flTotalArea;
    } else {
        m_center = CNavPolyTriangleIterator::GetVertex(this, 0);
    }
}

// src: server.dll:0xbb2d90 (561 B, 3 chunks); SDK name CNavArea::GetClosestPointOnArea
Vector CNavPoly::GetClosestPoint(const Vector& pos) const {
    Vector vBest;
    float flBestDistSqr = FLT_MAX;
    for (CNavPolyTriangleIterator it(this); it.IsValid(); it.Next()) {
        Vector v0, v1, v2;
        v0 = it.m_v0;
        v1 = it.m_v1;
        v2 = it.m_v2;
        Vector vClosest = ClosestPointOnTriangle(pos, v0, v1, v2);
        Vector vDelta = pos - vClosest;
        float flDistSqr = vDelta.LengthSqr();
        if (flDistSqr < flBestDistSqr) {
            flBestDistSqr = flDistSqr;
            vBest = vClosest;
        }
    }
    return vBest;
}
