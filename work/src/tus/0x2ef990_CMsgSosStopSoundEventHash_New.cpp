// src: RTTI - client.dll vftable 0xdeecd8, slot 3.
// src: schema - gameevents.proto, CMsgSosStopSoundEventHash.
// Callback 0x4be5e0 constructs the default instance at 0x113bfe0,
// also checked in the constructor to avoid recursive initialization.
#include "pb_tier0_new.h"
#include "gameevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gameevents_2eproto {
void InitDefaultsCMsgSosStopSoundEventHash() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgSosStopSoundEventHashImpl);
}
}

CMsgSosStopSoundEventHash::CMsgSosStopSoundEventHash()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_gameevents_2eproto::InitDefaultsCMsgSosStopSoundEventHash();
    _cached_size_ = 0;
    ::memset(&soundevent_hash_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&source_entity_index_) -
        reinterpret_cast<char*>(&soundevent_hash_)) + sizeof(source_entity_index_));
}

CMsgSosStopSoundEventHash*
CMsgSosStopSoundEventHash::New(google::protobuf::Arena* arena) const {
    auto* message = new CMsgSosStopSoundEventHash;
    if (arena)
        arena->Own(message);
    return message;
}
