// src: RTTI - server.dll 0xed3198, slot 2. The derived _t class inherits New.
// src: schema - usermessages.proto, CUserMessageHapticsManagerPulse.
// Callback 0x6b1380 initializes 0x126dd08, the default instance excluded below.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
void InitDefaultsCUserMessageHapticsManagerPulse() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageHapticsManagerPulseImpl);
}
}

CUserMessageHapticsManagerPulse::CUserMessageHapticsManagerPulse()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageHapticsManagerPulse();
    _cached_size_ = 0;
    memset(&hand_id_, 0, sizeof(hand_id_) + sizeof(effect_amplitude_) +
                         sizeof(effect_frequency_) + sizeof(effect_duration_));
}

CUserMessageHapticsManagerPulse*
CUserMessageHapticsManagerPulse::New(google::protobuf::Arena* arena) const {
    auto* pulse = new CUserMessageHapticsManagerPulse;
    if (arena)
        arena->Own(pulse);
    return pulse;
}
