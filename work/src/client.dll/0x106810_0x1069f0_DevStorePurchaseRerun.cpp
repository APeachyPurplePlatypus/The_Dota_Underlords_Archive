// src: str "purchase_test_dev_store_rerun" / "Causes the queued/failed purchases to be reprocessed"
//      (ConCommand registered at client.dll:0x00a710, callback 0x106d10 calls 0x1069f0 then tail-calls 0x106810).
#include <stdint.h>

#include "source2/tier1/utlstring.h"
#include "source2/tier1/utlvector.h"

// src: guess - 16-byte queued dev store purchase record (client.dll:0x11452f8, 0x1145398)
struct DevStoreQueuedPurchase_t {
    uint32_t m_unItemDef;  // +0x00
    uint32_t m_unQuantity; // +0x04
    CUtlString m_sTxnID;   // +0x08
};
static_assert(sizeof(DevStoreQueuedPurchase_t) == 0x10, "DevStoreQueuedPurchase_t size");

extern CUtlVector<DevStoreQueuedPurchase_t> g_vecQueuedDevStorePurchases; // src: client.dll:0x11452f8
extern CUtlVector<DevStoreQueuedPurchase_t> g_vecFailedDevStorePurchases; // src: client.dll:0x1145398

extern void ProcessQueuedDevStorePurchase(const DevStoreQueuedPurchase_t& entry); // src: client.dll:0x1066b0
extern void ProcessFailedDevStorePurchase(const DevStoreQueuedPurchase_t& entry); // src: client.dll:0x106280

// src: guess - copies and drains g_vecQueuedDevStorePurchases, reprocessing each entry (client.dll:0x106810, 477 B)
void RerunQueuedDevStorePurchases() {
    CUtlVector<DevStoreQueuedPurchase_t> vecCopy(g_vecQueuedDevStorePurchases);
    g_vecQueuedDevStorePurchases.RemoveAll();
    for (const DevStoreQueuedPurchase_t& entry : vecCopy) {
        ProcessQueuedDevStorePurchase(entry);
    }
}

// src: guess - copies and drains g_vecFailedDevStorePurchases, reprocessing each entry (client.dll:0x1069f0, 477 B)
void RerunFailedDevStorePurchases() {
    CUtlVector<DevStoreQueuedPurchase_t> vecCopy(g_vecFailedDevStorePurchases);
    g_vecFailedDevStorePurchases.RemoveAll();
    for (const DevStoreQueuedPurchase_t& entry : vecCopy) {
        ProcessFailedDevStorePurchase(entry);
    }
}
