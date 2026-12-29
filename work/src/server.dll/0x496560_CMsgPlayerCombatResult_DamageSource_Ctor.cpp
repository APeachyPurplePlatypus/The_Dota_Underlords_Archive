// src: RTTI CMsgPlayerCombatResult_DamageSource; schema dac_gamemessages.proto CMsgPlayerCombatResult.DamageSource.
// server.dll:0x496560 / client.dll:0x374a90 (136 B, 2-DLL shared): protoc 3.5.1 default constructor.
#include <string.h>
#include "dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
inline void InitDefaultsCMsgPlayerCombatResult_DamageSource() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgPlayerCombatResult_DamageSourceImpl);
}
}  // namespace protobuf_dac_5fgamemessages_2eproto

CMsgPlayerCombatResult_DamageSource::CMsgPlayerCombatResult_DamageSource()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance()) {
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgPlayerCombatResult_DamageSource();
    }
    _cached_size_ = 0;
    memset(&type_, 0, sizeof(type_) + sizeof(entity_id_) + sizeof(rank_) + sizeof(damage_dealt_));
}
