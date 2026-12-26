// src: RTTI - client.dll vftable 0xdc2ff0, slot 3.
// src: schema - dac_gcmessages_client.proto, CMsgClientToGCStopMatchmakingResponse.
// InitDefaults callback 0x3dec70 constructs and registers the default
// instance at 0x1136940, which skips the recursive once check below.
#include "pb_tier0_new.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgClientToGCStopMatchmakingResponse() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientToGCStopMatchmakingResponseImpl);
}
}

CMsgClientToGCStopMatchmakingResponse::CMsgClientToGCStopMatchmakingResponse()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientToGCStopMatchmakingResponse();
    _cached_size_ = 0;
    success_ = false;
}

CMsgClientToGCStopMatchmakingResponse*
CMsgClientToGCStopMatchmakingResponse::New(google::protobuf::Arena* arena) const {
    auto* response = new CMsgClientToGCStopMatchmakingResponse;
    if (arena)
        arena->Own(response);
    return response;
}
