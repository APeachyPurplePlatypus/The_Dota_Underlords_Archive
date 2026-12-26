// src: RTTI - client.dll 0xdc7c80 slot 3, CMsgClientToGCCanPurchaseItemResponse.
// src: schema - dac_gcmessages_client.proto. The once callback at 0x3e2630
// initializes the default response at 0x1136370 after the Reservation type.
#include "pb_tier0_new.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgClientToGCCanPurchaseItemResponse() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(
        &once, &InitDefaultsCMsgClientToGCCanPurchaseItemResponseImpl);
}
}

CMsgClientToGCCanPurchaseItemResponse::CMsgClientToGCCanPurchaseItemResponse()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientToGCCanPurchaseItemResponse();
    _cached_size_ = 0;
    result_ = 0;
}

CMsgClientToGCCanPurchaseItemResponse*
CMsgClientToGCCanPurchaseItemResponse::New(google::protobuf::Arena* arena) const {
    auto* response = new CMsgClientToGCCanPurchaseItemResponse;
    if (arena)
        arena->Own(response);
    return response;
}
