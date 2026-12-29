// src: RTTI (.?AVCInlineJob_CMsgGCToClientUpdateConsoleCommands@@ in client.dll, slot 13 / +0x68);
//      reads work/include/source2/client_gameplay_concommands.h and work/protos/gen/dac_gcmessages_client.pb.h read-only.
#include <stddef.h>
#include <stdint.h>

#include "source2/client_gameplay_concommands.h"
#include "../../protos/gen/dac_gcmessages_client.pb.h"

namespace GCClientInlineJobDetail {

struct CIncomingClientConsoleCmdsPacket {
    virtual ~CIncomingClientConsoleCmdsPacket();
    void* m_pNetData;                                // +0x08
    uint32_t m_nMsgType;                             // +0x10
    uint32_t m_nPacketFlags;                         // +0x14
    uint64_t m_nPacketSequence;                      // +0x18
    CMsgGCToClientUpdateConsoleCommands* m_pPayload; // +0x20
};
static_assert(offsetof(CIncomingClientConsoleCmdsPacket, m_pPayload) == 0x20, "m_pPayload");

} // namespace GCClientInlineJobDetail

class CInlineJob_CMsgGCToClientUpdateConsoleCommands {
public:
    void ExecuteFromPacket(GCClientInlineJobDetail::CIncomingClientConsoleCmdsPacket* pPacket); // client.dll:0x645550 (97 B)
};

// client.dll:0x645550 (97 B)
void CInlineJob_CMsgGCToClientUpdateConsoleCommands::ExecuteFromPacket(
    GCClientInlineJobDetail::CIncomingClientConsoleCmdsPacket* pPacket) {
    for (const ::std::string& strCmd : pPacket->m_pPayload->console_commands()) {
        g_pClientEngineCmdWin->ClientCmd(strCmd.c_str());
    }
}
