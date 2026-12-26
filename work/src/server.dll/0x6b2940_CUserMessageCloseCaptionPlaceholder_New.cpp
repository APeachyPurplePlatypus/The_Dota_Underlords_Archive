// src: RTTI - CUserMessageCloseCaptionPlaceholder, server.dll vftable 0xed7940, slot 2.
// src: schema - usermessages.proto, string, duration, from_player and ent_index.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
// Callback 0x6aeaa0 initializes the default message at 0x126d890.
void InitDefaultsCUserMessageCloseCaptionPlaceholder()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageCloseCaptionPlaceholderImpl);
}
}

CUserMessageCloseCaptionPlaceholder::CUserMessageCloseCaptionPlaceholder()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageCloseCaptionPlaceholder();

    _cached_size_ = 0;
    string_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    const size_t scalarBytes = offsetof(CUserMessageCloseCaptionPlaceholder, ent_index_)
        + sizeof(ent_index_) - offsetof(CUserMessageCloseCaptionPlaceholder, duration_);
    memset(&duration_, 0, scalarBytes);
}

CUserMessageCloseCaptionPlaceholder* CUserMessageCloseCaptionPlaceholder::New(google::protobuf::Arena* arena) const
{
    auto* caption = new CUserMessageCloseCaptionPlaceholder;
    if (arena)
        arena->Own(caption);
    return caption;
}
