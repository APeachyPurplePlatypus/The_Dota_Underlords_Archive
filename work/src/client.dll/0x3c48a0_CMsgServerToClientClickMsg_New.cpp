// src: RTTI - CMsgServerToClientClickMsg, client vftable 0xdc17e8 slot 2.
// src: schema - dac_gamemessages.proto, six scalar click fields.
#include "pb_tier0_new.h"
#include "dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
// Callback 0x36e290 constructs the default message at 0x1134eb8.
void InitDefaultsCMsgServerToClientClickMsg()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgServerToClientClickMsgImpl);
}
}

CMsgServerToClientClickMsg::CMsgServerToClientClickMsg()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgServerToClientClickMsg();

    _cached_size_ = 0;
    const size_t clickFields = offsetof(CMsgServerToClientClickMsg, click_z_)
                             + sizeof(click_z_) - offsetof(CMsgServerToClientClickMsg, click_type_);
    memset(&click_type_, 0, clickFields);
}

CMsgServerToClientClickMsg* CMsgServerToClientClickMsg::New(google::protobuf::Arena* arena) const
{
    auto* message = new CMsgServerToClientClickMsg;
    if (arena)
        arena->Own(message);
    return message;
}
