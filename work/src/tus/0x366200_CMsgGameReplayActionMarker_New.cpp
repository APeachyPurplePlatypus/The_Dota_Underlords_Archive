// src: RTTI - client.dll vftable 0xdc1658, slot 3.
// src: schema - dac_gamemessages.proto, CMsgGameReplayActionMarker.
// The once callback at 0x36df60 constructs the default instance at 0x11354c0.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgGameReplayActionMarker() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgGameReplayActionMarkerImpl);
}
}

CMsgGameReplayActionMarker::CMsgGameReplayActionMarker()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgGameReplayActionMarker();
    _cached_size_ = 0;
    action_ = k_eActionType_Placholder;
}

CMsgGameReplayActionMarker*
CMsgGameReplayActionMarker::New(google::protobuf::Arena* arena) const {
    auto* marker = new CMsgGameReplayActionMarker;
    if (arena)
        arena->Own(marker);
    return marker;
}
