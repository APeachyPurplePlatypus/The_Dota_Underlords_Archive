// src: RTTI - CEntityMessageDoSpark slot 2, server vftable 0xed73c8 and client 0xe14af0.
// src: schema - usermessages.proto, CEntityMessageDoSpark.
// The once callbacks construct the defaults checked below (server 0x6af790
// initializes 0x126db60, client 0x591b30 initializes 0x1141670).
#include <cstring>
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCEntityMessageDoSpark() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCEntityMessageDoSparkImpl);
}
}

CEntityMessageDoSpark::CEntityMessageDoSpark()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCEntityMessageDoSpark();
    _cached_size_ = 0;
    std::memset(&origin_, 0, reinterpret_cast<char*>(&duration_) -
                              reinterpret_cast<char*>(&origin_) + sizeof(duration_));
}

CEntityMessageDoSpark* CEntityMessageDoSpark::New(google::protobuf::Arena* arena) const {
    auto* spark = new CEntityMessageDoSpark;
    if (arena)
        arena->Own(spark);
    return spark;
}
