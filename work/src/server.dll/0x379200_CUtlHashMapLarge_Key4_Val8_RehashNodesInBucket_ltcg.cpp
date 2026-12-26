// src: disasm (server.dll:0x379200..0x379345, 325 B, 3 CHAININFO chunks);
//      LTCG-specialized CUtlHashMapLarge<EHashKey4, void*>::RehashNodesInBucket(int) on static global map at 0x1275850.

#include <stdint.h>

#include "source2/tier1/utlhashmaplarge.h"

enum EHashKey4 : uint32_t {
    k_EHashKey4_Invalid = 0,
};

static CUtlHashMapLarge<EHashKey4, void*> s_mapGlobalKey4Val8;

int InsertGlobalKey4Val8(EHashKey4 key, void* val) {
    return s_mapGlobalKey4Val8.Insert(key, val);
}
