// src: RTTI - client.dll CMsgPlayerInfo vftable 0xe00c80, slot 3.
// src: schema - networkbasetypes.proto, protoc 3.5.1.
// Callback 0x524210 constructs the same default instance (0x113e5d8)
// that the constructor excludes from recursive initialization.
#include "pb_tier0_new.h"
#include "networkbasetypes.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_networkbasetypes_2eproto {
void InitDefaultsCMsgPlayerInfo() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgPlayerInfoImpl);
}
}

CMsgPlayerInfo::CMsgPlayerInfo() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_networkbasetypes_2eproto::InitDefaultsCMsgPlayerInfo();
    _cached_size_ = 0;
    name_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    memset(&xuid_, 0, reinterpret_cast<char*>(&ishltv_) -
                      reinterpret_cast<char*>(&xuid_) + sizeof(ishltv_));
}

CMsgPlayerInfo* CMsgPlayerInfo::New(google::protobuf::Arena* arena) const {
    auto* info = new CMsgPlayerInfo;
    if (arena)
        arena->Own(info);
    return info;
}
