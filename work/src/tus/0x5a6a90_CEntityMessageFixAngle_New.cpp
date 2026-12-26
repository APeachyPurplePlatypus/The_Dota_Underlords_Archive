// src: RTTI - client.dll vftable 0xe11540, slot 2.
// src: schema - usermessages.proto, CEntityMessageFixAngle.
// Callback 0x591c10 constructs the default instance at 0x1141ab8 via 0x5a67d0.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCEntityMessageFixAngle() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCEntityMessageFixAngleImpl);
}
}

CEntityMessageFixAngle::CEntityMessageFixAngle() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCEntityMessageFixAngle();
    _cached_size_ = 0;
    const auto span = reinterpret_cast<char*>(&relative_) - reinterpret_cast<char*>(&angle_);
    memset(&angle_, 0, span + sizeof(relative_));
}

CEntityMessageFixAngle* CEntityMessageFixAngle::New(google::protobuf::Arena* arena) const {
    auto* message = new CEntityMessageFixAngle;
    if (arena)
        arena->Own(message);
    return message;
}
