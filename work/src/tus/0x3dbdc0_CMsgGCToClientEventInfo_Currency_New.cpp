// src: RTTI - client.dll vftable 0xdc7a28 slot 3, CMsgGCToClientEventInfo_Currency.
// src: schema - dac_gcmessages_client.proto, CMsgGCToClientEventInfo.Currency.
// Callback 0x3e06e0 constructs the default currency at 0x1136708.
#include "pb_tier0_new.h"
#include "dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgGCToClientEventInfo_Currency() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(
        &once, &InitDefaultsCMsgGCToClientEventInfo_CurrencyImpl);
}
}

CMsgGCToClientEventInfo_Currency::CMsgGCToClientEventInfo_Currency()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgGCToClientEventInfo_Currency();
    _cached_size_ = 0;
    memset(&currency_id_, 0, sizeof(currency_id_) + sizeof(balance_));
}

CMsgGCToClientEventInfo_Currency*
CMsgGCToClientEventInfo_Currency::New(google::protobuf::Arena* arena) const {
    auto* currency = new CMsgGCToClientEventInfo_Currency;
    if (arena)
        arena->Own(currency);
    return currency;
}
