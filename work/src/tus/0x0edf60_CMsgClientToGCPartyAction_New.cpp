// src: RTTI - client.dll vftable 0xdc4760, slot 3.
// src: schema - dac_gcmessages_client.proto, CMsgClientToGCPartyAction.
// The once callback at 0x3df690 constructs the default instance at 0x11361c8.
#include "pb_tier0_new.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgClientToGCPartyAction() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientToGCPartyActionImpl);
}
}

CMsgClientToGCPartyAction::CMsgClientToGCPartyAction()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientToGCPartyAction();
    _cached_size_ = 0;
    ::memset(&party_id_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&uint_value_) -
        reinterpret_cast<char*>(&party_id_)) + sizeof(uint_value_));
    action_id_ = 1;
}

CMsgClientToGCPartyAction*
CMsgClientToGCPartyAction::New(google::protobuf::Arena* arena) const {
    auto* action = new CMsgClientToGCPartyAction;
    if (arena)
        arena->Own(action);
    return action;
}
