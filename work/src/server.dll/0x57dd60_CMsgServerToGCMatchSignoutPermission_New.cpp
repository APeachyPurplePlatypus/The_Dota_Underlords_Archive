// src: RTTI - CMsgServerToGCMatchSignoutPermission, vftable 0xe9a4e0 slot 2.
// src: schema - dac_gcmessages_server.proto, five contiguous scalar fields.
#include "pb_tier0_new.h"
#include "dac_gcmessages_server.pb.h"
#include <google/protobuf/stubs/once.h>
#include <cstring>

namespace protobuf_dac_5fgcmessages_5fserver_2eproto {
// The callback at 0x568e40 constructs the default message at 0x1265bc8.
void InitDefaultsCMsgServerToGCMatchSignoutPermission()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgServerToGCMatchSignoutPermissionImpl);
}
}

CMsgServerToGCMatchSignoutPermission::CMsgServerToGCMatchSignoutPermission()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fserver_2eproto::InitDefaultsCMsgServerToGCMatchSignoutPermission();

    _cached_size_ = 0;
    const auto* end = reinterpret_cast<const char*>(&game_mode_ + 1);
    const auto* begin = reinterpret_cast<const char*>(&lobby_id_);
    std::memset(&lobby_id_, 0, end - begin);
}

CMsgServerToGCMatchSignoutPermission* CMsgServerToGCMatchSignoutPermission::New(
    google::protobuf::Arena* arena) const
{
    auto* request = new CMsgServerToGCMatchSignoutPermission;
    if (arena)
        arena->Own(request);
    return request;
}
