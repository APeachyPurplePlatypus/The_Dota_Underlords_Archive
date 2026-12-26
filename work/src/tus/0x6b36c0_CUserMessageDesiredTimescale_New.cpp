// src: RTTI - CUserMessageDesiredTimescale slot 2, server 0xed3648 and client 0xe10f00.
// src: schema - usermessages.proto, four consecutive float fields.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {

// The callbacks construct the default instance checked below.
// Server 0x6aeb20 initializes 0x126def8, client 0x590ec0 initializes 0x1141a48.
void InitDefaultsCUserMessageDesiredTimescale()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageDesiredTimescaleImpl);
}

} // namespace protobuf_usermessages_2eproto

CUserMessageDesiredTimescale::CUserMessageDesiredTimescale()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageDesiredTimescale();

    _cached_size_ = 0;
    memset(&desired_, 0, sizeof(*this) - offsetof(CUserMessageDesiredTimescale, desired_));
}

CUserMessageDesiredTimescale* CUserMessageDesiredTimescale::New(google::protobuf::Arena* arena) const
{
    auto* message = new CUserMessageDesiredTimescale;
    if (arena)
        arena->Own(message);
    return message;
}
