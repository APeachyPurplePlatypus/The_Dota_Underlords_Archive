// src: RTTI - CUserMessageCloseCaption slot 2, server 0xed4138 and client 0xe11928.
// src: schema - usermessages.proto. Each once callback constructs the default
// instance checked by the constructor (server 0x6aea20 / 0x126de00,
// client 0x590dc0 / 0x1141948).
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageCloseCaption() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageCloseCaptionImpl);
}
}

CUserMessageCloseCaption::CUserMessageCloseCaption() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageCloseCaption();
    _cached_size_ = 0;
    // protoc clears the contiguous scalar fields together, including alignment gaps.
    const auto bytes = reinterpret_cast<char*>(&ent_index_) - reinterpret_cast<char*>(&hash_)
                     + sizeof(ent_index_);
    memset(&hash_, 0, bytes);
}

CUserMessageCloseCaption* CUserMessageCloseCaption::New(google::protobuf::Arena* arena) const {
    auto* caption = new CUserMessageCloseCaption;
    if (arena)
        arena->Own(caption);
    return caption;
}
