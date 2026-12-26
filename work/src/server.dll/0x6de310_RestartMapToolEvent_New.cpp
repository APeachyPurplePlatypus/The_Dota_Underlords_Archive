// src: RTTI - RestartMapToolEvent, server.dll vftable 0xedc4b8 slot 2.
// src: schema - gametoolevents.proto, empty RestartMapToolEvent message.
#include "pb_tier0_new.h"
#include "gametoolevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gametoolevents_2eproto {
// The callback at 0x6daee0 constructs the default instance at 0x126e2f0.
void InitDefaultsRestartMapToolEvent()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsRestartMapToolEventImpl);
}
}

RestartMapToolEvent::RestartMapToolEvent()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_gametoolevents_2eproto::InitDefaultsRestartMapToolEvent();

    _cached_size_ = 0;
}

RestartMapToolEvent* RestartMapToolEvent::New(google::protobuf::Arena* arena) const
{
    auto* message = new RestartMapToolEvent;
    if (arena)
        arena->Own(message);
    return message;
}
