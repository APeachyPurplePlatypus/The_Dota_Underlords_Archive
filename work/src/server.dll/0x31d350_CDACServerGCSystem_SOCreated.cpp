// src: str "SOCreated type = %d owner = %s event=%d\n"; the type numbers are the ones of the factories registered at
//      server.dll:0x31c190 ("CDACLobby", "CDACServerStaticLobby", "CDACServerDynamicLobby")
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "../../include/source2/server_gcsystem.h"
#include "../../include/source2/gcsdk_shared_object_cache.h"
#include "../../include/source2/econ_item.h"

// guess: names
enum {
    k_nLobbyTypeID = 0x65,
    k_nServerDynamicLobbyTypeID = 0x66,
    k_nServerStaticLobbyTypeID = 0x69,
};

// server.dll:0x31d350 (278 B)
void CDACServerGCSystem::SOCreated(GCSDK::CSOID owner, const GCSDK::CSharedObject* pObject, int32_t eEvent) {
    char szBuf[128];
    Msg("SOCreated type = %d owner = %s event=%d\n", pObject->GetTypeID(), Server_RenderSOID(szBuf, owner), eEvent);
    if (pObject->GetTypeID() == k_nLobbyTypeID) {
        OnLobbyCreated(owner, pObject, nullptr, nullptr);
    }
    if (pObject->GetTypeID() == k_nServerStaticLobbyTypeID) {
        OnLobbyCreated(owner, nullptr, pObject, nullptr);
    }
    if (pObject->GetTypeID() == k_nServerDynamicLobbyTypeID) {
        OnLobbyCreated(owner, nullptr, nullptr, pObject);
    }
}
