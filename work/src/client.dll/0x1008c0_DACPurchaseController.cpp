// src: guess - client.dll:0x1008c0 returns the shared purchase controller.
#include "source2/client_dac_purchase_controller.h"
#include "source2/client_steam_controller.h"

CDACPurchaseController::CDACPurchaseController()
    : m_CallbackAuthorization(this, &CDACPurchaseController::OnMicroTxnAuthorizationResponse),
      m_bPurchaseActive(false), m_bEnabled(true), m_bHasReceipt(false), m_bTestPurchase(false),
      m_nPurchaseTime(0)
{
    m_nNextPurchaseID = 1;
    SteamController();
}

CDACPurchaseController& DACPurchaseController()
{
    static CDACPurchaseController controller;
    return controller;
}
