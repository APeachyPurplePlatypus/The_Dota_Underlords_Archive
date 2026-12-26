// src: RTTI - CMsgPlayerCombatResult_DamageSource, server.dll vftable 0xe83348, slot 3.
// src: schema - dac_gamemessages.proto, CMsgPlayerCombatResult.DamageSource.
// Callback 0x48a200 constructs the default instance at 0x12609a0.
#include <string.h>
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgPlayerCombatResult_DamageSource() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgPlayerCombatResult_DamageSourceImpl);
}
}

CMsgPlayerCombatResult_DamageSource::CMsgPlayerCombatResult_DamageSource()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgPlayerCombatResult_DamageSource();
    _cached_size_ = 0;
    memset(&type_, 0, sizeof(type_) + sizeof(entity_id_) + sizeof(rank_) + sizeof(damage_dealt_));
}

CMsgPlayerCombatResult_DamageSource*
CMsgPlayerCombatResult_DamageSource::New(google::protobuf::Arena* arena) const {
    auto* source = new CMsgPlayerCombatResult_DamageSource;
    if (arena)
        arena->Own(source);
    return source;
}
