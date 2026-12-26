// src: RTTI - client.dll CMsgClearEntityDecalsEvent vftable 0xdeef30, slot 2.
// src: schema - gameevents.proto has one optional uint32, flagstoclear.
#include "pb_tier0_new.h"
#include "gameevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gameevents_2eproto {
// src: str - gameevents.pb.cc callback 0x4be110 constructs default instance 0x113c198.
void InitDefaultsCMsgClearEntityDecalsEvent()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClearEntityDecalsEventImpl);
}
}

// src: RTTI - constructor 0x4c0860 used by the default-instance callback.
CMsgClearEntityDecalsEvent::CMsgClearEntityDecalsEvent()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_gameevents_2eproto::InitDefaultsCMsgClearEntityDecalsEvent();

    _cached_size_ = 0;
    flagstoclear_ = 0;
}

// src: RTTI - Message::New(Arena*) const.
CMsgClearEntityDecalsEvent* CMsgClearEntityDecalsEvent::New(google::protobuf::Arena* arena) const
{
    auto* event = new CMsgClearEntityDecalsEvent;
    if (arena)
        arena->Own(event);
    return event;
}
