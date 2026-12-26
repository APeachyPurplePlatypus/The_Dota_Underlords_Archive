// src: RTTI - client.dll CMsgClientToGCDevOperationResponse vftable 0xdc4c10, slot 2.
// src: schema - dac_gcmessages_client.proto defines this response without fields.
#include "pb_tier0_new.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {

// The callback at 0x3e3c10 initializes the default instance at 0x1136cf0.
void InitDefaultsCMsgClientToGCDevOperationResponse()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(initialized);
    google::protobuf::GoogleOnceInit(&initialized, InitDefaultsCMsgClientToGCDevOperationResponseImpl);
}

}

CMsgClientToGCDevOperationResponse::CMsgClientToGCDevOperationResponse()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientToGCDevOperationResponse();

    _cached_size_ = 0;
}

CMsgClientToGCDevOperationResponse* CMsgClientToGCDevOperationResponse::New(
    google::protobuf::Arena* arena) const
{
    auto* response = new CMsgClientToGCDevOperationResponse;
    if (arena != nullptr)
        arena->Own(response);
    return response;
}
