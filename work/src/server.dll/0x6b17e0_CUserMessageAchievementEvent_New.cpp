// src: RTTI - CUserMessageAchievementEvent vftable 0xed0bf0, slot 2.
// src: schema - usermessages.proto has one optional uint32, achievement.
#include "pb_tier0_new.h"
#include "usermessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_usermessages_2eproto {
// The callback at 0x6ae9e0 constructs the default instance at 0x126da00.
void InitDefaultsCUserMessageAchievementEvent()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCUserMessageAchievementEventImpl);
}
}

CUserMessageAchievementEvent::CUserMessageAchievementEvent()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_usermessages_2eproto::InitDefaultsCUserMessageAchievementEvent();

    _cached_size_ = 0;
    achievement_ = 0;
}

CUserMessageAchievementEvent* CUserMessageAchievementEvent::New(google::protobuf::Arena* arena) const
{
    auto* event = new CUserMessageAchievementEvent;
    if (arena)
        arena->Own(event);
    return event;
}
