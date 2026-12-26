// src: RTTI - client.dll ToolTraceRayResult vftable 0xe19778, slot 2.
// src: schema - gametoolevents.proto, with both vectors stored as message pointers.
#include "pb_tier0_new.h"
#include <cstddef>
#include <cstring>
#include "gametoolevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gametoolevents_2eproto {
// The callback at 0x5bd250 initializes both vectors of the default at 0x1141dc0.
void InitDefaultsToolTraceRayResult()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsToolTraceRayResultImpl);
}
}

ToolTraceRayResult::ToolTraceRayResult()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_gametoolevents_2eproto::InitDefaultsToolTraceRayResult();

    _cached_size_ = 0;
    std::memset(&impact_, 0, offsetof(ToolTraceRayResult, ehandle_) + sizeof(ehandle_) -
                              offsetof(ToolTraceRayResult, impact_));
}

ToolTraceRayResult* ToolTraceRayResult::New(google::protobuf::Arena* arena) const
{
    auto* result = new ToolTraceRayResult;
    if (arena)
        arena->Own(result);
    return result;
}
