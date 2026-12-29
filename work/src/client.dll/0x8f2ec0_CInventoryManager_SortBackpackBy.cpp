// src: RTTI (.?AVCInventoryManager@@, .?AVCDACInventoryManager@@, .?AV?$CProtoBufMsg@VCMsgSortItems@@@GCSDK@@ in client.dll);
//      public Source SDK 2013 econ_item_inventory.h (CInventoryManager::SortBackpackBy, slot 51);
//      econ_gcmessages.proto (k_EMsgGCSortItems = 1041), base_gcmessages.proto (CMsgSortItems).
// Canonical recipe: area=game (14.29.30148, --profile valve, /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast,
//                   --protobuf-obj base_gcmessages).

#include "base_gcmessages.pb.h"
#include "econ_gcmessages.pb.h"
#include "source2/dac_inventory.h"
#include "source2/gc_client_system.h"
#include "source2/gcsdk_protobufmsg_ctor.h"

// client.dll:0x8f2ec0 (710 B, 7 CHAININFO chunks)
void CInventoryManager::SortBackpackBy(uint32_t iSortType) {
    GCSDK::CProtoBufMsg<CMsgSortItems> msg(k_EMsgGCSortItems);
    msg.m_pBody->set_sort_type(iSortType);
    g_pGCClientSystem->m_GCClient.BSendMessage(msg);
    m_Sub70.m_bSortInProgress = true;
}
