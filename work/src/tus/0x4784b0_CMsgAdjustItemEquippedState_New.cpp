// src: RTTI - client.dll vftable 0xde0ce8, slot 3.
// src: schema - econ_gcmessages.proto, CMsgAdjustItemEquippedState.
// The once callback at 0x47c580 constructs the default instance at 0x113aeb0.
#include "pb_tier0_new.h"
#include "econ_gcmessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_econ_5fgcmessages_2eproto {
void InitDefaultsCMsgAdjustItemEquippedState() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgAdjustItemEquippedStateImpl);
}
}

CMsgAdjustItemEquippedState::CMsgAdjustItemEquippedState()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_econ_5fgcmessages_2eproto::InitDefaultsCMsgAdjustItemEquippedState();
    _cached_size_ = 0;
    constexpr auto fieldBytes = sizeof(item_id_) + sizeof(new_class_) +
                                sizeof(new_slot_) + sizeof(style_index_);
    memset(&item_id_, 0, fieldBytes);
}

CMsgAdjustItemEquippedState*
CMsgAdjustItemEquippedState::New(google::protobuf::Arena* arena) const {
    auto* message = new CMsgAdjustItemEquippedState;
    if (arena)
        arena->Own(message);
    return message;
}
