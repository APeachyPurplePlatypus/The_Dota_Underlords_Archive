// src: the two element releases of a CKeyValues3Context (see kv3_cluster.h); the context argument is not read.
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/tier1/kv3_cluster.h"

typedef CUtlVectorFixedGrowableKV3<CKV3ArrayCluster*, 4> KV3ArrayClusterList_t;
typedef CUtlVectorFixedGrowableKV3<CKV3TableCluster*, 4> KV3TableClusterList_t;

// server.dll:0xb5b260, client.dll:0xaa7aa0, host.dll:0x27d0c0
template void CKeyValues3Context::FreeClusterElement<CKV3Array, CKV3ArrayCluster, KV3ArrayClusterList_t>(
    CKV3Array*, CKV3ArrayCluster*, KV3ArrayClusterList_t*, CKV3ArrayCluster**);
// server.dll:0xb5b6b0, client.dll:0xaa7ef0, host.dll:0x27d510
template void CKeyValues3Context::FreeClusterElement<CKV3Table, CKV3TableCluster, KV3TableClusterList_t>(
    CKV3Table*, CKV3TableCluster*, KV3TableClusterList_t*, CKV3TableCluster**);
