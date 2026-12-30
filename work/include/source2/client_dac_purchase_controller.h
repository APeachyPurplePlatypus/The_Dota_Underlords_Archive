#pragma once

#include "econ_item_definition_index.h"
#include "steam_callback.h"
#include "tier0_threadtools.h"
#include "tier1/utllinkedlist.h"
#include "tier1/utlmap.h"
#include "tier1/utlstring.h"
#include "tier1/utlvector.h"

// src: RTTI at client.dll:0xd1a260, Steamworks callback 152, client.dll:0x102480
struct MicroTxnAuthorizationResponse_t {
    enum { k_iCallback = 152 };
    uint32_t m_unAppID;
    uint64_t m_ulOrderID;
    uint8_t m_bAuthorized;
};
static_assert(sizeof(MicroTxnAuthorizationResponse_t) == 0x18, "Steam authorization response");

// src: RTTI, client.dll:0xd1d910. Slots 1 and 2 from the IAP log strings.
class IInAppPurchaseHandler {
public:
    virtual void UpdateIAPPrice(const char* product, const char* price, const char* basePrice) = 0;
    virtual void UpdateIAPPurchaseStatus(const char* product, const char* receipt, int status, bool restored) = 0;
    virtual void UpdateIAPConsumedStatus(const char* receipt, int status) = 0;
};

// src: RTTI, client.dll:0xd1d910. Member names inferred from the IAP handlers.
class CDACPurchaseController : public IInAppPurchaseHandler {
public:
    CDACPurchaseController();
    ~CDACPurchaseController(); // client.dll:0x100aa0

    void UpdateIAPPrice(const char* product, const char* price, const char* basePrice) override;
    void UpdateIAPPurchaseStatus(const char* product, const char* receipt, int status, bool restored) override;
    void UpdateIAPConsumedStatus(const char* receipt, int status) override;
    // src: guess - client.dll:0x102480 records authorization by order ID.
    void OnMicroTxnAuthorizationResponse(MicroTxnAuthorizationResponse_t* response);

    // src: str, container instantiations at client.dll:0x127560 and in tier1_rbtree_instantiations.cpp
    struct MobilePrice_t {
        CUtlString m_strPrice;
        CUtlString m_strBasePrice;
    };
    struct AuthResponse_t {
        uint64_t m_ulOrderID;
        int m_nAuthorized;
    };
    struct MobilePurchase {
        item_definition_index_t m_Item;
        CUtlString m_Receipt;
    };
    CCallback<CDACPurchaseController, MicroTxnAuthorizationResponse_t> m_CallbackAuthorization;
    bool m_bPurchaseActive;
    bool m_bEnabled;
    bool m_bHasReceipt;
    bool m_bTestPurchase;
    int m_nNextPurchaseID;
    CUtlLinkedList<AuthResponse_t> m_AuthResponses;
    CUtlString m_Receipt;
    uint64_t m_nPurchaseTime;
    CThreadMutex m_PurchaseMutex;
    CThreadMutex m_ConsumptionMutex;
    CThreadMutex m_PriceMutex;
    CUtlMap<item_definition_index_t, MobilePrice_t, int, CDefLess<item_definition_index_t>> m_MobilePrices;
    CUtlVector<MobilePurchase> m_Purchases;
    CUtlVector<MobilePurchase> m_PendingPurchases;
    CUtlVector<item_definition_index_t> m_ConsumedItems;
};
static_assert(offsetof(CDACPurchaseController, m_CallbackAuthorization) == 8, "callback");
static_assert(offsetof(CDACPurchaseController, m_bTestPurchase) == 0x2b, "test flag");
static_assert(offsetof(CDACPurchaseController, m_AuthResponses) == 0x30, "authorization list");
static_assert(offsetof(CDACPurchaseController, m_PurchaseMutex) == 0x68, "purchase lock");
static_assert(offsetof(CDACPurchaseController, m_ConsumptionMutex) == 0xa0, "consumption lock");
static_assert(offsetof(CDACPurchaseController, m_PriceMutex) == 0xd8, "price lock");
static_assert(offsetof(CDACPurchaseController, m_MobilePrices) == 0x110, "prices");
static_assert(offsetof(CDACPurchaseController, m_Purchases) == 0x140, "purchases");
static_assert(sizeof(CDACPurchaseController) == 0x188, "purchase controller");

CDACPurchaseController& DACPurchaseController();
