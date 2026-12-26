// src: RTTI - server.dll CProtoItemSocket_Empty vftable 0xea37a0, slot 2.
// src: schema - econ_gcmessages.proto, CProtoItemSocket_Empty.
// The once callback at 0x59f150 constructs the default instance at 0x12674c8
// and assigns the parent socket's default instance to its socket field.
#include "pb_tier0_new.h"
#include "econ_gcmessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_econ_5fgcmessages_2eproto {
void InitDefaultsCProtoItemSocket_Empty() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCProtoItemSocket_EmptyImpl);
}
}

CProtoItemSocket_Empty::CProtoItemSocket_Empty() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_econ_5fgcmessages_2eproto::InitDefaultsCProtoItemSocket_Empty();
    _cached_size_ = 0;
    socket_ = nullptr;
}

CProtoItemSocket_Empty* CProtoItemSocket_Empty::New(google::protobuf::Arena* arena) const {
    auto* empty = new CProtoItemSocket_Empty;
    if (arena)
        arena->Own(empty);
    return empty;
}
