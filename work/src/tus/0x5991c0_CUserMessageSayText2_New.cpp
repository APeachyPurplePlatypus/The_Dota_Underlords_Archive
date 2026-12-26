// src: RTTI - client.dll CUserMessageSayText2 vftable 0xe14578, slot 2.
// src: schema - usermessages.proto. Callback 0x591130 constructs the
// default message at 0x1141140, which skips the once check below.
#include "pb_tier0_new.h"
#include "../../protos/gen/usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageSayText2() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageSayText2Impl);
}
}

CUserMessageSayText2::CUserMessageSayText2() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageSayText2();

    _cached_size_ = 0;
    const auto* empty = &google::protobuf::internal::GetEmptyStringAlreadyInited();
    messagename_.UnsafeSetDefault(empty);
    param1_.UnsafeSetDefault(empty);
    param2_.UnsafeSetDefault(empty);
    param3_.UnsafeSetDefault(empty);
    param4_.UnsafeSetDefault(empty);
    memset(&entityindex_, 0, sizeof(entityindex_) + sizeof(chat_));
}

CUserMessageSayText2* CUserMessageSayText2::New(google::protobuf::Arena* arena) const {
    auto* message = new CUserMessageSayText2;
    if (arena)
        arena->Own(message);
    return message;
}
