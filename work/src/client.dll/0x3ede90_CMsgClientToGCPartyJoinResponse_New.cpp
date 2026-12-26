// src: RTTI - CMsgClientToGCPartyJoinResponse, client.dll vftable 0xdc2e60 slot 2.
// src: schema - dac_gcmessages_client.proto, optional EResponse result = 1.
#include "pb_tier0_new.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
// Callback 0x3df650 constructs the default instance at 0x1136d08.
void InitDefaultsCMsgClientToGCPartyJoinResponse()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientToGCPartyJoinResponseImpl);
}
}

CMsgClientToGCPartyJoinResponse::CMsgClientToGCPartyJoinResponse()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientToGCPartyJoinResponse();

    _cached_size_ = 0;
    result_ = 0;
}

CMsgClientToGCPartyJoinResponse* CMsgClientToGCPartyJoinResponse::New(google::protobuf::Arena* arena) const
{
    auto* response = new CMsgClientToGCPartyJoinResponse;
    if (arena)
        arena->Own(response);
    return response;
}
