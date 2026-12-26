// src: RTTI - client.dll CMsgSynergy vftable 0xdc1720, slot 2.
// src: schema - dac_gamemessages.proto, keyword and two unique unit counts.
#include "pb_tier0_new.h"
#include "dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
// The callback at 0x369480 constructs the default instance at 0x1135368.
void InitDefaultsCMsgSynergy()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCMsgSynergyImpl);
}
}

CMsgSynergy::CMsgSynergy() : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgSynergy();
    _cached_size_ = 0;
    std::memset(&keyword_, 0, sizeof(keyword_) + sizeof(unique_unit_count_) +
                                 sizeof(bench_additional_unique_unit_count_));
}

CMsgSynergy* CMsgSynergy::New(google::protobuf::Arena* arena) const
{
    auto* synergy = new CMsgSynergy();
    if (arena)
        arena->Own(synergy);
    return synergy;
}
