// src: RTTI - client.dll CMsgPlayerInfo vftable 0xe00c80, slot 3.
// src: schema - networkbasetypes.proto, protoc 3.5.1.
// Callback 0x524210 constructs the same default instance (0x113e5d8)
// that the constructor excludes from recursive initialization.
#include "pb_tier0_new.h"
#include "../../include/source2/client_player_info.h"

CMsgPlayerInfo* CMsgPlayerInfo::New(google::protobuf::Arena* arena) const {
    auto* info = new CMsgPlayerInfo;
    if (arena)
        arena->Own(info);
    return info;
}
