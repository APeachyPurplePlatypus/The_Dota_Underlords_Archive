// src: RTTI - CUserMsg_HudError, server.dll vftable 0xed3af8.
// src: schema - usermessages.proto, optional order_id.
// The once callback at 0x6b1290 constructs and registers the same default
// instance (0x126dae0) that the constructor skips to avoid recursion.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMsg_HudError() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMsg_HudErrorImpl);
}
}

CUserMsg_HudError::CUserMsg_HudError() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMsg_HudError();
    _cached_size_ = 0;
    order_id_ = 0;
}

CUserMsg_HudError* CUserMsg_HudError::New(google::protobuf::Arena* arena) const {
    auto* error = new CUserMsg_HudError;
    if (arena)
        arena->Own(error);
    return error;
}
