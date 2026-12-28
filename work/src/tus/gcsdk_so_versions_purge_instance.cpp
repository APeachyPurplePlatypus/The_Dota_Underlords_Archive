// src: public SDK tier1/utlmap.h (PurgeAndDeleteElements); key and element from the element-size string of the map node
//      (server.dll:0xb47790). Deletes the shared object versions of CGCClient, then the nodes.
//      server.dll:0xb4acb0, client.dll:0xa930a0
#define SOURCE2_NO_GLOBAL_DELETE

#include "source2/gcsdk_client_so_partial.h"
#include "source2/gcsdk_job.h"

template void CUtlMap<GCSDK::CSOID, CGCClient::SOVersion_t*, int, CDefLess<GCSDK::CSOID>>::PurgeAndDeleteElements();
