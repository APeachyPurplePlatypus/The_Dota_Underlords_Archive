// src: RTTI .?AVCDACClientSimulation@@
#include "source2/dac_client_player_states.h"

// client.dll:0x6737a0
bool CDACClientSimulation::IsLocalPlayerSpectating() const {
    if (!IsLocalPlayerAlive())
        return true;
    return GetLocalPlayerSlot().m_nSlot == 0;
}
