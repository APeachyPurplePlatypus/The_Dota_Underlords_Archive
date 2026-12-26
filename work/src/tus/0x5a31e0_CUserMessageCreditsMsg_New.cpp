// src: RTTI - client.dll CUserMessageCreditsMsg vftable 0xe10410, slot 2.
// src: schema - usermessages.proto, CUserMessageCreditsMsg.
// The once callback at 0x5917f0 constructs the default instance at 0x1141c10.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageCreditsMsg() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageCreditsMsgImpl);
}
}

CUserMessageCreditsMsg::CUserMessageCreditsMsg()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageCreditsMsg();
    _cached_size_ = 0;
    logo_length_ = 0;
    rolltype_ = -1;
}

CUserMessageCreditsMsg* CUserMessageCreditsMsg::New(google::protobuf::Arena* arena) const {
    auto* credits = new CUserMessageCreditsMsg;
    if (arena)
        arena->Own(credits);
    return credits;
}
