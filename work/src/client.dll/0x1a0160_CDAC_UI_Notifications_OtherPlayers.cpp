// src: RTTI .?AVCDAC_UI_Notifications@@; str "AcquiredItem", "item_name", "DAC_UI.Scoreboard_Opp_ItemTier1",
//      "HeroCombine", "Combine2", "Combine3", "hero_name", "DAC_UI.Scoreboard_Opp_CombineTier1"
#include "include/cdac_ui_notifications_handlers.h"
#include "source2/dac_client_player_states.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"
#include "source2/panorama/iuisoundsystem.h"

class CGameRules;
extern CGameRules* g_pGameRules; // src: client.dll:0x118eac0

// client.dll:0x19f940
bool CDAC_UI_Notifications::OnHeroCombine(uint32_t nNotificationID, PlayerSlot_t playerSlot, int nUnitID, int nRank) {
    if (!g_pGameRules)
        return true;

    const DACUnitDef* pUnitDef = g_pDACGameManager->FindUnitDefinition(nUnitID);
    if (!pUnitDef)
        return true;

    const PlayerSlot_t localPlayerSlot = GetLocalPlayerSlot();
    panorama::CPanel2D* pNotification = CreateNotification("HeroCombine", nNotificationID);
    if (pNotification) {
        pNotification->m_pPanel->SetHasClass("Combine2", nRank == 2);
        pNotification->m_pPanel->SetHasClass("Combine3", nRank == 3);
        pNotification->SetDialogVariableInt("player_slot", playerSlot.m_nSlot);
        pNotification->SetDialogVariableLocString("hero_name", pUnitDef->m_strDisplayName.Get());
        SetupPlayerAvatar(pNotification, playerSlot);
        if (localPlayerSlot.m_nSlot != playerSlot.m_nSlot) {
            if (nRank == 2)
                g_pUIEngine->UISoundSystem()->PlaySound("DAC_UI.Scoreboard_Opp_CombineTier1", 2, 1.0f, 0.5f, 1.0f);
            else if (nRank == 3)
                g_pUIEngine->UISoundSystem()->PlaySound("DAC_UI.Scoreboard_Opp_CombineTier2", 2, 1.0f, 0.5f, 1.0f);
        }
    }
    return true;
}

// client.dll:0x1a0160
bool CDAC_UI_Notifications::OnAcquiredItem(uint32_t nNotificationID, PlayerSlot_t playerSlot, int nItemID) {
    enum { MIN_NOTIFIED_TIER = 4 };

    if (GetLocalPlayerSlot().m_nSlot == playerSlot.m_nSlot || !g_pGameRules)
        return true;

    const DACItemDef* pItemDef = g_pDACGameManager->FindItemDefinition(nItemID);
    if (pItemDef && pItemDef->m_nTier >= MIN_NOTIFIED_TIER) {
        panorama::CPanel2D* pNotification = CreateNotification("AcquiredItem", nNotificationID);
        if (pNotification) {
            pNotification->SetDialogVariableInt("player_slot", playerSlot.m_nSlot);
            pNotification->SetDialogVariableLocString("item_name", pItemDef->m_pszDisplayName);
            SetupPlayerAvatar(pNotification, playerSlot);
            if (pItemDef->m_nTier < MIN_NOTIFIED_TIER)
                g_pUIEngine->UISoundSystem()->PlaySound("DAC_UI.Scoreboard_Opp_ItemTier1", 2, 1.0f, 0.5f, 1.0f);
            else
                g_pUIEngine->UISoundSystem()->PlaySound("DAC_UI.Scoreboard_Opp_ItemTier2", 2, 1.0f, 0.5f, 1.0f);
        }
    }
    return true;
}
