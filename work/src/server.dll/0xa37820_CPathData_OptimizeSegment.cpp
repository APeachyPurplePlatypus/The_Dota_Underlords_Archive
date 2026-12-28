// src: server.dll:0xa37820 (CPathData::OptimizeSegment, 524 B, 1 chunk);
//      ConVar "nav_path_optimizer_debug" (server.dll:0x12957e0, init 0x08ed50);
//      callees server.dll:0xbb2290 (ComputePortal) and 0xbb13c0 (NavPortalSegment::ComputeCrossingPoint).
// src: guess - OptimizeSegment name inferred from nav_path_optimizer_debug and portal crossing update.
#define GAME_DLL
#include "source2/server_nav_path.h"
#include "source2/navlib_volumes.h"
#include "source2/debug_visualizer.h"
#include "source2/interfaces/idebugoverlay.h"

extern ConVar nav_path_optimizer_debug; // src: str "nav_path_optimizer_debug", server.dll:0x12957e0
extern const ColorRGBA_t g_ColorMagenta; // src: server.dll:0x11faeec (255, 0, 255, 255); guess: name

// server.dll:0xa37820 (524 B, 1 chunk)
bool CPathData::OptimizeSegment(int nIndex) {
    PathSegment_t* pNext = GetSegment(nIndex + 1);
    PathSegment_t* pCurr = GetSegment(nIndex);
    PathSegment_t* pPrev = GetSegment(nIndex - 1);
    if (!pNext || !pCurr || !pPrev)
        return false;
    if (pCurr->m_nRouteType != 0 || !pCurr->m_bPortalValid || pCurr->m_nType >= 4)
        return false;
    int32_t nFromIdx = static_cast<int32_t>(pCurr->m_nConnectionID);
    CNavArea* pFromArea = (nFromIdx >= 0) ? g_pTheNavMesh->m_areas[nFromIdx] : nullptr;
    CNavArea* pToArea = g_pTheNavMesh->m_areas[static_cast<int32_t>(pCurr->m_nAreaID)];
    if (!pFromArea || !pToArea)
        return false;
    Vector vNextPos = pNext->m_pos;
    Vector vPrevPos = pPrev->m_pos;
    NavPortalSegment portal;
    pFromArea->ComputePortal(pToArea, pCurr->m_nType, static_cast<int8_t>(pCurr->m_nHow), &portal);
    Vector vNewPos = portal.ComputeCrossingPoint(vPrevPos, vNextPos);
    if (nav_path_optimizer_debug.GetInt() != 0) {
        g_pDebugOverlay->AddHorzArrowOverlayColor(pCurr->m_pos, vNewPos, 1.0f, g_ColorMagenta, true, 0.0);
    }
    float dx = vNewPos.x - pCurr->m_pos.x;
    float dy = vNewPos.y - pCurr->m_pos.y;
    float dz = vNewPos.z - pCurr->m_pos.z;
    float flDistSqr = dy * dy + dx * dx + dz * dz;
    pCurr->m_pos = vNewPos;
    return flDistSqr > 0.1f * 0.1f;
}
