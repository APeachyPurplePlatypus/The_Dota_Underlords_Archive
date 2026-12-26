// src: RTTI CMsgClientToServerInitData, client.dll vtable 0xdb2290 slot 3.
// src: dac_gamemessages.proto, protoc 3.5.1. Callback 0x36eea0 initializes
// both message dependencies before constructing the default instance at 0x1134dc0.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>
#include <cstring>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgClientToServerInitData() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientToServerInitDataImpl);
}
}

CMsgClientToServerInitData::CMsgClientToServerInitData() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgClientToServerInitData();

    _cached_size_ = 0;
    load_save_file_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    feature_controls_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    const auto zeroBytes = reinterpret_cast<char*>(&active_challenge_slot_id_) -
                           reinterpret_cast<char*>(&game_modifiers_) + sizeof(active_challenge_slot_id_);
    std::memset(&game_modifiers_, 0, zeroBytes);
    local_mmr_level_ = -1;
    game_mode_ = 1;
}

CMsgClientToServerInitData* CMsgClientToServerInitData::New(google::protobuf::Arena* arena) const {
    auto* result = new CMsgClientToServerInitData;
    if (arena)
        arena->Own(result);
    return result;
}
