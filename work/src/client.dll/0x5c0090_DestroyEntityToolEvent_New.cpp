// src: RTTI - DestroyEntityToolEvent, client.dll vftable 0xe19840 slot 2.
// src: schema - gametoolevents.proto field 1 is optional int32 ehandle.
#include "pb_tier0_new.h"
#include "gametoolevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gametoolevents_2eproto {
void InitDefaultsDestroyEntityToolEvent()
{
    // The callback at 0x5bd370 constructs the default instance at 0x1141e68.
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsDestroyEntityToolEventImpl);
}
}

DestroyEntityToolEvent::DestroyEntityToolEvent()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_gametoolevents_2eproto::InitDefaultsDestroyEntityToolEvent();

    _cached_size_ = 0;
    ehandle_ = 0;
}

DestroyEntityToolEvent* DestroyEntityToolEvent::New(google::protobuf::Arena* arena) const
{
    auto* event = new DestroyEntityToolEvent;
    if (arena)
        arena->Own(event);
    return event;
}
