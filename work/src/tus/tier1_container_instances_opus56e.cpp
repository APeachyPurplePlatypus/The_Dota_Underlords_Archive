// Out-of-line members of tier1 containers used by the item schema and game rules code. The element types are not
// known: only their sizes and destructors show in the code (guess: every key and element type below).
// src: server.dll:0x1f9ac0, 0x1f3560, 0x1f9180; client.dll:0x6afd90, 0x6abff0, 0x664ff0

#include "../../include/source2/tier1/utlvector.h"
#include "../../include/source2/tier1/utlrbtree.h"
#include "../../include/source2/tier1/utlmap.h"
#include "../../include/source2/tier1/utlhashmaplarge.h"

typedef CUtlVector<int> IntVector_t;

// server.dll:0x1f9ac0, client.dll:0x6afd90: 24-byte nodes, a 32-bit key and an 8-byte element
template void CUtlHashMapLarge<int, void*>::RehashNodesInBucket(int);

// server.dll:0x1f3560, client.dll:0x6abff0: 48-byte nodes, an 8-byte key and a vector
template void CUtlMap<uint64_t, IntVector_t, int>::CTree::RemoveAll();

// server.dll:0x1f9180, client.dll:0x664ff0
template void CUtlMap<uint64_t, IntVector_t, int>::CTree::Purge();
