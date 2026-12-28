#pragma once
// src: RTTI .?AVCDAC_UI_Popup_Heropedia_Synergy@@ (vtable client.dll:0xd3c038), 0x70 bytes; the constructor is expanded in 0x1c3710
#include "client_ui_popup.h"

class CDAC_UI_Popup_Heropedia_Synergy : public CUI_Popup {
public:
    bool OnKeyDown(const panorama::KeyData_t& code) override; // slot 8, src: client.dll:0x1c0df0
    void SelectSynergy(int32_t nSynergyID); // src: client.dll:0x1bffa0; guess: name (shows "#DAC_Synergy_%s")
    bool OnSetPrevious();                   // src: client.dll:0x1c0db0 event "HeropediaSynergyPopupSetPrevious"
    bool OnSetNext();                       // src: client.dll:0x1c0dd0 event "HeropediaSynergyPopupSetNext"
    bool OnShowHeroPopup(int nHeroID);      // src: client.dll:0x1c0e40 event "DACShowHeroPopup"

    int32_t m_nSynergyID;                    // +0x58 guess: name
    int32_t m_nPreviousSynergyID;            // +0x5c guess: name (read by 0x1c0db0)
    int32_t m_nNextSynergyID;                // +0x60 guess: name (read by 0x1c0dd0)
    panorama::CPanel2D* m_pSynergyContainer; // +0x68 child "SynergyContainer"
};
static_assert(sizeof(CDAC_UI_Popup_Heropedia_Synergy) == 0x70, "CDAC_UI_Popup_Heropedia_Synergy size");
