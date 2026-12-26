// src: disasm (server.dll:0x1fbdc0..0x1fbf05, 325 B, 3 CHAININFO chunks);
//      LTCG-specialized CUtlHashMapLarge<EHashKey4, uint32_t>::RehashNodesInBucket(int) on static global map.

#include <stdint.h>

#include "source2/tier1/utlhashmaplarge.h"

enum EHashKey4 : uint32_t {
    k_EHashKey4_Invalid = 0,
};

static CUtlHashMapLarge<EHashKey4, uint32_t> s_mapGlobalKey4;

int InsertGlobalKey4(EHashKey4 key, uint32_t val) {
    return s_mapGlobalKey4.Insert(key, val);
}
