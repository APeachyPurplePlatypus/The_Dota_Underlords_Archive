// src: RTTI - server.dll CUserMessageColoredText vftable 0xed2518, arena New.
// src: schema - usermessages.proto. Callback 0x6af2c0 constructs the default
// instance at 0x126d7c0, the same instance excluded by the constructor.
#include "pb_tier0_new.h"
#include "../../protos/gen/usermessages.pb.h"
#include <google/protobuf/stubs/once.h>
#include <cstring>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageColoredText() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageColoredTextImpl);
}
}

CUserMessageColoredText::CUserMessageColoredText() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageColoredText();

    _cached_size_ = 0;
    text_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    const auto* end = reinterpret_cast<const char*>(&context_team_id_ + 1);
    std::memset(&color_, 0, end - reinterpret_cast<const char*>(&color_));
}

CUserMessageColoredText* CUserMessageColoredText::New(google::protobuf::Arena* arena) const {
    auto* message = new CUserMessageColoredText;
    if (arena)
        arena->Own(message);
    return message;
}
