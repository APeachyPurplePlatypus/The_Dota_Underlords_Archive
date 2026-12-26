// Source 2 navlib CNavPoly, CNavLadder, and mesh utility TU.
// src: RTTI (??_7CNavPoly@@6B@, ??_7CNavMesh@@6B@);
//      str ("NavSystem", "NavStepHeight", "maps\\%s.vpk");
//      server.dll:0xbaf070 (85 B), 0xbb23a0 (85 B), 0xbb2400 (161 B), 0xbb43c0 (50 B),
//                 0xbb8400 (81 B), 0xbbd3c0 (131 B), 0xbbdb00 (53 B, exact-refs),
//                 0xbbe030 (25 B), 0xbbe050 (50 B), 0xbbfdf0 (94 B).
// Canonical recipe: plain 14.29.30037 --profile valve (0 /d2, 0 /fp:fast).

#include <string.h>
#include "source2/navlib_volumes.h"

bool g_bNavStepHeightInitialized = false;
float g_flNavStepHeight = 18.0f;

// src: server.dll:0xbaf070 (85 B)
void DrawNavAreaDebug(const CNavArea* pArea) {
    NavColor32_t col = { 250, 50, 50, 255 };
    if (g_pNavAreaDebugDraw)
        g_pNavAreaDebugDraw->DrawArea(pArea, col, 10.0f, 1, &g_vNavVec3Origin, -2.0f);
}

// src: server.dll:0xbb23a0 (85 B)
bool CNavPoly::IsPointInside(const Vector& pos) const {
    if (!Contains2D(pos, 0.0f))
        return false;
    if (GetZ(pos.x, pos.y) - g_flNavStepHeight > pos.z)
        return false;
    return true;
}

// src: server.dll:0xbb2400 (161 B)
bool CNavPoly::ContainsPoly(const CNavPoly* pOther) const {
    for (int i = 0; i < pOther->m_nVertCount; ++i) {
        Vector v = pOther->m_aVerts[i];
        if (!IsPointInside(v))
            return false;
    }
    return true;
}

// src: server.dll:0xbb43c0 (50 B)
void CNavPoly::ProjectPoint(const void* pIn, bool bFlag, void* pOut) const {
    NavPolyProjectHelper(m_nVertCount, m_aVerts, pIn, 0, bFlag, pOut, nullptr);
}

// src: server.dll:0xbb8400 (81 B)
void InitNavStepHeight(CNavConfigKV* pGameInfo) {
    if (!g_bNavStepHeightInitialized && pGameInfo) {
        CNavConfigKV* pNav = pGameInfo->FindKey("NavSystem", false);
        if (pNav) {
            g_flNavStepHeight = pNav->GetFloat("NavStepHeight", g_flNavStepHeight);
        }
        g_bNavStepHeightInitialized = true;
    }
}

// src: server.dll:0xbbd3c0 (131 B)
void CNavLadder::DisconnectAll() {
    if (m_pTopForwardArea) {
        m_pTopForwardArea->DisconnectLadder(this);
        m_pTopForwardArea = nullptr;
    }
    if (m_pTopLeftArea) {
        m_pTopLeftArea->DisconnectLadder(this);
        m_pTopLeftArea = nullptr;
    }
    if (m_pTopRightArea) {
        m_pTopRightArea->DisconnectLadder(this);
        m_pTopRightArea = nullptr;
    }
    if (m_pTopBehindArea) {
        m_pTopBehindArea->DisconnectLadder(this);
        m_pTopBehindArea = nullptr;
    }
    if (m_pBottomArea) {
        m_pBottomArea->DisconnectLadder(this);
        m_pBottomArea = nullptr;
    }
}

// src: server.dll:0xbbdb00 (53 B, exact-refs)
void CNavLadder::UpdatePlace() {
    INavPlaceProvider* pProv = m_pNavMesh->m_pPlaceProvider;
    if (pProv) {
        m_nPlace = pProv->GetLadderPlace(this);
    } else {
        m_nPlace = -1;
    }
}

// src: server.dll:0xbbe030 (25 B)
CNavHullContainer::CNavHullContainer() {
    Reset(true);
}

// src: server.dll:0xbbe050 (50 B)
void CNavObjArray::PurgeAndDelete() {
    for (uint32_t i = 0; i < m_nCount; ++i) {
        DeleteNavElement(m_ppElements[i]);
    }
}

// src: server.dll:0xbbfdf0 (94 B)
const char* GetNavMapVpkFilename(const char* pszMapName) {
    static char s_szFilename[256];
    V_snprintf(s_szFilename, sizeof(s_szFilename), "maps\\%s.vpk", pszMapName);
    int nLen = (int)strlen(s_szFilename);
    if (nLen < 3)
        return nullptr;
    s_szFilename[nLen - 3] = 'v';
    s_szFilename[nLen - 2] = 'p';
    s_szFilename[nLen - 1] = 'k';
    return s_szFilename;
}
