// src: CDACClientSimulation::m_mapPublicPlayerStates (client.dll:0x667dce, 0x6ac3b0; PSTATE_MAP).
//      Explicit instantiation of CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*>::Find.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "source2/dac_client_simulation.h"

// client.dll:0x6ac3b0 (260 B)
template int CUtlHashMapLarge<PlayerSlot_t, CMsgPublicPlayerState*>::Find(const PlayerSlot_t& key) const;
