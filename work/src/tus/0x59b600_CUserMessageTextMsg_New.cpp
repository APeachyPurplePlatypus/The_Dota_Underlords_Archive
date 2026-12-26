// src: RTTI - client.dll CUserMessageTextMsg vftable 0xe0f858, slot 2.
// src: schema - usermessages.proto, CUserMessageTextMsg.
// Callback 0x5911f0 constructs the default instance at 0x1141460.
#include "pb_tier0_new.h"
#include "../../protos/gen/usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageTextMsg() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageTextMsgImpl);
}
}

CUserMessageTextMsg::CUserMessageTextMsg() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageTextMsg();
    _cached_size_ = 0;
    dest_ = 0;
}

CUserMessageTextMsg* CUserMessageTextMsg::New(google::protobuf::Arena* arena) const {
    auto* message = new CUserMessageTextMsg;
    if (arena)
        arena->Own(message);
    return message;
}
