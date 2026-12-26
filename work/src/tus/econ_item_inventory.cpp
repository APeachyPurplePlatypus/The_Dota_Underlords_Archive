#define SOURCE2_NO_GLOBAL_DELETE
// src: public Source SDK 2013 econ_item_inventory.cpp (CPlayerInventory); server.dll:0x99b3d0, 0x99be60.
#include "source2/econ_item_view_styles.h"
#include "source2/dac_inventory.h"
#include "source2/server_econ_item_view.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // tier0.dll

inline bool CInventoryListLess::Less(CEconItemView* const& src1, CEconItemView* const& src2, void* pCtx) {
    return src1->GetItemID().m_ulID < src2->GetItemID().m_ulID;
}

inline bool CPlayerInventory::AddEconItem(const CEconItem* pItem, bool bUpdateAckFile, bool bWriteAckFile, bool bCheckForNewItems) {
    CEconItemView* pNewItem = new CEconItemView;
    if (!FilloutItemFromEconItem(pNewItem, pItem)) {
        delete pNewItem;
        return false;
    }
    int iIdx = m_aInventoryItems.Insert(pNewItem);
    ItemHasBeenUpdated(m_aInventoryItems[iIdx], bUpdateAckFile, bWriteAckFile);
    return true;
}

// server.dll:0x99b3d0 (288 B)
void CPlayerInventory::SOCreated(SOID_t owner, const GCSDK::CSharedObject* pObject, int32_t eEvent) {
    if (pObject->GetTypeID() != 1) {
        return;
    }
    if (owner != m_OwnerID) {
        return;
    }
    if (!m_pSOCache) {
        return;
    }
    if (eEvent != 4) {
        return;
    }
    const CEconItem* pItem = static_cast<const CEconItem*>(pObject);
    AddEconItem(pItem, true, true, true);
    int nItemDef = pItem->m_unDefIndex;
    SendInventoryUpdatedEvent(0, nItemDef, pItem->GetID().m_ulID);
}

// server.dll:0x99be60 (276 B)
void CPlayerInventory::DumpInventoryToConsole(bool bRoot) {
    if (bRoot) {
        Msg("(SERVER) Inventory for account (%d):\n", GetOwner().GetAccountID());
        Msg("  Version: %llu:\n", m_pSOCache ? m_pSOCache->GetVersion() : -1);
    }

    int iCount = m_aInventoryItems.Count();
    Msg("   Num items: %d\n", iCount);
    for (int i = 0; i < iCount; i++) {
        CEconItemView* pItem = m_aInventoryItems[i];
        const char* pszName = pItem->GetStaticData()->GetDefinitionName();
        Msg("      %s (ID %llu)\n", pszName, pItem->GetItemID().m_ulID);
    }
}
