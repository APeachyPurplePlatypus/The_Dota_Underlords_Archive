// src: server.dll:0x22cc60 (CUtlHashMapLarge<uint8_t, bool>::InsertInternal, 644 B),
//      server.dll:0x22e0e0 (EnsureCapacity, 427 B), server.dll:0x22e290 (RehashNodesInBucket, 292 B).
#include "source2/tier1/utlhashmaplarge.h"

template class CUtlHashMapLarge<uint8_t, bool>;
