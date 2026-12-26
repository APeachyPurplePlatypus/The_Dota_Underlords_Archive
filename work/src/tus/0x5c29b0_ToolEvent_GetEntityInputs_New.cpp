// src: RTTI - client.dll vftable 0xe19458, slot 2.
// src: schema - gametoolevents.proto, ToolEvent_GetEntityInputs.
// InitDefaults callback 0x5bd5c0 constructs and registers the default
// instance at 0x1141e88, excluded by the constructor's recursion check.
#include "pb_tier0_new.h"
#include "gametoolevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gametoolevents_2eproto {
void InitDefaultsToolEvent_GetEntityInputs() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsToolEvent_GetEntityInputsImpl);
}
}

ToolEvent_GetEntityInputs::ToolEvent_GetEntityInputs()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_gametoolevents_2eproto::InitDefaultsToolEvent_GetEntityInputs();
    _cached_size_ = 0;
    memset(&ehandle_, 0, sizeof(ehandle_) + sizeof(clientsideentity_));
}

ToolEvent_GetEntityInputs* ToolEvent_GetEntityInputs::New(google::protobuf::Arena* arena) const {
    auto* request = new ToolEvent_GetEntityInputs;
    if (arena)
        arena->Own(request);
    return request;
}
