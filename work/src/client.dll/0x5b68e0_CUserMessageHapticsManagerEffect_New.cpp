// src: RTTI - client CUserMessageHapticsManagerEffect vftable 0xe0f790, slot 2.
// src: schema - usermessages.proto, hand ID, effect name hash and scale.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
// InitDefaultsImpl at 0x593760 constructs the default instance at 0x11419f0.
void InitDefaultsCUserMessageHapticsManagerEffect()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, InitDefaultsCUserMessageHapticsManagerEffectImpl);
}
}

CUserMessageHapticsManagerEffect::CUserMessageHapticsManagerEffect()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageHapticsManagerEffect();
    _cached_size_ = 0;
    std::memset(&hand_id_, 0, sizeof(hand_id_) + sizeof(effect_name_hash_code_) +
                             sizeof(effect_scale_));
}

CUserMessageHapticsManagerEffect* CUserMessageHapticsManagerEffect::New(
    google::protobuf::Arena* arena) const
{
    auto* effect = new CUserMessageHapticsManagerEffect();
    if (arena)
        arena->Own(effect);
    return effect;
}
