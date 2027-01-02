#include "econ_gcmessages.pb.h"
#include "source2/dac_inventory.h"
#include "source2/gcsdk_protobufmsg_ctor.h"

// src: SDK econ_item_inventory.h, CInventoryManager slot 44
void CInventoryManager::PersonaName_Precache(uint32_t unAccountID) {
    if (PersonaName_Get(unAccountID))
        return;

    GCSDK::CProtoBufMsg<CMsgClientToGCLookupAccountName> request(k_EMsgClientToGCLookupAccountName);
    request.m_pBody->set_account_id(unAccountID);
    g_pGCClientSystem->m_GCClient.BSendMessage(request);
    m_Sub70.m_mapPersonaNamesCache.InsertPendingName(unAccountID, CUtlString(""));
}
