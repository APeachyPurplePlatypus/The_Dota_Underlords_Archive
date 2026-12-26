// src: RTTI - client.dll vftable 0xdc5bb0, slot 2.
// src: schema - dac_gcmessages_client.proto, empty lobby departure response.
#include "pb_tier0_new.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgClientToGCLeaveLobbyResponse()
{
    // The callback at 0x3dee10 constructs the default instance at 0x1136ee8.
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCMsgClientToGCLeaveLobbyResponseImpl);
}
}

CMsgClientToGCLeaveLobbyResponse::CMsgClientToGCLeaveLobbyResponse()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientToGCLeaveLobbyResponse();
    _cached_size_ = 0;
}

CMsgClientToGCLeaveLobbyResponse* CMsgClientToGCLeaveLobbyResponse::New(
    google::protobuf::Arena* arena) const
{
    auto* response = new CMsgClientToGCLeaveLobbyResponse();
    if (arena)
        arena->Own(response);
    return response;
}
