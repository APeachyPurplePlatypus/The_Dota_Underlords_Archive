// src: RTTI - server.dll CUserMessageAudioParameter vftable 0xed3580, slot 2.
// src: schema - usermessages.proto. InitDefaults callback 0x6aef50 constructs
// the same default instance (0x126d9d8) excluded by the constructor below.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageAudioParameter() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageAudioParameterImpl);
}
}

CUserMessageAudioParameter::CUserMessageAudioParameter()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageAudioParameter();
    _cached_size_ = 0;
    ::memset(&parameter_type_, 0, reinterpret_cast<char*>(&int_value_) -
             reinterpret_cast<char*>(&parameter_type_) + sizeof(int_value_));
}

CUserMessageAudioParameter*
CUserMessageAudioParameter::New(google::protobuf::Arena* arena) const {
    auto* parameter = new CUserMessageAudioParameter;
    if (arena)
        arena->Own(parameter);
    return parameter;
}
