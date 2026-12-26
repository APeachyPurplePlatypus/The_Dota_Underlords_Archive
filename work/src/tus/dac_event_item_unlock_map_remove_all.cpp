// The map at +0x3d8 of CDACEventDefinition, key -> virtual item unlocks: RemoveAll of its tree
// src: server.dll:0x1a1050 empties the map with this function and fills it again; its NewNode call has the stored name
//      CUtlMap<unsigned int,class CUtlVector<struct EventVirtualItemUnlock_t const *, ...>,int,class CDefLess<unsigned int> >.
#include "source2/tier1/utlmap.h"
#include "source2/tier1/utlvector.h"

struct EventVirtualItemUnlock_t;

// server.dll:0x1f3560, client.dll:0x6abff0 (277 B)
typedef CUtlMap<uint32_t, CUtlVector<const EventVirtualItemUnlock_t*>, int, CDefLess<uint32_t> > ItemUnlockMap_t;
template void CUtlRBTree<ItemUnlockMap_t::Node_t, int, ItemUnlockMap_t::CKeyLess>::RemoveAll();
