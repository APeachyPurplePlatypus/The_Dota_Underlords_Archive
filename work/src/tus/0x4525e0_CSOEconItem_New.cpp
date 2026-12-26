// src: RTTI CSOEconItem slot 3, server.dll 0xe6e060 and client.dll 0xdaac30.
// src: base_gcmessages.proto, protoc 3.5.1. The once callbacks at server
// 0x455450 and client 0x32ce80 initialize the respective default instances
// at 0x125ee60 and 0x1132780 and set their interior_item_ to themselves.
#include "pb_tier0_new.h"
#include "base_gcmessages.pb.h"
#include <google/protobuf/stubs/once.h>
#include <cstring>

namespace protobuf_base_5fgcmessages_2eproto {
void InitDefaultsCSOEconItem() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCSOEconItemImpl);
}
}

CSOEconItem::CSOEconItem() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_base_5fgcmessages_2eproto::InitDefaultsCSOEconItem();

    _cached_size_ = 0;
    const auto zeroBytes = reinterpret_cast<char*>(&original_id_) -
                           reinterpret_cast<char*>(&interior_item_) + sizeof(original_id_);
    std::memset(&interior_item_, 0, zeroBytes);
    quality_ = 4;
    quantity_ = 1;
    level_ = 1;
}

CSOEconItem* CSOEconItem::New(google::protobuf::Arena* arena) const {
    auto* item = new CSOEconItem;
    if (arena)
        arena->Own(item);
    return item;
}
