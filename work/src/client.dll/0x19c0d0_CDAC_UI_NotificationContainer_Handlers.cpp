// src: RTTI .?AVCDAC_UI_NotificationContainer@@ (handlers registered by the constructor client.dll:0x1992e0);
//      str "PlayerEliminatedKnockout", "final_position", "LevelUp"
#include "include/w162_fmtstr.h"
#include "source2/client_ui_panel_layouts.h"
#include "source2/dac_client_player_states.h"

// client.dll:0x19c0d0
bool CDAC_UI_NotificationContainer::OnPlayerEliminated(uint32_t nNotificationID, PlayerSlot_t playerSlot, uint32_t nFinalPosition,
                                                       PlayerSlot_t eliminatorSlot, bool bKnockout) {
    if (m_bField24 && !(playerSlot == m_nEventPlayerSlot))
        return true;
    const int iPlayer = m_vecPlayerSlots.Find(playerSlot);
    if (m_bFieldA8 || iPlayer == -1)
        return true;

    const bool bTurbo = g_DACClientSimulation.m_nGameMode == k_EDACGameMode_Turbo;
    panorama::CPanel2D* pNotification =
        CreateNotification(bTurbo ? "PlayerEliminatedKnockout" : "PlayerEliminated", nNotificationID, true);
    if (pNotification) {
        if (bTurbo)
            pNotification->m_pPanel->SetAttribute("OnShowSound", "dac_ui.knockout");
        SetDialogVariableLocString("final_position", CFmtStr("DAC_Place_%d", nFinalPosition));
        pNotification->SetDialogVariableInt("player_slot", playerSlot.m_nSlot);
    }
    UpdateNotifications();
    return true;
}

// client.dll:0x19c410
bool CDAC_UI_NotificationContainer::OnPlayerLevelUp(uint32_t nNotificationID, PlayerSlot_t playerSlot, uint32_t nLevel) {
    enum { MIN_NOTIFIED_LEVEL = 6 };

    if (m_bField24 && !(playerSlot == m_nEventPlayerSlot))
        return true;
    const int iPlayer = m_vecPlayerSlots.Find(playerSlot);
    if (m_bFieldA8 || iPlayer == -1)
        return true;
    if (ShowsPlayer(g_DACClientSimulation.GetLocalPlayerSlot()) || nLevel < MIN_NOTIFIED_LEVEL)
        return true;

    panorama::CPanel2D* pNotification = CreateNotification("LevelUp", nNotificationID, true);
    if (pNotification) {
        pNotification->SetDialogVariableInt("player_slot", playerSlot.m_nSlot);
        pNotification->SetDialogVariableInt("level", nLevel);
        pNotification->m_pPanel->SetAttribute("OnShowSound", "DAC_UI.Scoreboard_Opp_levelup");
    }
    UpdateNotifications();
    return true;
}
