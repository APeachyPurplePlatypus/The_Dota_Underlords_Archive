// src: str "CGCSOCreateJob(owner=%s, type=%d)\n", "CGCSODestroyJob(owner=%s, type=%d)\n", "CGCSOUpdateJob(owner=%s, type=%d)\n";
//      callers server.dll:0xb45337, 0xb453c7, 0xb45457 (the jobs of the three messages).
#include "source2/gcsdk_job.h"
#include "source2/gcsdk_shared_object_cache.h"
#include "source2/gcsdk_util_p20.h"

#include "gcsdk_gcmessages.pb.h"

namespace GCSDK {

extern int g_nLogSharedObjects; // server.dll:0x1253eb0, guess: name

CSOID SOIDFromProto(const CMsgSOIDOwner& msgOwner); // server.dll:0xb522a0, guess: name
const char* RenderSOID(char* pchBuffer, CSOID owner);             // server.dll:0xb51f00, guess: name

enum { k_cchSOIDRender = 128 }; // guess: name; the stack buffer of the log lines

} // namespace GCSDK

using namespace GCSDK;

inline CGCClientSharedObjectCache* CGCClient::FindSOCache(const CSOID& owner) {
    int iCache = m_mapSOCache.FindKey(owner);
    return iCache != m_mapSOCache.InvalidIndex() ? m_mapSOCache[iCache] : nullptr;
}

// server.dll:0xb4b200 / client.dll:0xa93a40 (255 B)
void CGCClient::OnSOCreated(const CMsgSOSingleObject& msg) {
    CSOID owner = SOIDFromProto(msg.owner_soid());
    if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE)) {
        char rgchOwner[k_cchSOIDRender];
        LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "CGCSOCreateJob(owner=%s, type=%d)\n", RenderSOID(rgchOwner, owner), msg.type_id());
    }

    CGCClientSharedObjectCache* pCache = FindOrAddSOCache(owner);
    if (pCache) {
        pCache->BCreateFromMsg(*this, msg.service_id(), msg.type_id(), msg.object_data().data(), msg.object_data().size());
        SetSOCacheVersion(pCache, msg.service_id(), msg.version(), -1);
    }
}

// server.dll:0xb4b300 / client.dll:0xa93b40 (349 B)
void CGCClient::OnSODestroyed(const CMsgSOSingleObject& msg) {
    CSOID owner = SOIDFromProto(msg.owner_soid());
    if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE)) {
        char rgchOwner[k_cchSOIDRender];
        LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "CGCSODestroyJob(owner=%s, type=%d)\n", RenderSOID(rgchOwner, owner), msg.type_id());
    }

    CGCClientSharedObjectCache* pCache = FindSOCache(owner);
    if (pCache) {
        pCache->BDestroyFromMsg(*this, msg.type_id(), msg.object_data().data(), msg.object_data().size());
        SetSOCacheVersion(pCache, msg.service_id(), msg.version(), -1);
    }
}

// server.dll:0xb4b460 / client.dll:0xa93ca0 (349 B)
void CGCClient::OnSOUpdated(const CMsgSOSingleObject& msg) {
    CSOID owner = SOIDFromProto(msg.owner_soid());
    if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE)) {
        char rgchOwner[k_cchSOIDRender];
        LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "CGCSOUpdateJob(owner=%s, type=%d)\n", RenderSOID(rgchOwner, owner), msg.type_id());
    }

    CGCClientSharedObjectCache* pCache = FindSOCache(owner);
    if (pCache) {
        pCache->BUpdateFromMsg(*this, msg.type_id(), msg.object_data().data(), msg.object_data().size());
        SetSOCacheVersion(pCache, msg.service_id(), msg.version(), -1);
    }
}
