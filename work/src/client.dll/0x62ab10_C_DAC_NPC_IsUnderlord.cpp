// src: called by the celebration states (client.dll:0x62cae0, 0x62cce0) and the selling code (0x62a9c0); the message field is_placeable_item
#define CLIENT_DLL
#include "source2/client_dac_npc.h"
#include "source2/dac_client_player_states.h"
#include "source2/tier1/utlvector_fixedgrowable_compat.h"

// client.dll:0x62ab10
bool C_DAC_NPC::IsUnderlord() {
    const CMsgUnit* pUnitState = nullptr;
    CUtlVectorFixedGrowableCompat<const CMsgPublicPlayerState*, 32> vecPlayerStates;
    for (const CMsgPublicPlayerState* pPlayerState : g_DACClientSimulation.GetPublicPlayerStates(vecPlayerStates)) {
        if (!pPlayerState)
            continue;
        for (const CMsgUnit& unit : pPlayerState->units()) {
            if (unit.entindex() == m_nServerEntIndex)
                pUnitState = &unit;
        }
    }
    return pUnitState ? pUnitState->is_placeable_item() : false;
}
