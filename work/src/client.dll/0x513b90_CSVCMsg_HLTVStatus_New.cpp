// src: RTTI - client.dll vftable 0xdfc698, slot 2, CSVCMsg_HLTVStatus.
// src: schema - netmessages.proto, master and three HLTV counts.
#include "pb_tier0_new.h"
#include "netmessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_netmessages_2eproto {
// Callback 0x4fb260 initializes the default status at 0x113dba8.
void InitDefaultsCSVCMsg_HLTVStatus()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCSVCMsg_HLTVStatusImpl);
}
}

CSVCMsg_HLTVStatus::CSVCMsg_HLTVStatus()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_netmessages_2eproto::InitDefaultsCSVCMsg_HLTVStatus();

    _cached_size_ = 0;
    master_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    memset(&clients_, 0, sizeof(clients_) + sizeof(slots_) + sizeof(proxies_));
}

CSVCMsg_HLTVStatus* CSVCMsg_HLTVStatus::New(google::protobuf::Arena* arena) const
{
    auto* status = new CSVCMsg_HLTVStatus;
    if (arena)
        arena->Own(status);
    return status;
}
