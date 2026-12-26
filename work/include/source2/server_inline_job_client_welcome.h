#pragma once
// src: RTTI (.?AVCInlineJob_CMsgClientWelcome_Server@@ in server.dll, COL off=0x0);
//      disasm server.dll:0x36cd80 (21 B, exact-refs).
// Standalone Source 2 server CInlineJob_CMsgClientWelcome_Server header.

#include <stddef.h>
#include <stdint.h>

namespace ClientWelcomeJobDetail {

struct CIncomingNetPacket {
    virtual ~CIncomingNetPacket();
    void* m_pNetData;      // +0x08
    uint64_t m_nHeader10;  // +0x10
    uint64_t m_nHeader18;  // +0x18
    void* m_pPayloadMsg;   // +0x20
};
static_assert(offsetof(CIncomingNetPacket, m_pPayloadMsg) == 0x20, "CIncomingNetPacket::m_pPayloadMsg");

} // namespace ClientWelcomeJobDetail

// ---- CInlineJob_CMsgClientWelcome_Server ----
class CInlineJob_CMsgClientWelcome_Server {
public:
    virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
    virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
    virtual void V08(); virtual void V09(); virtual void V10(); virtual void V11();
    virtual void V12();
    virtual void HandleWelcomeMessage(ClientWelcomeJobDetail::CIncomingNetPacket* pPacket, void* pPayload); // slot 13 (+0x68)

    bool BYieldingRunJobFromMsg(ClientWelcomeJobDetail::CIncomingNetPacket* pPacket); // server.dll:0x36cd80 (21 B, exact-refs)
};
