// src: RTTI CDAC_UI_Hud, str "DACSelectPlayerSlot" (event 0x10a8b8c, constructor 0x14e985).
// src: guess - cache the selected player's gold and refresh the HUD after switching players.
#include "source2/dac_client_player_states.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/panorama/iuiengine.h"
#include "source2/panorama/iuisoundsystem.h"

extern PlayerSlot_t g_LocalPlayerSlot; // src: client.dll:0x115a7d9
extern template int CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

bool CDAC_UI_Hud::OnSelectPlayerSlot(PlayerSlot_t slot)
{
    g_DACClientSimulation.SetSelectedPlayerSlot(slot);
    PlayerSlot_t selected = g_LocalPlayerSlot;
    if (!selected.m_nSlot) {
        selected = GetLocalPlayerSlot();
        if (!selected.m_nSlot)
            selected.m_nSlot = 1;
    }

    PlayerSlot_t player = selected;
    auto& states = g_DACClientSimulation.m_mapPublicPlayerStates;
    int index = states.Find(player);
    if (index != states.InvalidIndex()) {
        const auto* state = states.Element(index);
        if (state)
            m_nSelectedPlayerGold = state->gold();
    }

    UpdateSelectedPlayerData();
    g_pUIEngine->UISoundSystem()->PlaySound("DAC_UI.AvatarSelect", 2, 1.0f, 0.5f, 1.0f);
    return true;
}
