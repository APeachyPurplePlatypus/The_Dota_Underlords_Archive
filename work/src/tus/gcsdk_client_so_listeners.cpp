// src: str "Removing listener %s\n"; public SDK gcsdk/gcclient.cpp (CGCClient, m_mapSOCache)
#include <typeinfo>

#include "source2/gcsdk_job.h"
#include "source2/gcsdk_shared_object_cache.h"
#include "source2/gcsdk_shared_object_listener.h"
#include "source2/gcsdk_util_p20.h"

namespace GCSDK {

extern int g_nLogSharedObjects; // server.dll:0x1253eb0, guess: name

// The reason a listener gets with SOCacheUnsubscribed when the client drops it. guess: name
enum { k_eSOCacheEvent_ListenerRemoved = 6 };

} // namespace GCSDK

using namespace GCSDK;

// server.dll:0xb4b090 / client.dll:0xa938d0 (365 B)
bool CGCClient::RemoveSOCacheListener(ISharedObjectListener* pListener) {
    int iListener = m_vecListeners.Find(pListener);
    if (iListener == m_vecListeners.InvalidIndex()) {
        return false;
    }
    if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE)) {
        LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "Removing listener %s\n", typeid(*pListener).name());
    }
    FOR_EACH_MAP_FAST(m_mapSOCache, iCache) {
        CGCClientSharedObjectCache* pCache = m_mapSOCache[iCache];
        if (pCache->m_bInitialized) {
            pListener->SOCacheUnsubscribed(pCache->GetOwner(), k_eSOCacheEvent_ListenerRemoved);
        }
    }
    m_vecListeners.Remove(iListener);
    return true;
}
