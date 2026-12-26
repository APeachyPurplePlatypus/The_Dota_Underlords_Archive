// src: RTTI - CP2P_TextMessage vtable at client.dll 0xdb1048, slot 2.
// src: schema - c_peer2peer_netmessages.proto, optional bytes text = 1.
#include "pb_tier0_new.h"
#include "c_peer2peer_netmessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_c_5fpeer2peer_5fnetmessages_2eproto {
// The callback at 0x3580b0 constructs the default object at 0x11333f8.
void InitDefaultsCP2P_TextMessage()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCP2P_TextMessageImpl);
}
}

CP2P_TextMessage::CP2P_TextMessage() : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_c_5fpeer2peer_5fnetmessages_2eproto::InitDefaultsCP2P_TextMessage();
    text_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    _cached_size_ = 0;
}

CP2P_TextMessage* CP2P_TextMessage::New(google::protobuf::Arena* arena) const
{
    auto* message = new CP2P_TextMessage();
    if (arena)
        arena->Own(message);
    return message;
}
