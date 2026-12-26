// src: RTTI CDAC_UI_UnderlordScenePanel, factory client.dll:0x22ca90
// src: guess - handle DACPublicPlayerStateUpdated for the displayed player.
#include "dac_gamemessages.pb.h"
#include "source2/dac_client_simulation.h"
#include "source2/client_dac_ui_underlord_scene_panel.h"

// src: explicit instantiation in 0x6ac3b0_CUtlHashMapLarge_PlayerSlot_Find.cpp
extern template int CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

bool CDAC_UI_UnderlordScenePanel::OnPublicPlayerStateUpdated(PlayerSlot_t slot)
{
    if (m_bField88 == slot.m_nSlot && m_bField88) {
        PlayerSlot_t player;
        player.m_nSlot = m_bField88;
        auto& states = g_DACClientSimulation.m_mapPublicPlayerStates;
        int index = states.Find(player);
        if (index != states.InvalidIndex()) {
            const auto* state = states.Element(index);
            if (state) {
                uint8_t id = static_cast<uint8_t>(state->underlord());
                if (m_nUnderlordID.m_Value != id) {
                    m_nUnderlordID.m_Value = id;
                    m_bLayoutTraversed = true;
                }
            }
        }
    }
    return true;
}
