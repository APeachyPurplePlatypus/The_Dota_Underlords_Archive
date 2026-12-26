// Source 2 navlib CNavVolumeSphere / CNavVolumeSphericalShell TU.
// src: RTTI (??_7CNavVolumeSphere@@6B@, ??_7CNavVolumeSphericalShell@@6B@);
//      server.dll:0xbad8e0 (173 B), 0xbadb00 (162 B), 0xbaf1b0 (84 B), 0xbaf210 (184 B, 2 chunks).
// Canonical recipe: plain 14.29.30037 --profile valve (0 /d2, 0 /fp:fast).

#include "source2/navlib_volumes.h"

// src: server.dll:0xbaf1b0 (84 B)
void CNavVolumeSphere::Draw(float flDuration) const {
    if (g_pNavDebugOverlay)
        g_pNavDebugOverlay->AddSphereOverlay(m_vCenter, m_flRadius, 100, 100, 100, 50, false, flDuration);
}

// src: server.dll:0xbad8e0 (173 B)
CNavVolumeSphericalShell::CNavVolumeSphericalShell(
    CNavMesh* pMesh, uint32_t nFlags, const NavVector3& vCenter, float flOuterRadius, float flInnerRadius)
    : CNavVolumeSphere(pMesh, nFlags)
{
    SetShell(vCenter, flOuterRadius, flInnerRadius);
}

// src: server.dll:0xbadb00 (162 B)
bool CNavVolumeSphericalShell::ContainsArea(const CNavArea* pArea) const {
    bool bInOuter = pArea->OverlapsSphere(m_vCenter, m_flRadius);
    bool bInInner = pArea->OverlapsSphere(m_vCenter, m_flRadiusInner);
    bool bIn = bInOuter && !bInInner;
    bool bMatch = bIn && (!m_bHasFilter || m_Filter.Passes(pArea));
    if (m_nDebugLevel >= 2 && !bIn)
        DrawNavAreaDebug(pArea);
    return bIn && bMatch;
}

// src: server.dll:0xbaf210 (173 B, 2 CHAININFO chunks)
void CNavVolumeSphericalShell::Draw(float flDuration) const {
    if (g_pNavDebugOverlay)
        g_pNavDebugOverlay->AddSphereOverlay(m_vCenter, m_flRadiusInner, 100, 100, 100, 50, false, flDuration);
    CNavVolumeSphere::Draw(flDuration);
}
