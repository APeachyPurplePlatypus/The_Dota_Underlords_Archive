// src: RTTI - client.dll vftable 0xdee580, slot 2, New(Arena*).
// src: schema - gameevents.proto, three consecutive uint32 fields.
#include "pb_tier0_new.h"
#include "gameevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gameevents_2eproto {
// Callback 0x4be150 initializes the default instance at 0x113c068.
void InitDefaultsCMsgClearDecalsForSkeletonInstanceEvent()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCMsgClearDecalsForSkeletonInstanceEventImpl);
}
}

CMsgClearDecalsForSkeletonInstanceEvent::CMsgClearDecalsForSkeletonInstanceEvent()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_gameevents_2eproto::InitDefaultsCMsgClearDecalsForSkeletonInstanceEvent();
    _cached_size_ = 0;
    std::memset(&flagstoclear_, 0, sizeof(flagstoclear_) + sizeof(entityhandleindex_) +
                                    sizeof(skeletoninstancehash_));
}

CMsgClearDecalsForSkeletonInstanceEvent* CMsgClearDecalsForSkeletonInstanceEvent::New(
    google::protobuf::Arena* arena) const
{
    auto* event = new CMsgClearDecalsForSkeletonInstanceEvent();
    if (arena)
        arena->Own(event);
    return event;
}
