// src: RTTI - client.dll vftable 0xdc5ed0, slot 2, CMsgClientToGCPartyActionResponse.
// src: schema - dac_gcmessages_client.proto, optional EResponse result = 1.
#include "pb_tier0_new.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
// Callback 0x3df6d0 constructs the default response at 0x1135f70.
void InitDefaultsCMsgClientToGCPartyActionResponse()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientToGCPartyActionResponseImpl);
}
}

CMsgClientToGCPartyActionResponse::CMsgClientToGCPartyActionResponse()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientToGCPartyActionResponse();

    result_ = k_eInternalError;
    _cached_size_ = 0;
}

CMsgClientToGCPartyActionResponse* CMsgClientToGCPartyActionResponse::New(
    google::protobuf::Arena* arena) const
{
    auto* response = new CMsgClientToGCPartyActionResponse;
    if (arena)
        arena->Own(response);
    return response;
}
