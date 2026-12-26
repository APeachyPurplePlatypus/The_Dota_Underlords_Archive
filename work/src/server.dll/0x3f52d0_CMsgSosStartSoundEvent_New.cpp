// src: RTTI - server.dll CMsgSosStartSoundEvent vftable 0xeb22f8,
// slot 3 is the parameterless New() defined in the generated header.
// src: schema - gameevents.proto, fields 1 through 6.
#include "pb_tier0_new.h"
#include "gameevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gameevents_2eproto {
// The callback at 0x5dd0e0 initializes the default instance at 0x1268340.
void InitDefaultsCMsgSosStartSoundEvent()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSosStartSoundEventImpl);
}
}

CMsgSosStartSoundEvent::CMsgSosStartSoundEvent()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_gameevents_2eproto::InitDefaultsCMsgSosStartSoundEvent();

    _cached_size_ = 0;
    packed_params_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    // The five numeric fields form one contiguous range in the generated layout.
    const auto numericSize = offsetof(CMsgSosStartSoundEvent, start_time_)
                           - offsetof(CMsgSosStartSoundEvent, soundevent_guid_) + sizeof(start_time_);
    std::memset(&soundevent_guid_, 0, numericSize);
}

CMsgSosStartSoundEvent* CMsgSosStartSoundEvent::New(google::protobuf::Arena* arena) const
{
    auto* event = new CMsgSosStartSoundEvent;
    if (arena)
        arena->Own(event);
    return event;
}
