// src: public GCSDK gcclient_sharedobjectcache.cpp (CGCClientSharedObjectCache::BParseCacheSubscribedMsg);
//      caller server.dll:0xb4a1dc (CGCClient::OnSOCacheSubscribed)
#include "source2/gcsdk_job.h"
#include "source2/gcsdk_shared_object_cache.h"

namespace GCSDK {

// server.dll:0xb55750 / client.dll:0xaa2cc0 (39 B)
bool CGCClientSharedObjectCache::BParseCacheSubscribedMsg(CGCClient& client, const CMsgSOCacheSubscribed& msg) {
    const CMsgSOCacheSubscribed* pMsg = &msg;
    return BParseCacheSubscribedMsgs(client, 1, &pMsg, 0, nullptr);
}

} // namespace GCSDK
