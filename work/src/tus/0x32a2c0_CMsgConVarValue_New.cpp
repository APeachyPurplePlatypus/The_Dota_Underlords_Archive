// src: RTTI - client.dll vftable 0xdab0e0, slot 3.
// src: schema - base_gcmessages.proto, CMsgConVarValue.
// Callback 0x32d2d0 constructs the default instance at 0x1132870.
#include "pb_tier0_new.h"
#include "base_gcmessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_base_5fgcmessages_2eproto {
void InitDefaultsCMsgConVarValue() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgConVarValueImpl);
}
}

CMsgConVarValue::CMsgConVarValue() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_base_5fgcmessages_2eproto::InitDefaultsCMsgConVarValue();
    _cached_size_ = 0;
    name_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    value_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CMsgConVarValue* CMsgConVarValue::New(google::protobuf::Arena* arena) const {
    auto* message = new CMsgConVarValue;
    if (arena)
        arena->Own(message);
    return message;
}
