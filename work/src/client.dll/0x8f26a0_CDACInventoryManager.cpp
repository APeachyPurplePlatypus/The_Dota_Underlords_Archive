// src: RTTI (.?AVCDACInventoryManager@@ in client.dll; base .?AVIGameSystem@@ @ 0xd08e00;
//      str "CEconItem" @ 0xeb1360, str "Create(CEconItem)" @ 0xeb1458,
//      str "Update(CEconItem)" @ 0xeb1440, str "BuildCacheSubscribed(CEconItem)" @ 0xeb1470,
//      str "CEconGameAccountClient" @ 0xeb13e0, str "Create(CEconGameAccountClient)" @ 0xeb1390,
//      str "Update(CEconGameAccountClient)" @ 0xeb1370,
//      str "BuildCacheSubscribed(CEconGameAccountClient)" @ 0xeb13b0; imp:tier0.dll!g_pMemAlloc)
// Reconstructed Source 2 CDACInventoryManager methods (5 RVAs in client.dll):
//   GetInventoryForAccount (0x8f26a0, 172 B), PostInitLocalInventory (0x8f2750, 131 B),
//   RegisterSharedObjectClasses (0x8f27e0, 135 B), GetItemInLoadoutSlot (0x8f3760, 151 B),
//   ??_GCDACInventoryManager (0x6a7090, 209 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`; dtor 0x6a7090 on 14.29 /Ob3)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include "../../include/source2/dac_inventory.h"
#include "../../include/source2/server_econ_item_view.h"

extern CGCClientSystem* g_pGCClientSystem; // src: client.dll:0x118fd00
extern uint64_t g_LocalSteamID64;          // src: client.dll:0x10c9e2b

typedef void* (*SOFactoryFn_t)();
struct CSharedObjectRegistry {
    static void* CreateEconItemSO();              // src: client.dll:0x9250f0
    static void* CreateEconGameAccountClientSO(); // src: client.dll:0x925150
    static void RegisterSharedObjectType(
        int32_t nTypeID,
        SOFactoryFn_t pfnFactory,
        void* pReserved,
        const char* pszClassName,
        const char* pszBuildCacheProfile,
        const char* pszCreateProfile,
        const char* pszUpdateProfile);            // src: client.dll:0xa9acd0
};

// Force implicit ~CDACInventoryManager scalar deleting destructor emission (client.dll:0x6a7090, 209 B)
CDACInventoryManager::CDACInventoryManager() {}

// client.dll:0x8f26a0 (172 B)
CPlayerInventory* CDACInventoryManager::GetInventoryForAccount(uint32_t unAccountID, bool bCheckLocal) {
    if (bCheckLocal) {
        CPlayerInventory* pLocal = GetLocalInventory();
        if (pLocal) {
            if (pLocal->GetOwner().GetAccountID() == unAccountID) {
                return pLocal;
            }
        }
    }
    int32_t nCount = m_vecInventories.m_Size;
    for (int32_t i = 0; i < nCount; ++i) {
        CPlayerInventory* pInv = m_vecInventories.m_Memory.m_pMemory[i];
        if (pInv->GetOwner().GetAccountID() == unAccountID) {
            return pInv;
        }
    }
    return nullptr;
}

// client.dll:0x8f2750 (131 B)
void CDACInventoryManager::PostInitLocalInventory() {
    CPlayerInventory* pLocal = GetLocalInventory();
    if (!pLocal) {
        return;
    }
    SOID_t localID(g_LocalSteamID64, 1);
    if (pLocal->m_OwnerID != localID) {
        pLocal->ResetOwner();
        pLocal->m_OwnerID = localID;
        if (pLocal->m_OwnerID.m_type != 0) {
            CGCClientSystem* pGC = g_pGCClientSystem;
            if (pGC && !pLocal->m_bSubscribed) {
                pLocal->m_bSubscribed = true;
                pGC->m_GCClient.AddListener(pLocal);
            }
        }
    }
}

// client.dll:0x8f27e0 (135 B)
bool CDACInventoryManager::RegisterSharedObjectClasses() {
    CSharedObjectRegistry::RegisterSharedObjectType(
        1,
        &CSharedObjectRegistry::CreateEconItemSO,
        nullptr,
        "CEconItem",
        "BuildCacheSubscribed(CEconItem)",
        "Create(CEconItem)",
        "Update(CEconItem)");
    CSharedObjectRegistry::RegisterSharedObjectType(
        7,
        &CSharedObjectRegistry::CreateEconGameAccountClientSO,
        nullptr,
        "CEconGameAccountClient",
        "BuildCacheSubscribed(CEconGameAccountClient)",
        "Create(CEconGameAccountClient)",
        "Update(CEconGameAccountClient)");
    return true;
}

// client.dll:0x8f3760 (151 B)
CEconItemView* CDACInventoryManager::GetItemInLoadoutSlot(int32_t nSlot) {
    CPlayerInventory* pLocal = GetLocalInventory();
    if (!pLocal) {
        return nullptr;
    }
    if (nSlot < 1 || nSlot > 0x84cf) {
        return nullptr;
    }
    for (int32_t i = 0; i < pLocal->m_aInventoryItems.Count(); ++i) {
        CEconItemView* pItem = pLocal->m_aInventoryItems[i];
        if (GetLoadoutSlotForPosition(pItem->m_iInventoryPosition) == nSlot) {
            return pItem;
        }
    }
    return nullptr;
}
