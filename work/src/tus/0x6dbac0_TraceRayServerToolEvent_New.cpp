// src: RTTI - server.dll vftable 0xedc8a0 slot 2, New(Arena*).
// src: schema - gametoolevents.proto, TraceRayServerToolEvent.
// Callback 0x6daca0 constructs the default at 0x126e308 and binds both
// endpoints to the CMsgVector default at 0x126aa00.
#include "pb_tier0_new.h"
#include "../../protos/gen/gametoolevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gametoolevents_2eproto {
void InitDefaultsTraceRayServerToolEvent() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsTraceRayServerToolEventImpl);
}
}

TraceRayServerToolEvent::TraceRayServerToolEvent()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_gametoolevents_2eproto::InitDefaultsTraceRayServerToolEvent();
    _cached_size_ = 0;
    memset(&start_, 0, sizeof(start_) + sizeof(end_));
}

TraceRayServerToolEvent*
TraceRayServerToolEvent::New(google::protobuf::Arena* arena) const {
    auto* event = new TraceRayServerToolEvent;
    if (arena)
        arena->Own(event);
    return event;
}
