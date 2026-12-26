// src: RTTI - server.dll vftable 0xed3d50, slot 2.
// src: schema - usermessages.proto, CUserMessageCameraTransition.
// The once callback at 0x6afa10 constructs the default instance at 0x126da48
// and sets its params_data_driven_ to the nested message's default instance.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageCameraTransition() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageCameraTransitionImpl);
}
}

CUserMessageCameraTransition::CUserMessageCameraTransition()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageCameraTransition();
    _cached_size_ = 0;
    ::memset(&params_data_driven_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&duration_) -
        reinterpret_cast<char*>(&params_data_driven_)) + sizeof(duration_));
}

CUserMessageCameraTransition*
CUserMessageCameraTransition::New(google::protobuf::Arena* arena) const {
    auto* transition = new CUserMessageCameraTransition;
    if (arena)
        arena->Own(transition);
    return transition;
}
