// src: public Source SDK game/server/baseentity.cpp CBaseEntity::Activate; RTTI .?AVCBaseEntity@@ slot 9.
#define GAME_DLL
#include "source2/networkvar.h"
#include "source2/entity_handle_parts.h"
#include "source2/server_entity_effects.h"
#include "source2/server_entity_name_search.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_flSimulationTime)

void EntityInstance_Activate(CEntityInstance* pEntity, int nActivateType); // src: server.dll:0xb17ad0; guess: name

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// server.dll:0x7d06f0 (482 B)
void CBaseEntity::Activate(int nActivateType) {
    EntityInstance_Activate(this, nActivateType);

    // NOTE: This forces a team change so that stuff in the level
    // that starts out on a team correctly changes team
    if (m_iInitialTeamNum)
        ChangeTeam(m_iInitialTeamNum);

    // Get a handle to my damage filter entity if there is one.
    if (m_iszDamageFilterName.m_pString)
        SetHandlePartsFromEntity(m_hDamageFilter, FindEntityByName(nullptr, m_iszDamageFilterName, this));

    // Add any non-null context strings to our context vector
    if (m_iszResponseContext.m_pString)
        AddContext(m_iszResponseContext.m_pString);

    ::DispatchUpdateTransmitState(this);

    SetAnimTime(CurTime(), 0);

    float flSimulationTime = CurTime();
    if (gpGlobals && gpGlobals->m_nMaxClients == 1 && m_bSimulatedEveryTick)
        flSimulationTime = 0.0f;
    SetNetworkVar<CBaseEntity_NetworkVar_m_flSimulationTime>(m_flSimulationTime, flSimulationTime);
}
