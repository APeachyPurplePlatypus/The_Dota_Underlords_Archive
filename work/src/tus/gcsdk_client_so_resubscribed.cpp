// src: str "NotifyResubscribedUpToDate(%s) [in cache, subscribed]\n"
#include "source2/gcsdk_client_so_partial.h"
#include "source2/gcsdk_shared_object_listener.h"
#include "source2/gcsdk_util_p20.h"

namespace GCSDK {

extern int g_nLogSharedObjects; // server.dll:0x1253eb0, guess: name

const char* RenderSOID(char* pchBuffer, CSOID owner); // server.dll:0xb51f00, guess: name

enum { k_cchSOIDRender = 128 }; // guess: name; the stack buffer of the log lines

enum { k_eSOCacheEvent_Resubscribed = 1 }; // guess: name; the reason the listeners get

} // namespace GCSDK

using namespace GCSDK;

// server.dll:0xb47ee0 / client.dll:0xa902d0 (469 B)
void CGCClient::NotifyResubscribedUpToDate(CSOID owner) {
    int iCache = m_mapSOCache.FindKey(owner);
    if (m_mapSOCache.IsValidIndex(iCache)) {
        CGCClientSharedObjectCache* pCache = m_mapSOCache[iCache];
        if (!pCache->m_bInitialized) {
            pCache->m_bInitialized = true;
            if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE)) {
                char rgchOwner[k_cchSOIDRender];
                LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "NotifyResubscribedUpToDate(%s) [in cache, subscribed]\n",
                                  RenderSOID(rgchOwner, owner));
            }
            for (int i = 0; i < m_vecListeners.Count(); i++) {
                m_vecListeners[i]->SOCacheSubscribed(owner, k_eSOCacheEvent_Resubscribed);
            }
        }
    } else if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE)) {
        char rgchOwner[k_cchSOIDRender];
        LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "NotifyResubscribedUpToDate(%s) [not in cache]\n",
                          RenderSOID(rgchOwner, owner));
    }
}
