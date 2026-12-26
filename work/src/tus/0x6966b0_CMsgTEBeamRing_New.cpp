// src: RTTI - CMsgTEBeamRing slot 2, server.dll 0xecf940 and client.dll 0xe0d130.
// src: schema - te.proto, CMsgTEBeamRing. The once callbacks at server 0x690ad0
// and client 0x572e40 initialize the default instances at 0x126cbc8 and 0x1140680.
#include "pb_tier0_new.h"
#include "te.pb.h"
#include <cstring>
#include <google/protobuf/stubs/once.h>

namespace protobuf_te_2eproto {
void InitDefaultsCMsgTEBeamRing() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEBeamRingImpl);
}
}

CMsgTEBeamRing::CMsgTEBeamRing() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_te_2eproto::InitDefaultsCMsgTEBeamRing();
    _cached_size_ = 0;
    std::memset(&base_, 0, sizeof(base_) + sizeof(startentity_) + sizeof(endentity_));
}

CMsgTEBeamRing* CMsgTEBeamRing::New(google::protobuf::Arena* arena) const {
    auto* ring = new CMsgTEBeamRing;
    if (arena)
        arena->Own(ring);
    return ring;
}
