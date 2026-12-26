// src: RTTI .?AVCBaseEntity@@ slot 7; public Source 2 SDK CEntityInstance::Spawn, public Source SDK baseentity.cpp
//      (lagcompensation->AddAdditionalEntity for m_bLagCompensate).
#include "source2/server_entities.h"
#include "source2/server_lag_compensation.h"

extern ILagCompensationManager* lagcompensation; // src: server.dll:0x11cc0e0; public Source SDK ilagcompensationmanager.h

void EntityInstance_Spawn(CEntityInstance* pEntity, const CEntityKeyValues* pKeyValues); // src: server.dll:0xb1a440; body of CEntityInstance slot 7
uint64_t EntityKeyValues_GetUint64(const CEntityKeyValues* pKeyValues, uint32_t nKeyHash, const uint64_t& nDefault); // src: server.dll:0x2de150; guess: name

inline float CurTime() {
    if (!gpGlobals)
        return 0.0f;
    return gpGlobals->GetCurTime();
}

// server.dll:0x7d94a0 (253 B)
void CBaseEntity::Spawn(const CEntityKeyValues* pKeyValues) {
    EntityInstance_Spawn(this, pKeyValues);
    ApplySpawnKeyValues(pKeyValues);
    if (m_bLagCompensate)
        lagcompensation->AddAdditionalEntity(this);

    m_flLastNetworkChangeTime = CurTime();
    memset(&m_isSteadyState, 0, sizeof(m_isSteadyState));

    m_bClientSideRagdoll = false;
    if (pKeyValues->HasKey(0x5f935f85)) {
        uint64_t nSpawnKeyValue = EntityKeyValues_GetUint64(pKeyValues, 0x5f935f85, 0);
        EntSlot82(nSpawnKeyValue);
    }
}
