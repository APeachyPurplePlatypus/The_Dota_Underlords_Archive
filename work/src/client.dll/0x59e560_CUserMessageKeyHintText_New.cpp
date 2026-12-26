// src: RTTI - CUserMessageKeyHintText vtable at client.dll 0xe15130, slot 2.
// src: schema - usermessages.proto, repeated string messages = 1.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
// The once flag at 0x118bd98 guards the default instance at 0x1141a18.
void InitDefaultsCUserMessageKeyHintText()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCUserMessageKeyHintTextImpl);
}
}

CUserMessageKeyHintText::CUserMessageKeyHintText() : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageKeyHintText();
    _cached_size_ = 0;
}

CUserMessageKeyHintText* CUserMessageKeyHintText::New(google::protobuf::Arena* arena) const
{
    auto* hint = new CUserMessageKeyHintText();
    if (arena)
        arena->Own(hint);
    return hint;
}
