// src: server.dll:0xbb8460 (FindNavAttributeByName, 140 B)
//      server.dll:0xbaf0d0 (CNavVolumeAll::Draw, 222 B)
//      server.dll:0xbada70 (CNavVolumeSphere::ContainsArea, 140 B)
//      server.dll:0xbadbb0 (CNavVolumeSphere::GetBounds, 105 B, exact-refs)
// Reconstructed Source 2 server navlib attribute lookup, volume draw, and sphere bounds/containment TU.
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, `/Iwork/include`, 0 `/d2`, 0 `/fp:fast`).

#include "source2/navlib_ext.h"

static inline Vector MakeNavBoundsVector(float x, float y, float z) {
    Vector v;
    v.x = x;
    v.y = y;
    v.z = z;
    return v;
}

static inline NavVector3 AddNavVector3(const NavVector3& a, const NavVector3& b) {
    NavVector3 r;
    r.x = a.x + b.x;
    r.y = a.y + b.y;
    r.z = a.z + b.z;
    return r;
}

static inline NavVector3 SubNavVector3(const NavVector3& a, const NavVector3& b) {
    NavVector3 r;
    r.x = a.x - b.x;
    r.y = a.y - b.y;
    r.z = a.z - b.z;
    return r;
}

// src: server.dll:0xbb8460 (140 B)
NavAttributeMask_t FindNavAttributeByName(const char* pszName) {
    for (int i = 0; i < g_NavAttributes.Count(); ++i) {
        const NavAttributeEntry_t& entry = g_NavAttributes[i];
        if (V_stricmp_fast(entry.m_pszName, pszName) == 0) {
            return NavAttributeMask_t(g_NavAttributes[i].m_nMask);
        }
    }
    return NavAttributeMask_t(0);
}

// src: server.dll:0xbaf0d0 (222 B)
void CNavVolumeAll::Draw(float flDuration) const {
    if (!m_pNavMesh)
        return;
    const NavSpatialGridView_t* pGrid = reinterpret_cast<const NavSpatialGridView_t*>(&m_pNavMesh->m_SpatialGrid);
    NavBoundsBox_t bounds;
    bounds.m_vMinBounds = MakeNavBoundsVector(pGrid->GetMinX(), pGrid->GetMinY(), -500.0f);
    bounds.m_vMaxBounds = MakeNavBoundsVector(pGrid->GetMaxX(), pGrid->GetMaxY(), 500.0f);
    if (g_pNavDebugOverlay) {
        g_pNavDebugOverlay->AddBoxOverlay(
            bounds.m_vMinBounds, bounds.m_vMaxBounds, 100, 100, 100, 255, false, flDuration);
    }
}

// src: server.dll:0xbada70 (140 B)
bool CNavVolumeSphereQueries::ContainsArea(const CNavArea* pArea) const {
    bool bIn = pArea->OverlapsSphere(m_vCenter, m_flRadius);
    bool bPass = bIn ? (!m_bHasFilter || m_Filter.Passes(pArea)) : false;
    if (m_nDebugLevel >= 2 && !bIn) {
        DrawNavAreaDebug(pArea);
    }
    return bIn && bPass;
}

// src: server.dll:0xbadbb0 (105 B, exact-refs)
void CNavVolumeSphericalShellBounds::GetSphereBounds(NavVolumeBounds_t* pOutBounds) const {
    NavVector3 vRadius;
    vRadius.x = m_flRadius;
    vRadius.y = m_flRadius;
    vRadius.z = m_flRadius;
    NavVector3 vMax = AddNavVector3(m_vCenter, vRadius);
    NavVector3 vMin = SubNavVector3(m_vCenter, vRadius);
    pOutBounds->m_vMinBounds = vMin;
    pOutBounds->m_vMaxBounds = vMax;
}
