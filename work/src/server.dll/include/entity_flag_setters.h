#pragma once
// src: public Source 2 SDK baseentity.h HasSpawnFlags / AddSpawnFlags / AddFlag; both members are network variables, and a change of
//      the flags is reported to server.dll:0x3e5600 with the old and the new value (expanded in server.dll:0x96f220, 0x7f67a0).
#include "networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CBaseEntity, m_spawnflags)
NETWORK_VAR_CHANGER(CBaseEntity, m_fFlags)

void OnEntityFlagsChanged(CBaseEntity* pEntity, uint32_t nOldFlags, uint32_t nNewFlags); // src: server.dll:0x3e5600; guess: name

inline bool HasSpawnFlags(const CBaseEntity* pEntity, uint32_t nFlags) {
    return (pEntity->m_spawnflags & nFlags) != 0;
}

inline void AddSpawnFlags(CBaseEntity* pEntity, uint32_t nFlags) {
    SetNetworkVar<CBaseEntity_NetworkVar_m_spawnflags>(pEntity->m_spawnflags, pEntity->m_spawnflags | nFlags);
}

inline void AddFlag(CBaseEntity* pEntity, uint32_t nFlags) {
    uint32_t nOldFlags = pEntity->m_fFlags;
    SetNetworkVar<CBaseEntity_NetworkVar_m_fFlags>(pEntity->m_fFlags, pEntity->m_fFlags | nFlags);
    OnEntityFlagsChanged(pEntity, nOldFlags, pEntity->m_fFlags);
}
