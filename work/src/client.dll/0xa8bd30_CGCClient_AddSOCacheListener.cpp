#include <typeinfo>

#include "source2/gcsdk_job.h"
#include "source2/gcsdk_shared_object_cache.h"
#include "source2/gcsdk_shared_object_listener.h"
#include "source2/gcsdk_util_p20.h"

namespace GCSDK {
extern int g_nLogSharedObjects; // src: guess - same channel as RemoveSOCacheListener
}

using namespace GCSDK;

// src: str "Adding listener %s\n", guess - counterpart of RemoveSOCacheListener
bool CGCClient::AddSOCacheListener(ISharedObjectListener* pListener) {
    if (m_vecListeners.HasElement(pListener)) {
        return false;
    }

    if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE)) {
        LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "Adding listener %s\n", typeid(*pListener).name());
    }

    constexpr int k_eSOCacheEvent_ListenerAdded = 5;
    FOR_EACH_MAP_FAST(m_mapSOCache, iCache) {
        CGCClientSharedObjectCache* pCache = m_mapSOCache[iCache];
        if (!pCache->m_bInitialized) {
            continue;
        }
        pListener->SOCacheSubscribed(pCache->GetOwner(), k_eSOCacheEvent_ListenerAdded);
        pCache->NotifyAllCreated(pListener, k_eSOCacheEvent_ListenerAdded);
    }

    m_vecListeners.AddToTail(pListener);
    return true;
}
