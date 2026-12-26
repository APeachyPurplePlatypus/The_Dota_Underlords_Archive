// src: str "DropdownType", "UnderlordID" (client.dll:0x1545c0); class from the caller 0x15a485 (CDAC_UI_Hud handler).
#define CLIENT_DLL
#include "source2/client_dac_npc.h"
#include "source2/dac_client_player_underlord.h"
#include "source2/client_panorama_social_hud_handlers.h"

extern PlayerSlot_t g_LocalPlayerSlot;  // src: client.dll:0x115a7d9
extern int32_t g_nClientUIHudSelectedUnitSlot; // src: client.dll:0x1158c50, the entity index of the selected unit

const int k_nDropdownTalent = 4; // guess: name; value of the attribute "DropdownType"

// guess: name
static inline PlayerSlot_t GetOwnerPlayerSlot(const C_DAC_NPC* pUnit) {
    PlayerSlot_t slot;
    slot.m_nSlot = pUnit->m_unOwnerPlayerSlot[0];
    return slot;
}

// client.dll:0x1545c0
void CDAC_UI_Hud::UpdateDebugTalentOptions() {
    UnderlordID_t underlordID = GetPlayerUnderlord(g_LocalPlayerSlot);
    if (g_nClientUIHudSelectedUnitSlot != -1) {
        if (C_DAC_NPC* pUnit = g_DACClientSimulation.FindUnitByEntIndex(g_nClientUIHudSelectedUnitSlot))
            underlordID = GetPlayerUnderlord(GetOwnerPlayerSlot(pUnit));
    }
    for (int i = 0; i < m_pDebugItemList->GetChildCount(); ++i) {
        panorama::CPanel2D* pOption = m_pDebugItemList->GetChild(i);
        if (pOption->m_pPanel->GetAttribute("DropdownType", 0) != k_nDropdownTalent)
            continue;
        if (pOption->m_pPanel->GetAttribute("UnderlordID", 0) == underlordID.m_Value)
            pOption->m_pPanel->SetVisible(true);
        else
            pOption->m_pPanel->SetVisible(false);
    }
}
