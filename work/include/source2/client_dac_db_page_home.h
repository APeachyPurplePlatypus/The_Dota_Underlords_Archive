#pragma once
// CDAC_DB_Page_Home (moved here from client_ui_panel_layouts.h and client_panorama_social_hud_handlers.h, which each
// declared a part of it).
#include <stddef.h>
#include <stdint.h>
#include "client_ui_page.h"
#include "dac_shareddefs.h" // UnderlordID_t

// src: RTTI .?AVCDAC_DB_Page_Home@@ (vtable client.dll:0xd15070), constructor 0xc9610, factory 0xc88b0 (0x40 bytes);
//      str "file://{resources}/layout/dac_db_page_home.xml"
class CDAC_DB_Page_Home : public CDAC_DB_Page {
public:
    CDAC_DB_Page_Home(panorama::CPanel2D* pParent, const char* pchPanelID); // src: client.dll:0xc9610

    bool OnEventUnderlordUpdated(uint32_t nEventID, UnderlordID_t nUnderlordID); // src: client.dll:0xcb490 event "DACEventUnderlordUpdated"
    void SetUnderlord(UnderlordID_t nUnderlordID); // src: client.dll:0xcb150; guess: name
    bool OnQuitAppConfirmed();                      // src: client.dll:0x0ca840 event "DACQuitAppConfirmed"
    bool OnToggleSocialPanel();                     // src: client.dll:0x0cafb0 event "DACToggleSocialPanel"
    bool OnShowSocialPartyPanel();                  // src: client.dll:0x0ca6a0
    bool OnShowSocialTab(const char* pszTabName);   // src: client.dll:0x0cb080

    uint64_t m_ulPartyID; // +0x28 guess: name and type (constructor copies the 64-bit global client.dll:0x1052a50)
    bool m_bFirstShow; // +0x30 guess: name (constructor true)
    bool m_bSocialShown; // +0x31 guess: name (constructor false)
    int32_t m_nBattlePassLevel; // +0x34 guess: name (constructor 0, then the result of a call)
    panorama::CPanel2D* m_pBanner; // +0x38 guess: name (constructor null)
};
static_assert(offsetof(CDAC_DB_Page_Home, m_pBanner) == 0x38, "CDAC_DB_Page_Home::m_pBanner");
static_assert(sizeof(CDAC_DB_Page_Home) == 0x40, "CDAC_DB_Page_Home size");
