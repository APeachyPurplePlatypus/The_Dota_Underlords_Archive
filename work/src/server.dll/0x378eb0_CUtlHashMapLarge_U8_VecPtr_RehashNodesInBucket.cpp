// src: disasm server.dll:0x378eb0 (CUtlHashMapLarge<uint8_t, CUtlVector<void*>>::RehashNodesInBucket, 296 B, 3 chunks);
//      called by server.dll:0x374830 (IncrementalRehash) on 40-byte nodes (uint8_t key +0x00, CUtlVector<void*> value +0x08, m_iNextNode +0x20);
//      hashes 1-byte key via MurmurHash3_32(seed 1047, server.dll:0xbdf820).
#include <stdint.h>
#include "source2/tier1/utlhashmaplarge.h"

template void CUtlHashMapLarge<uint8_t, CUtlVector<void*> >::RehashNodesInBucket(int);
