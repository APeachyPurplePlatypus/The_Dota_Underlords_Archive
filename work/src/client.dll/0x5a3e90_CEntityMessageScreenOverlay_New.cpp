// src: RTTI - client.dll CEntityMessageScreenOverlay vftable 0xe0f9e8, slot 2.
// src: schema - usermessages.proto, entity_msg and start_effect.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
// src: str - usermessages.pb.cc callback 0x591930 constructs the default at 0x1141760.
void InitDefaultsCEntityMessageScreenOverlay()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCEntityMessageScreenOverlayImpl);
}
}

CEntityMessageScreenOverlay::CEntityMessageScreenOverlay()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCEntityMessageScreenOverlay();

    _cached_size_ = 0;
    memset(&entity_msg_, 0, sizeof(entity_msg_) + sizeof(start_effect_));
}

CEntityMessageScreenOverlay* CEntityMessageScreenOverlay::New(google::protobuf::Arena* arena) const
{
    auto* overlay = new CEntityMessageScreenOverlay;
    if (arena)
        arena->Own(overlay);
    return overlay;
}
