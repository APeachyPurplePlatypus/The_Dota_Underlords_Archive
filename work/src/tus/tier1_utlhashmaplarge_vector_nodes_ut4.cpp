// src: public tier1 utlhashmap.h Find / RehashNodesInBucket (bit-vector form), bodies in the shared header
//      work/include/source2/tier1/utlhashmaplarge.h; nothing is re-typed here.
// Out-of-line CUtlHashMapLarge<K, T, L, H> members of the maps whose node is 40 bytes (int key, a CUtlVector element,
// link). The code depends only on the key hash and on the node layout, so the linker folded every map of that node
// shape into one address per module; an address is named by a map that provably uses it.
//
// server.dll:0x1fa410 (287 B) RehashNodesInBucket: CUtlHashMapLarge<int, CUtlVector<int> >.
//   Evidence: its only caller server.dll:0x1f2d20 (find-or-insert) is called at server.dll:0x199924 by the underlord
//   definition loader 0x199300 (str "level_talents", "level", "talents") with an element of three zeroed words (an
//   empty vector); the loader then appends 4-byte values to the element (`mov [m_pMemory + count*4], ebx`, 0x1999eb).
//   guess: int for the key and for the vector element (4-byte integers: a level number and talent ids).
// client.dll:0x6b0470 (the same bytes) RehashNodesInBucket and client.dll:0x6acc80 (253 B) Find:
//   CUtlHashMapLarge<int, CUtlVector<CMsgRoundCombat*> >, the map at CDACClientSimulation +0xa30.
//   Evidence: mac552 "bool CDACClientSimulation::SimulateCombat()" = client.dll:0x675460 calls 0x6acc80 on the map at
//   +0xa30 with the key at +0xc10 and walks the found element as a vector of pointers, comparing the dword at +0x8c of
//   each pointee (= CMsgRoundCombat::player_player_slot_ in the generated layout, after round_number_ +0x78) with
//   the simulation's player slot (0x6754d4..0x675509); 0x6b0470 is called by the insert 0x6ac960, which client.dll:0x672449
//   calls on the same map (0x67244e). guess: int for the key (the round number) and a non-const pointee.
// Recipe: 14.29.30148 valve, /Ob3 /fp:fast (no function-local statics here, so the game-area static switch is omitted).

#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlhashmaplarge.h"

class CMsgRoundCombat; // src: dac_gamemessages.proto (generated class; only pointers to it are stored)

template void CUtlHashMapLarge<int, CUtlVector<int> >::RehashNodesInBucket(int);              // server.dll:0x1fa410
template void CUtlHashMapLarge<int, CUtlVector<CMsgRoundCombat*> >::RehashNodesInBucket(int); // client.dll:0x6b0470
template int CUtlHashMapLarge<int, CUtlVector<CMsgRoundCombat*> >::Find(const int&) const;    // client.dll:0x6acc80
