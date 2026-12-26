// src: RTTI - CClientMsg_RotateAnchor, server.dll vftable 0xe73ce8 slot 2.
// src: schema - clientmessages.proto, optional float angle = 1.
#include "pb_tier0_new.h"
#include "clientmessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_clientmessages_2eproto {
// The callback at 0x480340 constructs the default instance at 0x125fa00.
void InitDefaultsCClientMsg_RotateAnchor()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCClientMsg_RotateAnchorImpl);
}
}

CClientMsg_RotateAnchor::CClientMsg_RotateAnchor()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_clientmessages_2eproto::InitDefaultsCClientMsg_RotateAnchor();

    angle_ = 0.0f;
    _cached_size_ = 0;
}

CClientMsg_RotateAnchor* CClientMsg_RotateAnchor::New(google::protobuf::Arena* arena) const
{
    auto* message = new CClientMsg_RotateAnchor;
    if (arena)
        arena->Own(message);
    return message;
}
