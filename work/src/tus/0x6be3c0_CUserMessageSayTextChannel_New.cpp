// src: RTTI - CUserMessageSayTextChannel, slot 2 at server vftable 0xed6cc0
// and client vftable 0xe144b0. The once callbacks (0x6af280 and 0x591620)
// construct the same defaults guarded here (0x126e008 and 0x1141ba8).
// src: schema - usermessages.proto, protoc 3.5.1.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <cstring>
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageSayTextChannel() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageSayTextChannelImpl);
}
}

CUserMessageSayTextChannel::CUserMessageSayTextChannel()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageSayTextChannel();

    _cached_size_ = 0;
    text_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    std::memset(&player_, 0, sizeof(player_) + sizeof(channel_));
}

CUserMessageSayTextChannel*
CUserMessageSayTextChannel::New(google::protobuf::Arena* arena) const {
    auto* message = new CUserMessageSayTextChannel;
    if (arena)
        arena->Own(message);
    return message;
}
