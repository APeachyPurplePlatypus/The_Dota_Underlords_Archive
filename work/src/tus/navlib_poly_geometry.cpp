// Source 2 navlib CNavPoly 2D geometry queries.
// src: RTTI (.?AVCNavPoly@@ in server.dll);
//      server.dll:0xbb1520 (CNavPoly::GetMaxVertexDistance, 430 B, 4 chunks, exact-refs),
//      server.dll:0xbb24b0 (CNavPoly::GetClosestCorner2D, 572 B, 3 chunks, exact-refs),
//      server.dll:0xbb3450 (CNavPoly::GetMaxCornerDist2DSqr, 379 B, 1 chunk, exact-refs),
//      server.dll:0xbb4880 (CNavPoly::Contains2D, 352 B, 1 chunk),
//      server.dll:0xbb49e0 (CNavPoly::Contains2DWithHullMask, 368 B, 1 chunk).
// Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include.

#include <float.h>
#include <math.h>

#include "source2/mathlib/vector_inlines.h"
#include "source2/navlib_volumes.h"
#include "source2/tier0/basetypes.h"

// src: server.dll:0xbb1520 (430 B, 4 chunks, exact-refs); guess: name
float CNavPoly::GetMaxVertexDistance() const {
    float flMaxDistSqr = 0.0f;
    if (m_nVertCount >= 3) {
        flMaxDistSqr = Max(
            (m_aVerts[0] - m_aVerts[1]).LengthSqr(),
            (m_aVerts[0] - m_aVerts[2]).LengthSqr()
        );
        flMaxDistSqr = Max(flMaxDistSqr, (m_aVerts[1] - m_aVerts[2]).LengthSqr());
        if (m_nVertCount == 4) {
            flMaxDistSqr = Max(flMaxDistSqr, (m_aVerts[3] - m_aVerts[0]).LengthSqr());
            flMaxDistSqr = Max(flMaxDistSqr, (m_aVerts[3] - m_aVerts[1]).LengthSqr());
            flMaxDistSqr = Max(flMaxDistSqr, (m_aVerts[3] - m_aVerts[2]).LengthSqr());
        }
    }
    return sqrtf(flMaxDistSqr);
}

// src: server.dll:0xbb24b0 (572 B, 3 chunks, exact-refs); guess: name
int CNavPoly::GetClosestCorner2D(const Vector2D& pos) const {
    int nBest = -1;
    float flBestDistSqr = FLT_MAX;
    for (int i = 0; i < m_nVertCount; ++i) {
        Vector vVert = m_aVerts[i];
        float flDx = pos.x - vVert.x;
        float flDy = pos.y - vVert.y;
        float flDistSqr = flDy * flDy + flDx * flDx;
        if (flDistSqr < flBestDistSqr) {
            flBestDistSqr = flDistSqr;
            nBest = i;
        }
    }
    return nBest;
}

// src: server.dll:0xbb3450 (379 B, 1 chunk, exact-refs); guess: name
float CNavPoly::GetMaxCornerDist2DSqr(const Vector& pos) const {
    float flMaxDistSqr = -1.0f;
    for (int i = 0; i < m_nVertCount; ++i) {
        Vector vVert = m_aVerts[i];
        float flDx = pos.x - vVert.x;
        float flDy = pos.y - vVert.y;
        float flDistSqr = flDy * flDy + flDx * flDx;
        if (flDistSqr > flMaxDistSqr) {
            flMaxDistSqr = flDistSqr;
        }
    }
    return flMaxDistSqr;
}

// src: server.dll:0xbb4880 (352 B, 1 chunk); SDK name CNavPoly::Contains2D
bool CNavPoly::Contains2D(const Vector& pos, float flTol) const {
    if (pos.x < m_vBoundsMin.x - flTol || pos.x > m_vBoundsMax.x + flTol ||
        pos.y < m_vBoundsMin.y - flTol || pos.y > m_vBoundsMax.y + flTol) {
        return false;
    }
    for (int i = 0; i < m_nVertCount; ++i) {
        Vector2D vPos = { pos.x, pos.y };
        int nNext = (i + 1) % m_nVertCount;
        Vector vNext = m_aVerts[nNext];
        Vector vEdge;
        vEdge.x = m_aVerts[nNext].x - m_aVerts[i].x;
        vEdge.y = m_aVerts[nNext].y - m_aVerts[i].y;
        vEdge.z = 0.0f;
        Vector vUp;
        vUp.Init(0.0f, 0.0f, 1.0f);
        Vector vNormal;
        CrossProduct(vEdge, vUp, vNormal);
        VectorNormalize(vNormal);
        Vector2D vDiff = { vPos.x - vNext.x, vPos.y - vNext.y };
        if (vDiff.x * vNormal.x + vDiff.y * vNormal.y > flTol) {
            return false;
        }
    }
    return true;
}

// src: server.dll:0xbb49e0 (368 B, 1 chunk); guess: name
bool CNavPoly::Contains2DWithHullMask(const Vector& pos, const uint8_t* pMask, float flTol) const {
    if ((*pMask & static_cast<uint8_t>(m_nHullIndex)) == 0) {
        return false;
    }
    if (pos.x < m_vBoundsMin.x - flTol || pos.x > m_vBoundsMax.x + flTol ||
        pos.y < m_vBoundsMin.y - flTol || pos.y > m_vBoundsMax.y + flTol) {
        return false;
    }
    for (int i = 0; i < m_nVertCount; ++i) {
        Vector2D vPos = { pos.x, pos.y };
        int nNext = (i + 1) % m_nVertCount;
        Vector vNext = m_aVerts[nNext];
        Vector vEdge;
        vEdge.x = m_aVerts[nNext].x - m_aVerts[i].x;
        vEdge.y = m_aVerts[nNext].y - m_aVerts[i].y;
        vEdge.z = 0.0f;
        Vector vUp;
        vUp.Init(0.0f, 0.0f, 1.0f);
        Vector vNormal;
        CrossProduct(vEdge, vUp, vNormal);
        VectorNormalize(vNormal);
        float flDist = (vPos.x - vNext.x) * vNormal.x + (vPos.y - vNext.y) * vNormal.y;
        if (flDist > flTol) {
            return false;
        }
    }
    return true;
}
