// src: RTTI - CMsgPlayerSignoutData_ChatStats vtable 0xe9f958, slot 2.
// src: schema - dac_gcmessages_server.proto, CMsgPlayerSignoutData.ChatStats.
#include "pb_tier0_new.h"
#include "dac_gcmessages_server.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fserver_2eproto {
// src: str - 0x568650 names dac_gcmessages_server.pb.cc and constructs the default at 0x1264fa0.
void InitDefaultsCMsgPlayerSignoutData_ChatStats()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCMsgPlayerSignoutData_ChatStatsImpl);
}
}

// src: RTTI - 0x579150 installs the ChatStats vtable and tests the default instance.
CMsgPlayerSignoutData_ChatStats::CMsgPlayerSignoutData_ChatStats() : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fserver_2eproto::InitDefaultsCMsgPlayerSignoutData_ChatStats();

    _cached_size_ = 0;
    memset(&yo_count_, 0, sizeof(yo_count_) + sizeof(chat_line_count_) + sizeof(combat_line_count_));
}

// src: RTTI - ChatStats::New(Arena*), ownership registered through 0x208f10.
CMsgPlayerSignoutData_ChatStats* CMsgPlayerSignoutData_ChatStats::New(google::protobuf::Arena* arena) const
{
    auto* stats = new CMsgPlayerSignoutData_ChatStats();
    if (arena)
        arena->Own(stats);
    return stats;
}
