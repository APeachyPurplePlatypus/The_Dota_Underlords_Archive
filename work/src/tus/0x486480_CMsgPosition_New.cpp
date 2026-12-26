// src: RTTI - server.dll CMsgPosition vftable 0xe84e80, slot 3.
// src: schema - dac_gamemessages.proto, CMsgPosition.
// InitDefaultsCMsgPositionImpl at 0x48a620 constructs the default instance
// at 0x125fb48, the address excluded from recursive initialization below.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <cstring>
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgPosition() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgPositionImpl);
}
}

CMsgPosition::CMsgPosition() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgPosition();
    _cached_size_ = 0;
    // protoc clears the contiguous x and y fields together.
    std::memset(&x_, 0, sizeof(x_) + sizeof(y_));
}

CMsgPosition* CMsgPosition::New(google::protobuf::Arena* arena) const {
    auto* position = new CMsgPosition;
    if (arena)
        arena->Own(position);
    return position;
}
