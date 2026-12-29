// src: public SDK gcsdk/gcclient.cpp (CGCClient::Uninit); callers: CGCClient::~CGCClient (server.dll:0xb42940),
//      CGCClientSystem::Shutdown (server.dll:0x9dc880, client.dll:0x9367a0), CDACServerGCSystem::Shutdown (server.dll:0x31c0f0)
// server.dll:0xb4c4a0 (605 B), client.dll:0xa94cd0 (605 B)

#include "source2/gcsdk_job.h"
#include "source2/gcsdk_shared_object_cache.h"
#include "source2/gcsdk_shared_object_listener.h"

namespace GCSDK {

// The reason a listener gets with SOCacheUnsubscribed when the client drops caches during Uninit. guess: name
enum { k_eSOCacheEvent_Unsubscribed = 6 };

} // namespace GCSDK

using namespace GCSDK;

void CGCClient::Uninit() {
    m_CallbackGCMessageAvailable.Unregister();

    int i = m_mapSOCache.FirstInorder();
    while (m_mapSOCache.IsValidIndex(i)) {
        int iNext = m_mapSOCache.NextInorder(i);
        CGCClientSharedObjectCache* pCache = m_mapSOCache[i];
        if (pCache) {
            if (pCache->m_bInitialized) {
                for (int j = 0; j < m_vecListeners.Count(); ++j) {
                    m_vecListeners[j]->SOCacheUnsubscribed(pCache->GetOwner(), k_eSOCacheEvent_Unsubscribed);
                }
            }
            delete pCache;
            m_mapSOCache.RemoveAt(i);
        }
        i = iNext;
    }

    m_JobMgr.Uninit();

    m_pMessageDispatcher = nullptr;
    m_pSteamUser = nullptr;
    m_pSteamGameServer = nullptr;
    m_eConnectionStatus = 4;
    m_ulTimeLastHello = 0;
    m_ulTimeStatusChanged = 0;
    m_ulTimeLoggedOn = 0;
    m_unAppID = 0;
    m_bSimulateGCDown = false;
    m_nHelloVersion = 0;
    m_nHelloVersionSent = -1;
    m_bRepeatHello = true;
    m_nHelloField2d8 = 0;
    m_nHelloField2dc = -1;
}
