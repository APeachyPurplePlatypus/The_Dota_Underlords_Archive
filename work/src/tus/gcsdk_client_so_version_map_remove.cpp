// The map of the shared object cache versions of CGCClient: the removal fix-up of its tree
// src: CGCClient::m_mapSOVersions (source2/gcsdk_job.h). ForgetSOCacheVersion (server.dll:0xb49390, client.dll:0xa91780)
//      reaches it through CUtlRBTree::Unlink (server.dll:0x891950, client.dll:0xa94f30).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/gcsdk_client_so_partial.h"

// server.dll:0x892180, client.dll:0xa93480 (1,089 B)
typedef CUtlMap<GCSDK::CSOID, CGCClient::SOVersion_t*, int, CDefLess<GCSDK::CSOID> > SOVersionMap_t;
template void CUtlRBTree<SOVersionMap_t::Node_t, int, SOVersionMap_t::CKeyLess>::RemoveRebalance(int);
