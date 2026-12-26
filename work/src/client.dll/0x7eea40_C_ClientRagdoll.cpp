// src: RTTI (.?AVC_ClientRagdoll@@ in client.dll:0x7eea40, 0x7eeca0, 0x7ef020)
// Reconstructed C_ClientRagdoll methods: OnNewModel, FadeOut, SetupWeights.

#include "../../include/source2/client_client_ragdoll.h"

#include <string.h>

static inline CRagdollBodyComponentEntry* GetRagdollBodyComponent(CEntityIdentity* pIdent) {
    CRagdollEntityIdentityView* pView = static_cast<CRagdollEntityIdentityView*>(static_cast<void*>(pIdent));
    uint8_t* pBase = pView->m_pComponentBase;
    if (pBase) {
        uint16_t nOffset = pView->m_pClassInfo->m_pComponentSlots[g_nRagdollBodyComponentIdx];
        if (nOffset != 0xFFFFu) {
            return *static_cast<CRagdollBodyComponentEntry**>(static_cast<void*>(pBase + nOffset));
        }
    }
    return nullptr;
}

void C_ClientRagdoll::OnNewModel(WearableModelArg_t a, WearableModelArg_t b) {
    Ragdoll_BaseAnimatingSetModel(this, a, b);
    m_iEyeAttachment = LookupAttachment("eyes");
}

void C_ClientRagdoll::FadeOut() {
    m_bFadingOut = true;
    g_RagdollThinkList.SetNextClientThink(GetEntityHandle(), 0, &Ragdoll_ClientThinkThunk, -1293.0f);
}

void C_ClientRagdoll::SetupWeights(
    const void* pBoneToWorld,
    int32_t nFlexWeightCount,
    float* pFlexWeights,
    float* pFlexDelayedWeights) {
    (void)pBoneToWorld;
    CRagdollBodyComponentEntry* pBody = GetRagdollBodyComponent(m_pEntity);
    CRagdollSkeletonModelState* pSkel = pBody->m_pNode->GetSkeletonForAnim();
    if (!pSkel || !pSkel->m_pModelRef || !pSkel->m_pModelRef->m_pModel) {
        return;
    }
    if (Ragdoll_GetModelFlexCount(pSkel->m_pModelRef->m_pModel) != 0) {
        size_t nBytes = static_cast<size_t>(static_cast<int64_t>(nFlexWeightCount)) * sizeof(float);
        memset(pFlexWeights, 0, nBytes);
        if (pFlexDelayedWeights) {
            memset(pFlexDelayedWeights, 0, nBytes);
        }
    }
}
