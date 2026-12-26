// src: RTTI .?AVCPlayerInventory@@ (slot 10); str "(CLIENT) Inventory:\n" @ 0xeb1190; Source SDK 2013 econ_item_inventory.cpp
//   CPlayerInventory::DumpInventoryToConsole (0x8f5ca0, 257 B), client form of server.dll:0x99be60
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/econ_item_view_styles.h"
#include "source2/dac_inventory.h"
#include "source2/server_econ_item_view.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...); // tier0.dll

// client.dll:0x8f5ca0 (257 B)
void CPlayerInventory::DumpInventoryToConsole(bool bRoot) {
    if (bRoot) {
        Msg("(CLIENT) Inventory:\n");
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
