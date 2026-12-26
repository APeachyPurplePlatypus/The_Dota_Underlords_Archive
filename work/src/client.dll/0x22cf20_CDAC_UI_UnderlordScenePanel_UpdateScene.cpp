// src: RTTI CDAC_UI_UnderlordScenePanel, slot 80, client.dll:0x22cf20
#include "include/w193_entity_lookup.h"
#include "source2/client_dac_ui_underlord_scene_panel.h"
#include "source2/client_dac_underlord.h"
#include "source2/interfaces/ianimationsystem.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/tier1/kv3.h"

// src: guess - inlined at client.dll:0x22d137
static CUnderlordHSeq SelectIdleSequence(IUnderlordAnimController* pController, int nActivity) {
    CUnderlordHSeq hSequence;
    auto* pModelRef = pController->m_pSkeleton->m_pModelRef;
    if (pModelRef) {
        if (void* pModel = pModelRef->m_pModel) {
            CUnderlordHSeq selected = Underlord_SelectWeightedSequence(pModel, nActivity, pController->GetModifiers().m_nValue);
            hSequence = selected;
        }
    }
    return hSequence;
}

// src: guess - update the portrait's idle sequence and playback rate
void CDAC_UI_UnderlordScenePanel::UpdateScene() {
    float flRate = 1.0f;
    if (m_pPortraitSettings) {
        static const CKV3MemberNameChecked rate("PortraitAnimationRate");
        flRate = m_pPortraitSettings->GetMemberFloat(CKV3MemberName(rate.m_nHash, rate.m_pszName), flRate);
    }
    if (!EntityFromHandle(m_hUnderlord))
        return;

    int nActivity = m_nFieldBC;
    if (nActivity == 0x637) {
        if (auto* pDefinition = FindUnderlordPortrait(m_nUnderlordID, m_bField88, 2)) {
            if (auto* pActivity = FindPortraitActivity(pDefinition)) {
                const char* pszActivity = pActivity->m_pszActivity ? pActivity->m_pszActivity : "";
                nActivity = !g_pAnimationSystem ? -1 : g_pAnimationSystem->LookupActivity(pszActivity);
            }
        }
    }

    m_bField33 = false;
    C_DAC_Underlord* pUnderlord = static_cast<C_DAC_Underlord*>(EntityFromHandle(m_hUnderlord));
    pUnderlord->m_nIdleActivity = nActivity;
    auto* pNode = reinterpret_cast<IUnderlordSceneNode*>(pUnderlord->m_pGameSceneNode);
    auto* pSkeleton = pNode->GetSkeletonConst();
    auto* pController = pSkeleton ? pSkeleton->m_pAnimController : nullptr;
    pUnderlord->m_hIdleSequence = SelectIdleSequence(pController, nActivity).m_iValue;

    pNode = reinterpret_cast<IUnderlordSceneNode*>(pUnderlord->m_pGameSceneNode);
    pSkeleton = pNode->GetSkeleton();
    pController = pSkeleton ? pSkeleton->m_pAnimController : nullptr;
    pController->SetPlaybackRate(flRate);
    pUnderlord->RefreshAnimation(true);
}
