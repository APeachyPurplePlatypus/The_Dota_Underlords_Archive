// src: RTTI - CDACAccountSyncStorage slots 7 and 8 share client.dll 0x635fe0.
// src: schema - dac_gcmessages_common.proto, CSOAccountSyncStorage.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_dac_account_sync_storage.h"
#include "dac_gcmessages_common.pb.h"

bool CDACAccountSyncStorage::BAddToMessage(std::string* pOut) const
{
    CSOAccountSyncStorage message;
    message.set_id(m_nID);
    message.set_value(m_nValue);
    return message.SerializeToString(pOut);
}
