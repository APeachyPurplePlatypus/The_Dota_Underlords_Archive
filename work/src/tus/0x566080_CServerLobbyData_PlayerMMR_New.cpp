// src: RTTI - server.dll vftable 0xe9b868, slot 3.
// src: schema - dac_gcmessages_server.proto, CServerLobbyData.PlayerMMR.
// The once callback at 0x567730 constructs the default instance at 0x1265440.
#include "pb_tier0_new.h"
#include "../../protos/gen/dac_gcmessages_server.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fserver_2eproto {
void InitDefaultsCServerLobbyData_PlayerMMR() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCServerLobbyData_PlayerMMRImpl);
}
}

CServerLobbyData_PlayerMMR::CServerLobbyData_PlayerMMR()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fserver_2eproto::InitDefaultsCServerLobbyData_PlayerMMR();
    _cached_size_ = 0;
    ::memset(&lords_elo_k_duos_, 0,
             reinterpret_cast<char*>(&duos_mmr_level_score_change_mult_) -
             reinterpret_cast<char*>(&lords_elo_k_duos_) + sizeof(duos_mmr_level_score_change_mult_));
}

CServerLobbyData_PlayerMMR* CServerLobbyData_PlayerMMR::New(google::protobuf::Arena* arena) const {
    auto* mmr = new CServerLobbyData_PlayerMMR;
    if (arena)
        arena->Own(mmr);
    return mmr;
}
