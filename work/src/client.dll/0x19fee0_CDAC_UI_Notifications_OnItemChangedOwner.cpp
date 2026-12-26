// src: RTTI .?AVCDAC_UI_Notifications@@; str "ItemChangedOwner", "old_player_slot", "new_player_slot", "item_name",
//      "DAC_UI.Scoreboard_Opp_levelup"
#include "include/cdac_ui_notifications_handlers.h"
#include "source2/client_game_rules.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/panorama/iuisoundsystem.h"

// client.dll:0x19fee0
bool CDAC_UI_Notifications::OnItemChangedOwner(uint32_t nNotificationID, PlayerSlot_t oldPlayerSlot, PlayerSlot_t newPlayerSlot,
                                               int nItemID) {
    if (!g_pGameRules)
        return true;

    const DACItemDef* pItemDef = g_pDACGameManager->FindItemDefinition(nItemID);
    if (pItemDef) {
        panorama::CPanel2D* pNotification = CreateNotification("ItemChangedOwner", nNotificationID);
        if (pNotification) {
            pNotification->SetDialogVariableInt("old_player_slot", oldPlayerSlot.m_nSlot);
            pNotification->SetDialogVariableInt("new_player_slot", newPlayerSlot.m_nSlot);
            SetupPlayerAvatar(pNotification, newPlayerSlot);
            pNotification->SetDialogVariableLocString("item_name", pItemDef->m_pszDisplayName);
            g_pUIEngine->UISoundSystem()->PlaySound("DAC_UI.Scoreboard_Opp_levelup", 2, 1.0f, 0.5f, 1.0f);
        }
    }
    return true;
}
