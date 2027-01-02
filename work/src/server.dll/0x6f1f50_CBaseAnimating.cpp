// src: schema CBaseAnimating (server.dll class ops 0x8afb00, 0x43f5f0)
#include "source2/server_entities.h"
#include "source2/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseModelEntity, m_flFadeScale)

CBaseAnimating::CBaseAnimating() {
    m_AudioEvents.m_pOwner = this;
    m_Footsteps.m_pOwner = this;

    m_bShouldAnimateDuringGameplayPause = false;
    m_bAnimGraphUpdateEnabled = true;
    m_vecForce.Init();
    m_nForceBone = 0;
    SetNetworkVar<CBaseModelEntity_NetworkVar_m_flFadeScale>(m_flFadeScale, 1.0f);
    m_nMuzzleFlashParity = 0;
    m_bHasAnimGraphCache = false;
    InitGlow(m_Glow, this);
}
