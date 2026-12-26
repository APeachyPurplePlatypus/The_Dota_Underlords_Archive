// src: server.dll:0x76daa0 (5ch, 247 B) / client.dll:0x71fd00 (5ch, 247 B)
//      (CUtlVectorKV3<CSaveFieldBucket>::Purge(), 3/3 exact-refs on g_pMemAlloc).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/saverestore_field_buckets.h"

template void CUtlVectorKV3<CSaveFieldBucket>::Purge();
