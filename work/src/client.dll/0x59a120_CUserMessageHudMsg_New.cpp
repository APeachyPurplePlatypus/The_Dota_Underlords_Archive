// src: RTTI - client.dll vftable 0xe10e38, slot 2.
// src: schema - usermessages.proto, CUserMessageHudMsg.
// The once callback at 0x591170 constructs the default instance at 0x11415e0.
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageHudMsg()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCUserMessageHudMsgImpl);
}
}

CUserMessageHudMsg::CUserMessageHudMsg()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageHudMsg();

    _cached_size_ = 0;
    message_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    // The generated layout groups the scalar fields from channel through fx_time.
    auto* begin = reinterpret_cast<char*>(&channel_);
    auto* end = reinterpret_cast<char*>(&fx_time_) + sizeof(fx_time_);
    std::memset(begin, 0, end - begin);
}

CUserMessageHudMsg* CUserMessageHudMsg::New(google::protobuf::Arena* arena) const
{
    auto* message = new CUserMessageHudMsg;
    if (arena)
        arena->Own(message);
    return message;
}
