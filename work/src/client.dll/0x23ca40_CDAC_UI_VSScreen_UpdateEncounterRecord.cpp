// src: RTTI .?AVCDAC_UI_VSScreen@@, client.dll:0x23ca40
#include "dac_gamemessages.pb.h"
#define PANORAMA_GAME_INLINE_NEW
#include "include/p5_dac_ui_panels.h"
#include "source2/dac_client_simulation.h"

// src: explicit instantiation in 0x6ac3b0_CUtlHashMapLarge_PlayerSlot_Find.cpp
extern template int CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

// src: guess - display the player's record against the current opponent.
void CDAC_UI_VSScreen::UpdateEncounterRecord()
{
    PlayerSlot_t slot = m_nPlayerSlot;
    const auto& states = g_DACClientSimulation.m_mapPublicPlayerStates;
    int index = states.Find(slot);
    if (index == states.InvalidIndex())
        return;
    const auto* state = states.Element(index);
    if (!state)
        return;

    const int wins = state->vs_opponent_wins();
    const int losses = state->vs_opponent_losses();
    const int draws = state->vs_opponent_draws();
    SetDialogVariableInt("wins", wins);
    SetDialogVariableInt("losses", losses);
    SetDialogVariableInt("draws", draws);
    const bool firstEncounter = wins == 0 && losses == 0 && draws == 0;
    m_pPanel->SetHasClass("FirstEncounter", firstEncounter);
    m_pPanel->SetHasClass("HasDraws", draws > 0);
}
