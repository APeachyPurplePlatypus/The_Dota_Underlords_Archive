// src: server.dll:0x769c80 (5ch, 393 B) / client.dll:0x71c4f0 (5ch, 393 B)
//      (CUtlHashMap<uint64_t, CUtlString>::~CUtlHashMap() in entity2 saverestore).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/saverestore_hashmap_ops.h"

template CUtlHashMapSave<uint64_t, CUtlStringSave>::~CUtlHashMapSave();
