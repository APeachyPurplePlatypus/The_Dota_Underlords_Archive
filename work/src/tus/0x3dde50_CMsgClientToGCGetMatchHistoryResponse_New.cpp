// src: RTTI - client.dll vftable 0xdc30b8, slot 3.
// src: schema - dac_gcmessages_client.proto, CMsgClientToGCGetMatchHistoryResponse.
// Callback 0x3e4470 constructs the default instance at 0x1136610 that
// the constructor skips during recursive initialization.
#include "pb_tier0_new.h"
#include "../../protos/gen/dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgClientToGCGetMatchHistoryResponse() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientToGCGetMatchHistoryResponseImpl);
}
}

CMsgClientToGCGetMatchHistoryResponse::CMsgClientToGCGetMatchHistoryResponse()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientToGCGetMatchHistoryResponse();
    _cached_size_ = 0;
    ::memset(&match_id_cursor_, 0, sizeof(match_id_cursor_) + sizeof(result_));
}

CMsgClientToGCGetMatchHistoryResponse*
CMsgClientToGCGetMatchHistoryResponse::New(google::protobuf::Arena* arena) const {
    auto* response = new CMsgClientToGCGetMatchHistoryResponse;
    if (arena)
        arena->Own(response);
    return response;
}
