// src: RTTI - CUserMessageHudText vtable at client.dll 0xe10730.
// src: schema - usermessages.proto, optional string message = 1.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
// The initializer at 0x5911b0 constructs the default instance at 0x1141878.
void InitDefaultsCUserMessageHudText()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCUserMessageHudTextImpl);
}
}

CUserMessageHudText::CUserMessageHudText() : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageHudText();

    _cached_size_ = 0;
    message_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
}

CUserMessageHudText* CUserMessageHudText::New(google::protobuf::Arena* arena) const
{
    auto* text = new CUserMessageHudText();
    if (arena)
        arena->Own(text);
    return text;
}
