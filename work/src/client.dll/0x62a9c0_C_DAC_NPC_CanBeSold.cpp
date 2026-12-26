// src: called by the HUD before it writes "sell_unit_value" (client.dll:0x15d2cf)
#define CLIENT_DLL
#include "source2/client_dac_npc.h"
#include "source2/client_dac_combat_clock.h"
#include "source2/client_dac_input.h"
#include "source2/dac_client_player_states.h"
#include "source2/dac_definitions.h"

// guess: name. A unit on the board stays there while the round gets ready or is fought.
static inline bool IsBoardLocked() {
    const CMsgMatchState* pMatchState = g_DACClientSimulation.m_pMatchState;
    if (pMatchState && pMatchState->game_state() == EGameState_Playing && pMatchState->round_state() == ERoundState_Ready)
        return true;
    return g_pDACCombatClock && !g_pDACCombatClock->m_bFinished;
}

// client.dll:0x62a9c0
bool C_DAC_NPC::CanBeSold() {
    bool bIsSellableUnit = !IsUnderlord() && m_pUnitDef && !m_pUnitDef->m_bIsUnderlord && m_bClientCanMoveToBench && m_pUnitDef->m_nGoldCost > 0;
    const PlayerSlot_t localPlayerSlot = g_DACClientSimulation.GetLocalPlayerSlot();
    bool bCanMove = (m_bIsOnBench || !IsBoardLocked()) && g_DACInput.m_bCanSendUnits;

    switch (g_DACClientSimulation.m_nGameMode) {
    case k_EDACGameMode_Sandbox:
        break;
    case k_EDACGameMode_Puzzle:
        bIsSellableUnit = true;
        bCanMove = true;
        // the other tests as in the default case
    default:
        if (!bCanMove)
            return false;
        if (localPlayerSlot.m_nSlot != m_unOwnerPlayerSlot[0] || !bIsSellableUnit)
            return false;
        break;
    }
    if (m_bClientCanBeSold)
        return true;
    return false;
}
