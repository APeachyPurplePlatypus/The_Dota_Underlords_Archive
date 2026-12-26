// src: RTTI - CUserMessageCrosshairAngle vftable 0xe11860, slot 2.
// src: schema - usermessages.proto, optional CMsgQAngle angcrosshair.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
// src: str - usermessages.pb.cc callback 0x591720 constructs the default at 0x11417c0.
void InitDefaultsCUserMessageCrosshairAngle()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageCrosshairAngleImpl);
}
}

// src: RTTI - constructor 0x5a2570 shared with the default instance.
CUserMessageCrosshairAngle::CUserMessageCrosshairAngle()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageCrosshairAngle();

    _cached_size_ = 0;
    angcrosshair_ = nullptr;
}

// src: RTTI - CUserMessageCrosshairAngle::New(Arena*) const.
CUserMessageCrosshairAngle* CUserMessageCrosshairAngle::New(google::protobuf::Arena* arena) const
{
    auto* message = new CUserMessageCrosshairAngle;
    if (arena)
        arena->Own(message);
    return message;
}
