// src: RTTI - ToolEvent_GetEntityInfo, vftable slot 2 at client 0xe19030 and server 0xedbef8.
// src: schema - gametoolevents.proto, ehandle and clientsideentity.
// The initialization callbacks (client 0x5bd430, server 0x6daf20) construct the
// default instances excluded below (client 0x1141ff8, server 0x126e540).
#include "pb_tier0_new.h"
#include "../../protos/gen/gametoolevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gametoolevents_2eproto {
void InitDefaultsToolEvent_GetEntityInfo() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsToolEvent_GetEntityInfoImpl);
}
}

ToolEvent_GetEntityInfo::ToolEvent_GetEntityInfo()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_gametoolevents_2eproto::InitDefaultsToolEvent_GetEntityInfo();
    _cached_size_ = 0;
    std::memset(&ehandle_, 0, sizeof(ehandle_) + sizeof(clientsideentity_));
}

ToolEvent_GetEntityInfo* ToolEvent_GetEntityInfo::New(google::protobuf::Arena* arena) const {
    auto* request = new ToolEvent_GetEntityInfo;
    if (arena)
        arena->Own(request);
    return request;
}
