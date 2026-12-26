// src: RTTI - client.dll vftable 0xdb74d8, slot 3.
// src: schema - dac_gamemessages.proto, CMsgServerToClientChatMsg.
// InitDefaults callback 0x36e1a0 constructs the default instance at 0x1134b80.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgServerToClientChatMsg() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgServerToClientChatMsgImpl);
}
}

CMsgServerToClientChatMsg::CMsgServerToClientChatMsg()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgServerToClientChatMsg();
    _cached_size_ = 0;
    custom_text_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    memset(&player_slot_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&sprayed_board_player_slot_) -
        reinterpret_cast<char*>(&player_slot_)) + sizeof(sprayed_board_player_slot_));
}

CMsgServerToClientChatMsg*
CMsgServerToClientChatMsg::New(google::protobuf::Arena* arena) const {
    auto* message = new CMsgServerToClientChatMsg;
    if (arena)
        arena->Own(message);
    return message;
}
