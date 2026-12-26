// src: RTTI - CUserMessageGameTitle at server.dll vftable 0xed2900, slot 2.
// src: str - usermessages.pb.cc in the default-instance callback at 0x6aee90.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {

void InitDefaultsCUserMessageGameTitle()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCUserMessageGameTitleImpl);
}

} // namespace protobuf_usermessages_2eproto

CUserMessageGameTitle::CUserMessageGameTitle()
    : _internal_metadata_(nullptr)
{
    // The callback constructs the default instance at 0x126d6d8.
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageGameTitle();
    _cached_size_ = 0;
}

CUserMessageGameTitle* CUserMessageGameTitle::New(google::protobuf::Arena* arena) const
{
    auto* title = new CUserMessageGameTitle();
    if (arena != nullptr)
        arena->Own(title);
    return title;
}
