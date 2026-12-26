// src: public tier1 utlhashmap.h RehashNodesInBucket (bit-vector form), body in the shared header
//      work/include/source2/tier1/utlhashmaplarge_inorder.h; nothing is re-typed here.
// CUtlHashMapLarge<K, T, L, H>::RehashNodesInBucket(int iBucketSrc): out-of-line instantiations in game code. The code
// depends only on the key hash and on the node layout, so the linker folded every map of one node shape into one
// address; an address is named by a map that provably uses it.
//
// server.dll:0x2d9870 (287 B, node 12 B = int key, 4-byte element, link): CUtlHashMapLarge<int, float>.
//   Evidence: its caller server.dll:0x2d8370 (the key-only find-or-insert) is called by CDAC_NPC code
//   server.dll:0x2b5340 on the map at CDAC_NPC +0x748 and by server.dll:0x2a7a60 on the map at +0x7f8, and 0x2a7a60
//   then does float arithmetic on the element (`movss xmm0,[nodes + i*12 + 4]; addss xmm0,xmm7; movss [..],xmm0`,
//   0x2a80ef..0x2a80f9). guess: the key type int (a 4-byte integer hashed with the 32-bit mix; the key variable is
//   loaded from an int32 field, 0x2b5744).
// client.dll:0x2487f0 (the same bytes): CUtlHashMapLarge<int, int>.
//   Evidence: its caller client.dll:0x2482d0 (the key + element find-or-insert) is called at client.dll:0x245e1d with
//   an element variable set to integer 0 and the stored element is then tested with `cmp dword ptr [nodes + i*12 + 4], 0`
//   (0x245e2d). guess: int for both types (4-byte integers; no float use at either call site).
// Recipe: game area, 14.29.30148, /Ob3 /d2OptimizeMagicStatics- /fp:fast.

#include <stddef.h>
#include <stdint.h>
#include "source2/tier1/utlhashmaplarge_inorder.h"

template void CUtlHashMapLarge<int, float>::RehashNodesInBucket(int); // server.dll:0x2d9870
template void CUtlHashMapLarge<int, int>::RehashNodesInBucket(int);   // client.dll:0x2487f0
