// src: schema - dac_gcmessages_server.proto, PuzzleResultsResponse field 1.
// The nested list in dac_gcmessages_common.proto owns the repeated histograms.
#include "pb_boundary_v4.h"
#include "../../protos/split/dac_gcmessages_server.pb.cc"

namespace protobuf_dac_5fgcmessages_5fcommon_2eproto {
void InitDefaultsCMsgPuzzleLeaderboardHistogramList() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgPuzzleLeaderboardHistogramListImpl);
}
}

CMsgPuzzleLeaderboardHistogramList::CMsgPuzzleLeaderboardHistogramList()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fcommon_2eproto::InitDefaultsCMsgPuzzleLeaderboardHistogramList();
    _cached_size_ = 0;
}
