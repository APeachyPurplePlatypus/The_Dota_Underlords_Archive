// The tree of a map from a name to an index: Purge (server.dll:0x1f9ec0, client.dll:0x126d30, 187 B)
// src: CGameEventManager::m_GameEventsMap, event name -> index of the descriptor (read by GetEventDescriptor server.dll:0x74d900,
//      client.dll:0x70bf80); its destructor calls the function (server.dll:0x74a74a). The linker folded the trees of other
//      16-byte elements into it, the map of CAsyncDataCache<EventDataCacheKey_t, CMsgGCToClientEventInfo> among them (client.dll:0x11f372).
#include "source2/tier1/utlmap.h"

typedef CUtlMap<const char*, int, int> GameEventIndexMap_t;
template void CUtlRBTree<GameEventIndexMap_t::Node_t, int, GameEventIndexMap_t::CKeyLess>::Purge();
