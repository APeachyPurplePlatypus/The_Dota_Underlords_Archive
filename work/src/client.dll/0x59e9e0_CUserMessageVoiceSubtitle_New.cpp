// src: RTTI - client.dll CUserMessageVoiceSubtitle vftable 0xe0fdd0, slot 2.
// src: schema - usermessages.proto groups player, menu and item as int32 fields.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
// The callback at 0x591430 passes the default instance (0x1141558) to the constructor.
void InitDefaultsCUserMessageVoiceSubtitle()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCUserMessageVoiceSubtitleImpl);
}
}

CUserMessageVoiceSubtitle::CUserMessageVoiceSubtitle() : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageVoiceSubtitle();
    _cached_size_ = 0;
    std::memset(&player_, 0, sizeof(player_) + sizeof(menu_) + sizeof(item_));
}

CUserMessageVoiceSubtitle* CUserMessageVoiceSubtitle::New(google::protobuf::Arena* arena) const
{
    auto* subtitle = new CUserMessageVoiceSubtitle();
    if (arena)
        arena->Own(subtitle);
    return subtitle;
}
