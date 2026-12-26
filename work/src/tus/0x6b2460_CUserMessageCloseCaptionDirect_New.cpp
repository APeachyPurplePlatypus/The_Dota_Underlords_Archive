// src: RTTI - server.dll vftable 0xed70a8, slot 2.
// src: schema - usermessages.proto, CUserMessageCloseCaptionDirect.
// InitDefaults callback 0x6aea60 constructs and registers the default
// instance at 0x126dcc0, excluded from recursive initialization below.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageCloseCaptionDirect() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageCloseCaptionDirectImpl);
}
}

CUserMessageCloseCaptionDirect::CUserMessageCloseCaptionDirect()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageCloseCaptionDirect();
    _cached_size_ = 0;
    memset(&hash_, 0, reinterpret_cast<char*>(&ent_index_) -
                      reinterpret_cast<char*>(&hash_) + sizeof(ent_index_));
}

CUserMessageCloseCaptionDirect*
CUserMessageCloseCaptionDirect::New(google::protobuf::Arena* arena) const {
    auto* caption = new CUserMessageCloseCaptionDirect;
    if (arena)
        arena->Own(caption);
    return caption;
}
