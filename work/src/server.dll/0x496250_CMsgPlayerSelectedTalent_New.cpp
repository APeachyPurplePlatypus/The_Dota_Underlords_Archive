// src: RTTI - server.dll vtable 0xe83998, slot 2 is New(Arena*).
// src: schema - dac_gamemessages.proto, CMsgPlayerSelectedTalent.
#include "pb_tier0_new.h"
#include "dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
// src: str - callback 0x48a1c0 names dac_gamemessages.pb.cc and constructs the default at 0x125fd58.
void InitDefaultsCMsgPlayerSelectedTalent()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCMsgPlayerSelectedTalentImpl);
}
}

// src: RTTI - constructor 0x496130 installs the same vtable and checks the same default instance.
CMsgPlayerSelectedTalent::CMsgPlayerSelectedTalent() : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgPlayerSelectedTalent();
    _cached_size_ = 0;
    memset(&player_slot_, 0, sizeof(player_slot_) + sizeof(talent_itemdef_index_) + sizeof(notification_id_));
}

// src: RTTI - CMsgPlayerSelectedTalent, arena ownership via 0x208f10.
CMsgPlayerSelectedTalent* CMsgPlayerSelectedTalent::New(google::protobuf::Arena* arena) const
{
    auto* selection = new CMsgPlayerSelectedTalent();
    if (arena)
        arena->Own(selection);
    return selection;
}
