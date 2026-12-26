// src: RTTI .?AVCDAC_UI_Notifications@@; str "LevelUp", "player_slot", "level", "DAC_UI.Scoreboard_Opp_levelup"
#include "include/cdac_ui_notifications_handlers.h"
#include "source2/dac_client_player_states.h"
#include "source2/panorama/iuisoundsystem.h"

// client.dll:0x1a0000
bool CDAC_UI_Notifications::OnPlayerLevelUp(uint32_t nNotificationID, PlayerSlot_t playerSlot, uint32_t nLevel) {
    enum { MIN_NOTIFIED_LEVEL = 6 };

    if (GetLocalPlayerSlot().m_nSlot == playerSlot.m_nSlot || nLevel < MIN_NOTIFIED_LEVEL)
        return true;

    panorama::CPanel2D* pNotification = CreateNotification("LevelUp", nNotificationID);
    if (pNotification) {
        pNotification->SetDialogVariableInt("player_slot", playerSlot.m_nSlot);
        pNotification->SetDialogVariableInt("level", nLevel);
        SetupPlayerAvatar(pNotification, playerSlot);
        g_pUIEngine->UISoundSystem()->PlaySound("DAC_UI.Scoreboard_Opp_levelup", 2, 1.0f, 0.5f, 1.0f);
    }
    return true;
}
