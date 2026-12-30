#pragma once

// src: schema - networkbasetypes.proto, protoc 3.5.1 CMsgPlayerInfo lifetime.
// src: RTTI - CMsgPlayerInfo vftable 0xe00c80. Keep the same default-instance
// guard as work/src/tus/0x5233e0_CMsgPlayerInfo_New.cpp (callback 0x524210).
#include "networkbasetypes.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_networkbasetypes_2eproto {
inline void InitDefaultsCMsgPlayerInfo() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgPlayerInfoImpl);
}
}

inline CMsgPlayerInfo::CMsgPlayerInfo() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_networkbasetypes_2eproto::InitDefaultsCMsgPlayerInfo();
    _cached_size_ = 0;
    name_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    const auto scalarBytes = reinterpret_cast<char*>(&ishltv_) - reinterpret_cast<char*>(&xuid_) + sizeof(ishltv_);
    memset(&xuid_, 0, scalarBytes);
}

inline CMsgPlayerInfo::~CMsgPlayerInfo() {
    name_.DestroyNoArena(&google::protobuf::internal::GetEmptyStringAlreadyInited());
}

static_assert(sizeof(CMsgPlayerInfo) == 0x38, "CMsgPlayerInfo size");
