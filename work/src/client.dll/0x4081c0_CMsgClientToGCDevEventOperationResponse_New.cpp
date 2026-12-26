// src: RTTI client.dll vftable 0xdd35d0 slot 2, dac_gcmessages_client.proto
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgClientToGCDevEventOperationResponse()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(initialized);
    google::protobuf::GoogleOnceInit(&initialized, InitDefaultsCMsgClientToGCDevEventOperationResponseImpl);
}
}

// src: schema - empty response still initializes its default instance and byte count.
CMsgClientToGCDevEventOperationResponse::CMsgClientToGCDevEventOperationResponse()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientToGCDevEventOperationResponse();
    _cached_size_ = 0;
}

// src: RTTI - Message::New(Arena*) transfers ownership of the heap allocation.
CMsgClientToGCDevEventOperationResponse*
CMsgClientToGCDevEventOperationResponse::New(google::protobuf::Arena* arena) const
{
    auto* response = new CMsgClientToGCDevEventOperationResponse;
    if (arena)
        arena->Own(response);
    return response;
}
