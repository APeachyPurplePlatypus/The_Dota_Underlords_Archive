// src: RTTI - CMsgClientToGCClearPurchaseReserveResponse, client vftable 0xdd2ba8 slot 2.
// src: schema - dac_gcmessages_client.proto field 1, optional EResponse result.
#include "pb_tier0_new.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgClientToGCClearPurchaseReserveResponse()
{
    // The once callback at 0x3e2e50 constructs the default response at 0x1135d10.
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientToGCClearPurchaseReserveResponseImpl);
}
}

CMsgClientToGCClearPurchaseReserveResponse::CMsgClientToGCClearPurchaseReserveResponse()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientToGCClearPurchaseReserveResponse();

    result_ = k_eInternalError;
    _cached_size_ = 0;
}

CMsgClientToGCClearPurchaseReserveResponse*
CMsgClientToGCClearPurchaseReserveResponse::New(google::protobuf::Arena* arena) const
{
    auto* response = new CMsgClientToGCClearPurchaseReserveResponse;
    if (arena)
        arena->Own(response);
    return response;
}
