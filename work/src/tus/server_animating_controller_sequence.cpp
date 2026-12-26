// server.dll:0x6fd570 / client.dll:0x5f8080 (321 B): CBaseAnimatingController::LastVisibleCycle
// src: str (the name is in the messages); public Source SDK baseanimating.cpp GetLastVisibleCycle
#include "source2/server_animating_controller.h"
#include "source2/studio_hdr.h"
#include "source2/interfaces/ianimationsystem.h"

// src: str "NULL CModel" (server.dll:0x722070); the queries are those of CStudioHdr (server.dll:0xb9f220 is called for both)
inline CModel* GetSkeletonModel(const CSkeletonInstance* pSkeleton) { // guess: name; m_hModel is a resource handle
    CModel** ppModel = static_cast<CModel**>(pSkeleton->m_modelState.m_hModel);
    return ppModel ? *ppModel : nullptr;
}

inline float GetSequenceCycleRate(const CBaseAnimatingController* pController, HSequence hSequence) { // SDK name
    CModel* pModel = GetSkeletonModel(pController->m_pSkeletonInstance);
    if (!pModel || !pModel->IsValidSequence(hSequence))
        return 0.0f;
    return g_pAnimationSystem->GetSequenceCycleRate(pModel, hSequence.m_Value, pController->m_flPoseParameter);
}

float CBaseAnimatingController::LastVisibleCycle(CStudioHdr* pStudioHdr, HSequence hSequence) {
    if (hSequence.m_Value == -1)
        return 0.0f;
    if (!pStudioHdr) {
        DevWarning(2, "CBaseAnimatingController::LastVisibleCycle( %d ) NULL pstudiohdr on %s!\n", hSequence.m_Value,
                   static_cast<CBaseEntity*>(m_pSkeletonInstance->m_pOwner)->m_pEntity->GetClassname());
        return 0.0f;
    }
    if (!pStudioHdr->IsValidSequence(hSequence)) {
        DevWarning(2, "CBaseAnimatingController::LastVisibleCycle( %d ) on %s!\n", hSequence.m_Value,
                   static_cast<CBaseEntity*>(m_pSkeletonInstance->m_pOwner)->m_pEntity->GetClassname());
        return 0.0f;
    }
    if (pStudioHdr->pSeqdesc(hSequence)->IsLooping())
        return 0.0f;
    return pStudioHdr->pSeqdesc(hSequence)->GetFadeOutTime() * GetSequenceCycleRate(this, hSequence);
}
