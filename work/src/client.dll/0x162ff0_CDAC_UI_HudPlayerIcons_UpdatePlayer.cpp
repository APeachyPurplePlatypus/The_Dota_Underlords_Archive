// src: RTTI (.?AVCDAC_UI_HudPlayerIcons@@, .?AVCDAC_UI_Inventory@@, .?AVCDAC_UI_DPSChart@@);
//      str "HidePlayer", "ShowPlayer", "LocalPlayerSelected", "ShowSynergies", "ShowItems",
//          "ShowBattleStats", "NumSynergyIconsVisible", "NumSynergyIconsVisible%d",
//          "HasAnySynergies", "NumActiveSynergyIconsVisible", "NumActiveSynergyIconsVisible%d",
//          "HasAnyActiveSynergies", "NumItemIconsVisible", "NumItemIconsVisible%d",
//          "HasAnyItems", "itemsUnassigned", "HasUnassignedItems", "itemsBenched",
//          "HasBenchedItems", "NoBattleStats", "HasAnyBattleStats";
//      client.dll:0x162ff0 (978 B).
#include <stddef.h>
#include <stdint.h>
#include <utility>

#include "dac_gamemessages.pb.h"
#include "source2/client_ui_dps_chart.h"
#include "source2/client_ui_inventory.h"
#include "source2/client_ui_main.h"
#include "source2/client_ui_panel_layouts.h"
#include "source2/dac_client_player_states.h"
#include "source2/tier1/fmtstr.h"

extern void CDAC_UI_HudPlayerIcons_UpdateSynergies(CDAC_UI_HudPlayerIcons* pIcons, const CMsgPublicPlayerState* pPlayerState); // src: guess - client.dll:0x1633d0
extern void CDAC_UI_Inventory_UpdateItems(CDAC_UI_Inventory* pInventory, const CMsgPublicPlayerState* pPlayerState, int32_t* pUnassignedCount, int32_t* pBenchedCount); // src: guess - client.dll:0x167f40

static inline std::pair<int32_t, int32_t> UpdateInventoryItems(CDAC_UI_Inventory* pInventory, const CMsgPublicPlayerState* pPlayerState) {
    int32_t nUnassigned = 0;
    int32_t nBenched = 0;
    CDAC_UI_Inventory_UpdateItems(pInventory, pPlayerState, &nUnassigned, &nBenched);
    return std::make_pair(nUnassigned, nBenched);
}

// src: guess - updates the HUD player icons panel for the selected player state (client.dll:0x162ff0, 978 B)
void CDAC_UI_HudPlayerIcons_UpdatePlayer(CDAC_UI_HudPlayerIcons* pIcons, const CMsgPublicPlayerState* pPlayerState) {
    if (!pPlayerState) {
        pIcons->m_pPanel->SetHasClass("HidePlayer", true);
        pIcons->m_pPanel->SetHasClass("ShowPlayer", false);
        return;
    }

    pIcons->m_pPanel->SetHasClass("HidePlayer", false);
    pIcons->m_pPanel->SetHasClass("ShowPlayer", true);

    PlayerSlot_t playerSlot;
    playerSlot.m_nSlot = static_cast<uint8_t>(pPlayerState->player_slot());
    PlayerSlot_t localSlot = g_DACClientSimulation.GetLocalPlayerSlot();
    bool bLocalPlayerSelected = (g_DACClientSimulation.m_nUnkc09 == playerSlot.m_nSlot) && (playerSlot == localSlot);
    pIcons->m_pPanel->SetHasClass("LocalPlayerSelected", bLocalPlayerSelected);

    CDAC_UI_HudPlayerIcons_UpdateSynergies(pIcons, pPlayerState);

    std::pair<int32_t, int32_t> counts = UpdateInventoryItems(pIcons->m_pItems, pPlayerState);

    int32_t nNumItems = pIcons->m_pItems->m_nNumItems;
    if (nNumItems != pIcons->m_nField40) {
        pIcons->m_nField40 = nNumItems;
        if (bLocalPlayerSelected && nNumItems > 0 && !pIcons->m_bFieldA0) {
            if (g_pDACUIMain->m_bCondensedLayout) {
                pIcons->m_bFieldA0 = true;
                pIcons->m_bFieldA1 = false;
                pIcons->m_bFieldA2 = false;
            }
            pIcons->m_pPanel->SetHasClass("ShowSynergies", pIcons->m_bFieldA1);
            pIcons->m_pPanel->SetHasClass("ShowItems", pIcons->m_bFieldA0);
            pIcons->m_pPanel->SetHasClass("ShowBattleStats", pIcons->m_bFieldA2);
            pIcons->m_pPanel->ApplyStyles(true);
            pIcons->m_pItemsSection->m_pPanel->InvalidateSizeAndPosition();
        }
    }

    pIcons->SwitchClass("NumSynergyIconsVisible", CFmtStr("NumSynergyIconsVisible%d", pIcons->m_nField24));
    pIcons->m_pPanel->SetHasClass("HasAnySynergies", pIcons->m_nField24 > 0);

    pIcons->SwitchClass("NumActiveSynergyIconsVisible", CFmtStr("NumActiveSynergyIconsVisible%d", pIcons->m_nField28));
    pIcons->m_pPanel->SetHasClass("HasAnyActiveSynergies", pIcons->m_nField28 > 0);

    pIcons->SwitchClass("NumItemIconsVisible", CFmtStr("NumItemIconsVisible%d", pIcons->m_nField40));
    pIcons->m_pPanel->SetHasClass("HasAnyItems", pIcons->m_nField40 > 0);

    int32_t nUnassigned = counts.first;
    pIcons->SetDialogVariableInt("itemsUnassigned", nUnassigned);
    pIcons->m_pPanel->SetHasClass("HasUnassignedItems", nUnassigned > 0);

    int32_t nBenched = counts.second;
    pIcons->SetDialogVariableInt("itemsBenched", nBenched);
    pIcons->m_pPanel->SetHasClass("HasBenchedItems", nBenched > 0);

    bool bHasBattleStats = pIcons->m_pDPS->m_Snapshot.has_snapshot_time();
    pIcons->m_pPanel->SetHasClass("NoBattleStats", !bHasBattleStats);
    pIcons->m_pPanel->SetHasClass("HasAnyBattleStats", bHasBattleStats);

    int32_t* pItemCounts = reinterpret_cast<int32_t*>(&pIcons->m_ulField98);
    pItemCounts[0] = nUnassigned;
    pItemCounts[1] = nBenched;
}
