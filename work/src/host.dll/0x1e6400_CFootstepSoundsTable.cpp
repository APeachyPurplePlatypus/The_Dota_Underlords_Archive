// src: host.dll:0x1e6400 (CFootstepSoundsTable::ParseSurfaceSounds)
// Reconstructed Source 2 Translation Unit: CFootstepSoundsTable::ParseSurfaceSounds.
// Canonical recipe: area=engine (`14.29.30037`, `--profile valve`, flags=[]).

#include "../../include/source2/host_footsteps.h"

void CFootstepSoundsTable::ParseSurfaceSounds(int nSurfaceIndex, CFootstepKV3* pKV3) { // src: host.dll:0x1e6400 (499B)
    FootstepSoundHashes_t& surface = m_pSurfaces[nSurfaceIndex];

    int nWalkLeftIdx = -1;
    CFootstepKV3* pWalkLeft = pKV3->FindMember(FootstepKV3MemberName_t(0x1779d657u, "walkleft"), &nWalkLeftIdx);
    int nWalkRightIdx = -1;
    CFootstepKV3* pWalkRight = pKV3->FindMember(FootstepKV3MemberName_t(0x493d1090u, "walkright"), &nWalkRightIdx);
    int nRunLeftIdx = -1;
    CFootstepKV3* pRunLeft = pKV3->FindMember(FootstepKV3MemberName_t(0x88107ca9u, "runleft"), &nRunLeftIdx);
    int nRunRightIdx = -1;
    CFootstepKV3* pRunRight = pKV3->FindMember(FootstepKV3MemberName_t(0xbbbaf466u, "runright"), &nRunRightIdx);

    if (!pRunLeft && pWalkLeft) {
        pRunLeft = pWalkLeft;
    }
    if (!pRunRight && pWalkRight) {
        pRunRight = pWalkRight;
    }

    surface.m_nWalkLeft = !pWalkLeft ? surface.m_nWalkLeft : g_pSoundOpSystemHost->LookupSoundEventHash(pWalkLeft->GetString(""));
    surface.m_nWalkRight = !pWalkRight ? surface.m_nWalkRight : g_pSoundOpSystemHost->LookupSoundEventHash(pWalkRight->GetString(""));
    surface.m_nRunLeft = !pRunLeft ? surface.m_nRunLeft : g_pSoundOpSystemHost->LookupSoundEventHash(pRunLeft->GetString(""));
    surface.m_nRunRight = !pRunRight ? surface.m_nRunRight : g_pSoundOpSystemHost->LookupSoundEventHash(pRunRight->GetString(""));
}
