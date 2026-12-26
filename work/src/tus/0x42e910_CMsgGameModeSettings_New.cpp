// src: RTTI - client.dll CMsgGameModeSettings vftable 0xdd6fd0, slot 3.
// src: schema - dac_gcmessages_common.proto, settings oneof.
// The once callback at 0x42fe50 constructs and registers the same default
// instance at 0x11388d0 that the constructor checks for recursion.
#include "pb_tier0_new.h"
#include "dac_gcmessages_common.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgcmessages_5fcommon_2eproto {
void InitDefaultsCMsgGameModeSettings() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgGameModeSettingsImpl);
}
}

CMsgGameModeSettings::CMsgGameModeSettings()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgcmessages_5fcommon_2eproto::InitDefaultsCMsgGameModeSettings();
    _cached_size_ = 0;
    clear_has_settings();
}

CMsgGameModeSettings* CMsgGameModeSettings::New(google::protobuf::Arena* arena) const {
    auto* settings = new CMsgGameModeSettings;
    if (arena)
        arena->Own(settings);
    return settings;
}
