// src: RTTI .?AVCDAC_UI_Popup_BattlepassPurchase@@ (handler registered by the constructor client.dll:0x1b1060); str "Purchasing"
#include "source2/client_ui_popup_battlepass_purchase.h"
#include "source2/client_entities.h"

// The store purchase calls as client_dac_ui_concommands.h declares them (that header brings its own panel stand-ins).
class CDACStorePurchaseManager;
extern CDACStorePurchaseManager* GetDACStorePurchaseManager();                                      // src: client.dll:0x1008c0
extern void StartDACStorePurchaseTest(CDACStorePurchaseManager* pMgr, uint32_t nDefIndex);          // src: client.dll:0x105450

const float k_flPurchaseRepeatDelay = 5.0f; // seconds; guess: name

// client.dll:0x1b22c0
bool CDAC_UI_Popup_BattlepassPurchase::OnPurchaseConfirm() {
    m_pPanel->AddClass("Purchasing");
    const float flCurTime = ReadClientCurTime();
    if (flCurTime - m_flLastConfirmTime < k_flPurchaseRepeatDelay)
        return false;

    m_flLastConfirmTime = flCurTime;
    if (m_nPrice > m_nCredits) {
        m_bWaitingForCredits = true;
        StartDACStorePurchaseTest(GetDACStorePurchaseManager(), m_nItemDefIndex);
        return true;
    }
    PurchaseWithCredits();
    return true;
}

// client.dll:0x1b26c0
bool CDAC_UI_Popup_BattlepassPurchase::OnToggleDebugPurchaseButtons() {
    m_pPanel->ToggleClass("DebugButtonsShow");
    return true;
}
