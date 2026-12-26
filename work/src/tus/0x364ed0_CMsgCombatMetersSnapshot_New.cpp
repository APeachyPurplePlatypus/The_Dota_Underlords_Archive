// src: RTTI - client.dll CMsgCombatMetersSnapshot, vftable 0xdb5bd8 slot 3.
// src: schema - dac_gamemessages.proto, repeated units and snapshot_time.
#include "pb_tier0_new.h"
#include "../../protos/mapfix/dac_gamemessages.pb.h"
#include <google/protobuf/stubs/once.h>

namespace protobuf_dac_5fgamemessages_2eproto {
// src: str - dac_gamemessages.pb.cc callback 0x36bc20 initializes the unit
// snapshot dependency before constructing the default instance at 0x1135898.
void InitDefaultsCMsgCombatMetersSnapshot() {
    static GOOGLE_PROTOBUF_DECLARE_ONCE(once);
    google::protobuf::GoogleOnceInit(&once, &InitDefaultsCMsgCombatMetersSnapshotImpl);
}
}

// src: schema - CMsgCombatMetersSnapshot
CMsgCombatMetersSnapshot::CMsgCombatMetersSnapshot() : _internal_metadata_(nullptr) {
    if (this != internal_default_instance())
        protobuf_dac_5fgamemessages_2eproto::InitDefaultsCMsgCombatMetersSnapshot();
    _cached_size_ = 0;
    snapshot_time_ = 0;
}

// src: RTTI - CMsgCombatMetersSnapshot, protobuf Message::New arena overload
CMsgCombatMetersSnapshot* CMsgCombatMetersSnapshot::New(google::protobuf::Arena* arena) const {
    auto* snapshot = new CMsgCombatMetersSnapshot;
    if (arena)
        arena->Own(snapshot);
    return snapshot;
}
