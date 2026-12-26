// src: RTTI - server.dll CMsgTEPlayerDecal vftable 0xecfad0, slot 2.
// src: schema - te.proto, CMsgTEPlayerDecal.
// Callback 0x6917d0 constructs the default instance at 0x126cbf0 and
// sets its origin to the CMsgVector default instance.
#include "pb_tier0_new.h"
#include "../../protos/gen/te.pb.h"
#include <google/protobuf/stubs/once.h>
#include <cstring>

namespace protobuf_te_2eproto {
void InitDefaultsCMsgTEPlayerDecal() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgTEPlayerDecalImpl);
}
}

CMsgTEPlayerDecal::CMsgTEPlayerDecal() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_te_2eproto::InitDefaultsCMsgTEPlayerDecal();
    _cached_size_ = 0;
    // te.pb.cc SharedCtor clears the contiguous fields from origin through entity.
    std::memset(&origin_, 0, sizeof(origin_) + sizeof(player_) + sizeof(entity_));
}

CMsgTEPlayerDecal* CMsgTEPlayerDecal::New(google::protobuf::Arena* arena) const {
    auto* decal = new CMsgTEPlayerDecal;
    if (arena)
        arena->Own(decal);
    return decal;
}
