// src: RTTI - client.dll vftable 0xdc48f0, slot 3.
// src: schema - dac_gcmessages_client.proto, CMsgClientToGCHandleItemPurchase.
// Callback 0x3e28d0 constructs the default instance at 0x11360d0,
// which the constructor checks to avoid recursive initialization.
#include "pb_tier0_new.h"
#include <cstring>
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgClientToGCHandleItemPurchase() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientToGCHandleItemPurchaseImpl);
}
}

CMsgClientToGCHandleItemPurchase::CMsgClientToGCHandleItemPurchase()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgClientToGCHandleItemPurchase();
    _cached_size_ = 0;
    std::memset(&store_info_ios_, 0,
        reinterpret_cast<char*>(&platform_) - reinterpret_cast<char*>(&store_info_ios_) + sizeof(platform_));
}

CMsgClientToGCHandleItemPurchase*
CMsgClientToGCHandleItemPurchase::New(google::protobuf::Arena* arena) const {
    auto* purchase = new CMsgClientToGCHandleItemPurchase;
    if (arena)
        arena->Own(purchase);
    return purchase;
}
