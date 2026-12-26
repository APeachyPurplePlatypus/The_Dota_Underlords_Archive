// src: RTTI - server.dll CSODACServerDynamicLobby vftable 0xe9ae40, slot 3 (New without arena).
// src: schema - dac_gcmessages_server.proto, repeated left_account_ids and lobby_id.
#include "pb_tier0_new.h"
#include "dac_gcmessages_server.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fserver_2eproto {
// src: str - callback 0x567880 names dac_gcmessages_server.pb.cc and constructs the default at 0x12651c8.
void InitDefaultsCSODACServerDynamicLobby()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCSODACServerDynamicLobbyImpl);
}
}

CSODACServerDynamicLobby::CSODACServerDynamicLobby() : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fserver_2eproto::InitDefaultsCSODACServerDynamicLobby();

    _cached_size_ = 0;
    lobby_id_ = 0;
}

CSODACServerDynamicLobby* CSODACServerDynamicLobby::New(google::protobuf::Arena* arena) const
{
    auto* lobby = new CSODACServerDynamicLobby;
    if (arena)
        arena->Own(lobby);
    return lobby;
}
