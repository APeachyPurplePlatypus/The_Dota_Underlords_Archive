// src: RTTI - client.dll vftable 0xdb14f0, slot 3.
// src: schema - clientmessages.proto, CClientMsg_ClientUIEvent.
// The clientmessages.pb.cc callback at 0x35d350 constructs and registers
// the same default instance (0x1133570) checked by the constructor.
#include "pb_tier0_new.h"
#include "clientmessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_clientmessages_2eproto {
void InitDefaultsCClientMsg_ClientUIEvent() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCClientMsg_ClientUIEventImpl);
}
}

CClientMsg_ClientUIEvent::CClientMsg_ClientUIEvent()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_clientmessages_2eproto::InitDefaultsCClientMsg_ClientUIEvent();
    _cached_size_ = 0;
    data1_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    data2_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    ::memset(&event_, 0, static_cast<size_t>(
        reinterpret_cast<char*>(&client_ehandle_) -
        reinterpret_cast<char*>(&event_)) + sizeof(client_ehandle_));
}

CClientMsg_ClientUIEvent* CClientMsg_ClientUIEvent::New(google::protobuf::Arena* arena) const {
    auto* event = new CClientMsg_ClientUIEvent;
    if (arena)
        arena->Own(event);
    return event;
}
