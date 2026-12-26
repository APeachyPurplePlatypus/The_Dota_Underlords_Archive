// src: RTTI - client.dll vtable 0xe0fe98, slot 2 is the arena overload.
// src: schema - usermessages.proto, CUserMessageHintText.message (field 1).
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
// src: str - usermessages.pb.cc at 0x5913b0 initializes 0x11413d8 once.
void InitDefaultsCUserMessageHintText()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCUserMessageHintTextImpl);
}
}

// src: RTTI - constructor at 0x59de40 also used by the default instance.
CUserMessageHintText::CUserMessageHintText() : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageHintText();

    _cached_size_ = 0;
    message_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
}

// src: RTTI - CUserMessageHintText::New at 0x59dff0.
CUserMessageHintText* CUserMessageHintText::New(google::protobuf::Arena* arena) const
{
    auto* hint = new CUserMessageHintText();
    if (arena)
        arena->Own(hint);
    return hint;
}
