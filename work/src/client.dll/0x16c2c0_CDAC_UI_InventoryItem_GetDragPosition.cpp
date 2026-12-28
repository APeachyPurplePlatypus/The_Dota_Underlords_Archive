// src: called by client.dll:0x16c470 (OnHudUpdate) and 0x16c540 (OnDragEnd)
#define PANORAMA_GAME_INLINE_NEW
#include "source2/panorama_fillcolor_p17.h"
#include "source2/mathlib_types.h"
#include "include/p9_dac_ui_inventoryitem.h"
#include <float.h>

// client.dll:0x16c2c0 (417 B)
Vector2D CDAC_UI_InventoryItem::GetDragPosition() {
    panorama::CUILength x = {FLT_MIN, 0};
    panorama::CUILength y = {FLT_MIN, 0};
    panorama::CUILength z = {FLT_MIN, 0};
    m_hDragPanel.Get()->GetPosition(&x, &y, &z, true);

    float flLeft = x.m_flValue;
    int nCenterX = static_cast<int>(flLeft + m_hDragPanel.Get()->m_pPanel->GetActualRenderWidth() * 0.5f);
    float flTop = y.m_flValue;
    int nCenterY = static_cast<int>(flTop + m_hDragPanel.Get()->m_pPanel->GetActualLayoutHeight() * 0.5f);
    return {static_cast<float>(nCenterX), static_cast<float>(nCenterY)};
}
