// src: RTTI CMsgIndividualPostMatchStats, slot 3 at server vtable 0xe83808
// and client vtable 0xdc1018. InitDefaults callbacks 0x48b7b0 and 0x36a180
// construct the default instances at 0x12615b0 and 0x1135020 respectively.
// src: dac_gamemessages.proto, protoc 3.5.1.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>
#include <cstring>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgIndividualPostMatchStats() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgIndividualPostMatchStatsImpl);
}
}

CMsgIndividualPostMatchStats::CMsgIndividualPostMatchStats() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgIndividualPostMatchStats();

    _cached_size_ = 0;
    const auto fieldBytes = reinterpret_cast<char*>(&underlord_build_id_) -
                            reinterpret_cast<char*>(&individual_rank_update_) + sizeof(underlord_build_id_);
    std::memset(&individual_rank_update_, 0, fieldBytes);
}

CMsgIndividualPostMatchStats* CMsgIndividualPostMatchStats::New(google::protobuf::Arena* arena) const {
    auto* result = new CMsgIndividualPostMatchStats;
    if (arena)
        arena->Own(result);
    return result;
}
