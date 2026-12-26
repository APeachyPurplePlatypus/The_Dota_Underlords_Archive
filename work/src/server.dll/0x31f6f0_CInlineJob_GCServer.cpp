// src: RTTI (.?AVCInlineJob_CMsgGCToServerUpdateConsoleCommands@@,
//            .?AVCInlineJob_CMsgGCToServerCancelAllocateForMatch@@ in server.dll);
//      str ("Received a cancel match reservation for match %llu\n",
//           "Match reservation was canceled but %llu didn't match the reservation match id %llu or state was invalid: %u\n");
//      imp (tier0.dll!Msg, tier0.dll!Warning);
//      reads work/protos/gen/dac_gcmessages_server.pb.h read-only.
// Reconstructed Source 2 server GC-to-server inline job handlers (2 RVAs / 198 B):
//   CInlineJob_CMsgGCToServerUpdateConsoleCommands::ExecuteFromPacket (0x31f6f0, 97 B)
//   CInlineJob_CMsgGCToServerCancelAllocateForMatch::HandleMessage    (0x31f990, 101 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_inline_job_gc_server.h"

// server.dll:0x31f6f0 (97 B)
void CInlineJob_CMsgGCToServerUpdateConsoleCommands::ExecuteFromPacket(
    GCServerInlineJobDetail::CIncomingConsoleCmdsPacket* pPacket) {
    for (const ::std::string& strCmd : pPacket->m_pPayload->console_commands()) {
        GCServerInlineJobDetail::g_pGCEngineServer->ServerCommand(strCmd.c_str());
    }
}

// server.dll:0x31f990 (101 B)
void CInlineJob_CMsgGCToServerCancelAllocateForMatch::HandleMessage(
    void* pPacket, const CMsgGCToServerCancelAllocateForMatch* pMsg) {
    (void)pPacket;
    uint64_t unMatchID = pMsg->match_id();
    Msg("Received a cancel match reservation for match %llu\n", unMatchID);
    uint64_t unReservedID = GCServerInlineJobDetail::g_ServerGCManager.m_unReservedMatchID;
    uint32_t eState = GCServerInlineJobDetail::g_ServerGCManager.m_eReservationState;
    if (unReservedID == unMatchID && eState == 2u) {
        GCServerInlineJobDetail::g_ServerGCManager.m_unReservedMatchID = 0;
        GCServerInlineJobDetail::g_ServerGCManager.ResetMatchReservation();
    } else {
        Warning(
            "Match reservation was canceled but %llu didn't match the reservation match id %llu or state was invalid: %u\n",
            unMatchID,
            unReservedID,
            eState);
    }
}
