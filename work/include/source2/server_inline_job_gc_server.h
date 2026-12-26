#pragma once
// src: RTTI (.?AVCInlineJob_CMsgGCToServerUpdateConsoleCommands@@,
//            .?AVCInlineJob_CMsgGCToServerCancelAllocateForMatch@@ in server.dll);
//      str ("Received a cancel match reservation for match %llu\n",
//           "Match reservation was canceled but %llu didn't match the reservation match id %llu or state was invalid: %u\n");
//      imp (tier0.dll!Msg, tier0.dll!Warning);
//      reads work/protos/gen/dac_gcmessages_server.pb.h & entity_common.h read-only.
// Standalone Source 2 server GC-to-server inline job handlers header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_NEW
#include "entity_common.h"
#include "../../protos/gen/dac_gcmessages_server.pb.h"

extern "C" {
__declspec(dllimport) void Msg(const char* pMsg, ...);
__declspec(dllimport) void Warning(const char* pMsg, ...);
}

namespace GCServerInlineJobDetail {

struct CIncomingConsoleCmdsPacket {
    virtual ~CIncomingConsoleCmdsPacket();
    void* m_pNetData;                                // +0x08
    uint32_t m_nMsgType;                             // +0x10
    uint32_t m_nPacketFlags;                         // +0x14
    uint64_t m_nPacketSequence;                      // +0x18
    CMsgGCToServerUpdateConsoleCommands* m_pPayload; // +0x20
};
static_assert(offsetof(CIncomingConsoleCmdsPacket, m_pPayload) == 0x20, "m_pPayload");

class IGCEngineServerCommandSink {
public:
    virtual void Es00(); virtual void Es01(); virtual void Es02(); virtual void Es03();
    virtual void Es04(); virtual void Es05(); virtual void Es06(); virtual void Es07();
    virtual void Es08(); virtual void Es09(); virtual void Es10(); virtual void Es11();
    virtual void Es12(); virtual void Es13(); virtual void Es14(); virtual void Es15();
    virtual void Es16(); virtual void Es17(); virtual void Es18(); virtual void Es19();
    virtual void Es20(); virtual void Es21(); virtual void Es22(); virtual void Es23();
    virtual void Es24(); virtual void Es25(); virtual void Es26(); virtual void Es27();
    virtual void Es28(); virtual void Es29(); virtual void Es30(); virtual void Es31();
    virtual void Es32(); virtual void Es33(); virtual void Es34();
    virtual void ServerCommand(const char* pszCmd); // slot 35 (+0x118)
};

struct CGCServerSlotEntry {
    uint64_t m_unSteamId;    // +0x00
    uint64_t m_unPartyId;    // +0x08
    uint32_t m_nSlotFlags;   // +0x10
    uint32_t m_nTeamIndex;   // +0x14
    uint64_t m_nJoinTime;    // +0x18
};
static_assert(sizeof(CGCServerSlotEntry) == 0x20, "CGCServerSlotEntry size");

struct CServerGCManagerState {
    virtual ~CServerGCManagerState();
    void ResetMatchReservation(); // src: server.dll:0x31e920

    const char* m_pszSystemName;         // +0x008
    uint64_t m_nSystemFlags;             // +0x010
    CUtlVectorRaw m_vecConnectedClients; // +0x018..+0x030
    CGCServerSlotEntry m_Slots[31];      // +0x030..+0x410
    uint32_t m_eReservationState;        // +0x410 (0x1275cc0)
    uint32_t m_nAlign414;                // +0x414
    uint64_t m_unReservationTicket;      // +0x418
    uint64_t m_unReservationCluster;     // +0x420
    uint64_t m_nReservationTimestamp;    // +0x428
    void* m_pLobby;                      // +0x430 (0x1275ce0)
    uint64_t m_unReservedMatchID;        // +0x438 (0x1275ce8)
};
static_assert(offsetof(CServerGCManagerState, m_eReservationState) == 0x410, "m_eReservationState");
static_assert(offsetof(CServerGCManagerState, m_pLobby) == 0x430, "m_pLobby");
static_assert(offsetof(CServerGCManagerState, m_unReservedMatchID) == 0x438, "m_unReservedMatchID");

extern IGCEngineServerCommandSink* g_pGCEngineServer; // src: server.dll:0x12b5fb8
extern CServerGCManagerState g_ServerGCManager;       // src: server.dll:0x12758b0

} // namespace GCServerInlineJobDetail

class CInlineJob_CMsgGCToServerUpdateConsoleCommands {
public:
    void ExecuteFromPacket(GCServerInlineJobDetail::CIncomingConsoleCmdsPacket* pPacket); // server.dll:0x31f6f0 (97 B)
};

class CInlineJob_CMsgGCToServerCancelAllocateForMatch {
public:
    void HandleMessage(void* pPacket, const CMsgGCToServerCancelAllocateForMatch* pMsg); // server.dll:0x31f990 (101 B)
};
