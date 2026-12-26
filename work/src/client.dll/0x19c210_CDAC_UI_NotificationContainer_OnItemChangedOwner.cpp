// src: RTTI .?AVCDAC_UI_NotificationContainer@@ (handler registered by the constructor client.dll:0x1992e0); str "ItemChangedOwner", "old_player_slot"
#include "include/w162_fmtstr.h"
#include "source2/client_ui_notification_items.h"
#include "source2/client_ui_panel_layouts.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"

class CGameRules;
extern CGameRules* g_pGameRules; // src: client.dll:0x118eac0

// client.dll:0x19c210
bool CDAC_UI_NotificationContainer::OnItemChangedOwner(uint32_t nNotificationID, PlayerSlot_t oldPlayerSlot, PlayerSlot_t newPlayerSlot,
                                                       int nItemID) {
    const int iPlayer = m_vecPlayerSlots.Find(newPlayerSlot);
    if (m_bFieldA8 || iPlayer == -1 || !g_pGameRules)
        return true;

    const DACItemDef* pItemDef = g_pDACGameManager->FindItemDefinition(nItemID);
    if (!pItemDef)
        return true;

    panorama::CPanel2D* pNotification = CreateNotification("ItemChangedOwner", nNotificationID, true);
    if (pNotification) {
        SetImageSource(GetChildImage(pNotification, "ItemIcon"), CFmtStr("file://{images}/items/%s.psd", pItemDef->m_pszIcon));
        pNotification->SetDialogVariableInt("old_player_slot", oldPlayerSlot.m_nSlot);
        pNotification->SetDialogVariableInt("new_player_slot", newPlayerSlot.m_nSlot);
        pNotification->SetDialogVariableLocString("item_name", pItemDef->m_pszDisplayName);
        SetItemSound(pNotification, *pItemDef);
    }
    UpdateNotifications();
    return true;
}
