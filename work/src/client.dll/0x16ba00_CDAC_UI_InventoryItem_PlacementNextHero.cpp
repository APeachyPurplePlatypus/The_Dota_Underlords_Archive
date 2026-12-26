// src: RTTI (.?AVCDAC_UI_InventoryItem@@ in client.dll, ctor 0x169040, handler registered at 0x1692b1)
//      client.dll:0x16ba00 (64 B) - CDAC_UI_InventoryItem::OnInventoryItemPlacementDigitalNavigateNextHero

#define CLIENT_DLL
#define PANORAMA_GAME_INLINE_NEW
#include <stdint.h>
#include "source2/client_dac_input.h"
#include "include/p9_dac_ui_inventoryitem.h"

extern panorama::CPanel2D* DACInput_FindNextItemPlacementTarget(
    CDACInput* pInput,
    panorama::CPanel2D* pCurrentTarget,
    int32_t nDirX,
    int32_t nDirY,
    bool bWrap); // src: client.dll:0x6503a0; guess: name

// src: RTTI CDAC_UI_InventoryItem event "DACInventoryItemPlacementDigitalNavigateNextHero" (client.dll:0x16ba00)
bool CDAC_UI_InventoryItem_OnPlacementDigitalNavigateNextHero(
    CDAC_UI_InventoryItem* pSelf,
    int32_t nDirX,
    int32_t nDirY) {
    if (pSelf->m_pPlacementTarget) {
        panorama::CPanel2D* pNext = DACInput_FindNextItemPlacementTarget(
            &g_DACInput, pSelf->m_pPlacementTarget, nDirX, nDirY, true);
        pSelf->m_pPlacementTarget = pNext ? pNext : pSelf->m_pPlacementTarget;
    }
    return true;
}
