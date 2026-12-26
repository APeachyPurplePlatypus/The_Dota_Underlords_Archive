// src: RTTI - CMsgSource1LegacyListenEvents, slot 2 at server vftable 0xeb23c0
// and client vftable 0xdefad0. Both take the arena in RDX.
// src: schema - gameevents.proto. Callback 0x5dcf60 initializes the default
// instance at 0x1268628 (client 0x4be3e0 and 0x113c0e0).
#include "pb_tier0_new.h"
#include "gameevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gameevents_2eproto {
void InitDefaultsCMsgSource1LegacyListenEvents() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSource1LegacyListenEventsImpl);
}
}

CMsgSource1LegacyListenEvents::CMsgSource1LegacyListenEvents()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_gameevents_2eproto::InitDefaultsCMsgSource1LegacyListenEvents();
    _cached_size_ = 0;
    playerslot_ = 0;
}

CMsgSource1LegacyListenEvents*
CMsgSource1LegacyListenEvents::New(google::protobuf::Arena* arena) const {
    auto* events = new CMsgSource1LegacyListenEvents;
    if (arena)
        arena->Own(events);
    return events;
}
