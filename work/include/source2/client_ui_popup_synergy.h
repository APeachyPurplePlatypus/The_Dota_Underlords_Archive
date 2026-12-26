#pragma once
// src: RTTI .?AVCDAC_UI_Popup_Synergy@@ : .?AVCUI_Popup@@ (destructor client.dll:0x1d1fb0, handlers registered from 0x1d1e0b on)
#include <stddef.h>
#include <stdint.h>

#ifndef SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_NO_GLOBAL_DELETE
#endif
#include "client_ui_popup.h"
#include "panorama/panelptr.h"

class CDAC_UI_Popup_Synergy : public CUI_Popup {
public:
    ~CDAC_UI_Popup_Synergy() override; // src: client.dll:0x1d1fb0

    bool OnUpdate(); // src: client.dll:0x1d2020; guess: name (event type word client.dll:0x10a8f28)
    bool Close();    // src: client.dll:0x1d21a0; guess: name (handler of several events, 0x1d1e0b)

    panorama::CPanelPtr<panorama::CPanel2D> m_hTargetPanel; // +0x58 guess: name; the synergy icon the popup belongs to
    int32_t m_nKeyword;                                     // +0x60 the icon's keyword (compared with the two icon classes, 0x1d20f1)
    uint64_t m_aUnk68[5];                                   // +0x68 child panels ("SynergyExtraData" at +0x80)
    float m_flTargetX;                                      // +0x90 guess: name; where the icon was when the popup opened
    float m_flTargetY;                                      // +0x94 guess: name
};
static_assert(offsetof(CDAC_UI_Popup_Synergy, m_hTargetPanel) == 0x58, "CDAC_UI_Popup_Synergy::m_hTargetPanel");
static_assert(offsetof(CDAC_UI_Popup_Synergy, m_flTargetX) == 0x90, "CDAC_UI_Popup_Synergy::m_flTargetX");
static_assert(sizeof(CDAC_UI_Popup_Synergy) == 0x98, "CDAC_UI_Popup_Synergy size");
