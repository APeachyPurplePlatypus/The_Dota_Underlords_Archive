// src: RTTI - client.dll CMsgClientToServerChatMsg vftable 0xdc10e0, slot 3.
// src: schema - dac_gamemessages.proto, CMsgClientToServerChatMsg.
// The once callback at 0x36e160 constructs the default instance at 0x1135650.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgClientToServerChatMsg() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientToServerChatMsgImpl);
}
}

CMsgClientToServerChatMsg::CMsgClientToServerChatMsg()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgClientToServerChatMsg();
    _cached_size_ = 0;
    custom_text_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    const size_t fieldBytes = reinterpret_cast<char*>(&sprayed_board_player_slot_) -
                              reinterpret_cast<char*>(&message_id_) + sizeof(sprayed_board_player_slot_);
    memset(&message_id_, 0, fieldBytes);
}

CMsgClientToServerChatMsg*
CMsgClientToServerChatMsg::New(google::protobuf::Arena* arena) const {
    auto* message = new CMsgClientToServerChatMsg;
    if (arena)
        arena->Own(message);
    return message;
}
