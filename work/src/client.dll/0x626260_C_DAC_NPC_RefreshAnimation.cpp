// src: RTTI - C_DAC_NPC, slot 224 in client.dll.
// src: guess - restart the capture sequence before updating the animation state.
#include "source2/client_dac_npc.h"
#include "source2/interfaces/ianimationsystem.h"

static ISkeletonAnimationController* GetAnimationController(CGameSceneNode* pNode) {
    auto* pSkeleton = static_cast<CSkeletonInstance*>(pNode->GetSkeletonForAnim());
    return pSkeleton ? pSkeleton->m_pAnimationController : nullptr;
}

// The same step as C_DAC_NPC_AnimState::PlaySequence (client_dac_npc_animstate.h).
static void PlaySequence(CGameSceneNode* pNode, HSequence hSequence) {
    GetAnimationController(pNode)->SetSequence(hSequence, 1);
}

void C_DAC_NPC::RefreshAnimation(bool) {
    if (m_nState == DAC_NPC_STATE_CAPTURE) {
        int nActivity = !g_pAnimationSystem ? -1 : g_pAnimationSystem->LookupActivity("ACT_DOTA_CAPTURE");
        PlaySequence(m_pGameSceneNode, SelectActivity(nActivity));
        GetAnimationController(m_pGameSceneNode)->m_bNotifyWhenSequenceFinished = true;
    }
    UpdateAnimationState();
}
