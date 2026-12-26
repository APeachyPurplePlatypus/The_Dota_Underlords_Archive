#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_entities.h"

// src: guess - CPhysicsProp IPlayerPickupVPhysics slot 10 fires m_OnPlayerPickup (server.dll:0x926c50).
bool CPhysicsProp::OnPlayerPickup(CBasePlayer* pPlayer) {
    const bool fireOutput = (m_spawnflags & 0x100u) == 0x100u;
    if (fireOutput) {
        m_OnPlayerPickup.FireOutput(pPlayer, this);
    }
    m_bTouchedByPlayer = true;
    return true;
}
