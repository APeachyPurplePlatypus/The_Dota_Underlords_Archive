#pragma once
// src: RTTI .?AVCDAC_UI_Popup_BattlepassPurchase@@, constructor client.dll:0x1b1060. guess: member names (from the two handlers)
#include <stddef.h>
#include <stdint.h>

#include "client_ui_popup.h"

class CDAC_UI_Popup_BattlepassPurchase : public CUI_Popup {
public:
    bool OnPurchaseConfirm();                 // src: client.dll:0x1b22c0 event "DACOnPurchaseConfirm"
    bool OnCreditsUpdated(uint32_t nCredits); // src: client.dll:0x1b26e0 event "DACCreditsUpdated"
    bool OnToggleDebugPurchaseButtons();      // src: client.dll:0x1b26c0 event "DACToggleDebugPurchaseButtons"
    void ClosePopup(bool bImmediate);         // of the base CUI_Popup, src: client.dll:0x93f5d0
    void PurchaseWithCredits();               // src: client.dll:0x1b27b0; guess: name (removes "Purchasing" and sends the purchase)

    void* m_pUnk58;                // +0x58 not read yet
    uint32_t m_nItemDefIndex;      // +0x60 given to the store purchase
    int32_t m_nUnk64;              // +0x64 not read yet
    int32_t m_nUnk68;              // +0x68 not read yet
    int32_t m_nPrice;              // +0x6c in credits
    bool m_bWaitingForCredits;     // +0x70 the missing credits are being bought first
    bool m_bWaitingForPurchase;    // +0x71 falling credits mean that the purchase is done
    float m_flLastConfirmTime;     // +0x74
    int32_t m_nCredits;            // +0x78 credits of the local player
};
static_assert(offsetof(CDAC_UI_Popup_BattlepassPurchase, m_nPrice) == 0x6c, "CDAC_UI_Popup_BattlepassPurchase::m_nPrice");
static_assert(offsetof(CDAC_UI_Popup_BattlepassPurchase, m_flLastConfirmTime) == 0x74, "CDAC_UI_Popup_BattlepassPurchase::m_flLastConfirmTime");
static_assert(offsetof(CDAC_UI_Popup_BattlepassPurchase, m_nCredits) == 0x78, "CDAC_UI_Popup_BattlepassPurchase::m_nCredits");
