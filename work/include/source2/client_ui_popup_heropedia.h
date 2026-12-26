#pragma once
// CDAC_UI_Popup_Heropedia (client.dll): the in-game heropedia popup with its six sub-pages.
// src: RTTI .?AVCDAC_UI_Popup_Heropedia@@ (vtable client.dll:0xd3c2c8; bases CUI_Popup, CPanel2D), constructor
//      client.dll:0x1beda0 (child ids "HeroPanel", "ItemPanel", "SynergyPanel", "CreepsPanel", "ToggleOwnedHeroes",
//      "ToggleOwnedItems", "HowToPlayPanel", "SeasonPanel"; nine handler registrations), destructor 0x1bf1e0.
// p4 2026-11-28: was a stand-in (filler base CDAC_UI_PopupHeropediaBase, private input-manager struct); now the real
// CUI_Popup subclass with members named from the constructor.
#include <stddef.h>
#include <stdint.h>

#include "client_dac_input.h"
#include "client_db_page_heropedia_heroes.h"
#include "client_ui_popup.h"
#include "panorama/button.h"

class CDAC_DB_Page_Heropedia_Synergies : public CDAC_DB_Page {
public:
    void EnsurePopulated(); // src: client.dll:0x0c6930; guess: method name

    bool m_bPopulated;                  // +0x28 guess: name
    panorama::CPanel2D* m_pSynergyList; // +0x30 guess: name (gets one "SynergySnippet" panel for each synergy)
};
static_assert(offsetof(CDAC_DB_Page_Heropedia_Synergies, m_pSynergyList) == 0x30, "CDAC_DB_Page_Heropedia_Synergies::m_pSynergyList");

class CDAC_DB_Page_Heropedia_Creeps : public CDAC_DB_Page {
public:
    void EnsurePopulated(); // src: client.dll:0x0b69d0; guess: method name

    bool m_bPopulated; // +0x28 guess: name
};
static_assert(offsetof(CDAC_DB_Page_Heropedia_Creeps, m_bPopulated) == 0x28, "CDAC_DB_Page_Heropedia_Creeps::m_bPopulated");

class CDAC_UI_Popup_Heropedia : public CUI_Popup {
public:
    CDAC_UI_Popup_Heropedia(panorama::CPanel2D* pParent, const char* pchPanelID, panorama::CPanel2D* pInvokingPanel); // src: client.dll:0x1beda0
    virtual ~CDAC_UI_Popup_Heropedia() override; // src: client.dll:0x1bf1e0

    // Handlers registered by the constructor (event symbol address in brackets). guess: names from the class each
    // one switches on "HeropediaPopupSwitch".
    void ShowHeroes();         // src: client.dll:0x1bf240, called by the constructor; guess: name
    bool OnSwitchHowToPlay();  // src: client.dll:0x1bf3f0 [0x10a911c] "SwitchHowToPlay"
    bool OnSwitchHeroes();     // src: client.dll:0x1bf430 [0x10a9120] "SwitchHeroes"
    bool OnSwitchItems();      // src: client.dll:0x1bf4e0 [0x10a9124] "SwitchItems"
    bool OnSwitchSynergies();  // src: client.dll:0x1bf580 [0x10a9128] "SwitchSynergies"
    bool OnSwitchCreeps();     // src: client.dll:0x1bf5c0 [0x10a912c] "SwitchCreeps"
    bool OnSwitchSeason();     // src: client.dll:0x1bf600 [0x10a9130] "SwitchSeason"
    bool OnToggleOwnedHeroes(); // src: client.dll:0x1bf920 event "OnHeropediaToggleOwnedHeroes"
    bool OnToggleOwnedItems(); // src: client.dll:0x1bfa00 event "OnHeropediaToggleOwnedItems"

    CDAC_DB_Page_Heropedia_HowToPlay* m_pHowToPlayPanel; // +0x58 child "HowToPlayPanel"
    CDAC_DB_Page_Heropedia_Heroes* m_pHeroPanel;         // +0x60 child "HeroPanel"
    CDAC_DB_Page_Heropedia_Items* m_pItemPanel;          // +0x68 child "ItemPanel"
    CDAC_DB_Page_Heropedia_Synergies* m_pSynergyPanel;   // +0x70 child "SynergyPanel"
    CDAC_DB_Page_Heropedia_Creeps* m_pCreepsPanel;       // +0x78 child "CreepsPanel"
    CDAC_DB_Page_Heropedia_Season* m_pSeasonPanel;       // +0x80 child "SeasonPanel"
    panorama::CPanel2D* m_pUnderlordPanel;               // +0x88 guess: name; not set by the constructor
    panorama::CToggleButton* m_pToggleOwnedHeroes;       // +0x90 child "ToggleOwnedHeroes" (layout tag <ToggleButton>, g5)
    panorama::CToggleButton* m_pToggleOwnedItems;        // +0x98 child "ToggleOwnedItems" (layout tag <ToggleButton>, g5)
};
static_assert(offsetof(CDAC_UI_Popup_Heropedia, m_pHowToPlayPanel) == 0x58, "CDAC_UI_Popup_Heropedia::m_pHowToPlayPanel");
static_assert(offsetof(CDAC_UI_Popup_Heropedia, m_pToggleOwnedItems) == 0x98, "CDAC_UI_Popup_Heropedia::m_pToggleOwnedItems");
static_assert(sizeof(CDAC_UI_Popup_Heropedia) == 0xa0, "CDAC_UI_Popup_Heropedia size");
