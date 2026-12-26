// src: schema - dac_gamemessages.proto CMsgRoundCombatGlobal.combat_player_slot_to_events
// src: upstream protobuf 3.5.1 map.h. Both buckets use host 0x0a4d90.
#include "../../protos/mapfix/dac_gamemessages.pb.h"

namespace google {
namespace protobuf {
using CombatEventMap = Map<uint32, CMsgRoundCombatGlobal_EventList>;
extern template size_t CombatEventMap::InnerMap::CopyListToTree(
    size_t, CombatEventMap::InnerMap::Tree*);
template void CombatEventMap::InnerMap::TreeConvert(size_t);
}
}
