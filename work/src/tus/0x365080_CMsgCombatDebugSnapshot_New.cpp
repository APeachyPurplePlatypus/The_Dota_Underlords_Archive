// src: RTTI - client.dll vftable 0xdb7668, slot 3.
// src: schema - dac_gamemessages.proto, CMsgCombatDebugSnapshot.
// The once callback at 0x36be50 initializes the nested messages and
// constructs the default instance at 0x1133670 excluded below.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
void InitDefaultsCMsgCombatDebugSnapshot() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgCombatDebugSnapshotImpl);
}
}

CMsgCombatDebugSnapshot::CMsgCombatDebugSnapshot()
    : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgCombatDebugSnapshot();
    _cached_size_ = 0;
}

CMsgCombatDebugSnapshot*
CMsgCombatDebugSnapshot::New(google::protobuf::Arena* arena) const {
    auto* snapshot = new CMsgCombatDebugSnapshot;
    if (arena)
        arena->Own(snapshot);
    return snapshot;
}
