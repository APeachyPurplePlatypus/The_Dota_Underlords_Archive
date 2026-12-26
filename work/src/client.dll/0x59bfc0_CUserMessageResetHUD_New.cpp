// src: RTTI - client.dll vftable 0xe11090, slot 2 is CUserMessageResetHUD::New(Arena*).
// src: str - callback 0x591270 names usermessages.pb.cc and constructs the
// default instance at 0x1141748 via the constructor at 0x59be90.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {

void InitDefaultsCUserMessageResetHUD()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCUserMessageResetHUDImpl);
}

} // namespace protobuf_usermessages_2eproto

CUserMessageResetHUD::CUserMessageResetHUD()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageResetHUD();
    _cached_size_ = 0;
}

CUserMessageResetHUD* CUserMessageResetHUD::New(google::protobuf::Arena* arena) const
{
    auto* message = new CUserMessageResetHUD;
    if (arena)
        arena->Own(message);
    return message;
}
