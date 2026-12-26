// src: event "DACHudUpdate" registered by the constructor client.dll:0x169040
#define PANORAMA_GAME_INLINE_NEW
#include "source2/dac_client_player_states.h"
#include "source2/client_dac_input.h"
#include "source2/mathlib_types.h"
#include "include/p9_dac_ui_inventoryitem.h"

// client.dll:0x16c470
bool CDAC_UI_InventoryItem::OnHudUpdate() {
    if (m_hDragPanel.Get()) {
        Vector2D vecPosition = GetDragPosition();
        int nX = static_cast<int>(vecPosition.x);
        int nY = static_cast<int>(vecPosition.y);
        PlayerSlot_t nPlayerSlot;
        nPlayerSlot.m_nSlot = static_cast<uint8_t>(m_pOwner->player_slot());
        g_DACInput.UpdateItemDrag(nPlayerSlot, m_nSlot, static_cast<float>(nX), static_cast<float>(nY));
    }
    return true;
}
