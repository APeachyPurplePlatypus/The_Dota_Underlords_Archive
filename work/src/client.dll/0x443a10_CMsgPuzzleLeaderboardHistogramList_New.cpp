// src: RTTI - client.dll vtable 0xdd44f8, slot 2 takes an Arena.
// src: schema - dac_gcmessages_common.proto, repeated leaderboard_histograms.
#include "pb_tier0_new.h"
#include "dac_gcmessages_common.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fcommon_2eproto {
void InitDefaultsCMsgPuzzleLeaderboardHistogramList()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCMsgPuzzleLeaderboardHistogramListImpl);
}
}

CMsgPuzzleLeaderboardHistogramList::CMsgPuzzleLeaderboardHistogramList()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fcommon_2eproto::InitDefaultsCMsgPuzzleLeaderboardHistogramList();
    _cached_size_ = 0;
}

CMsgPuzzleLeaderboardHistogramList* CMsgPuzzleLeaderboardHistogramList::New(
    google::protobuf::Arena* arena) const
{
    auto* list = new CMsgPuzzleLeaderboardHistogramList();
    if (arena)
        arena->Own(list);
    return list;
}
