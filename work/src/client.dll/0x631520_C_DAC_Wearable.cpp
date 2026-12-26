// src: RTTI (.?AVC_DAC_Wearable@@ in client.dll:0x631520, 0x631d20)
// Reconstructed C_DAC_Wearable methods: OnPostDataChanged, ShouldDrawWearable.

#include "../../include/source2/client_dac_wearable.h"

void C_DAC_Wearable::OnPostDataChanged(uint32_t nUpdateType) {
    BaseModelOnPostData();
    AddToEntityList(1, 0);
    if (nUpdateType > 1u) {
        void* pModel = GetModel();
        if (pModel) {
            m_bIsStaticProp = ((DacWearable_GetModelFlags(pModel) >> 10) & 1u) == 0;
        }
        m_bInitModelEffects = true;
        AddToEntityList(1, 0);
        BaseAnimatingPostModel();
    }
    InitPhonemeStrings();
    if (nUpdateType == 2u) {
        BaseFlexPostDataA();
        BaseFlexPostDataB();
    }
    m_nSceneObjectOverrideFlags |= 1;
}

bool C_DAC_Wearable::ShouldDrawWearable() {
    if (BaseShouldDrawWearable()) {
        CGameSceneNode* pParent = m_pGameSceneNode->m_pParent;
        IDacWearableParentEntity* pOwner = pParent ? static_cast<IDacWearableParentEntity*>(pParent->m_pOwner) : nullptr;
        if (pOwner->IsParentWearableVisible()) {
            return true;
        }
    }
    return false;
}
