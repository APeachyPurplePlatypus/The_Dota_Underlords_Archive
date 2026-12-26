// src: RTTI - SpawnEntityToolEvent, slot 2 at server 0xedc580 and client 0xe196b0.
// src: schema - gametoolevents.proto. Each InitDefaults callback (server 0x6dade0,
// client 0x5bd2f0) constructs the default instance excluded by the constructor.
#include "pb_tier0_new.h"
#include "gametoolevents.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_gametoolevents_2eproto {
void InitDefaultsSpawnEntityToolEvent() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsSpawnEntityToolEventImpl);
}
}

SpawnEntityToolEvent::SpawnEntityToolEvent() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_gametoolevents_2eproto::InitDefaultsSpawnEntityToolEvent();
    _cached_size_ = 0;
    entity_keyvalues_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    clientsideentity_ = false;
}

SpawnEntityToolEvent* SpawnEntityToolEvent::New(google::protobuf::Arena* arena) const {
    auto* event = new SpawnEntityToolEvent;
    if (arena)
        arena->Own(event);
    return event;
}
