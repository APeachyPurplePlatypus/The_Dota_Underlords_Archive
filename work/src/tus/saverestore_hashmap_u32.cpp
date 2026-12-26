// src: CUtlHashMap<uint32_t, uint32_t>::~CUtlHashMap (server.dll:0x2d7540 / client.dll:0x0b8bc0, 1ch 288 B x2 = 2 rows);
//      reuses frozen saverestore_hashmap_ops.h CUtlHashMapSave read-only.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE

#include <stdint.h>
#include "source2/saverestore_hashmap_ops.h"

template CUtlHashMapSave<uint32_t, uint32_t>::~CUtlHashMapSave();
