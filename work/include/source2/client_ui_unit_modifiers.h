#pragma once
// CDAC_UI_UnitModifiers (client.dll): the icons of the statuses and modifiers of the selected unit.
// src: RTTI .?AVCDAC_UI_UnitModifiers@@ (vtable client.dll:0xd53660), factory client.dll:0x232eb0 (0x48 bytes, constructor
//      inlined), destructor client.dll:0x2330d0; str "file://{resources}/layout/dac_ui_unit_modifiers.xml"
#include <stddef.h>
#include <stdint.h>

#include "panorama_panel2d.h"
#include "tier1/utlstring.h"

enum UnitStatusLabel : int32_t; // client_dac_npc.h

class CDAC_UI_UnitModifiers : public panorama::CPanel2D {
public:
    bool OnHideStatusIconTooltip(); // src: client.dll:0x233680 event "DACHideStatusIconTooltip"
    virtual ~CDAC_UI_UnitModifiers();

    // Handlers registered by the factory (names from the events).
    bool OnShowStatusIconTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel, UnitStatusLabel eStatus); // src: client.dll:0x2334e0
    bool OnShowModifierIconTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hPanel, int nModifierNameID);   // src: client.dll:0x2336e0
    bool OnHideModifierIconTooltip();                                                                             // src: client.dll:0x233a20

    int32_t m_nField20;                     // +0x20 constructor -1 (one 8-byte store with +0x24)
    int32_t m_nField24;                     // +0x24 constructor -1
    bool m_bField28;                        // +0x28 constructor false
    int32_t m_nTooltipModifierNameID;       // +0x2c guess: name (constructor -1, then the modifier of the last tooltip)
    CUtlString m_strModifierTooltipID;      // +0x30 guess: name (id and parameters of the open modifier tooltip)
    panorama::CPanel2D* m_pModifierContainer; // +0x38 child "ModifierSnippetContainer"
    panorama::CPanel2D* m_pStatusContainer;   // +0x40 child "StatusSnippetContainer"
};
static_assert(offsetof(CDAC_UI_UnitModifiers, m_strModifierTooltipID) == 0x30, "CDAC_UI_UnitModifiers::m_strModifierTooltipID");
static_assert(sizeof(CDAC_UI_UnitModifiers) == 0x48, "CDAC_UI_UnitModifiers size");
