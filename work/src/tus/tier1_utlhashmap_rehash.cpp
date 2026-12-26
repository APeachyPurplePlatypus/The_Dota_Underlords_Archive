// src: public tier1/utlhashmap.h, instantiated by InsertUnconstructed at server.dll:0x2d95c0.
// The PRD map uses 12-byte nodes and the migrated bucket words at +0x28.
// RehashNodesInBucket also occurs at client.dll:0x0be1f0. Both calls resolve to the same
// MurmurHash2 implementation as host.dll:0x2a17a0 (generichash.h). The 160-byte spans
// at server.dll:0xbdf3b0 and client.dll:0xbf8860 are byte-identical to that host span.
#include "source2/tier1/utlhashmap.h"

template void CUtlHashMap<int, float>::RehashNodesInBucket(int);
