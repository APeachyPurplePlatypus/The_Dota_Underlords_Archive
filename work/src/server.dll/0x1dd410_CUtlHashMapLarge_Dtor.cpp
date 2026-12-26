// src: public tier1 utlhashmaplarge.h ~CUtlHashMapLarge() { RemoveAll(); } with the member destructors; the body is the
//      shared header's (work/include/source2/tier1/utlhashmaplarge.h); nothing is re-typed here.
// server.dll:0x1dd410 (241 B): the out-of-line destructor of the maps whose nodes need no destruction (the linker folded
// them into one address). It is named by a map that provably uses it: CDACPlayerItemSlots::m_mapSlotIndexToPendingTransfer
// (the deleting destructor server.dll:0x325fa8 calls it with this + 0x38); CCoJobMgr's destructor calls the same
// address for its two trivially destructible maps (server.dll:0xbf02af, 0xbf0330, 0xbf0553).
// Area game: 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "../../include/source2/server_gamemodes.h"

template CUtlHashMapLarge<int, CDACPlayerItemSlots::PendingTransfer_t>::~CUtlHashMapLarge(); // server.dll:0x1dd410
