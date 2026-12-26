// src: RTTI - client.dll CUserMessageTrain vftable 0xe10348, slot 2.
// src: schema - usermessages.proto defines position as an optional uint32.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {

// Callback 0x5915e0 constructs the default instance at 0x1141b10.
void InitDefaultsCUserMessageTrain()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCUserMessageTrainImpl);
}

} // namespace protobuf_usermessages_2eproto

CUserMessageTrain::CUserMessageTrain()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageTrain();

    _cached_size_ = 0;
    position_ = 0;
}

CUserMessageTrain* CUserMessageTrain::New(google::protobuf::Arena* arena) const
{
    auto* message = new CUserMessageTrain;
    if (arena)
        arena->Own(message);
    return message;
}
