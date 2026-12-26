// src: str "CGCSOCacheSubscribedJob(owner=%s) [in cache]\n", "CGCSOCacheSubscribedJob(owner=%s) [not in cache]\n";
//      caller server.dll:0xb45130 (CGCSOCacheSubscribedJob::BYieldingRunJobFromMsg)
#include "source2/gcsdk_job.h"
#include "source2/gcsdk_shared_object_cache.h"
#include "source2/gcsdk_util_p20.h"

#include "gcsdk_gcmessages.pb.h"

namespace GCSDK {

extern int g_nLogSharedObjects; // server.dll:0x1253eb0, guess: name

CSOID SOIDFromProto(const CMsgSOIDOwner& msgOwner);   // server.dll:0xb522a0, guess: name
const char* RenderSOID(char* pchBuffer, CSOID owner); // server.dll:0xb51f00, guess: name

enum { k_cchSOIDRender = 128 }; // guess: name; the stack buffer of the log lines

} // namespace GCSDK

using namespace GCSDK;

// server.dll:0xb4a050 / client.dll:0xa92440 (440 B)
void CGCClient::OnSOCacheSubscribed(const CMsgSOCacheSubscribed& msg) {
    if (!msg.has_owner_soid()) {
        return;
    }

    CSOID owner = SOIDFromProto(msg.owner_soid());
    if (!BCheckSOCacheVersion(SOIDFromProto(msg.owner_soid()), msg.version(), msg.service_id(), msg.sync_version(),
                              msg.service_list_size(), msg.service_list().data(), &msg)) {
        return;
    }

    CGCClientSharedObjectCache* pCache = FindOrAddSOCache(owner);
    if (pCache) {
        if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_WARNING)) {
            char rgchOwner[k_cchSOIDRender];
            LoggingSystem_Log(g_nLogSharedObjects, LS_WARNING, "CGCSOCacheSubscribedJob(owner=%s) [in cache]\n",
                              RenderSOID(rgchOwner, SOIDFromProto(msg.owner_soid())));
        }
        pCache->BParseCacheSubscribedMsg(*this, msg);
    } else if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_WARNING)) {
        char rgchOwner[k_cchSOIDRender];
        LoggingSystem_Log(g_nLogSharedObjects, LS_WARNING, "CGCSOCacheSubscribedJob(owner=%s) [not in cache]\n",
                          RenderSOID(rgchOwner, SOIDFromProto(msg.owner_soid())));
    }
}
