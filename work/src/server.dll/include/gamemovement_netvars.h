#pragma once
// src: RTTI .?AVCDCGGameMovement@@ (server.dll:0xe0a2b0): networked player members written by CGameMovement (slots 33, 65, 67, 69, 71, 72, 73);
//      public Source SDK 2013 baseentity_shared.h AddFlag / RemoveFlag.
#include "../../../include/source2/server_gamemovement.h"
#include "networkvar_plain_member.h"
#include "w174_dac_entity_lookup.h"

NETWORK_VAR_CHANGER(CBaseEntity, m_fFlags)
NETWORK_VAR_CHANGER(CPlayerLocalData, m_bDucked)
NETWORK_VAR_CHANGER(CPlayerLocalData, m_bDucking)
NETWORK_VAR_CHANGER(CPlayerLocalData, m_bInDuckJump)
NETWORK_VAR_CHANGER(CPlayerLocalData, m_nDuckTimeMsecs)
NETWORK_VAR_CHANGER(CPlayerLocalData, m_nDuckJumpTimeMsecs)
NETWORK_VAR_CHANGER(CPlayerLocalData, m_nJumpTimeMsecs)
NETWORK_VAR_CHANGER(CPlayerLocalData, m_flFallVelocity)

#define FL_DUCKING (1 << 1)

// Reacts to changed flag bits; a CBaseEntity member that server_entities.h does not declare yet. // guess: name
extern void OnEntityFlagsChanged(CBaseEntity* pEntity, uint32_t nOldFlags, uint32_t nNewFlags); // src: server.dll:0x3e5600

inline void AddFlag(CBaseEntity* pEntity, uint32_t nFlags)
{
    uint32_t nOldFlags = pEntity->m_fFlags;
    SetNetworkVar<CBaseEntity_NetworkVar_m_fFlags>(pEntity->m_fFlags, nOldFlags | nFlags);
    OnEntityFlagsChanged(pEntity, nOldFlags, pEntity->m_fFlags);
}

inline void RemoveFlag(CBaseEntity* pEntity, uint32_t nFlagsToRemove)
{
    uint32_t nOldFlags = pEntity->m_fFlags;
    SetNetworkVar<CBaseEntity_NetworkVar_m_fFlags>(pEntity->m_fFlags, nOldFlags & ~nFlagsToRemove);
    OnEntityFlagsChanged(pEntity, nOldFlags, pEntity->m_fFlags);
}
