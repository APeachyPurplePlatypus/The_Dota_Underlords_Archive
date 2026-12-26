// src: RTTI .?AVCDAC_UI_InventoryItem@@; handler of the event "DACInventoryDigitalNavigateOver" (constructor client.dll:0x169040);
//      enum values: work/protos/dac_gamemessages.proto EDACItemType
#define PANORAMA_GAME_INLINE_NEW
#include "include/p9_dac_ui_inventoryitem.h"
#include "source2/client_ui_hud_registry_actions.h"
#include "source2/dac_definitions.h"
#include "source2/dac_game_manager.h"

enum EDACItemType {
    EDACItemType_Equipment_Offensive = 1,
    EDACItemType_Equipment_Defensive = 2,
    EDACItemType_Equipment_Support = 3,
    EDACItemType_Equipment_Hat = 9,
};

// client.dll:0x16ac70
bool CDAC_UI_InventoryItem::OnInventoryDigitalNavigateOver() {
    const DACItemDef* pItemDef = g_pDACGameManager->FindItemDefinition(m_nItemDef);
    if (pItemDef && m_nEntIndex != -1 && m_nItemDef != 0) {
        if (pItemDef->m_eType == EDACItemType_Equipment_Offensive || pItemDef->m_eType == EDACItemType_Equipment_Defensive ||
            pItemDef->m_eType == EDACItemType_Equipment_Support || pItemDef->m_eType == EDACItemType_Equipment_Hat) {
            g_ClientUIHudCommandRegistry.DispatchBoardCommand(m_nEntIndex, 0);
        }
    }
    return true;
}
