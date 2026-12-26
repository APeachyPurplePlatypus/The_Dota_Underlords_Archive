// src: RTTI - server.dll CMsgTEBeamEnts vftable 0xecfb98, slot 2.
// src: schema - te.proto. Callback 0x690950 constructs the default
// instance at 0x126cba0, also excluded from the constructor's once check.
#include "pb_tier0_new.h"
#include "te.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_te_2eproto {
void InitDefaultsCMsgTEBeamEnts() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEBeamEntsImpl);
}
}

CMsgTEBeamEnts::CMsgTEBeamEnts() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_te_2eproto::InitDefaultsCMsgTEBeamEnts();
    _cached_size_ = 0;
    memset(&base_, 0, sizeof(base_) + sizeof(startentity_) + sizeof(endentity_));
}

CMsgTEBeamEnts* CMsgTEBeamEnts::New(google::protobuf::Arena* arena) const {
    auto* message = new CMsgTEBeamEnts;
    if (arena)
        arena->Own(message);
    return message;
}
