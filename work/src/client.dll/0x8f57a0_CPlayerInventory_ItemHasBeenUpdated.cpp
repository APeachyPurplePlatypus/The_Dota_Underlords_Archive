// src: RTTI .?AVCPlayerInventory@@ (client.dll vtable 0xeaaf08, slot 19); public Source SDK 2013 econ_item_inventory.cpp
//   CPlayerInventory::ItemHasBeenUpdated 0x8f57a0 (458 B) with the ack-file helpers it inlines
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/dac_inventory.h"
#include "../../include/source2/tier1/keyvalues.h"

extern "C" __declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...); // tier0.dll

extern CDACInventoryManager g_InventoryManager; // src: client.dll:0x10aef80
static inline CInventoryManager* LocalInventoryManager() { return &g_InventoryManager; }

inline KeyValues* CInventoryManager::GetAckKeyForItem(CEconItemView* pItem) {
    VerifyAckFileLoaded();

    static char szTmp[128];
    V_snprintf(szTmp, sizeof(szTmp), "%llu", pItem->GetItemID().m_ulID);
    return m_pkvItemClientAckFile->FindKey(szTmp);
}

inline bool CInventoryManager::HasBeenAckedByClient(CEconItemView* pItem) {
    return GetAckKeyForItem(pItem) != nullptr;
}

inline void CInventoryManager::SetAckedByGC(CEconItemView* pItem, bool bSaveAckFile) {
    KeyValues* pkvItem = GetAckKeyForItem(pItem);
    if (pkvItem) {
        m_pkvItemClientAckFile->RemoveSubKey(pkvItem);
        pkvItem->deleteThis();
        m_bClientAckDirty = true;
        if (bSaveAckFile) {
            SaveAckFile();
        }
    }
}

inline void CInventoryManager::ClearAckedByClient(CEconItemView* pItem) {
    VerifyAckFileLoaded();

    static char szTmp[128];
    V_snprintf(szTmp, sizeof(szTmp), "%llu", pItem->GetItemID().m_ulID);
    KeyValues* pkvItem = m_pkvItemClientAckFile->FindKey(szTmp);
    if (pkvItem) {
        m_pkvItemClientAckFile->RemoveSubKey(pkvItem);
        pkvItem->deleteThis();
    }
    m_bClientAckDirty = true;
}

inline bool IsUnacknowledged(uint32_t iBackendPosition) {
    return iBackendPosition == 0 || (iBackendPosition & kBackendPosition_Unacked) != 0;
}

// client.dll:0x8f57a0 (458 B)
void CPlayerInventory::ItemHasBeenUpdated(CEconItemView* pItem, bool bUpdateAckFile, bool bWriteAckFile) {
    if (bUpdateAckFile) {
        if (!IsUnacknowledged(pItem->m_iInventoryPosition)) {
            if (LocalInventoryManager()->GetLocalInventory() == this) {
                LocalInventoryManager()->SetAckedByGC(pItem, bWriteAckFile);
            }
        } else if (LocalInventoryManager()->HasBeenAckedByClient(pItem)) {
            LocalInventoryManager()->ClearAckedByClient(pItem);
        }
    }
    pItem->RefreshAttributeCache();
}
