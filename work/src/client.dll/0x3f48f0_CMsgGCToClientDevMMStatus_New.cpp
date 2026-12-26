// src: RTTI - CMsgGCToClientDevMMStatus vtable at client.dll 0xdc6b50.
// src: schema - dac_gcmessages_client.proto, repeated Party parties.
#include "pb_tier0_new.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgGCToClientDevMMStatus()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCMsgGCToClientDevMMStatusImpl);
}
}

CMsgGCToClientDevMMStatus::CMsgGCToClientDevMMStatus() : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgGCToClientDevMMStatus();
    _cached_size_ = 0;
}

CMsgGCToClientDevMMStatus* CMsgGCToClientDevMMStatus::New(google::protobuf::Arena* arena) const
{
    auto* status = new CMsgGCToClientDevMMStatus();
    if (arena)
        arena->Own(status);
    return status;
}
