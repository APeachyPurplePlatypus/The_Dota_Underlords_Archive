// src: RTTI - server.dll vftable 0xed7620, slot 2.
// src: schema - usermessages.proto, CUserMessageShakeDir.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
// Callback 0x6aebe0 constructs the default instance at 0x126d8c0.
void InitDefaultsCUserMessageShakeDir()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageShakeDirImpl);
}
}

CUserMessageShakeDir::CUserMessageShakeDir()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageShakeDir();

    _cached_size_ = 0;
    ::memset(&shake_, 0, reinterpret_cast<char*>(&direction_) -
                          reinterpret_cast<char*>(&shake_) + sizeof(direction_));
}

CUserMessageShakeDir* CUserMessageShakeDir::New(google::protobuf::Arena* arena) const
{
    auto* message = new CUserMessageShakeDir;
    if (arena)
        arena->Own(message);
    return message;
}
