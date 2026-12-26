// src: event "DACPlayerCombatResult" (type client.dll:0x10a8c80; registered by the constructor at client.dll:0x164747)
#include "source2/client_ui_hud_top_bar.h"
#include "source2/dac_client_player_states.h"

// client.dll:0x164d90
bool CDAC_UI_HudTopBar::OnPlayerCombatResult(PlayerSlot_t nSlot, int nResult) {
    if (!(nSlot == g_DACClientSimulation.GetLocalPlayerSlot()))
        return false;
    m_bLocalPlayerCombatOver = true;
    UpdateCombatState();
    return true;
}
