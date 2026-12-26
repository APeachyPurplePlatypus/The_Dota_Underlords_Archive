// src: RTTI - server.dll vftable 0xedbca0, slot 2, DestroyAllEntitiesToolEvent.
// src: schema - gametoolevents.proto declares a message with no fields.
#include "pb_tier0_new.h"
#include "gametoolevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gametoolevents_2eproto {
// The callback at 0x6daea0 constructs the default instance at 0x126e418.
void InitDefaultsDestroyAllEntitiesToolEvent()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsDestroyAllEntitiesToolEventImpl);
}
}

DestroyAllEntitiesToolEvent::DestroyAllEntitiesToolEvent()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_gametoolevents_2eproto::InitDefaultsDestroyAllEntitiesToolEvent();

    _cached_size_ = 0;
}

DestroyAllEntitiesToolEvent* DestroyAllEntitiesToolEvent::New(google::protobuf::Arena* arena) const
{
    auto* event = new DestroyAllEntitiesToolEvent;
    if (arena != nullptr)
        arena->Own(event);
    return event;
}
