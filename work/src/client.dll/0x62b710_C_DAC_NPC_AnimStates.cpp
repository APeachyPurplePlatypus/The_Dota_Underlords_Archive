// src: RTTI (.?AVC_DAC_NPC_AnimState_Spawning@@, .?AVC_DAC_NPC_AnimState_Notice@@,
//      .?AVC_DAC_NPC_AnimState_HiddenPostCombat@@ in client.dll:0x62b770, 0x62b820,
//      0x62b8d0, 0x62bda0, 0x62bdf0)
// Reconstructed DAC NPC AnimState methods.

#include "../../include/source2/client_dac_npc_animstates.h"

static inline IAnimStateController* GetAnimStateCtrlForAnim(IAnimStateDacNpc* pNpc) {
    CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(pNpc->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkel ? static_cast<IAnimStateController*>(static_cast<void*>(pSkel->m_pAnimationController)) : nullptr;
}

static inline IAnimStateController* GetAnimStateCtrlConst(IAnimStateDacNpc* pNpc) {
    CSkeletonInstance* pSkel = pNpc->m_pGameSceneNode->GetSkeletonInstance();
    return pSkel ? static_cast<IAnimStateController*>(static_cast<void*>(pSkel->m_pAnimationController)) : nullptr;
}

C_DAC_NPC_AnimState_Spawning* C_DAC_NPC_AnimState_Spawning::OnUpdate() {
    if (m_pNpc->m_bDeadOrHidden) {
        return nullptr;
    }
    if (GetAnimStateCtrlConst(m_pNpc)->IsSequenceFinished()) {
        return nullptr;
    }
    int32_t nCurSeq;
    GetAnimStateCtrlConst(m_pNpc)->GetCurrentSequence(&nCurSeq);
    if (nCurSeq == -1) {
        return nullptr;
    }
    if (m_pNpc->m_bSpawnComplete) {
        return nullptr;
    }
    return this;
}

void C_DAC_NPC_AnimState_Notice::OnEnter() {
    HSequence hSeq = m_pNpc->SelectActivity(0x6d3);
    int32_t nSeq = hSeq.m_Value;
    if (nSeq == -1) {
        HSequence hFb = m_pNpc->SelectActivity(0x637);
        hSeq = hFb;
        nSeq = hSeq.m_Value;
    }
    if (nSeq == -1) {
        HSequence hFb = m_pNpc->SelectActivity(0x5dc);
        hSeq = hFb;
        nSeq = hSeq.m_Value;
    }
    GetAnimStateCtrlForAnim(m_pNpc)->ResetSequence(nSeq, 0);
}

C_DAC_NPC_AnimState_Notice* C_DAC_NPC_AnimState_Notice::OnUpdate() {
    IAnimStateDacNpc* pNpc = m_pNpc;
    if (pNpc->m_bDeadOrHidden) {
        return nullptr;
    }
    if (((pNpc->m_bNoticeFlagA || pNpc->m_bNoticeFlagB)
            && g_pAnimStateRoundMgr
            && g_pAnimStateRoundMgr->IsNoticePhaseActive())
        || pNpc->m_bNoticeFlagC) {
        if (GetAnimStateCtrlConst(m_pNpc)->IsSequenceFinished()) {
            OnEnter();
        }
        return this;
    }
    return nullptr;
}

void C_DAC_NPC_AnimState_HiddenPostCombat::OnEnter() {
    IAnimStateDacNpc* pNpc = m_pNpc;
    pNpc->SetEffects(pNpc->m_fEffects | 0x20u);
    if (pNpc->m_fEffects & 4u) {
        AnimState_AddToEntityList(pNpc, 0, 0);
    }
    pNpc->OnShadowEffectChanged();
}

void C_DAC_NPC_AnimState_HiddenPostCombat::OnExit() {
    IAnimStateDacNpc* pNpc = m_pNpc;
    pNpc->SetEffects(pNpc->m_fEffects & ~0x20u);
    pNpc->OnShadowEffectChanged();
}
