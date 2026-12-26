// src: RTTI - CBaseEntity slot 21 inherited by CDevtestHierarchy.
// src: guess - Mark the full transmit state changed and restart steady-state tracking.
#include "source2/server_entities.h"

void CBaseEntity::EntSlot21() {
    CNetworkTransmitComponent& transmit = m_NetworkTransmitComponent;
    if (transmit.m_pTransmitProxy && transmit.m_pTransmitProxy->m_bActive) {
        transmit.m_bTransmitStateDirty = true;
    } else {
        transmit.m_nTransmitFlags |= 3;
        transmit.m_nTransmitStateOwnedCounter = 0;
    }

    m_flLastNetworkChangeTime = !gpGlobals ? 0.0f : gpGlobals->GetCurTime();
    memset(&m_isSteadyState, 0, sizeof(m_isSteadyState));
}
