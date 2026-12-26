// src: RTTI - server.dll CUserMessageFade vftable 0xed33f0, slot 2.
// src: schema - usermessages.proto. Callback 0x6aeb60 constructs the
// default instance at 0x126d7f8 that the constructor checks below.
#include "pb_tier0_new.h"
#include "../../protos/gen/usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageFade() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageFadeImpl);
}
}

CUserMessageFade::CUserMessageFade() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageFade();
    _cached_size_ = 0;
    memset(&duration_, 0, reinterpret_cast<char*>(&color_) -
                          reinterpret_cast<char*>(&duration_) + sizeof(color_));
}

CUserMessageFade* CUserMessageFade::New(google::protobuf::Arena* arena) const {
    auto* fade = new CUserMessageFade;
    if (arena)
        arena->Own(fade);
    return fade;
}
