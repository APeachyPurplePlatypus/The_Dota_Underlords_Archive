// src: RTTI CDAC_UI_MiniProfile, event registration at client.dll:0x186efb.
// src: guess - refresh the selected player's mini profile on DACUpdateSelectedPlayerData.
#include "source2/dac_client_player_states.h"
#include "source2/client_ui_panel_layouts.h"

extern PlayerSlot_t g_LocalPlayerSlot; // src: client.dll:0x115a7d9
// src: explicit instantiation in 0x6ac3b0_CUtlHashMapLarge_PlayerSlot_Find.cpp
extern template int CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

bool CDAC_UI_MiniProfile::OnUpdateSelectedPlayerData()
{
    if (m_bSelectedPlayer) {
        PlayerSlot_t slot = g_LocalPlayerSlot;
        if (!slot.m_nSlot) {
            slot = GetLocalPlayerSlot();
            if (!slot.m_nSlot)
                slot.m_nSlot = 1;
        }

        PlayerSlot_t player = slot;
        auto& states = g_DACClientSimulation.m_mapPublicPlayerStates;
        int index = states.Find(player);
        if (index != states.InvalidIndex()) {
            const auto* state = states.Element(index);
            if (state)
                UpdatePlayerState(*state);
        }
    }
    return true;
}
