// src: RTTI - server.dll vftable 0xe9a5a8, slot 2, CServerLobbyData_GameModifiers.
// src: schema - dac_gcmessages_server.proto, CServerLobbyData_GameModifiers.
#include "pb_tier0_new.h"
#include "dac_gcmessages_server.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fserver_2eproto {
void InitDefaultsCServerLobbyData_GameModifiers()
{
    // Callback 0x5677f0 constructs the default instance at 0x1265348.
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCServerLobbyData_GameModifiersImpl);
}
}

CServerLobbyData_GameModifiers::CServerLobbyData_GameModifiers()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fserver_2eproto::InitDefaultsCServerLobbyData_GameModifiers();

    _cached_size_ = 0;
    game_modifiers_ = nullptr;
}

CServerLobbyData_GameModifiers*
CServerLobbyData_GameModifiers::New(google::protobuf::Arena* arena) const
{
    auto* modifiers = new CServerLobbyData_GameModifiers;
    if (arena)
        arena->Own(modifiers);
    return modifiers;
}
