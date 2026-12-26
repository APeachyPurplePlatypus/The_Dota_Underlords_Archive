// src: RTTI - client.dll vftable 0xdc6ce0, slot 3.
// src: schema - dac_gcmessages_client.proto, CMsgGCToClientEventInfo.Claim.
// Callback 0x3e0720 constructs and registers the default instance at
// 0x1135c28, also used by the constructor's recursion check.
#include "pb_tier0_new.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgGCToClientEventInfo_Claim() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgGCToClientEventInfo_ClaimImpl);
}
}

CMsgGCToClientEventInfo_Claim::CMsgGCToClientEventInfo_Claim()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgGCToClientEventInfo_Claim();
    _cached_size_ = 0;
    // The generated schema groups these consecutive uint32 fields.
    memset(&claim_id_, 0, sizeof(claim_id_) + sizeof(num_claims_));
}

CMsgGCToClientEventInfo_Claim*
CMsgGCToClientEventInfo_Claim::New(google::protobuf::Arena* arena) const {
    auto* claim = new CMsgGCToClientEventInfo_Claim;
    if (arena)
        arena->Own(claim);
    return claim;
}
