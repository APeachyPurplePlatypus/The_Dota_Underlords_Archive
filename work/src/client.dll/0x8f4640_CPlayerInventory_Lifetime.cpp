// src: RTTI .?AVCPlayerInventory@@ (client.dll vtable 0xeaaf08); public Source SDK 2013 econ_item_inventory.cpp
//   constructor 0x8f4640 (293 B), destructor 0x8f47b0 (261 B), ResetOwner 0x8f48c0 (135 B; slot 12)
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/dac_inventory.h"
#include "../../include/source2/gc_client_system.h"

extern CGCClientSystem* g_pGCClientSystem; // src: client.dll:0x118fd00

// client.dll:0x8f4640 (293 B)
CPlayerInventory::CPlayerInventory() : m_OwnerID(0, 0) {
    m_bSubscribed = false;
    m_bGotItemsFromGC = false;
    m_aInventoryItems.PurgeAndDeleteElements();
    m_pSOCache = nullptr;
    m_bHasLoanerItems = false;
}

// client.dll:0x8f47b0 (261 B)
CPlayerInventory::~CPlayerInventory() {
    CPlayerInventory::ResetOwner();
}

// client.dll:0x8f48c0 (135 B)
void CPlayerInventory::ResetOwner() {
    if (g_pGCClientSystem && m_bSubscribed) {
        g_pGCClientSystem->m_GCClient.RemoveListener(this);
    }
    m_bSubscribed = false;
    m_pSOCache = nullptr;
    m_mapSOCData.RemoveAll();
}
