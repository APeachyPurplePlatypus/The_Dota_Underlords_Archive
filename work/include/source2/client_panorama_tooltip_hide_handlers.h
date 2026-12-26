#pragma once
// src: RTTI (.?AVCUI_TooltipManager@@, .?AVCDAC_UI_TooltipManager@@ in client.dll:0x21f950, 0x946610)
//      str ("sticky_tooltips" @ 0xebe8a0, "DACTalentInfoTooltip" @ 0xd4df40, "DACSynergyTooltip" @ 0xd4df58,
//           "DACUnderlordAbilityTooltip" @ 0xd4df08, "DACMeterDetailsTooltip" @ 0xd4df28,
//           "DACItemTooltip" @ 0xd4dee0, "DACPlayerTooltip" @ 0xd4def0, "DACXPTooltip" @ 0xd4ded0,
//           "DACHeroTooltip" @ 0xd4dec0, "TextTooltip" @ 0xebb270, "TitleTextTooltip" @ 0xebb280,
//           "TitleImageTextTooltip" @ 0xebaab8)
//      client.dll:0x220200..0x220f80 (8) & 0x946dc0..0x947420 (3)
// Canonical Source 2 CUI_TooltipManager / CDAC_UI_TooltipManager hide-tooltip handlers
// (reads concommand_base.h and panorama_panel2d.h read-only).

// p7 2026-11-29: the two managers are real panorama::CPanel2D subclasses now (0x30 bytes each, factories
// client.dll:0x946580 / 0x21f8c0; constructors 0x946610 / 0x21f950), sticky_tooltips is the tier1 ConVar and the
// tooltip panels are the real CUI_Tooltip_Base family (panorama_tooltip_base.h). The earlier stand-ins
// (CTooltipConVarValue, IPanoramaTooltipPanel, free Tooltip_Hide) are gone.
#include <stddef.h>
#include <stdint.h>

#include "panorama_panel2d.h"
#include "panorama_tooltip_base.h"
#include "tier1/convar.h"

extern ConVar sticky_tooltips; // src: client.dll:0x1180cb0 (str "sticky_tooltips"; m_pParent @ 0x1180ce8)

// src: RTTI .?AVCUI_Tooltip_Text@@ (vtable client.dll:0xebad68), allocation 0x48 in client.dll:0x946bf1,
//      str "file://{resources}/layout/tooltips/tooltip_text.xml"
class CUI_Tooltip_Text : public CUI_Tooltip_Base {
public:
    CUI_Tooltip_Text(panorama::CPanel2D* pParent, const char* pchID) : CUI_Tooltip_Base(pParent, pchID) {
        panorama::CPanel2D* pContents = m_pContents;
        pContents->m_pPanel->BLoadLayout("file://{resources}/layout/tooltips/tooltip_text.xml", false, false);
        panorama::IUIPanel* pLabel = pContents->m_pPanel->FindChildInLayoutFile("TextLabel");
        m_pTextLabel = pLabel ? static_cast<panorama::CLabel*>(pLabel->ClientPtr()) : nullptr;
    }

    panorama::CLabel* m_pTextLabel; // +0x40 src: child id "TextLabel"
};
static_assert(sizeof(CUI_Tooltip_Text) == 0x48, "CUI_Tooltip_Text size");

// src: RTTI .?AVCUI_Tooltip_TitleText@@ (vtable client.dll:0xebea90), allocation 0x50 in client.dll:0x946e10,
//      str "file://{resources}/layout/tooltips/tooltip_title_text.xml"
class CUI_Tooltip_TitleText : public CUI_Tooltip_Base {
public:
    CUI_Tooltip_TitleText(panorama::CPanel2D* pParent, const char* pchID) : CUI_Tooltip_Base(pParent, pchID) {
        panorama::CPanel2D* pContents = m_pContents;
        pContents->m_pPanel->BLoadLayout("file://{resources}/layout/tooltips/tooltip_title_text.xml", false, false);
        panorama::IUIPanel* pTitle = pContents->m_pPanel->FindChildInLayoutFile("TitleLabel");
        m_pTitleLabel = pTitle ? static_cast<panorama::CLabel*>(pTitle->ClientPtr()) : nullptr;
        panorama::IUIPanel* pText = pContents->m_pPanel->FindChildInLayoutFile("TextLabel");
        m_pTextLabel = pText ? static_cast<panorama::CLabel*>(pText->ClientPtr()) : nullptr;
    }

    panorama::CLabel* m_pTitleLabel; // +0x40 src: child id "TitleLabel"
    panorama::CLabel* m_pTextLabel;  // +0x48 src: child id "TextLabel"
};
static_assert(sizeof(CUI_Tooltip_TitleText) == 0x50, "CUI_Tooltip_TitleText size");

// p9: event symbols the two manager constructors register for (registration order; names from the event-type
// initialisers).
extern panorama::CPanoramaSymbol g_Event_UIShowTextTooltip; // src: client.dll:0x10c9c84 event "UIShowTextTooltip"
extern panorama::CPanoramaSymbol g_Event_UIShowTextTooltipStyled; // src: client.dll:0x10c9c88 event "UIShowTextTooltipStyled"
extern panorama::CPanoramaSymbol g_Event_UIHideTextTooltip; // src: client.dll:0x10c9cc4 event "UIHideTextTooltip"
extern panorama::CPanoramaSymbol g_Event_UIShowTitleTextTooltip; // src: client.dll:0x10c9cc8 event "UIShowTitleTextTooltip"
extern panorama::CPanoramaSymbol g_Event_UIShowTitleTextTooltipStyled; // src: client.dll:0x10c9ccc event "UIShowTitleTextTooltipStyled"
extern panorama::CPanoramaSymbol g_Event_UIHideTitleTextTooltip; // src: client.dll:0x10c9cd0 event "UIHideTitleTextTooltip"
extern panorama::CPanoramaSymbol g_Event_UIShowTitleImageTextTooltip; // src: client.dll:0x10c9c8c event "UIShowTitleImageTextTooltip"
extern panorama::CPanoramaSymbol g_Event_UIShowTitleImageTextTooltipStyled; // src: client.dll:0x10c9c90 event "UIShowTitleImageTextTooltipStyled"
extern panorama::CPanoramaSymbol g_Event_UIHideTitleImageTextTooltip; // src: client.dll:0x10c9c94 event "UIHideTitleImageTextTooltip"
extern panorama::CPanoramaSymbol g_Event_UIShowCustomLayoutParametersTooltip; // src: client.dll:0x10c9ca8 event "UIShowCustomLayoutParametersTooltip"
extern panorama::CPanoramaSymbol g_Event_UIShowCustomLayoutTooltip; // src: client.dll:0x10c9c98 event "UIShowCustomLayoutTooltip"
extern panorama::CPanoramaSymbol g_Event_UIHideCustomLayoutTooltip; // src: client.dll:0x10c9cac event "UIHideCustomLayoutTooltip"
extern panorama::CPanoramaSymbol g_Event_UIShowTooltipAtPos; // src: client.dll:0x10c9c9c event "UIShowTooltipAtPos"
extern panorama::CPanoramaSymbol g_Event_DACShowTalentInfoTooltip; // src: client.dll:0x10a9568 event "DACShowTalentInfoTooltip"
extern panorama::CPanoramaSymbol g_Event_DACHideTalentInfoTooltip; // src: client.dll:0x10a956c event "DACHideTalentInfoTooltip"
extern panorama::CPanoramaSymbol g_Event_DACShowSynergyTooltip; // src: client.dll:0x10a9570 event "DACShowSynergyTooltip"
extern panorama::CPanoramaSymbol g_Event_DACHideSynergyTooltip; // src: client.dll:0x10a9574 event "DACHideSynergyTooltip"
extern panorama::CPanoramaSymbol g_Event_DACShowUnderlordAbilityTooltip; // src: client.dll:0x10a95ac event "DACShowUnderlordAbilityTooltip"
extern panorama::CPanoramaSymbol g_Event_DACHideUnderlordAbilityTooltip; // src: client.dll:0x10a95b0 event "DACHideUnderlordAbilityTooltip"
extern panorama::CPanoramaSymbol g_Event_DACShowMeterDetailsTooltip; // src: client.dll:0x10a95b4 event "DACShowMeterDetailsTooltip"
extern panorama::CPanoramaSymbol g_Event_DACHideMeterDetailsTooltip; // src: client.dll:0x10a95b8 event "DACHideMeterDetailsTooltip"
extern panorama::CPanoramaSymbol g_Event_DACShowItemTooltip; // src: client.dll:0x10a95dc event "DACShowItemTooltip"
extern panorama::CPanoramaSymbol g_Event_DACShowPrestigeItemTooltip; // src: client.dll:0x10a95bc event "DACShowPrestigeItemTooltip"
extern panorama::CPanoramaSymbol g_Event_DACHideItemTooltip; // src: client.dll:0x10a95e0 event "DACHideItemTooltip"
extern panorama::CPanoramaSymbol g_Event_DACShowPlayerTooltip; // src: client.dll:0x10a9578 event "DACShowPlayerTooltip"
extern panorama::CPanoramaSymbol g_Event_DACHidePlayerTooltip; // src: client.dll:0x10a957c event "DACHidePlayerTooltip"
extern panorama::CPanoramaSymbol g_Event_DACShowXPTooltip; // src: client.dll:0x10a9580 event "DACShowXPTooltip"
extern panorama::CPanoramaSymbol g_Event_DACHideXPTooltip; // src: client.dll:0x10a9584 event "DACHideXPTooltip"
extern panorama::CPanoramaSymbol g_Event_DACShowHeroTooltip; // src: client.dll:0x10a95c0 event "DACShowHeroTooltip"
extern panorama::CPanoramaSymbol g_Event_DACHideHeroTooltip; // src: client.dll:0x10a95c4 event "DACHideHeroTooltip"

// src: RTTI .?AVCUI_TooltipManager@@ (vtable client.dll:0xebaad8)
class CUI_TooltipManager : public panorama::CPanel2D {
public:
    CUI_TooltipManager(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x946610 (factory 0x946580)
    virtual ~CUI_TooltipManager() {}

    // src: client.dll:0x946970; guess: name. False when this manager's window is not the one that owns the target panel.
    bool BCanShowTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget);

    // Handlers registered by the constructor client.dll:0x946610 (event names from the symbol initialisers).
    bool OnShowTextTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, const char* pchText); // src: client.dll:0x946db0 event "UIShowTextTooltip" (leaf: clears the class argument and jumps to the styled handler)
    bool OnShowTextTooltipStyled(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, const char* pchText, const char* pchClass); // src: client.dll:0x946b80 event "UIShowTextTooltipStyled"
    bool OnShowTitleTextTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, const char* pchTitle, const char* pchText); // src: client.dll:0x947080 event "UIShowTitleTextTooltip"
    bool OnShowTitleTextTooltipStyled(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, const char* pchTitle, const char* pchText, const char* pchClass); // src: client.dll:0x946e10 event "UIShowTitleTextTooltipStyled"
    bool OnHideCustomLayoutTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, const char* pchTooltipID); // src: client.dll:0x947600 event "UIHideCustomLayoutTooltip"
    // p9: the five show handlers the constructor registers besides the ones above (guess: names from the events,
    // parameter names; the unstyled / parameterless forms pass a null last argument to the following one).
    bool OnShowTitleImageTextTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, const char* pchTitle, const char* pchImage, const char* pchText); // src: client.dll:0x9473f0 event "UIShowTitleImageTextTooltip"
    bool OnShowTitleImageTextTooltipStyled(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, const char* pchTitle, const char* pchImage, const char* pchText, const char* pchClass); // src: client.dll:0x9470f0 event "UIShowTitleImageTextTooltipStyled"
    bool OnShowCustomLayoutParametersTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, const char* pchTooltipID, const char* pchLayoutFile, const char* pchParameters); // src: client.dll:0x947490 event "UIShowCustomLayoutParametersTooltip"
    bool OnShowCustomLayoutTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, const char* pchTooltipID, const char* pchLayoutFile); // src: client.dll:0x947470 event "UIShowCustomLayoutTooltip"
    bool OnShowTooltipAtPos(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, float flX, float flY, panorama::IUIEvent* pShowEvent); // src: client.dll:0x947650 event "UIShowTooltipAtPos" (stores the position, dispatches a copy of the event)
    bool OnHideTextTooltip();           // src: client.dll:0x946dc0
    bool OnHideTitleTextTooltip();      // src: client.dll:0x9470a0
    bool OnHideTitleImageTextTooltip(); // src: client.dll:0x947420

    // Common tail of every show handler: position attributes, owner, visibility. Out of line at client.dll:0x946a80
    // (called by the custom-layout handler client.dll:0x947490, which returns its result) and expanded in the others.
    bool ShowTooltip(const char* pchTooltipID, const panorama::CPanelPtr<panorama::IUIPanel>& hTarget) {
        panorama::IUIPanel* pPanel = m_pPanel->FindChild(pchTooltipID);
        panorama::CTooltip* pTooltip = pPanel ? static_cast<panorama::CTooltip*>(pPanel->ClientPtr()) : nullptr;
        if (pTooltip) {
            if (m_bHasTargetPosition) {
                pTooltip->m_pPanel->SetAttribute("has-tooltip-target-position", 1);
                pTooltip->m_pPanel->SetAttribute("tooltip-target-x", m_flTargetX);
                pTooltip->m_pPanel->SetAttribute("tooltip-target-y", m_flTargetY);
            } else {
                pTooltip->m_pPanel->SetAttribute("has-tooltip-target-position", 0);
            }
            pTooltip->SetOwnerPanel(hTarget.m_Handle);
            pTooltip->CalculatePosition();
            pTooltip->SetVisible(true);
            if (sticky_tooltips.GetInt())
                pTooltip->m_pPanel->SetHitTestChildren(true);
        }
        return true;
    }

    // Common body of every hide handler (inline at each of them).
    bool HideTooltip(const char* pchTooltipID) {
        if (!sticky_tooltips.GetInt()) {
            panorama::IUIPanel* pPanel = m_pPanel->FindChild(pchTooltipID);
            if (pPanel) {
                panorama::CTooltip* pTooltip = static_cast<panorama::CTooltip*>(pPanel->ClientPtr());
                if (pTooltip)
                    pTooltip->SetVisible(false);
            }
        }
        return true;
    }

    bool m_bHasTargetPosition; // +0x20 guess: name (selects the "has-tooltip-target-position" attribute value)
    float m_flTargetX;         // +0x24 src: attribute "tooltip-target-x"
    float m_flTargetY;         // +0x28 src: attribute "tooltip-target-y"
};
static_assert(offsetof(CUI_TooltipManager, m_bHasTargetPosition) == 0x20, "CUI_TooltipManager::m_bHasTargetPosition");
static_assert(offsetof(CUI_TooltipManager, m_flTargetY) == 0x28, "CUI_TooltipManager::m_flTargetY");
static_assert(sizeof(CUI_TooltipManager) == 0x30, "CUI_TooltipManager size");

class CDAC_UI_Tooltip_MeterDetails; // src: RTTI .?AVCDAC_UI_Tooltip_MeterDetails@@ (vtable client.dll:0xd4e998, 0x90 bytes)

// src: RTTI .?AVCDAC_UI_TooltipManager@@ (vtable client.dll:0xd500b8)
class CDAC_UI_TooltipManager : public CUI_TooltipManager {
public:
    CDAC_UI_TooltipManager(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0x21f950 (factory 0x21f8c0)

    // guess: name. Finds the child "DACMeterDetailsTooltip" or creates it; last call of the constructor, also used by
    // the meter-details show handler.
    CDAC_UI_Tooltip_MeterDetails* GetMeterDetailsTooltip(); // src: client.dll:0x225060

    // p9: show handlers registered by the constructor that were not declared yet (guess: names from the events).
    bool OnShowDACTalentInfoTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget); // src: client.dll:0x21ff60 event "DACShowTalentInfoTooltip"
    bool OnShowDACMeterDetailsTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, int nEntIndex, int nDamage); // src: client.dll:0x2204d0 event "DACShowMeterDetailsTooltip" (arguments "entindex, damage")
    bool OnShowDACXPTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget); // src: client.dll:0x220b30 event "DACShowXPTooltip"

    // Show handlers registered by the constructor client.dll:0x21f950 (the tooltip classes are in client_ui_dac_tooltips.h).
    bool OnShowDACSynergyTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, int nKeyword, class PlayerSlot_t nPlayerSlot, bool bShowUnits); // src: client.dll:0x21fda0 (help "Show a synergy tooltip.")
    bool OnShowDACPlayerTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, class PlayerSlot_t nPlayerSlot);                   // src: client.dll:0x220880 (help "Show info about a player.")
    bool OnShowDACUnderlordAbilityTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, const char* pchAbility, class PlayerSlot_t nPlayerSlot); // src: client.dll:0x2202a0 (help "Show an underlord ability tooltip.")
    bool OnShowDACItemTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, int nItemDef);                         // src: client.dll:0x220820 (help "Show an item tooltip."; leaf: passes -1 and jumps to the handler below)
    bool OnShowDACItemTooltipForEntity(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, int nItemDef, int nEntIndex); // src: client.dll:0x220650 (help "Show an item tooltip."); guess: name suffix
    bool OnShowDACHeroTooltip(const panorama::CPanelPtr<panorama::IUIPanel>& hTarget, int nUnitID);                           // src: client.dll:0x220db0 (help "Show a hero tooltip.")
    bool OnHideDACTalentInfoTooltip();       // src: client.dll:0x220200
    bool OnHideDACSynergyTooltip();          // src: client.dll:0x220250
    bool OnHideDACUnderlordAbilityTooltip(); // src: client.dll:0x220480
    bool OnHideDACMeterDetailsTooltip();     // src: client.dll:0x220600
    bool OnHideDACItemTooltip();             // src: client.dll:0x220830
    bool OnHideDACPlayerTooltip();           // src: client.dll:0x220ae0
    bool OnHideDACXPTooltip();               // src: client.dll:0x220d60
    bool OnHideDACHeroTooltip();             // src: client.dll:0x220f80
};
static_assert(sizeof(CDAC_UI_TooltipManager) == 0x30, "CDAC_UI_TooltipManager size");
