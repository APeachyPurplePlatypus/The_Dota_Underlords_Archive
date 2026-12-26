#pragma once
// src: RTTI (.?AVCDAC_UI_Inventory@@ in client.dll:0x167db0)
// Canonical Source 2 CDAC_UI_Inventory header (reads gameeventmanager.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"
#include "client_player_slot.h"
#include "panorama/panel2d.h"

class CDAC_UI_Inventory : public panorama::CPanel2D {
public:
    virtual ~CDAC_UI_Inventory() override; // src: client.dll:0x167db0

    bool StartItemPlacement(int itemIndex); // src: guess - client.dll:0x168590
    bool OnItemSlotDigitalNavigateStart();  // src: client.dll:0x1686b0 event "DACItemSlotDigitalNavigateStart"
    // Moves the highlight by nStep slots to the next slot that is enabled, without a highlight for nStep < 0 to the last one.
    bool OnItemSlotDigitalNavigateMove(int nStep); // src: client.dll:0x168990 event "DACItemSlotDigitalNavigateMove"
    bool OnItemSlotDigitalNavigateSelect(); // src: client.dll:0x168cb0 event "DACItemSlotDigitalNavigateSelect"
    bool OnItemSlotDigitalNavigateCancel(); // src: client.dll:0x168c00 event "DACItemSlotDigitalNavigateCancel"

    CUtlVectorMemAlloc<panorama::CPanel2D*> m_vecItems; // +0x20..+0x38
    union {
        PlayerSlot_t m_playerSlot; // +0x38, compared with GetLocalPlayerSlot() at client.dll:0x168616
        bool m_bUnk38;             // +0x38 cleared without a player state, else copied from it (client.dll:0x167f40)
    };
    int32_t m_nNumItems;        // +0x3c guess: name (zeroed at the start of the refresh client.dll:0x167f40; the HUD hides the item tab at 0)
    int32_t m_nHighlightedSlot; // +0x40 guess: name (-1 when no slot has the controller highlight)
};
static_assert(offsetof(CDAC_UI_Inventory, m_vecItems) == 0x20, "CDAC_UI_Inventory::m_vecItems");
static_assert(offsetof(CDAC_UI_Inventory, m_nNumItems) == 0x3c, "CDAC_UI_Inventory::m_nNumItems");
static_assert(sizeof(CDAC_UI_Inventory) == 0x48, "CDAC_UI_Inventory size");
