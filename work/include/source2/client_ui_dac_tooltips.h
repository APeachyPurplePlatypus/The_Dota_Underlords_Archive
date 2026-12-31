#pragma once
// DAC tooltip panels created by CDAC_UI_TooltipManager (client.dll) and the manager's show handlers.
// src: RTTI .?AVCDAC_UI_Tooltip_Item@@ (vtable client.dll:0xd4e200), .?AVCDAC_UI_Tooltip_Hero@@ (0xd4f130),
//      .?AVCDAC_UI_Tooltip_UnderlordAbility@@ (0xd4ec20); each derives from CUI_Tooltip_Base. Sizes are the allocation
//      sizes in the show handlers (client.dll:0x220650 / 0x220db0 / 0x2202a0), constructors are inline there.
// Owner: p7 (2026-11-29).
#include <stddef.h>
#include <stdint.h>
#include "client_panorama_tooltip_hide_handlers.h"
#include "client_panorama_uievent_factories.h"
#include "tier1/utlstring.h"
#include "client_ui_tooltip_underlord_ability.h"

struct KeyValues3;
// src: guess - client.dll:0x16c8b0 sets dialog variables from item or ability values.
void SetTooltipVariables(panorama::CPanel2D* panel, KeyValues3* data, int prestige);

// src: RTTI .?AVCDAC_UI_Tooltip_Item@@, str "file://{resources}/layout/tooltips/tooltip_item.xml"
class CDAC_UI_Tooltip_Item : public CUI_Tooltip_Base {
public:
    CDAC_UI_Tooltip_Item(panorama::CPanel2D* pParent, const char* pchID) : CUI_Tooltip_Base(pParent, pchID) {
        m_pContents->m_pPanel->BLoadLayout("file://{resources}/layout/tooltips/tooltip_item.xml", false, false);
    }
    void SetItem(int itemID, int prestigeOverride); // src: guess - client.dll:0x21f1b0 uses Streetfight prestige for a negative override.
};
static_assert(sizeof(CDAC_UI_Tooltip_Item) == 0x40, "CDAC_UI_Tooltip_Item size");

// src: RTTI .?AVCDAC_UI_Tooltip_Hero@@, str "file://{resources}/layout/tooltips/tooltip_hero.xml"
class CDAC_UI_Tooltip_Hero : public CUI_Tooltip_Base {
public:
    CDAC_UI_Tooltip_Hero(panorama::CPanel2D* pParent, const char* pchID) : CUI_Tooltip_Base(pParent, pchID) {
        m_pContents->m_pPanel->BLoadLayout("file://{resources}/layout/tooltips/tooltip_hero.xml", false, false);
    }
    void SetHero(int nUnitID); // src: client.dll:0x21ef90; guess: name
};
static_assert(sizeof(CDAC_UI_Tooltip_Hero) == 0x40, "CDAC_UI_Tooltip_Hero size");

// src: RTTI .?AVCDAC_UI_Tooltip_Synergy@@ (vtable client.dll:0xd4eea8), allocation 0x68 in client.dll:0x21fe05,
//      str "file://{resources}/layout/tooltips/tooltip_synergy.xml"
class CDAC_UI_Tooltip_Synergy : public CUI_Tooltip_Base {
public:
    CDAC_UI_Tooltip_Synergy(panorama::CPanel2D* pParent, const char* pchID) : CUI_Tooltip_Base(pParent, pchID) { LoadTooltipLayout(); }
    void LoadTooltipLayout();                                        // src: client.dll:0x222bf0; guess: name (loads the layout and looks the five children up)
    void SetSynergy(int nKeyword, PlayerSlot_t nPlayerSlot, bool bShowUnits); // src: client.dll:0x222d00; guess: name and last argument name (argument types = RTTI CUIPanelEvent3<int,PlayerSlot_t,bool>)

    panorama::CPanel2D* m_pIcon;             // +0x40 src: child id "icon"
    panorama::CPanel2D* m_pLevelRow;         // +0x48 src: child id "LevelRow"
    panorama::CPanel2D* m_pLevelDescription; // +0x50 src: child id "LevelDescription"
    panorama::CPanel2D* m_pSynergyExtraData; // +0x58 src: child id "SynergyExtraData"
    panorama::CPanel2D* m_pHeroesContainer;  // +0x60 src: child id "HeroesContainer"
};
static_assert(sizeof(CDAC_UI_Tooltip_Synergy) == 0x68, "CDAC_UI_Tooltip_Synergy size");

// src: RTTI .?AVCDAC_UI_Tooltip_Player@@ (vtable client.dll:0xd4df78), allocation 0x60 in client.dll:0x220880,
//      str "file://{resources}/layout/tooltips/tooltip_player.xml"
class CDAC_UI_Tooltip_Player : public CUI_Tooltip_Base {
public:
    CDAC_UI_Tooltip_Player(panorama::CPanel2D* pParent, const char* pchID) : CUI_Tooltip_Base(pParent, pchID) {
        panorama::CPanel2D* pContents = m_pContents;
        pContents->m_pPanel->BLoadLayout("file://{resources}/layout/tooltips/tooltip_player.xml", false, false);
        panorama::IUIPanel* pRoster = pContents->m_pPanel->FindChildInLayoutFileRequired("RosterContainer");
        m_pRosterContainer = pRoster ? static_cast<panorama::CPanel2D*>(pRoster->ClientPtr()) : nullptr;
        panorama::IUIPanel* pSynergy = pContents->m_pPanel->FindChildInLayoutFileRequired("SynergyContainer");
        m_pSynergyContainer = pSynergy ? static_cast<panorama::CPanel2D*>(pSynergy->ClientPtr()) : nullptr;
        panorama::IUIPanel* pGlobal = pContents->m_pPanel->FindChildInLayoutFileRequired("GlobalContainer");
        m_pGlobalContainer = pGlobal ? static_cast<panorama::CPanel2D*>(pGlobal->ClientPtr()) : nullptr;
    }
    void SetPlayer(PlayerSlot_t nPlayerSlot); // src: client.dll:0x2221a0; guess: name

    panorama::CPanel2D* m_pRosterContainer;  // +0x40 src: child id "RosterContainer"
    panorama::CPanel2D* m_pSynergyContainer; // +0x48 src: child id "SynergyContainer"
    panorama::CPanel2D* m_pGlobalContainer;  // +0x50 src: child id "GlobalContainer"
    bool m_bBuilt = false;                   // +0x58 guess: name (constructed false)
};
static_assert(sizeof(CDAC_UI_Tooltip_Player) == 0x60, "CDAC_UI_Tooltip_Player size");
