// src: RTTI - CUserMessageAmmoDenied vftable 0xed6e50, slot 2 in server.dll.
// src: schema - usermessages.proto, optional uint32 ammo_id (field 1).
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
// The once flag at 0x12b32c8 guards the default instance at 0x126dbf0.
void InitDefaultsCUserMessageAmmoDenied()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageAmmoDeniedImpl);
}
}

CUserMessageAmmoDenied::CUserMessageAmmoDenied()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageAmmoDenied();

    _cached_size_ = 0;
    ammo_id_ = 0;
}

CUserMessageAmmoDenied* CUserMessageAmmoDenied::New(google::protobuf::Arena* arena) const
{
    auto* message = new CUserMessageAmmoDenied;
    if (arena)
        arena->Own(message);
    return message;
}
