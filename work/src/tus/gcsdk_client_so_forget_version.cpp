// src: caller server.dll:0xb480de (CGCClient::NotifySOCacheUnsubscribed)
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/gcsdk_client_so_partial.h"

using namespace GCSDK;

// server.dll:0xb49390 / client.dll:0xa91780 (532 B)
void CGCClient::ForgetSOCacheVersion(CSOID owner) {
    int iVersion = m_mapSOVersions.FindKey(owner);
    if (iVersion != m_mapSOVersions.InvalidIndex()) {
        delete m_mapSOVersions[iVersion];
        m_mapSOVersions.RemoveAt(iVersion);
    }

    int iPartial = m_mapPartialSOCache.FindKey(owner);
    if (iPartial != m_mapPartialSOCache.InvalidIndex()) {
        delete m_mapPartialSOCache[iPartial];
        m_mapPartialSOCache.RemoveAt(iPartial);
    }
}
