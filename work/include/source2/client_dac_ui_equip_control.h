#pragma once
// src: RTTI (.?AVCDAC_UI_EquipControl@@, .?AVCPanel2D@panorama@@ in client.dll:0x13fe80)
//      str "global_loadout_slot" @ 0xd2ae68
// Canonical Source 2 CDAC_UI_EquipControl header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "econ_item_definition_index.h"
#include "panorama_panel2d.h"

extern uint32_t EquipControl_ParseLoadoutSlot(const char* pszValue); // src: client.dll:0x6a7300
extern const uint32_t g_nEquipControlDefaultItem;                     // src: client.dll:0xd2a9f8

class CDacEquipControlPanelBase : public panorama::CPanel2D {
public:
    bool BSetPropertyBase(panorama::CPanoramaSymbol symName, const char* pszValue); // src: client.dll:0xaf6260
};

class CDAC_UI_EquipControl : public CDacEquipControlPanelBase {
public:
    uint32_t m_nLoadoutSlot;                  // +0x20
    uint64_t m_aFields28[13];                 // +0x28..+0x90 not read yet
    panorama::CPanel2D* m_pEquippedItemPreview; // +0x90 src: child id "EquippedItemPreview"
    bool m_bEquipInProgress;                  // +0x98 guess: name (the panel class "EquipInProgress", client.dll:0x14186a)
    int32_t m_nCurrentPage;                   // +0x9c guess: name (0x141cb0 and 0x141cf0 step it)
    int32_t m_nLastPage;                      // +0xa0 guess: name (upper bound of the current page)

    void SetEquippedItem(uint32_t nItemDef); // src: client.dll:0x140240
    bool OnEquipLoadoutFailed(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel, item_definition_index_t unItemDefIndex); // src: client.dll:0x1418d0
    bool OnPageLeft();  // src: client.dll:0x141cb0 event "DACEquipControlPageLeft"; guess: name
    bool OnPageRight(); // src: client.dll:0x141cf0 event "DACEquipControlPageRight"; guess: name
    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue); // src: client.dll:0x13fe80
};
static_assert(offsetof(CDAC_UI_EquipControl, m_nLoadoutSlot) == 0x20, "CDAC_UI_EquipControl::m_nLoadoutSlot");
static_assert(offsetof(CDAC_UI_EquipControl, m_nCurrentPage) == 0x9c, "CDAC_UI_EquipControl::m_nCurrentPage");
