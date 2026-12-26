// src: RTTI - ToolEvent_SFMToolActiveStateChanged, slot 2 at client.dll
// vftable 0xe18ea0 and server.dll vftable 0xedbd68.
// src: schema - gametoolevents.proto, optional bool isactive.
// InitDefaults callbacks 0x5bd6c0 (client) and 0x6db1b0 (server) construct
// the guarded default instances at 0x1141d68 and 0x126e2b0 respectively.
#include "pb_tier0_new.h"
#include "gametoolevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gametoolevents_2eproto {
void InitDefaultsToolEvent_SFMToolActiveStateChanged() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsToolEvent_SFMToolActiveStateChangedImpl);
}
}

ToolEvent_SFMToolActiveStateChanged::ToolEvent_SFMToolActiveStateChanged()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_gametoolevents_2eproto::InitDefaultsToolEvent_SFMToolActiveStateChanged();
    _cached_size_ = 0;
    isactive_ = false;
}

ToolEvent_SFMToolActiveStateChanged*
ToolEvent_SFMToolActiveStateChanged::New(google::protobuf::Arena* arena) const {
    auto* event = new ToolEvent_SFMToolActiveStateChanged;
    if (arena)
        arena->Own(event);
    return event;
}
