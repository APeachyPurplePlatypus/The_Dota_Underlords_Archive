// src: callers CDACServerGCSystem::SOUpdated (server.dll:0x31d470), ProtoBufMessagesDiffer (server.dll:0x31d850),
//      CSODACServerDynamicLobby (dac_gcmessages_server.pb.h), CDACServerGCSystem (server_gcsystem.h);
//      server.dll:0x31df50 (272 B, 5 chained chunks); copies updated CSODACServerDynamicLobby if it differs
//      from the active lobby's cached copy, then tail-calls the active lobby refresh helper (0x31e520).
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/server_gcsystem.h"
#include "source2/gcsdk_shared_object_cache.h"
#include "dac_gcmessages_common.pb.h"
#include "dac_gcmessages_server.pb.h"

bool ProtoBufMessagesDiffer(const google::protobuf::Message& msgOld, const google::protobuf::Message& msgNew); // src: server.dll:0x31d850
void OnActiveLobbyUpdated(CDACServerGCSystem* pSystem, CGCLobbyOwnerRecord* pActiveLobby);                     // src: guess - server.dll:0x31e520

struct CDACActiveLobbyState {
    CUtlVectorRaw m_vecMembers;               // +0x00..+0x18
    GCSDK::CSOID m_Owner;                     // +0x18..+0x28
    uint64_t m_unLobbyStateFlags;             // +0x28..+0x30
    const GCSDK::CSharedObject* m_pLobbySO;   // +0x30
    CSODACLobby m_Lobby;                      // +0x38..+0x88
    const GCSDK::CSharedObject* m_pStaticSO;  // +0x88
    CSODACServerStaticLobby m_StaticLobby;    // +0x90..+0x120
    const GCSDK::CSharedObject* m_pDynamicSO; // +0x120
    CSODACServerDynamicLobby m_DynamicLobby;  // +0x128..+0x160
};
static_assert(offsetof(CDACActiveLobbyState, m_DynamicLobby) == 0x128, "m_DynamicLobby offset");
static_assert(sizeof(CDACActiveLobbyState) == 0x160, "CDACActiveLobbyState size");

class CDACServerDynamicLobbySO {
public:
    virtual ~CDACServerDynamicLobbySO();
    CSODACServerDynamicLobby m_Object; // +0x08
};
static_assert(offsetof(CDACServerDynamicLobbySO, m_Object) == 0x08, "m_Object offset");

// src: guess - server.dll:0x31df50 (272 B)
void OnServerDynamicLobbyUpdated(
    CDACServerGCSystem* pSystem,
    CDACActiveLobbyState* pLobby,
    const CDACServerDynamicLobbySO* pNewLobbySO)
{
    if (ProtoBufMessagesDiffer(pLobby->m_DynamicLobby, pNewLobbySO->m_Object)) {
        pLobby->m_DynamicLobby = pNewLobbySO->m_Object;
    }
    OnActiveLobbyUpdated(pSystem, pSystem->m_pActiveLobby);
}
