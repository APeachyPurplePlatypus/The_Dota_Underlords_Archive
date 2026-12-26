// src: RTTI .?AVCDAC_HUD_ItemDisplay@@ (client.dll): event handlers registered by the constructor client.dll:0xf02c0;
//      str "IsDraggingItem".
// Area game: --toolset 14.29.30148 --profile valve, /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define PANORAMA_GAME_INLINE_NEW
#include "../../include/source2/client_dac_hud_item_display.h"

// client.dll:0xf17d0; event "DACStartDraggingItem"
bool CDAC_HUD_ItemDisplay::OnStartDraggingItem(item_definition_index_t nItemDef) {
    m_pPanel->AddClass("IsDraggingItem");
    m_nDraggedItemDef = nItemDef;
    OnUpdate();
    return true;
}

// client.dll:0xf1810; event "DACStopDraggingItem"
bool CDAC_HUD_ItemDisplay::OnStopDraggingItem() {
    m_pPanel->RemoveClass("IsDraggingItem");
    m_nDraggedItemDef = item_definition_index_t();
    OnUpdate();
    return true;
}
