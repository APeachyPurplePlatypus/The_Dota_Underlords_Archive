// src: RTTI .?AVC_DAC_NPC_AnimState_ModifierActivity@@ / _Moving@@ / _Dead@@ / _TeleportOut@@ (vtables client.dll:0xe2a980,
//      0xe2a9b8, 0xe2a948, 0xe2ab40); schema activity names
// Unit animation states: the per-frame update of the modifier, moving, dead and teleport-out states.
// Recipe: game area, 14.29 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include.
#define CLIENT_DLL
#include "source2/client_dac_npc_animstate.h"

static const int32_t ACT_DOTA_RUN = 1502; // src: schema enum GameActivity_t

static const uint32_t EF_NODRAW = 0x20; // src: public SDK const.h

// client.dll:0x62b9d0 (184 B)
C_DAC_NPC_AnimState* C_DAC_NPC_AnimState_ModifierActivity::Update() {
    if (m_pNPC->GetModifierActivity() == m_nActivity) {
        if (GetAnimationController()->IsSequenceFinished())
            PlayActivity(m_nActivity);
        return this;
    }
    return nullptr;
}

// client.dll:0x62bec0 (204 B)
C_DAC_NPC_AnimState* C_DAC_NPC_AnimState_Moving::Update() {
    if (m_pNPC->GetModifierActivity() != -1)
        return nullptr;
    if (m_pNPC->IsMoving() || m_pNPC->IsRelocating()) {
        if (GetAnimationController()->IsSequenceFinished())
            PlayActivity(ACT_DOTA_RUN);
        return this;
    }
    return nullptr;
}

// client.dll:0x62bc50 (326 B)
C_DAC_NPC_AnimState* C_DAC_NPC_AnimState_Dead::Update() {
    if (GetAnimationController()->IsSequenceFinished() || GetCurrentSequence().m_Value == -1) {
        if (m_flSinkStartTime < 0.0f)
            m_flSinkStartTime = ReadClientCurTime();
        float flSinkTime = ReadClientCurTime() - m_flSinkStartTime;
        m_pNPC->m_flZOffset = (flSinkTime > 0.0f ? flSinkTime : 0.0f) * -50.0f;
        if (m_pNPC->m_nState != DAC_NPC_STATE_DEAD)
            return nullptr;
    }
    return this;
}

// client.dll:0x62ca10 (199 B)
C_DAC_NPC_AnimState* C_DAC_NPC_AnimState_TeleportOut::Update() {
    int32_t nState = m_pNPC->m_nState;
    if (m_VisibilityTimer.HasStarted() && m_VisibilityTimer.IsElapsed()) {
        m_VisibilityTimer.Invalidate();
        m_pNPC->AddEffects(EF_NODRAW);
    }
    return nState == DAC_NPC_STATE_TELEPORT_OUT ? this : nullptr;
}
