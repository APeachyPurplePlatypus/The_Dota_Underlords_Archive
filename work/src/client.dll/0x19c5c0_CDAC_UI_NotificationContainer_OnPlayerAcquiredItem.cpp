// src: RTTI .?AVCDAC_UI_NotificationContainer@@ (handler registered by the constructor client.dll:0x1992e0); str "AcquiredItem"
#include "include/w162_fmtstr.h"
#include "source2/client_ui_notification_items.h"
#include "source2/client_ui_panel_layouts.h"
#include "source2/dac_client_player_states.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"

class CGameRules;
extern CGameRules* g_pGameRules; // src: client.dll:0x118eac0

// client.dll:0x19c5c0
bool CDAC_UI_NotificationContainer::OnPlayerAcquiredItem(uint32_t nNotificationID, PlayerSlot_t playerSlot, int nItemID) {
    const int iPlayer = m_vecPlayerSlots.Find(playerSlot);
    if (m_bFieldA8 || iPlayer == -1)
        return true;
    if (ShowsPlayer(GetLocalPlayerSlot()) || !g_pGameRules)
        return true;

    const DACItemDef* pItemDef = g_pDACGameManager->FindItemDefinition(nItemID);
    if (!pItemDef || pItemDef->m_nTier < MIN_NOTIFIED_TIER)
        return true;

    panorama::CPanel2D* pNotification = CreateNotification("AcquiredItem", nNotificationID, true);
    if (pNotification) {
        SetImageSource(GetChildImage(pNotification, "ItemIcon"), CFmtStr("file://{images}/items/%s.psd", pItemDef->m_pszIcon));
        pNotification->SetDialogVariableInt("player_slot", playerSlot.m_nSlot);
        pNotification->SetDialogVariableLocString("item_name", pItemDef->m_pszDisplayName);
        SetItemSound(pNotification, *pItemDef);
    }
    UpdateNotifications();
    return true;
}
