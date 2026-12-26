// src: public Source SDK 2013 game/server/nav_ladder.cpp CNavLadder::OnSplit (server.dll:0xbbdb40)
#include <float.h>
#include <stddef.h>
#include <stdint.h>
#include "source2/mathlib_types.h"
#include "source2/mathlib/vector_inlines.h"

class CNavMesh;

class CNavArea {
public:
    float GetDistSqrToPoint(const Vector& vPos) const;
};

class CNavLadder {
public:
    enum ConnectionType {
        LADDER_TOP_FORWARD = 0,
        LADDER_TOP_LEFT,
        LADDER_TOP_RIGHT,
        LADDER_TOP_BEHIND,
        LADDER_BOTTOM,
        NUM_LADDER_CONNECTIONS
    };

    CNavArea** GetConnection(int nDir) {
        switch (nDir) {
        case LADDER_TOP_FORWARD: return &m_pTopForwardArea;
        case LADDER_TOP_LEFT:    return &m_pTopLeftArea;
        case LADDER_TOP_RIGHT:   return &m_pTopRightArea;
        case LADDER_TOP_BEHIND:  return &m_pTopBehindArea;
        case LADDER_BOTTOM:      return &m_pBottomArea;
        default:                 return nullptr;
        }
    }

    void OnSplit(CNavArea* pOriginal, int nCount, CNavArea** ppNewAreas);

    Vector m_vTop;                   // +0x00
    Vector m_vBottom;                // +0x0c
    float m_flLength;                // +0x18
    float m_flWidth;                 // +0x1c
    CNavArea* m_pTopForwardArea;     // +0x20
    CNavArea* m_pTopLeftArea;        // +0x28
    CNavArea* m_pTopRightArea;       // +0x30
    CNavArea* m_pTopBehindArea;      // +0x38
    CNavArea* m_pBottomArea;         // +0x40
    int m_nPlace;                    // +0x48
    int m_nDirection;                // +0x4c
    Vector m_vNormal;                // +0x50
    uint32_t m_nLadderID;            // +0x5c
    CNavMesh* m_pNavMesh;            // +0x60
};
static_assert(offsetof(CNavLadder, m_pTopForwardArea) == 0x20, "CNavLadder::m_pTopForwardArea offset");
static_assert(offsetof(CNavLadder, m_pBottomArea) == 0x40, "CNavLadder::m_pBottomArea offset");

// server.dll:0xbbdb40
void CNavLadder::OnSplit(CNavArea* pOriginal, int nCount, CNavArea** ppNewAreas) {
    Vector vCenter = (m_vBottom + m_vTop) * 0.5f;
    for (int i = 0; i < NUM_LADDER_CONNECTIONS; ++i) {
        CNavArea** ppArea = GetConnection(i);
        if (ppArea && *ppArea == pOriginal) {
            int nBestIndex = -1;
            float flBestDist = FLT_MAX;
            for (int j = 0; j < nCount; ++j) {
                float flDist = ppNewAreas[j]->GetDistSqrToPoint(vCenter);
                if (flDist < flBestDist) {
                    nBestIndex = j;
                    flBestDist = flDist;
                }
            }
            *ppArea = ppNewAreas[nBestIndex];
        }
    }
}
