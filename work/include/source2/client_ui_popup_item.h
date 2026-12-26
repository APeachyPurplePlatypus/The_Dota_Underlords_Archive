#pragma once
// src: RTTI (.?AVCDAC_UI_Popup_Item@@ in client.dll:0x1c13e0)
// Canonical Source 2 CDAC_UI_Popup_Item header (reads gameeventmanager.h read-only).

#include <stddef.h>
#include <stdint.h>

#include "gameeventmanager.h"

struct DACItemDef;

namespace panorama {
struct KeyData_t;
}

class CDAC_UI_PopupItemBase {
public:
    virtual ~CDAC_UI_PopupItemBase(); // src: client.dll:0x93f330

    uint8_t m_Opaque08[0x60]; // +0x08..+0x68 // RULE-EXCEPTION: filler-member, opaque Panorama popup panel prefix before m_vecEntries (+0x68)
};
static_assert(sizeof(CDAC_UI_PopupItemBase) == 0x68, "CDAC_UI_PopupItemBase size");

class CDAC_UI_Popup_Item : public CDAC_UI_PopupItemBase {
public:
    virtual ~CDAC_UI_Popup_Item() override; // src: client.dll:0x1c13e0

    void ClosePopup(bool bImmediate);                       // src: client.dll:0x93f5d0 (base CUI_Popup::ClosePopup)
    void SelectItem(int32_t nItemID, int32_t nRankOrSlot);  // src: client.dll:0x1c1490 // src: guess - populates item popup for item def id
    bool OnItemPopupSetNext();                              // src: client.dll:0x1c1a70 (event "ItemPopupSetNext")
    bool OnItemPopupSetPrevious();                          // src: client.dll:0x1c1b10 (event "ItemPopupSetPrevious")
    virtual bool OnKeyDown(const panorama::KeyData_t& code); // src: client.dll:0x1c1b90 (vtable slot 8)

    CUtlVectorMemAlloc<const DACItemDef*> m_vecEntries; // +0x68..+0x80
    const DACItemDef* m_pSelectedItem;                  // +0x80..+0x88
};
static_assert(offsetof(CDAC_UI_Popup_Item, m_vecEntries) == 0x68, "CDAC_UI_Popup_Item::m_vecEntries");
static_assert(offsetof(CDAC_UI_Popup_Item, m_pSelectedItem) == 0x80, "CDAC_UI_Popup_Item::m_pSelectedItem");
static_assert(sizeof(CDAC_UI_Popup_Item) == 0x88, "CDAC_UI_Popup_Item size");
