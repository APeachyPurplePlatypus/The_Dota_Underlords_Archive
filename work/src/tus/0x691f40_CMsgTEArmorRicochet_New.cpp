// src: RTTI - CMsgTEArmorRicochet, slot 2 of server 0xecfa08 and client 0xe0d068.
// src: schema - te.proto, pos and dir are CMsgVector messages.
// The once callbacks (server 0x690700, client 0x572a70) initialize the same
// default instances checked by the constructor (0x126c968 and 0x1140540).
#include "pb_tier0_new.h"
#include "te.pb.h"
#include <cstring>
#include <google/protobuf/stubs/once.h>

namespace protobuf_te_2eproto {
void InitDefaultsCMsgTEArmorRicochet() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEArmorRicochetImpl);
}
}

CMsgTEArmorRicochet::CMsgTEArmorRicochet()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_te_2eproto::InitDefaultsCMsgTEArmorRicochet();
    _cached_size_ = 0;
    std::memset(&pos_, 0, sizeof(pos_) + sizeof(dir_));
}

CMsgTEArmorRicochet* CMsgTEArmorRicochet::New(google::protobuf::Arena* arena) const {
    auto* message = new CMsgTEArmorRicochet;
    if (arena)
        arena->Own(message);
    return message;
}
