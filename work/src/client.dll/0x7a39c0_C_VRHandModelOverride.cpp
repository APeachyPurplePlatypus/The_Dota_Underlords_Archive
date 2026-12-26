// src: RTTI (.?AVC_VRHandModelOverride@@ in client.dll:0x8ae210)
// Reconstructed C_VRHandModelOverride methods: ShouldShowHand.

#include "../../include/source2/client_vr_hand_model_override.h"

static inline CVrAttachBodyComponent* GetVrAttachBodyComponent(CEntityIdentity* pIdent, int32_t nSlot) {
    CVREntityIdentityView* pView = static_cast<CVREntityIdentityView*>(static_cast<void*>(pIdent));
    uint8_t* pBase = pView->m_pComponentBase;
    if (pBase) {
        uint16_t nOffset = pView->m_pClassInfo->m_pComponentSlots[nSlot];
        if (nOffset != 0xFFFFu) {
            return *static_cast<CVrAttachBodyComponent**>(static_cast<void*>(pBase + nOffset));
        }
    }
    return nullptr;
}

bool C_VRHandModelOverride::ShouldShowHand() {
    CVrAttachBodyComponent* pBody = GetVrAttachBodyComponent(m_pEntity, g_nVrAttachBodyComponentIdx);
    CVrSkeletonModelState* pSkel = pBody->m_pNode->GetSkeletonForAnim();
    void* pModelRef = pSkel ? pSkel->m_pModelRef : nullptr;
    return pModelRef == nullptr;
}
