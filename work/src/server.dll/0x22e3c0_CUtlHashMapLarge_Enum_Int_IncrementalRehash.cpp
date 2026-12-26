// src: server.dll:0x22e3c0 (CUtlHashMapLarge<EUnitKeyword, int32_t>::IncrementalRehash, 406 B, 5 chunks);
//      called by 0x22d2e0 (InsertInternal) and 0x375e44; hashes 4-byte enum key via MurmurHash3_32(seed 1047).
#include "source2/tier1/utlhashmaplarge.h"

enum EUnitKeyword : int32_t;

template void CUtlHashMapLarge<EUnitKeyword, int32_t>::IncrementalRehash();
