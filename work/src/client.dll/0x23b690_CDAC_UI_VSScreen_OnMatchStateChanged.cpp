// src: RTTI .?AVCDAC_UI_VSScreen@@; event "DACMatchStateChanged" (registered at client.dll:0x23adbd); str "DisplayType",
//      "DuosOpponent", "PlayerOpponent", "NeutralOpponent", "RoundOverVSScreen"
#define CLIENT_DLL
#include <string.h>
#include "source2/dac_client_player_states.h"
#include "source2/client_dac_match_state.h"
#include "source2/client_panorama_underlord_weekly_event_parsers.h"
#include "source2/client_ui_vs_screen.h"
#include "source2/panorama/iuiengine.h"

// src: explicit instantiation in 0x6ac3b0_CUtlHashMapLarge_PlayerSlot_Find.cpp
extern template int CUtlHashMapLarge<PlayerSlot_t, const CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

extern PlayerSlot_t g_LocalPlayerSlot; // src: client.dll:0x115a7d9

// client.dll:0x23b690
bool CDAC_UI_VSScreen::OnMatchStateChanged(const DACMatchStateChange_t& change) {
    if (change.m_New.m_eRoundPhase != 1 || change.m_New.m_ePhaseStep != 1)
        return true;
    if (change.m_Old.m_nRound == change.m_New.m_nRound && change.m_Old.m_eRoundPhase == 1 && change.m_Old.m_ePhaseStep == 1)
        return true;

    PlayerSlot_t selected = g_LocalPlayerSlot;
    if (!selected.m_nSlot) {
        selected = GetLocalPlayerSlot();
        if (!selected.m_nSlot)
            selected.m_nSlot = 1;
    }
    PlayerSlot_t slot = selected;
    int i = g_mapDACPublicPlayerStates.Find(slot);
    const CMsgPublicPlayerState* pPlayerState = i != -1 ? g_mapDACPublicPlayerStates[i] : nullptr;
    if (!pPlayerState || pPlayerState->health() <= 0)
        return true;

    switch (g_DACClientSimulation.m_nGameMode) {
    case k_EDACGameMode_Sandbox:
        return true;
    case k_EDACGameMode_Puzzle:
        return true;
    }

    m_nPlayerSlot.m_nSlot = static_cast<uint8_t>(pPlayerState->player_slot());
    if (g_DACClientSimulation.m_nGameMode == k_EDACGameMode_Duos && !pPlayerState->has_opponent_neutral_wave()) {
        SetDuosOpponents();
        m_pPanel->SwitchClass("DisplayType", "DuosOpponent");
    } else if (pPlayerState->has_opponent_player_slot()) {
        PlayerSlot_t opponentSlot;
        opponentSlot.m_nSlot = static_cast<uint8_t>(pPlayerState->opponent_player_slot());
        SetPlayerOpponent(opponentSlot);
        m_pPanel->SwitchClass("DisplayType", "PlayerOpponent");
    } else if (pPlayerState->has_opponent_neutral_wave()) {
        SetNeutralOpponent();
        m_pPanel->SwitchClass("DisplayType", "NeutralOpponent");
    } else {
        return true;
    }

    if (strcmp(m_pPanel->GetID(), "RoundOverVSScreen") != 0)
        panorama::UIEngine()->DispatchEvent(CreateUIEvent_DACShowVSScreen(this));
    return true;
}
