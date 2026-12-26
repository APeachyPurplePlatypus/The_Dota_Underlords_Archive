// src: RTTI - CUserMessageSendAudio slot 2 at server.dll 0xed37d8 and client.dll 0xe10be0.
// src: schema - usermessages.proto. The once callbacks at 0x6aef10 and 0x5912b0
// initialize the respective default instances at 0x126d988 and 0x1141498.
#include "pb_tier0_new.h"
#include "../../protos/gen/usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageSendAudio() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageSendAudioImpl);
}
}

CUserMessageSendAudio::CUserMessageSendAudio()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageSendAudio();
    _cached_size_ = 0;
    soundname_.UnsafeSetDefault(&google::protobuf::internal::GetEmptyStringAlreadyInited());
    stop_ = false;
}

CUserMessageSendAudio* CUserMessageSendAudio::New(google::protobuf::Arena* arena) const {
    auto* message = new CUserMessageSendAudio;
    if (arena)
        arena->Own(message);
    return message;
}
