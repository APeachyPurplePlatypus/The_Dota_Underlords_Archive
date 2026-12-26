// src: RTTI - client.dll CUserMessageSayText vftable 0xe10ca8, slot 2.
// src: schema - usermessages.proto. The callback at 0x5910f0 constructs
// the default instance at 0x1141530 via the constructor at 0x598960.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageSayText()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageSayTextImpl);
}
}

CUserMessageSayText::CUserMessageSayText()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageSayText();

    _cached_size_ = 0;
    text_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    memset(&playerindex_, 0, sizeof(playerindex_) + sizeof(chat_));
}

CUserMessageSayText* CUserMessageSayText::New(google::protobuf::Arena* arena) const
{
    auto* message = new CUserMessageSayText;
    if (arena)
        arena->Own(message);
    return message;
}
