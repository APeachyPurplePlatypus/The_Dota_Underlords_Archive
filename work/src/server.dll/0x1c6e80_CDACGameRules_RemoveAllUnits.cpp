// CDACGameRules::RemoveAllUnits (dac_gamerules.cpp)
// src: str "CDACPlayerState::RemoveUnit" (the method expanded in the loop). FUN_1c6e80. guess: name. Takes every unit state away from one player, last to first, through
// CDACPlayerState::RemoveUnit (str "CDACPlayerState::RemoveUnit", assert site server.dll:0xde6180).
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/server_dac_gamerules_w20.h"

void CDACGameRules::RemoveAllUnits(PlayerSlot_t slot)
{
    CDACPlayerState* pPlayerState = GetPlayerStateForModify(slot);
    if (!pPlayerState)
        return;

    for (int i = pPlayerState->m_vecUnits.Count() - 1; i >= 0; i--)
        pPlayerState->RemoveUnit(pPlayerState->m_vecUnits[i], true);
}
