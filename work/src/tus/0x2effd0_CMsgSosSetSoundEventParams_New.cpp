// src: RTTI - client.dll vftable 0xdefb98, slot 3.
// src: schema - gameevents.proto, CMsgSosSetSoundEventParams.
// Callback 0x4be620 constructs the default instance at 0x113c0b8,
// the same object excluded from recursive initialization below.
#include "pb_tier0_new.h"
#include "gameevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gameevents_2eproto {
void InitDefaultsCMsgSosSetSoundEventParams() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSosSetSoundEventParamsImpl);
}
}

CMsgSosSetSoundEventParams::CMsgSosSetSoundEventParams()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_gameevents_2eproto::InitDefaultsCMsgSosSetSoundEventParams();
    _cached_size_ = 0;
    packed_params_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    soundevent_guid_ = 0;
}

CMsgSosSetSoundEventParams*
CMsgSosSetSoundEventParams::New(google::protobuf::Arena* arena) const {
    auto* params = new CMsgSosSetSoundEventParams;
    if (arena)
        arena->Own(params);
    return params;
}
