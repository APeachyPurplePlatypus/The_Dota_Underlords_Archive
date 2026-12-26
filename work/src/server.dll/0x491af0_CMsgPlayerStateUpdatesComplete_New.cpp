// src: RTTI - server.dll CMsgPlayerStateUpdatesComplete vftable 0xe82910, slot 2.
// src: schema - dac_gamemessages.proto declares an empty completion message.
#include "pb_tier0_new.h"
#include "dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
// Callback 0x489cb0 constructs the default instance at 0x12614c8.
void InitDefaultsCMsgPlayerStateUpdatesComplete()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCMsgPlayerStateUpdatesCompleteImpl);
}
}

CMsgPlayerStateUpdatesComplete::CMsgPlayerStateUpdatesComplete()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgPlayerStateUpdatesComplete();
    _cached_size_ = 0;
}

CMsgPlayerStateUpdatesComplete* CMsgPlayerStateUpdatesComplete::New(
    google::protobuf::Arena* arena) const
{
    auto* message = new CMsgPlayerStateUpdatesComplete();
    if (arena)
        arena->Own(message);
    return message;
}
