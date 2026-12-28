#pragma once
// src: guess - cached server lobby state shared by the update handlers at
// server.dll:0x31dde0 and 0x31df50. CGCLobbyOwnerRecord exposes the owner
// without requiring generated protobuf headers in other GC system users.
#include "source2/server_gcsystem.h"
#include "source2/gcsdk_shared_object_cache.h"
#include "source2/client_dac_party.h"
#include "dac_gcmessages_server.pb.h"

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

static_assert(sizeof(CDACActiveLobbyState) == sizeof(CGCLobbyOwnerRecord), "active lobby size");
static_assert(offsetof(CDACActiveLobbyState, m_StaticLobby) == 0x90, "static lobby offset");

// src: str - lobby factories registered at server.dll:0x31c190
enum {
    k_nLobbyTypeID = 0x65,
    k_nServerDynamicLobbyTypeID = 0x66,
    k_nServerStaticLobbyTypeID = 0x69,
};
class CDACServerStaticLobby : public GCSDK::CProtoBufSharedObject<CSODACServerStaticLobby, k_nServerStaticLobbyTypeID> {
public:
    void Dump() const override; // server.dll:0x0c7d20
};

// The two existing update handlers use different names for the same active record.
struct CDACActiveLobbyRecord;
class CDACLobbySO;
class CDACServerDynamicLobbySO;
void OnLobbyUpdated(CDACServerGCSystem*, CDACActiveLobbyRecord*, const CDACLobbySO*); // server.dll:0x31dde0
void OnServerDynamicLobbyUpdated(CDACServerGCSystem*, CDACActiveLobbyState*, const CDACServerDynamicLobbySO*); // server.dll:0x31df50
bool ProtoBufMessagesDiffer(const google::protobuf::Message&, const google::protobuf::Message&); // server.dll:0x31d850
