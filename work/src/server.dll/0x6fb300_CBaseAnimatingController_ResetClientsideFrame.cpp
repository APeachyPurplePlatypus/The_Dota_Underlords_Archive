// src: public Source SDK game/server/baseanimating.cpp CBaseAnimating::ResetClientsideFrame, SetSequence (the two parity counters);
//      str "anim_resetclientsideframe_old_behavior" (dyninit server.dll:0x61720)
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/server_entities.h"
#include "source2/server_animating_controller.h"
#include "source2/server_curtime.h"
#include "source2/networkvar_plain_member.h"

extern ConVar anim_resetclientsideframe_old_behavior; // src: server.dll:0x127bde0
bool FUN_00b19590(CBaseEntity* pEntity);               // src: server.dll:0xb19590; guess: true for an entity that is in the world
void SequenceTransitioner_Reset(CSequenceTransitioner2* pTransitioner, float flTime); // src: server.dll:0x949380; guess: name

NETWORK_VAR_CHANGER(CBaseAnimatingController, m_nNewSequenceParity)
NETWORK_VAR_CHANGER(CBaseAnimatingController, m_nResetEventsParity)

enum { EF_PARITY_MASK = 7 }; // public Source SDK const.h

static inline CBaseEntity* GetOwner(const CBaseAnimatingController* pController) { // guess: name
    return pController->m_pSkeletonInstance ? static_cast<CBaseEntity*>(pController->m_pSkeletonInstance->m_pOwner) : nullptr;
}

// server.dll:0x6fb300 (451 B)
void CBaseAnimatingController::ResetClientsideFrame() {
    if (FUN_00b19590(GetOwner(this))) {
        SetNetworkVar<CBaseAnimatingController_NetworkVar_m_nNewSequenceParity>(m_nNewSequenceParity, (m_nNewSequenceParity + 1) & EF_PARITY_MASK);
        SetNetworkVar<CBaseAnimatingController_NetworkVar_m_nResetEventsParity>(m_nResetEventsParity, (m_nResetEventsParity + 1) & EF_PARITY_MASK);
        int nFlags = anim_resetclientsideframe_old_behavior.GetInt() == 0 ? 4 : 0;
        if (!GetOwner(this)->SetAnimTime(CurTime(), nFlags))
            SequenceTransitioner_Reset(&m_SequenceTransitioner, CurTime());
    } else {
        SequenceTransitioner_Reset(&m_SequenceTransitioner, CurTime());
    }
}
