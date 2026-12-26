// Source 2 navlib CNavArea constructor and ladder connection query.
// src: RTTI CNavArea (server.dll:0xc794f8 vtable, 0xbb8730 ctor 179 B, 0xbbab20 IsConnectedToLadder 138 B exact-refs).
// Canonical recipe: plain 14.29.30037 --profile valve (0 /d2, 0 /fp:fast).

#include "source2/navlib_volumes.h"

CNavArea::CNavArea()
    : CNavPoly()
    , m_bInOpenList(0)
    , m_bBlocked(0)
    , m_bDamaging(0)
    , m_bMarked(0)
{
    m_nBlockFlags = 0xffffffffu;
    m_nAttributeFlags = 0;
    m_nAreaState84 = 0;
    m_pLadders = nullptr;
    m_pHidingSpots = nullptr;
    m_nUnknownAC = 0;
    m_avoidanceObstacleHeight = 0;
    m_nPlace = 0xffffffffu;
    m_nOpenListMarker = 0xff;
    for (int i = 0; i < 8; ++i) {
        m_pConnect[i] = nullptr;
    }
    m_nID = g_nNavAreaNextID++;
    Reset();
}

bool CNavArea::IsConnectedToLadder(const CNavLadder* pLadder, int nDir) const {
    if (!m_pLadders) {
        return false;
    }
    for (int i = 0; i < 2; ++i) {
        if (nDir == 3 || nDir == i) {
            NavLadderList_t* pList = m_pLadders->m_pLists[i];
            CNavLadder** pCur = &pList->m_aLadders[0];
            CNavLadder** pEnd = &pList->m_aLadders[pList ? static_cast<int>(pList->m_nCount) : 0];
            for (; pCur != pEnd; ++pCur) {
                if (!pLadder || pLadder == *pCur) {
                    return true;
                }
            }
        }
    }
    return false;
}
