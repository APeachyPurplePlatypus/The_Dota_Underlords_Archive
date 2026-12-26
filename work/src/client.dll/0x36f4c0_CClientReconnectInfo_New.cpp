// src: RTTI - client.dll CClientReconnectInfo vftable 0xdc0a90 slot 2.
// src: schema - dac_gamemessages.proto, two 64-bit IDs and four 32-bit values.
#include <cstring>
#include "pb_tier0_new.h"
#include "dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCClientReconnectInfo()
{
    // Callback 0x368690 constructs the default instance at 0x1135308.
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCClientReconnectInfoImpl);
}
}

CClientReconnectInfo::CClientReconnectInfo()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCClientReconnectInfo();

    _cached_size_ = 0;
    // protoc clears the six contiguous scalar fields together.
    std::memset(&server_steam_id_, 0, sizeof(server_steam_id_) + sizeof(lobby_id_) +
        sizeof(time_updated_) + sizeof(udp_connect_ip_) + sizeof(udp_connect_port_) +
        sizeof(compatibility_version_));
}

CClientReconnectInfo* CClientReconnectInfo::New(google::protobuf::Arena* arena) const
{
    auto* info = new CClientReconnectInfo;
    if (arena)
        arena->Own(info);
    return info;
}
