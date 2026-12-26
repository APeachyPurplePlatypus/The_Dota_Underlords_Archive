// src: RTTI CDAC_UI_Inventory (client.dll:0x167db0)
#include "source2/client_ui_inventory.h"
#include "source2/dac_client_player_states.h"
#include "source2/client_dac_input.h"
#include "source2/panorama/iuiengine.h"

// src: explicit instantiation at client.dll:0x6ac3b0
extern template int CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*>::Find(const PlayerSlot_t&) const;

// src: str "DACInventoryItemPlacementDigitalNavigateStart" registered at 0x011a70, factory 0x1496f0
extern panorama::IUIEvent* CreateDACInventoryItemPlacementDigitalNavigateStart(panorama::IUIPanelClient* target);

// src: guess - start digital placement of an item from the living local player's inventory.
bool CDAC_UI_Inventory::StartItemPlacement(int itemIndex)
{
    if (m_playerSlot.m_nSlot != GetLocalPlayerSlot().m_nSlot)
        return true;

    const PlayerSlot_t slot = m_playerSlot;
    const auto& states = g_DACClientSimulation.m_mapPublicPlayerStates;
    const int index = states.Find(slot);
    if (index == states.InvalidIndex())
        return true;

    const auto* state = states.Element(index);
    if (state && state->health() > 0 && itemIndex < m_vecItems.Count()) {
        auto* item = m_vecItems[itemIndex];
        panorama::UIEngine()->DispatchEvent(CreateDACInventoryItemPlacementDigitalNavigateStart(item));
        g_DACInput.SetInputMode(6, true);
    }
    return true;
}
