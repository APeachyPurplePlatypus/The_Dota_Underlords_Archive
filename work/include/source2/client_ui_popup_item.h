#pragma once
// src: RTTI (.?AVCDAC_UI_Popup_Item@@ in client.dll:0x1c13e0)
// Canonical Source 2 CDAC_UI_Popup_Item header (base CUI_Popup).

#include <stddef.h>
#include <stdint.h>

#include "client_ui_popup.h"
#include "tier1/utlvector.h"

struct DACItemDef;

class CDAC_UI_Popup_Item : public CUI_Popup {
public:
    virtual ~CDAC_UI_Popup_Item() override; // src: client.dll:0x1c13e0

    void SelectItem(int32_t nItemID, int32_t nRankOrSlot);  // src: client.dll:0x1c1490 // src: guess - populates item popup for item def id
    bool OnItemPopupSetNext();                              // src: client.dll:0x1c1a70 (event "ItemPopupSetNext")
    bool OnItemPopupSetPrevious();                          // src: client.dll:0x1c1b10 (event "ItemPopupSetPrevious")
    bool OnKeyDown(const panorama::KeyData_t& code) override; // src: client.dll:0x1c1b90 (vtable slot 8)

    panorama::CPanel2D* m_pItemImage;           // +0x58 child "ItemImage"
    panorama::CPanel2D* m_pItemLore;            // +0x60 child "ItemLore"
    CUtlVector<const DACItemDef*> m_vecEntries; // +0x68
    const DACItemDef* m_pSelectedItem;                  // +0x80..+0x88
};
static_assert(offsetof(CDAC_UI_Popup_Item, m_vecEntries) == 0x68, "CDAC_UI_Popup_Item::m_vecEntries");
static_assert(offsetof(CDAC_UI_Popup_Item, m_pSelectedItem) == 0x80, "CDAC_UI_Popup_Item::m_pSelectedItem");
static_assert(sizeof(CDAC_UI_Popup_Item) == 0x88, "CDAC_UI_Popup_Item size");
