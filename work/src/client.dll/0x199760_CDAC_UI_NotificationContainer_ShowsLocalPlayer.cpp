// src: called by client.dll:0x19a520 and 0x19ace0 (CDAC_UI_NotificationContainer::UpdateNotifications)
#include "source2/dac_client_player_states.h"
#include "source2/client_ui_panel_layouts.h"

// client.dll:0x199760
bool CDAC_UI_NotificationContainer::ShowsLocalPlayer() const {
    return ShowsPlayer(g_DACClientSimulation.GetLocalPlayerSlot());
}
