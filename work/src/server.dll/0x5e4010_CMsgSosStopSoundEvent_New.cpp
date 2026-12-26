// src: RTTI - server.dll vftable 0xeb2550, slot 2, CMsgSosStopSoundEvent.
// src: schema - gameevents.proto, soundevent_guid is the only field.
#include "pb_tier0_new.h"
#include "gameevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gameevents_2eproto {
// src: str - gameevents.pb.cc callback 0x5dd120 initializes the instance at 0x1268398.
void InitDefaultsCMsgSosStopSoundEvent()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSosStopSoundEventImpl);
}
}

// src: RTTI - constructor 0x5e3f80 also used by the default-instance callback.
CMsgSosStopSoundEvent::CMsgSosStopSoundEvent()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_gameevents_2eproto::InitDefaultsCMsgSosStopSoundEvent();

    _cached_size_ = 0;
    soundevent_guid_ = 0;
}

// src: RTTI - CMsgSosStopSoundEvent, Message::New(Arena*) const.
CMsgSosStopSoundEvent* CMsgSosStopSoundEvent::New(google::protobuf::Arena* arena) const
{
    auto* event = new CMsgSosStopSoundEvent;
    if (arena)
        arena->Own(event);
    return event;
}
