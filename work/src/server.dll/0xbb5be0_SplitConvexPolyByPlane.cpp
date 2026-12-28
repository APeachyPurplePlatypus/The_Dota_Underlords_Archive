// src: server.dll:0xbb5be0 (1,434 B, 2 chunks; callers 0xbb6180 @ 0xbb61d4, 0xbb63b0 @ 0xbb688d);
//      free convex polygon plane-splitting helper in navlib.
// Canonical recipe: tier1 --profile valve --toolset 14.29.30148 -- /Ob3 /fp:fast /Iwork/include.

#include <math.h>
#include <stdint.h>

#define SOURCE2_MATHLIB_SDK_VECTOR_CTORS
#define SOURCE2_MATHLIB_SDK_VECTOR_ASSIGN
#include "source2/mathlib/vector.h"

// src: server.dll:0xbb5be0, 0xbb5830 (25-byte split polygon edge topology record; sizeof == 0x19); guess: name
struct NavSplitPolyInfo_t {
    int8_t m_nOrigEdge[8];            // +0x00 (-1 for newly created split/fan edges)
    int8_t m_nSplitNeighborPoly[8];   // +0x08 (output poly index across split edge)
    int8_t m_nSplitNeighborEdge[8];   // +0x10 (edge index on neighbor output poly)
    int8_t m_nFlags;                  // +0x18 (padding/flags byte; sizeof == 0x19)
};
static_assert(sizeof(NavSplitPolyInfo_t) == 0x19, "NavSplitPolyInfo_t size");

// src: server.dll:0xbb5be0 (1,434 B, 2 chunks); guess: name
int SplitConvexPolyByPlane(
    int nVerts,
    const Vector* pVerts,
    const Vector& vNormal,
    float flDist,
    float flEpsilon,
    int nMaxVertsPerPoly,
    int nMaxOutPolys,
    int* pOutVertCounts,
    Vector* pOutVerts,
    NavSplitPolyInfo_t* pOutInfo)
{
    struct PolySplitPoint_t {
        int m_nVertIdx;   // +0x00
        int m_nEdgeIdx;   // +0x04
        Vector m_vPos;    // +0x08
    };

    float flHalfEps = flEpsilon * 0.5f;

    int nSplits = 0;
    PolySplitPoint_t splits[2];
    splits[0].m_nVertIdx = -1;
    splits[0].m_nEdgeIdx = -1;
    splits[1].m_nVertIdx = -1;
    splits[1].m_nEdgeIdx = -1;

    float flPrevDist = vNormal.x * pVerts[0].x + vNormal.y * pVerts[0].y + vNormal.z * pVerts[0].z - flDist;
    float flPrevAbs = fabsf(flPrevDist);
    int nPrevSide;
    if (flPrevAbs < flHalfEps) {
        nPrevSide = 2;
    } else {
        nPrevSide = (flPrevDist < 0.0f) ? 1 : 0;
    }

    for (int i = 0; i < nVerts && nSplits < 2; ++i) {
        int nNext = (i + 1) % nVerts;
        const Vector& vNext = pVerts[nNext];
        float flNextDist = vNext.x * vNormal.x + vNext.y * vNormal.y + vNext.z * vNormal.z - flDist;
        float flNextAbs = fabsf(flNextDist);
        int nNextSide;
        if (flNextAbs < flHalfEps) {
            nNextSide = 2;
        } else {
            nNextSide = (flNextDist < 0.0f) ? 1 : 0;
        }

        if (nPrevSide == 2) {
            if (nNextSide == 2) {
                return 0;
            }
            splits[nSplits].m_nVertIdx = i;
            ++nSplits;
        } else if (nPrevSide != nNextSide && nNextSide != 2) {
            splits[nSplits].m_nEdgeIdx = i;
            float flFrac = flPrevAbs / (flNextAbs + flPrevAbs);
            splits[nSplits].m_vPos = Vector(
                (vNext.x - pVerts[i].x) * flFrac + pVerts[i].x,
                (vNext.y - pVerts[i].y) * flFrac + pVerts[i].y,
                (vNext.z - pVerts[i].z) * flFrac + pVerts[i].z);
            ++nSplits;
        }

        flPrevAbs = flNextAbs;
        nPrevSide = nNextSide;
    }

    if (nSplits < 2) {
        return 0;
    }

    int nOutPolys = 0;
    int nFirstPolyIdx[2];

    for (int h = 0; h < 2; ++h) {
        NavSplitPolyInfo_t* pInfo = &pOutInfo[nOutPolys];
        nFirstPolyIdx[h] = nOutPolys;
        int nStopVert;
        if (splits[h].m_nVertIdx != -1) {
            pOutVerts[nOutPolys * nMaxVertsPerPoly] = pVerts[splits[h].m_nVertIdx];
            nStopVert = (splits[h].m_nVertIdx - 1 + nVerts) % nVerts;
        } else {
            pOutVerts[nOutPolys * nMaxVertsPerPoly] = splits[h].m_vPos;
            nStopVert = splits[h].m_nEdgeIdx;
        }

        pInfo->m_nOrigEdge[0] = -1;

        int nCurVert;
        if (splits[1 - h].m_nVertIdx != -1) {
            pOutVerts[nOutPolys * nMaxVertsPerPoly + 1] = pVerts[splits[1 - h].m_nVertIdx];
            pInfo->m_nOrigEdge[1] = static_cast<int8_t>(splits[1 - h].m_nVertIdx);
            nCurVert = (splits[1 - h].m_nVertIdx + 1) % nVerts;
        } else {
            pOutVerts[nOutPolys * nMaxVertsPerPoly + 1] = splits[1 - h].m_vPos;
            pInfo->m_nOrigEdge[1] = static_cast<int8_t>(splits[1 - h].m_nEdgeIdx);
            nCurVert = (splits[1 - h].m_nEdgeIdx + 1) % nVerts;
        }
        pOutVertCounts[nOutPolys] = 2;

        int nPrevVert;
        do {
            int nVertIdx = pOutVertCounts[nOutPolys];
            nPrevVert = nCurVert;
            Vector vCur = pVerts[nCurVert];
            pOutVerts[nOutPolys * nMaxVertsPerPoly + nVertIdx] = vCur;
            pInfo->m_nOrigEdge[nVertIdx] = static_cast<int8_t>(nCurVert);
            pOutVertCounts[nOutPolys]++;

            if (nCurVert != nStopVert && pOutVertCounts[nOutPolys] == nMaxVertsPerPoly) {
                if (nOutPolys >= nMaxOutPolys - 1) {
                    return 0;
                }
                pInfo->m_nSplitNeighborPoly[pOutVertCounts[nOutPolys] - 1] = static_cast<int8_t>(nOutPolys + 1);
                pInfo->m_nSplitNeighborEdge[pOutVertCounts[nOutPolys] - 1] = 0;

                ++nOutPolys;
                pInfo = &pOutInfo[nOutPolys];
                pOutVerts[nOutPolys * nMaxVertsPerPoly] = pOutVerts[(nOutPolys - 1) * nMaxVertsPerPoly];
                pInfo->m_nOrigEdge[0] = -1;
                pOutVerts[nOutPolys * nMaxVertsPerPoly + 1] = vCur;
                pInfo->m_nOrigEdge[1] = static_cast<int8_t>(nCurVert);
                pOutVertCounts[nOutPolys] = 2;
            }

            nCurVert = (nCurVert + 1) % nVerts;
        } while (nPrevVert != nStopVert);

        ++nOutPolys;
    }

    pOutInfo[nFirstPolyIdx[0]].m_nSplitNeighborPoly[0] = static_cast<int8_t>(nFirstPolyIdx[1]);
    pOutInfo[nFirstPolyIdx[0]].m_nSplitNeighborEdge[0] = 0;
    return nOutPolys;
}
