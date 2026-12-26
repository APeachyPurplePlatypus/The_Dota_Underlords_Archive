// src: RTTI (.?AVCPlayerInventory@@ in client.dll:0x8f4c70, 161 B)
// Reuses SOID_t and CPlayerInventory from source2/dac_inventory.h.
// Canonical Source 2 CPlayerInventory::SOCreated (eEvent == kESOCacheEvent_Incremental).

#include "source2/dac_inventory.h"
#include "source2/econ_item.h"
#include "source2/server_econ_item_view.h"

// client.dll:0x8f4c70 (161 B)
void CPlayerInventory::SOCreated(SOID_t ownerID, const GCSDK::CSharedObject* pObject, int32_t eEvent) {
    if (pObject->GetTypeID() != 1) {
        return;
    }
    if (ownerID != m_OwnerID) {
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
