// src: RTTI (.?AVCReloadMatchFilter@@, .?AVIEntityFindFilter@@);
//      disasm server.dll:0x3e7250 (73 B, exact-refs), client.dll:0x2a9f30 (73 B, exact-refs).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/reload_match_filter_g12.h"

bool CReloadMatchFilter::ShouldFindEntity(CBaseEntity* pEntity) { // src: server.dll:0x3e7250 (73 B, exact-refs)
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    if (!pNode) {
        return false;
    }
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pNode->GetSkeletonForAnim());
    if (!pSkeleton) {
        return false;
    }
    switch (m_nResourceType) {
    case 0x6c646d76ULL:
        return pSkeleton->m_modelState.m_hModel == m_hTargetResource;
    default:
        return false;
    }
}

bool CReloadMatchFilter::ShouldFindEntity(C_BaseEntity* pEntity) { // src: client.dll:0x2a9f30 (73 B, exact-refs)
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    if (!pNode) {
        return false;
    }
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pNode->GetSkeletonForAnim());
    if (!pSkeleton) {
        return false;
    }
    switch (m_nResourceType) {
    case 0x6c646d76ULL:
        return pSkeleton->m_modelState.m_hModel == m_hTargetResource;
    default:
        return false;
    }
}
