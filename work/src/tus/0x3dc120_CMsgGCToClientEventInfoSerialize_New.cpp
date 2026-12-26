// src: RTTI - client.dll CMsgGCToClientEventInfoSerialize vftable 0xdc42b0, slot 3.
// src: schema - dac_gcmessages_client.proto. The callback at 0x3e0cf0 constructs
// the default instance at 0x11369a8 and sets its event_info child.
#include "pb_tier0_new.h"
#include "../../protos/gen/dac_gcmessages_client.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fclient_2eproto {
void InitDefaultsCMsgGCToClientEventInfoSerialize() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgGCToClientEventInfoSerializeImpl);
}
}

CMsgGCToClientEventInfoSerialize::CMsgGCToClientEventInfoSerialize()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fclient_2eproto::InitDefaultsCMsgGCToClientEventInfoSerialize();
    _cached_size_ = 0;
    const auto length = reinterpret_cast<char*>(&account_id_) -
                        reinterpret_cast<char*>(&event_info_) + sizeof(account_id_);
    std::memset(&event_info_, 0, length);
}

CMsgGCToClientEventInfoSerialize*
CMsgGCToClientEventInfoSerialize::New(google::protobuf::Arena* arena) const {
    auto* message = new CMsgGCToClientEventInfoSerialize;
    if (arena)
        arena->Own(message);
    return message;
}
