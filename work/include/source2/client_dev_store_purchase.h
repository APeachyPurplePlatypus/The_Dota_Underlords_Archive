#pragma once
// The purchases of the test store that wait for their processing.
// src: str "purchase_test_dev_store", "purchase_test_dev_store_rerun" / "Causes the queued/failed purchases to be reprocessed"
//      (commands registered at client.dll:0x00a710). Users: client.dll:0x106810, 0x1069f0, 0x106bd0.
#include <stdint.h>

#include "tier1/utlstring.h"

// guess: type and member names. The 16-byte element of the lists client.dll:0x11452f8 and 0x1145398.
struct DevStoreQueuedPurchase_t {
    uint32_t m_unItemDef;
    uint32_t m_unQuantity;
    CUtlString m_sTxnID;
};
static_assert(sizeof(DevStoreQueuedPurchase_t) == 0x10, "DevStoreQueuedPurchase_t size");

extern void ProcessQueuedDevStorePurchase(const DevStoreQueuedPurchase_t& entry); // src: client.dll:0x1066b0; guess: name
extern void ProcessFailedDevStorePurchase(const DevStoreQueuedPurchase_t& entry); // src: client.dll:0x106280; guess: name
