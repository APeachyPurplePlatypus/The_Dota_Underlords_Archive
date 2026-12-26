// src: RTTI - CUserMessageItemPickup vtable at server.dll 0xed3c88.
// src: schema - usermessages.proto field 1 is the optional string itemname.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

// src: schema - the once flag at 0x12b32b0 guards the initializer at 0x6af300.
namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageItemPickup()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCUserMessageItemPickupImpl);
}
}

// src: RTTI - 0x6af300 constructs the default instance at 0x126d708.
CUserMessageItemPickup::CUserMessageItemPickup() : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageItemPickup();

    _cached_size_ = 0;
    itemname_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
}

// src: RTTI - CUserMessageItemPickup::New, protobuf 3.5.1 arena overload.
CUserMessageItemPickup* CUserMessageItemPickup::New(google::protobuf::Arena* arena) const
{
    auto* pickup = new CUserMessageItemPickup();
    if (arena)
        arena->Own(pickup);
    return pickup;
}
