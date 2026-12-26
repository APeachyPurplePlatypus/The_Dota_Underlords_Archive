// src: RTTI - server.dll vftable 0xe84a00, slot 3.
// src: schema - dac_gamemessages.proto, CMsgClientToServerTeammateDuosMessage.
// The once callback at 0x48fc60 constructs the default instance at 0x125fc80.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgClientToServerTeammateDuosMessage() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientToServerTeammateDuosMessageImpl);
}
}

CMsgClientToServerTeammateDuosMessage::CMsgClientToServerTeammateDuosMessage()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgClientToServerTeammateDuosMessage();
    _cached_size_ = 0;
    std::memset(&teammate_slot_, 0, sizeof(teammate_slot_) + sizeof(message_type_) +
                                    sizeof(target_type_) + sizeof(target_id_));
}

CMsgClientToServerTeammateDuosMessage*
CMsgClientToServerTeammateDuosMessage::New(google::protobuf::Arena* arena) const {
    auto* message = new CMsgClientToServerTeammateDuosMessage;
    if (arena)
        arena->Own(message);
    return message;
}
