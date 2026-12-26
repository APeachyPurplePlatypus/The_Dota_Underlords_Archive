// src: RTTI - client.dll 0xe18f68 slot 3, ToolEvent_SFMRecordingStateChanged.
// src: schema - gametoolevents.proto. Callback 0x5bd680 initializes the
// default instance at 0x1141cf8, also checked here to prevent recursion.
#include "pb_tier0_new.h"
#include "gametoolevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gametoolevents_2eproto {
void InitDefaultsToolEvent_SFMRecordingStateChanged() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsToolEvent_SFMRecordingStateChangedImpl);
}
}

ToolEvent_SFMRecordingStateChanged::ToolEvent_SFMRecordingStateChanged()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_gametoolevents_2eproto::InitDefaultsToolEvent_SFMRecordingStateChanged();
    _cached_size_ = 0;
    isrecording_ = false;
}

ToolEvent_SFMRecordingStateChanged*
ToolEvent_SFMRecordingStateChanged::New(google::protobuf::Arena* arena) const {
    auto* event = new ToolEvent_SFMRecordingStateChanged;
    if (arena)
        arena->Own(event);
    return event;
}
