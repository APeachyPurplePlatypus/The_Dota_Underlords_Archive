// src: str "Server state transitioned to state %s" (0xdfb378);
//      callers CDACServerGCSystem::SOUpdated (server.dll:0x31d470), ProtoBufMessagesDiffer (server.dll:0x31d850),
//      CSODACLobby / ELobbyServerState_Name (dac_gcmessages_common.pb.h), CDACServerGCSystem (server_gcsystem.h);
//      server.dll:0x31dde0 (368 B); copies updated CSODACLobby if it differs, and on transition to SignedOut or
//      Abandoned schedules server quit in 5 seconds if running in GC offline mode.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/server_gcsystem.h"
#include "source2/gcsdk_shared_object_cache.h"
#include "source2/tier1/fmtstr.h"
#include "dac_gcmessages_common.pb.h"
#include "dac_gcmessages_server.pb.h"

extern "C" __declspec(dllimport) int32_t RandomInt(int32_t iLow, int32_t iHigh); // src: imp:vstdlib.dll!RandomInt
extern uint32_t g_rtDACServerTime;                                               // src: server.dll:0x1253e7c

bool ProtoBufMessagesDiffer(const google::protobuf::Message& msgOld, const google::protobuf::Message& msgNew); // src: server.dll:0x31d850

inline void CDACServerGCSystem::ScheduleQuit(int nSeconds, int nRandomRange, const char* pszReason)
{
    if (Server_IsGCOfflineMode()) {
        int nRandomSeconds = RandomInt(0, nRandomRange);
        uint32_t rtQuit = g_rtDACServerTime;
        rtQuit += nRandomSeconds;
        rtQuit += nSeconds;
        m_rtQuit = rtQuit;
        m_strQuitReason = pszReason;
    }
}

struct CDACActiveLobbyRecord {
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
static_assert(offsetof(CDACActiveLobbyRecord, m_Lobby) == 0x38, "m_Lobby offset");
static_assert(sizeof(CDACActiveLobbyRecord) == 0x160, "CDACActiveLobbyRecord size");

class CDACLobbySO {
public:
    virtual ~CDACLobbySO();
    CSODACLobby m_Object; // +0x08
};
static_assert(offsetof(CDACLobbySO, m_Object) == 0x08, "m_Object offset");

// src: guess - server.dll:0x31dde0 (368 B)
void OnLobbyUpdated(
    CDACServerGCSystem* pSystem,
    CDACActiveLobbyRecord* pLobby,
    const CDACLobbySO* pNewLobbySO)
{
    if (ProtoBufMessagesDiffer(pLobby->m_Lobby, pNewLobbySO->m_Object)) {
        pLobby->m_Lobby = pNewLobbySO->m_Object;
    }

    ELobbyServerState eState = pNewLobbySO->m_Object.server_state();
    if (eState == k_eLobbyServerState_SignedOut || eState == k_eLobbyServerState_Abandoned) {
        static bool s_bScheduledQuit = false;
        if (!s_bScheduledQuit) {
            s_bScheduledQuit = true;
            pSystem->ScheduleQuit(5, 0, CFmtStr("Server state transitioned to state %s", ELobbyServerState_Name(eState).c_str()));
        }
    }
}
