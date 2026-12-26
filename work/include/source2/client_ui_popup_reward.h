#pragma once
// src: RTTI (.?AVCDAC_UI_Popup_Reward@@ in client.dll:0x1ce460)
// Canonical Source 2 CDAC_UI_Popup_Reward header.

#include <stddef.h>
#include <stdint.h>

class CDAC_UI_Popup_Reward;

class CDAC_UI_PopupBase {
public:
    virtual ~CDAC_UI_PopupBase(); // src: client.dll:0x93f330

    uint8_t m_Opaque08[0x58]; // +0x08..+0x60 // RULE-EXCEPTION: filler-member, opaque Panorama popup panel base layout
};
static_assert(sizeof(CDAC_UI_PopupBase) == 0x60, "CDAC_UI_PopupBase size");

extern CDAC_UI_Popup_Reward* g_pActivePopupReward; // src: client.dll:0x1131f38

class CDAC_UI_Popup_Reward : public CDAC_UI_PopupBase {
public:
    virtual ~CDAC_UI_Popup_Reward() override; // src: client.dll:0x1ce460
    void PlayMusicStinger();                  // src: client.dll:0x1ce6e0 (slot 79) guess: name
    virtual void OnPopupClosed();             // src: guess - vtable slot 80, dispatches DACRewardPopupClosed async event (client.dll:0x1ce650)
};
static_assert(sizeof(CDAC_UI_Popup_Reward) == 0x60, "CDAC_UI_Popup_Reward size");
