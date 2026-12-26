// src: schema CBasePlayer::m_hasAnySteadyStateEnts, m_lastEntitySteadyState, m_availableEntitySteadyState,
//      CBaseEntity::m_isSteadyState; CBasePlayer vtable slot 565
#include "source2/server_entity_iteration.h"
#include "source2/tier1/bitvec_fixed.h"

const float STEADY_STATE_RETRY_TIME = 2.5f; // guess: name

// guess: name. Takes this player's bit out of every entity's steady state set.
class CBasePlayerSteadyState : public CBasePlayer {
public:
    void ClearSteadyState();
};

static inline CFixedBitVec<64>& SteadyStateBits(CBaseEntity* pEntity) { return reinterpret_cast<CFixedBitVec<64>&>(pEntity->m_isSteadyState); }

// The server's form of ReadClientCurTime (client_entities.h).
static inline float ReadServerCurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// server.dll:0x8f3300
void CBasePlayerSteadyState::ClearSteadyState() {
    if (!m_hasAnySteadyStateEnts)
        return;
    m_hasAnySteadyStateEnts = false;
    CEntityIndex nIndex = GetEntityIndex();
    CBaseEntity* pEntity = nullptr;
    while ((pEntity = NextEnt(pEntity)) != nullptr) {
        int nPlayer = nIndex.Get() - 1;
        if (SteadyStateBits(pEntity).Get(nPlayer))
            SteadyStateBits(pEntity).Clear(nPlayer);
    }
    m_lastEntitySteadyState = ReadServerCurTime() + STEADY_STATE_RETRY_TIME;
    m_availableEntitySteadyState = 0;
}
