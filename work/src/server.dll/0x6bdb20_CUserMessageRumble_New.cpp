// src: RTTI - server.dll CUserMessageRumble vftable 0xed2838, slot 2.
// src: schema - usermessages.proto, three optional int32 fields.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
// Callback 0x6af200 constructs the default instance at 0x126dc98.
void InitDefaultsCUserMessageRumble()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCUserMessageRumbleImpl);
}
}

// Constructor 0x6bda00 is also expanded in the arena factory.
CUserMessageRumble::CUserMessageRumble() : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageRumble();
    _cached_size_ = 0;
    std::memset(&index_, 0, sizeof(index_) + sizeof(data_) + sizeof(flags_));
}

CUserMessageRumble* CUserMessageRumble::New(google::protobuf::Arena* arena) const
{
    auto* rumble = new CUserMessageRumble;
    if (arena)
        arena->Own(rumble);
    return rumble;
}
