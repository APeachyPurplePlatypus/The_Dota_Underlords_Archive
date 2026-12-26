// src: RTTI - CUserMessageCurrentTimescale vftable 0xe107f8, slot 2.
// src: schema - usermessages.proto has one optional float, current.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
// The callback at 0x590e80 constructs the default instance at 0x1141b60.
void InitDefaultsCUserMessageCurrentTimescale()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageCurrentTimescaleImpl);
}
}

CUserMessageCurrentTimescale::CUserMessageCurrentTimescale()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageCurrentTimescale();

    _cached_size_ = 0;
    current_ = 0.0f;
}

CUserMessageCurrentTimescale* CUserMessageCurrentTimescale::New(google::protobuf::Arena* arena) const
{
    auto* message = new CUserMessageCurrentTimescale;
    if (arena)
        arena->Own(message);
    return message;
}
