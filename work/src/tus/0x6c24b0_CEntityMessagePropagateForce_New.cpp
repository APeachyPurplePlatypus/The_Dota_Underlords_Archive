// src: RTTI - CEntityMessagePropagateForce slot 2 at server.dll vftable 0xed4520
// and client.dll vftable 0xe14320.
// src: schema - usermessages.proto, CEntityMessagePropagateForce.
// The once callbacks construct the default instance excluded by the constructor:
// server 0x6af6b0 -> 0x126d9b0, client 0x591a50 -> 0x11414c0.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCEntityMessagePropagateForce() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCEntityMessagePropagateForceImpl);
}
}

CEntityMessagePropagateForce::CEntityMessagePropagateForce()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCEntityMessagePropagateForce();
    _cached_size_ = 0;
    ::memset(&impulse_, 0, sizeof(impulse_) + sizeof(entity_msg_));
}

CEntityMessagePropagateForce*
CEntityMessagePropagateForce::New(google::protobuf::Arena* arena) const {
    auto* message = new CEntityMessagePropagateForce;
    if (arena)
        arena->Own(message);
    return message;
}
