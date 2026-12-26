// src: RTTI (.?AVC_GenericFlexCyclerAlias_cycler@@ in client.dll:0x7d3610, 0x84ce80)
// Reconstructed Source 2 C_GenericFlexCyclerAlias_cycler methods (UpdateOnRemove, OnDataChanged).

#include "../../include/source2/client_generic_flex_cycler.h"

// client.dll:0x7d3610 (61 B)
void C_GenericFlexCyclerAlias_cycler::UpdateOnRemove() {
    if (m_pEyeOcclusionSceneObject) {
        g_pSceneSystem->DeleteSceneObject(m_pEyeOcclusionSceneObject);
        m_pEyeOcclusionSceneObject = nullptr;
    }
    BaseUpdateOnRemove();
}

static inline FlexCyclerRenderComp_t* GetFlexRenderComp(FlexCyclerIdentityView_t* pId) {
    if (pId->m_pComponentBase) {
        uint16_t nSlot = pId->m_pClass->m_pComponentSlots[g_nFlexCyclerRenderCompIdx];
        if (nSlot != 0xFFFFu) {
            return *static_cast<FlexCyclerRenderComp_t**>(static_cast<void*>(pId->m_pComponentBase + nSlot));
        }
    }
    return nullptr;
}

// client.dll:0x84ce80 (250 B)
void C_GenericFlexCyclerAlias_cycler::OnDataChanged(uint32_t nUpdateType) {
    BaseModelOnPostData();
    AddToEntityList(1, 0);
    if (nUpdateType > 1u) {
        void* pModel = GetModel();
        if (pModel) {
            m_bIsStaticProp = ((FlexCyclerModelGetFlags(pModel) >> 10) & 1u) == 0;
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

    FlexCyclerIdentityView_t* pId = static_cast<FlexCyclerIdentityView_t*>(static_cast<void*>(m_pEntity));
    FlexCyclerRenderComp_t* pRenderComp = GetFlexRenderComp(pId);
    FlexCyclerModelSkeleton_t* pModelSkel = pRenderComp->m_pSceneObj->GetModel();
    if (pModelSkel && pModelSkel->m_pSkeletonHolder && *pModelSkel->m_pSkeletonHolder) {
        m_nBoneOverrideIndex = FlexCyclerLookupBone(*pModelSkel->m_pSkeletonHolder, "ValveBiped.Bip01_Head1");
    }
}
