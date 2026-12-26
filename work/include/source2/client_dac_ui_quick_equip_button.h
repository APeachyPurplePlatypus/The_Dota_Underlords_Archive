#pragma once
// CDAC_UI_QuickEquipButton (client.dll): the one-click "equip this item" button.
// src: RTTI .?AVCDAC_UI_QuickEquipButton@@ (vtable client.dll:0xd44200; bases CPanel2D, IUIPanelClient), factory
//      client.dll:0x1e0a40 (0x28 bytes), str "file://{resources}/layout/dac_ui_quick_equip_button.xml",
//      "EquipInProgress"; event argument types from RTTI
//      .?AV?$CUIEvent3@Vitem_definition_index_t@@W4EDACGlobalLoadoutSlot@@VDACEquipSubSlot_t@@@panorama@@ and
//      .?AV?$CUIPanelEvent1@Vitem_definition_index_t@@@panorama@@.
// p3 2026-11-28: was a one-method stand-in (BSetProperty with a by-reference symbol); now the canonical class.
#include "tier0_memalloc.h"
#include "panorama_event.h"
#include "panorama_panel2d.h"
#include "client_panorama_uievent_factories_ext.h" // item_definition_index_t

enum EDACGlobalLoadoutSlot : int; // src: RTTI (event argument W4EDACGlobalLoadoutSlot@@); handler takes it in r8d
// src: RTTI (event argument VDACEquipSubSlot_t@@), schema atomic DACEquipSubSlot_t (host.dll); a 16-bit value class
//      (handler client.dll:0x1e0ef0 receives it in r9w). guess: member name, as its sibling value classes.
class DACEquipSubSlot_t {
public:
    DACEquipSubSlot_t() : m_nValue(0) {}
    uint16_t m_nValue;
};
static_assert(sizeof(DACEquipSubSlot_t) == 2, "DACEquipSubSlot_t size");

extern panorama::CPanoramaSymbol g_Event_DACQuickEquipLoadoutItem; // src: client.dll:0x10a9454
extern panorama::CPanoramaSymbol g_Event_DACEquipLoadoutSuccess;   // src: client.dll:0x10aecc4
extern panorama::CPanoramaSymbol g_Event_DACEquipLoadoutFailed;    // src: client.dll:0x10aecc8

class CDAC_UI_QuickEquipButton : public panorama::CPanel2D {
public:
    CDAC_UI_QuickEquipButton(panorama::CPanel2D* pParent, const char* pchPanelID)
        : panorama::CPanel2D(pParent, pchPanelID), m_bEquipInProgress(false), m_bEquipQueued(false)
    {
        m_pPanel->LoadLayout("file://{resources}/layout/dac_ui_quick_equip_button.xml", false, false);
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACQuickEquipLoadoutItem,
                panorama::UtlMakeDelegate(this, &CDAC_UI_QuickEquipButton::OnQuickEquipLoadoutItem));
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACEquipLoadoutSuccess,
                panorama::UtlMakeDelegate(this, &CDAC_UI_QuickEquipButton::OnEquipLoadoutSuccess));
        if (g_pUIEngine)
            g_pUIEngine->RegisterForUnhandledEvent(
                g_Event_DACEquipLoadoutFailed,
                panorama::UtlMakeDelegate(this, &CDAC_UI_QuickEquipButton::OnEquipLoadoutFailed));
    }
    virtual ~CDAC_UI_QuickEquipButton();
    virtual bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pchValue) override; // src: client.dll:0x1e0bb0

    void Update(); // src: client.dll:0x1e0bd0; guess: name
    // guess: name; expanded in client.dll:0x9b480
    void SetItemDef(uint32_t unItemDef) {
        m_unItemDef.m_nValue = unItemDef;
        Update();
    }

    bool OnQuickEquipLoadoutItem(item_definition_index_t unItemDef, EDACGlobalLoadoutSlot eSlot,
                                 DACEquipSubSlot_t unSubSlot); // src: client.dll:0x1e0ef0
    bool OnEquipLoadoutSuccess(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel,
                               item_definition_index_t unItemDef); // src: client.dll:0x1e0fd0
    bool OnEquipLoadoutFailed(const panorama::CPanelPtr<panorama::IUIPanel>& pPanel,
                              item_definition_index_t unItemDef); // src: client.dll:0x1e10a0

    item_definition_index_t m_unItemDef; // +0x20 guess: name (item index the update function 0x1e0bf0 looks up)
    bool m_bEquipInProgress;             // +0x24 (class "EquipInProgress"; set in 0x1e0ef0, cleared in 0x1e0fd0 / 0x1e10a0)
    bool m_bEquipQueued;                 // +0x25 guess: name (cleared with the flag above in the constructor; no
                                         //       other reader found yet)
};
static_assert(offsetof(CDAC_UI_QuickEquipButton, m_bEquipInProgress) == 0x24, "CDAC_UI_QuickEquipButton::m_bEquipInProgress");
static_assert(sizeof(CDAC_UI_QuickEquipButton) == 0x28, "CDAC_UI_QuickEquipButton size");
