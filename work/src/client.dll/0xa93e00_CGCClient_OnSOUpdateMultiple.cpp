// src: guess - CGCSOUpdateMultipleJob calls this handler for a batch of changes to one owner's cache.
// Log and owner declarations follow gcsdk_client_so_messages.cpp.
#include "source2/gcsdk_job.h"
#include "source2/gcsdk_shared_object_cache.h"
#include "source2/gcsdk_util_p20.h"
#include "gcsdk_gcmessages.pb.h"

namespace GCSDK {
extern int g_nLogSharedObjects;
CSOID SOIDFromProto(const CMsgSOIDOwner& msgOwner);
const char* RenderSOID(char* pchBuffer, CSOID owner);
enum { k_cchSOIDRender = 128 };
}

using namespace GCSDK;

void CGCClient::OnSOUpdateMultiple(const CMsgSOMultipleObjects& msg) {
    CSOID owner = SOIDFromProto(msg.owner_soid());
    if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE)) {
        char ownerText[k_cchSOIDRender];
        LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "CGCSOUpdateJob(owner=%s)\n", RenderSOID(ownerText, owner));
    }

    CGCClientSharedObjectCache* cache = FindOrAddSOCache(owner);
    if (!cache)
        return;

    if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE))
        LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "  Added\n");
    for (int i = 0; i < msg.objects_added_size(); ++i) {
        const auto& object = msg.objects_added(i);
        if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE))
            LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "     type %d\n", object.type_id());
        const auto& data = object.object_data();
        cache->BCreateFromMsg(*this, msg.service_id(), object.type_id(), data.data(), data.size());
    }

    if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE))
        LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "  Modified\n");
    for (int i = 0; i < msg.objects_modified_size(); ++i) {
        const auto& object = msg.objects_modified(i);
        if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE))
            LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "     type %d\n", object.type_id());
        const auto& data = object.object_data();
        cache->BUpdateFromMsg(*this, object.type_id(), data.data(), data.size());
    }

    if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE))
        LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "  Removed\n");
    for (int i = 0; i < msg.objects_removed_size(); ++i) {
        const auto& object = msg.objects_removed(i);
        if (LoggingSystem_IsChannelEnabled(g_nLogSharedObjects, LS_MESSAGE))
            LoggingSystem_Log(g_nLogSharedObjects, LS_MESSAGE, "     type %d\n", object.type_id());
        const auto& data = object.object_data();
        cache->BDestroyFromMsg(*this, object.type_id(), data.data(), data.size());
    }

    SetSOCacheVersion(cache, msg.service_id(), msg.version(), -1);
}
