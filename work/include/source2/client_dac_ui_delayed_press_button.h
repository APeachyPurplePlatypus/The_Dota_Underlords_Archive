#pragma once
// src: RTTI (.?AVCDAC_UI_DelayedPressButton@@, .?AVCPanel2D@panorama@@ in client.dll:0x11e460)
//      imp:tier0.dll!V_atof
//      str "onheld" @ 0xd24aa8, "onreleased" @ 0xd24a78, "ontapped" @ 0xd24a88, "minholdduration" @ 0xd24ae8
// Canonical Source 2 CDAC_UI_DelayedPressButton header (reads panorama_panel2d.h read-only).

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "panorama_panel2d.h"

extern "C" __declspec(dllimport) double V_atof(const char* pszStr);

struct CDelayedBtnString {
    const char* m_pString; // +0x00

    void Set(const char* pszVal); // src: client.dll:0xbf6550
};
static_assert(sizeof(CDelayedBtnString) == 0x08, "CDelayedBtnString size");

class CDacDelayedBtnPanelBase : public panorama::CPanel2D {
public:
    bool BSetPropertyBase(panorama::CPanoramaSymbol symName, const char* pszValue); // src: client.dll:0xaf6260
};

class CDAC_UI_DelayedPressButton : public CDacDelayedBtnPanelBase {
public:
    CDelayedBtnString m_sOnHeld;     // +0x20
    CDelayedBtnString m_sOnReleased; // +0x28
    CDelayedBtnString m_sOnTapped;   // +0x30
    float m_flMinHoldDuration;       // +0x38
    bool m_bPressed;                 // +0x3c guess: name (set by the button down, cleared by the button up)
    bool m_bWaitingForHold;          // +0x3d guess: name (true until the event DACTapTimerFinished arrives)

    bool OnMouseButtonDown(const panorama::MouseData_t& code) override; // src: client.dll:0x11e780 (slot 14)
    bool OnMouseButtonUp(const panorama::MouseData_t& code) override;   // src: client.dll:0x11e6c0 (slot 15)
    // Handlers registered by the factory client.dll:0x11dcf0
    bool OnTapTimerFinished(); // src: client.dll:0x11e7f0 event "DACTapTimerFinished"
    bool OnDACMouseOver();     // src: client.dll:0x11e880 event "DACOnMouseOver"
    bool OnDACMouseOut();      // src: client.dll:0x11e910 event "DACOnMouseOut"

    bool BSetProperty(panorama::CPanoramaSymbol symName, const char* pszValue); // src: client.dll:0x11e460
};
static_assert(offsetof(CDAC_UI_DelayedPressButton, m_sOnHeld) == 0x20, "CDAC_UI_DelayedPressButton::m_sOnHeld");
static_assert(offsetof(CDAC_UI_DelayedPressButton, m_sOnReleased) == 0x28, "CDAC_UI_DelayedPressButton::m_sOnReleased");
static_assert(offsetof(CDAC_UI_DelayedPressButton, m_sOnTapped) == 0x30, "CDAC_UI_DelayedPressButton::m_sOnTapped");
static_assert(offsetof(CDAC_UI_DelayedPressButton, m_flMinHoldDuration) == 0x38, "CDAC_UI_DelayedPressButton::m_flMinHoldDuration");
static_assert(sizeof(CDAC_UI_DelayedPressButton) == 0x40, "CDAC_UI_DelayedPressButton size");
