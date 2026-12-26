// src: RTTI - client.dll CSOAccountSyncStorage vftable 0xdd3f80, slot 2.
// src: schema - dac_gcmessages_common.proto, three adjacent optional uint32 fields.
#include "pb_tier0_new.h"
#include "dac_gcmessages_common.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fcommon_2eproto {
// The callback at 0x42fc80 constructs the default instance at 0x1138468.
void InitDefaultsCSOAccountSyncStorage()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCSOAccountSyncStorageImpl);
}
}

CSOAccountSyncStorage::CSOAccountSyncStorage() : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fcommon_2eproto::InitDefaultsCSOAccountSyncStorage();

    _cached_size_ = 0;
    std::memset(&account_id_, 0, sizeof(account_id_) + sizeof(id_) + sizeof(value_));
}

CSOAccountSyncStorage* CSOAccountSyncStorage::New(google::protobuf::Arena* arena) const
{
    auto* storage = new CSOAccountSyncStorage();
    if (arena)
        arena->Own(storage);
    return storage;
}
