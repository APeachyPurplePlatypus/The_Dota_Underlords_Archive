// src: RTTI .?AVCDAC_UI_InventoryItem@@ (client.dll): event handlers registered by the constructor client.dll:0x169040.
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "include/p9_dac_ui_inventoryitem.h"
#include "../../include/source2/tier1/configvalue.h"

// src: client.dll:0x014000 (str "dac_ui_input_mode", "Set UI Input Mode ( 0 = touch, 1 = cursor )")
extern CConfigValue<int> dac_ui_input_mode; // src: client.dll:0x1149a78

// client.dll:0x16ac20; event "DACInventoryItemActivate"
bool CDAC_UI_InventoryItem::OnInventoryItemActivate() {
    if (dac_ui_input_mode.Get() == 0)
        panorama::UIEngine()->DispatchEvent(CreateUIEvent_DACShowPrestigeItemPopup(this, m_nItemDef, m_nOwnerPlayerSlot));
    return true;
}
