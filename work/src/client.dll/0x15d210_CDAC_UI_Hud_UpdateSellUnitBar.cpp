// src: RTTI .?AVCDAC_UI_Hud@@ (called by its member client.dll:0x159fc0); str "sell_unit_value", "SellUnitVisible"
#define CLIENT_DLL
#include "source2/client_entities.h"
#include "source2/client_dac_npc.h"
#include "source2/client_dac_round_manager.h"
#include "source2/client_panorama_social_hud_handlers.h"
#include "source2/dac_client_player_states.h"

extern PlayerSlot_t g_LocalPlayerSlot; // src: client.dll:0x115a7d9

// client.dll:0x15d210 (308 B)
bool CDAC_UI_Hud::UpdateSellUnitBar(int nUnitEntIndex) {
    // The units of another board only show what they sell for when every unit may be moved.
    if (!(GetLocalPlayerSlot() == g_LocalPlayerSlot) && !(g_pAnimStateRoundMgr && g_pAnimStateRoundMgr->m_bCanManipulateAllUnits))
        return true;

    C_DAC_NPC* pUnit = g_DACClientSimulation.FindUnitByEntIndex(nUnitEntIndex);
    if (pUnit && pUnit->CanBeSold()) {
        m_pSellUnitBar->SetDialogVariable("sell_unit_value", pUnit->m_nSellValue);
        m_pPanel->AddClass("SellUnitVisible");
    } else {
        m_pPanel->RemoveClass("SellUnitVisible");
    }
    return true;
}
