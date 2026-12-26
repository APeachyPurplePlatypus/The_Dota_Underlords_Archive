// src: str "NotifySOCacheUnsubscribed(%s) [in cache, subscribed]\n"; caller server.dll:0xb452a7 (CGCSOCacheUnsubscribedJob)
#include "source2/gcsdk_client_so_partial.h"
#include "source2/gcsdk_shared_object_listener.h"
#include "source2/gcsdk_util_p20.h"

namespace GCSDK {

extern int g_nLogSharedObjects; // server.dll:0x1253eb0, guess: name

const char* RenderSOID(char* pchBuffer, CSOID owner); // server.dll:0xb51f00, guess: name

enum { k_cchSOIDRender = 128 }; // guess: name; the stack buffer of the log lines

enum { k_eSOIDType_Persistent = 1 };       // guess: name; the client keeps the cache of such an owner
enum { k_eSOCacheEvent_Unsubscribed = 2 }; // guess: name; the reason the listeners get

} // namespace GCSDK

using namespace GCSDK;

// server.dll:0xb480c0 / client.dll:0xa904b0 (762 B)
void CGCClient::NotifySOCacheUnsubscribed(CSOID owner) {
    ForgetSOCacheVersion(owner);

    int iCache = m_mapSOCache.FindKey(owner);
    if (m_mapSOCache.IsValidIndex(iCache)) {
        CGCClientSharedObjectCache* pCache = m_mapSOCache[iCache];
        const bool bKeepCache = owner.m_type == k_eSOIDType_Persistent;
        if (pCache->m_bInitialized) {
            pCache->m_bInitialized = false;
            if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE)) {
                char rgchOwner[k_cchSOIDRender];
                LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "NotifySOCacheUnsubscribed(%s) [in cache, subscribed]\n",
                                  RenderSOID(rgchOwner, owner));
            }
            for (int i = 0; i < m_vecListeners.Count(); i++) {
                m_vecListeners[i]->SOCacheUnsubscribed(owner, k_eSOCacheEvent_Unsubscribed);
            }
            if (!bKeepCache) {
                for (int i = 0; i < m_vecListeners.Count(); i++) {
                    pCache->NotifyAllDestroyed(m_vecListeners[i], k_eSOCacheEvent_Unsubscribed);
                }
            }
        } else if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE)) {
            char rgchOwner[k_cchSOIDRender];
            LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "NotifySOCacheUnsubscribed(%s) [in cache, not subscribed]\n",
                              RenderSOID(rgchOwner, owner));
        }
        if (!bKeepCache) {
            delete pCache;
            m_mapSOCache.RemoveAt(iCache);
        }
    } else if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE)) {
        char rgchOwner[k_cchSOIDRender];
        LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "NotifySOCacheUnsubscribed(%s) [not in cache]\n",
                          RenderSOID(rgchOwner, owner));
    }
}
