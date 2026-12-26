// src: RTTI - server.dll vftable 0xe787b0, slot 3.
// src: schema - dac_gamemessages.proto, CMsgPrivatePlayerState.Challenge.
// Callback 0x48bb80 constructs the default instance at 0x1261690.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgPrivatePlayerState_Challenge() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgPrivatePlayerState_ChallengeImpl);
}
}

CMsgPrivatePlayerState_Challenge::CMsgPrivatePlayerState_Challenge()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgPrivatePlayerState_Challenge();
    _cached_size_ = 0;
    memset(&slot_id_, 0, offsetof(CMsgPrivatePlayerState_Challenge, claimed_) -
                         offsetof(CMsgPrivatePlayerState_Challenge, slot_id_) + sizeof(claimed_));
}

CMsgPrivatePlayerState_Challenge*
CMsgPrivatePlayerState_Challenge::New(google::protobuf::Arena* arena) const {
    auto* challenge = new CMsgPrivatePlayerState_Challenge;
    if (arena)
        arena->Own(challenge);
    return challenge;
}
