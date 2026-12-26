// src: RTTI - DestroyEntityToolEvent, server.dll vftable 0xedc710 slot 2.
// src: schema - gametoolevents.proto, optional int32 ehandle.
// InitDefaults callback 0x6dae60 constructs the default at 0x126e3d8.
#include "pb_tier0_new.h"
#include "gametoolevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gametoolevents_2eproto {
void InitDefaultsDestroyEntityToolEvent() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsDestroyEntityToolEventImpl);
}
}

DestroyEntityToolEvent::DestroyEntityToolEvent() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_gametoolevents_2eproto::InitDefaultsDestroyEntityToolEvent();
    _cached_size_ = 0;
    ehandle_ = 0;
}

DestroyEntityToolEvent* DestroyEntityToolEvent::New(google::protobuf::Arena* arena) const {
    auto* event = new DestroyEntityToolEvent;
    if (arena)
        arena->Own(event);
    return event;
}
