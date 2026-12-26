// src: RTTI - CMsgSetItemPositions vtable at client.dll 0xdaaf50.
// src: schema - base_gcmessages.proto, repeated ItemPosition item_positions.
#include "pb_tier0_new.h"
#include "base_gcmessages.pb.h"
#include <google/protobuf/stubs/once.h>

// The constructor and New share the once flag for the default object.
// client.dll 0x32d570 initializes ItemPosition before the outer message.
namespace protobuf_base_5fgcmessages_2eproto {
void InitDefaultsCMsgSetItemPositions()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCMsgSetItemPositionsImpl);
}
}

CMsgSetItemPositions::CMsgSetItemPositions() : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_base_5fgcmessages_2eproto::InitDefaultsCMsgSetItemPositions();
    _cached_size_ = 0;
}

CMsgSetItemPositions* CMsgSetItemPositions::New(google::protobuf::Arena* arena) const
{
    auto* positions = new CMsgSetItemPositions();
    if (arena != nullptr)
        arena->Own(positions);
    return positions;
}
