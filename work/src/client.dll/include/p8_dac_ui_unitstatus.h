#pragma once
// CDAC_UI_UnitStatus (client.dll game UI panel), laid out by worker p8 for its single-source link-time constructor and
// factory rows.  Conventions as in p5_dac_ui_panels.h (included for the registration helpers): size from the factory
// allocation, event names from the registrar stubs of the event-type globals, child-pointer names from the ids the
// constructor looks up.  A source that includes this header defines PANORAMA_GAME_INLINE_NEW first.
#include "p5_dac_ui_panels.h"

extern panorama::CPanoramaSymbol g_Event_DACSelectedUnitModified; // src: client.dll:0x10a96f0
extern panorama::CPanoramaSymbol g_Event_DACUnitShowAbilityTooltip; // src: client.dll:0x10a965c
extern panorama::CPanoramaSymbol g_Event_DACUnitHideAbilityTooltip; // src: client.dll:0x10a9660
extern panorama::CPanoramaSymbol g_Event_DACUnitStatusAbilitySelected; // src: client.dll:0x10a9664
extern panorama::CPanoramaSymbol g_Event_DACUnitShowLegendaryTooltip; // src: client.dll:0x10a9668
extern panorama::CPanoramaSymbol g_Event_DACUnitHideLegendaryTooltip; // src: client.dll:0x10a966c
extern panorama::CPanoramaSymbol g_Event_DACUnitActivateLegendaryPopup; // src: client.dll:0x10a9670

// src: RTTI .?AVCDAC_UI_UnitStatus@@ (vtable client.dll:0xd533e0), constructor 0x233b30, factory 0x233aa0 (0x58 bytes)
class CDAC_UI_UnitStatus : public panorama::CPanel2D {
public:
    CDAC_UI_UnitStatus(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x233b30
    virtual ~CDAC_UI_UnitStatus() {}

    bool OnSelectedUnitModified(); // src: client.dll:0x234580
    bool OnUnitShowAbilityTooltip(); // src: client.dll:0x235e90 guess: the event carries two arguments, not declared here
    bool OnUnitHideAbilityTooltip(); // src: client.dll:0x236420
    bool OnUnitStatusAbilitySelected(); // src: client.dll:0x236060
    bool OnUnitShowLegendaryTooltip(); // src: client.dll:0x235a40
    bool OnUnitHideLegendaryTooltip(); // src: client.dll:0x235bb0
    bool OnUnitActivateLegendaryPopup(); // src: client.dll:0x235c20

    // The three ids are plain integers set to -1 in the initialiser list (a handle class member would construct
    // itself, and the shipped constructor loads m_pPanel before these stores, which the plain form gives).
    int32_t m_nUnitEntIndex;      // +0x20 guess: name (-1 by default; OnSelectedUnitModified 0x234580 reads it)
    int32_t m_nPreviousUnitEntIndex; // +0x24 guess: name (set to -1 together with +0x20; no other access found)
    int32_t m_nAbilityEntIndex;   // +0x28 guess: name (-1 by default; the tooltip handlers 0x235e90 / 0x236060 / 0x235a40
                                  //       pass it to the entity lookup)
    bool m_bHasLegendary;         // +0x2c guess: name (false by default)
    panorama::CPanel2D* m_pHealthBar; // +0x30 child "HealthBar"
    panorama::CPanel2D* m_pAbilitySnippetContainer; // +0x38 child "AbilitySnippetContainer"
    panorama::CPanel2D* m_pAbilityCooldown; // +0x40 child "AbilityCooldown"
    panorama::CPanel2D* m_pStatusIcon; // +0x48 child "StatusIcon"
    panorama::CPanel2D* m_pUnitPortraitView; // +0x50 child "UnitPortraitView"
};
static_assert(offsetof(CDAC_UI_UnitStatus, m_pHealthBar) == 0x30, "CDAC_UI_UnitStatus layout");
static_assert(sizeof(CDAC_UI_UnitStatus) == 0x58, "CDAC_UI_UnitStatus size");
