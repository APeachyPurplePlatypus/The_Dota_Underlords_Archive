// src: RTTI - client.dll vftable 0xdc82c0, slot 2, New(Arena*).
// src: schema - dac_gcmessages_client.proto, optional EResponse result = 1.
#include "pb_tier0_new.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
// The callback at 0x3e2d60 constructs the default instance at 0x1135d80.
void InitDefaultsCMsgClientToGCEventEquipVirtualItemsResponse()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientToGCEventEquipVirtualItemsResponseImpl);
}
}

CMsgClientToGCEventEquipVirtualItemsResponse::CMsgClientToGCEventEquipVirtualItemsResponse()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientToGCEventEquipVirtualItemsResponse();

    result_ = k_eInternalError;
    _cached_size_ = 0;
}

CMsgClientToGCEventEquipVirtualItemsResponse*
CMsgClientToGCEventEquipVirtualItemsResponse::New(google::protobuf::Arena* arena) const
{
    auto* response = new CMsgClientToGCEventEquipVirtualItemsResponse;
    if (arena)
        arena->Own(response);
    return response;
}
