// src: RTTI - client.dll CUserMsg_HudError vftable 0xe112e8, slot 2.
// src: schema - usermessages.proto field 1 is optional int32 order_id.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMsg_HudError()
{
    // The flag at 0x118bce8 guards the default instance at 0x11415c0.
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMsg_HudErrorImpl);
}
}

CUserMsg_HudError::CUserMsg_HudError()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMsg_HudError();

    _cached_size_ = 0;
    order_id_ = 0;
}

CUserMsg_HudError* CUserMsg_HudError::New(google::protobuf::Arena* arena) const
{
    auto* result = new CUserMsg_HudError;
    if (arena)
        arena->Own(result);
    return result;
}
