// src: RTTI - client.dll vftable 0xdeeb48, slot 2, CMsgClearWorldDecalsEvent.
// src: schema - gameevents.proto declares a single optional uint32 flagstoclear.
#include "pb_tier0_new.h"
#include "gameevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gameevents_2eproto {
// src: str - gameevents.pb.cc callback 0x4be0d0 constructs the default at 0x113be30.
void InitDefaultsCMsgClearWorldDecalsEvent()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(initialized);
    google::protobuf::GoogleOnceInit(&initialized, &InitDefaultsCMsgClearWorldDecalsEventImpl);
}
}

// src: RTTI - constructor 0x4c0490 installs the same vftable.
CMsgClearWorldDecalsEvent::CMsgClearWorldDecalsEvent()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_gameevents_2eproto::InitDefaultsCMsgClearWorldDecalsEvent();

    _cached_size_ = 0;
    flagstoclear_ = 0;
}

CMsgClearWorldDecalsEvent* CMsgClearWorldDecalsEvent::New(google::protobuf::Arena* arena) const
{
    auto* decals = new CMsgClearWorldDecalsEvent;
    if (arena)
        arena->Own(decals);
    return decals;
}
