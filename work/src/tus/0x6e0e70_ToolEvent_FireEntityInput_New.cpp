// src: RTTI - ToolEvent_FireEntityInput slot 2, server 0xedb760 and client 0xe187c8.
// src: schema - gametoolevents.proto. The callbacks at server 0x6db130 and client
// 0x5bd640 construct the default instances at 0x126e560 and 0x1142018 respectively.
#include "pb_tier0_new.h"
#include "gametoolevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gametoolevents_2eproto {
void InitDefaultsToolEvent_FireEntityInput() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsToolEvent_FireEntityInputImpl);
}
}

ToolEvent_FireEntityInput::ToolEvent_FireEntityInput() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_gametoolevents_2eproto::InitDefaultsToolEvent_FireEntityInput();
    _cached_size_ = 0;
    input_name_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    input_param_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    memset(&ehandle_, 0, sizeof(ehandle_) + sizeof(clientsideentity_));
}

ToolEvent_FireEntityInput* ToolEvent_FireEntityInput::New(google::protobuf::Arena* arena) const {
    auto* event = new ToolEvent_FireEntityInput;
    if (arena)
        arena->Own(event);
    return event;
}
