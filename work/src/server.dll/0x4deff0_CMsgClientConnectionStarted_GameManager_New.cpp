// src: RTTI - server.dll vftable 0xe79d90, slot 2.
// src: schema - dac_gamemessages.proto, CMsgClientConnectionStarted.GameManager.
#include "pb_tier0_new.h"
#include "dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
// The callback at 0x48f2b0 constructs the default instance at 0x1260a28.
void InitDefaultsCMsgClientConnectionStarted_GameManager()
{
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgClientConnectionStarted_GameManagerImpl);
}
}

CMsgClientConnectionStarted_GameManager::CMsgClientConnectionStarted_GameManager()
    : _internal_metadata_(nullptr)
{
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgClientConnectionStarted_GameManager();

    _cached_size_ = 0;
    definition_set_ = 0;
}

CMsgClientConnectionStarted_GameManager*
CMsgClientConnectionStarted_GameManager::New(google::protobuf::Arena* arena) const
{
    auto* manager = new CMsgClientConnectionStarted_GameManager;
    if (arena)
        arena->Own(manager);
    return manager;
}
