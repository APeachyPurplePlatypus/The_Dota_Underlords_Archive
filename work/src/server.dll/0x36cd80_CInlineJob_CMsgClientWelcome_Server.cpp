// src: RTTI (.?AVCInlineJob_CMsgClientWelcome_Server@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x36cd80 (21 B, exact-refs).
// Reconstructed Source 2 server CInlineJob_CMsgClientWelcome_Server method (1 RVA / 21 B):
//   BYieldingRunJobFromMsg (0x36cd80, 21 B, exact-refs).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_inline_job_client_welcome.h"

// server.dll:0x36cd80 (21 B)
bool CInlineJob_CMsgClientWelcome_Server::BYieldingRunJobFromMsg(ClientWelcomeJobDetail::CIncomingNetPacket* pPacket) {
    HandleWelcomeMessage(pPacket, pPacket->m_pPayloadMsg);
    return true;
}
