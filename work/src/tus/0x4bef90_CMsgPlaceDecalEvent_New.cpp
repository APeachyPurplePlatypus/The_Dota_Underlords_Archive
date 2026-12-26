// src: RTTI - CMsgPlaceDecalEvent, client vtable 0xdeeff8 slot 2.
// src: schema - gameevents.proto. Callback 0x4be030 constructs the default
// instance at 0x113c140 and installs the three CMsgVector defaults.
#include "pb_tier0_new.h"
#include "gameevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gameevents_2eproto {
void InitDefaultsCMsgPlaceDecalEvent() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgPlaceDecalEventImpl);
}
}

CMsgPlaceDecalEvent::CMsgPlaceDecalEvent() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_gameevents_2eproto::InitDefaultsCMsgPlaceDecalEvent();
    _cached_size_ = 0;
    memset(&position_, 0, reinterpret_cast<char*>(&is_adjacent_) -
           reinterpret_cast<char*>(&position_) + sizeof(is_adjacent_));
}

CMsgPlaceDecalEvent* CMsgPlaceDecalEvent::New(google::protobuf::Arena* arena) const {
    auto* event = new CMsgPlaceDecalEvent;
    if (arena)
        arena->Own(event);
    return event;
}
