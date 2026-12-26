#pragma once
// src: str `"Test_CheckPoint "` (server.dll:0xeeaf00, client.dll:0xdede70);
//      imp:tier0.dll!_V_strnicmp_fast;
//      proto work/protos/gen/networkbasetypes.pb.h (CNETMsg_StringCmd::command());
//      disasm server.dll:0x74e5d0 / client.dll:0x70ce30 (OnTestCheckPointConsoleCommand, 1ch 119 B x2).
// Source 2 TestScript console-command checkpoint listener (reuses canonical CNETMsg_StringCmd).

#include <stddef.h>
#include <stdint.h>

#include "networkbasetypes.pb.h"

extern "C" {
__declspec(dllimport) int32_t _V_strnicmp_fast(const char* s1, const char* s2, int32_t n); // src: imp:tier0.dll!_V_strnicmp_fast
}

// src: public/networksystem/inetworkserializer.h CNetMessage 0x10-byte header preceding protobuf payload
class CNetMessageHeader {
public:
    virtual ~CNetMessageHeader();
    void* m_pNetMessageInfo; // +0x08
};
static_assert(sizeof(CNetMessageHeader) == 0x10, "CNetMessageHeader size");

// Source 2 CNetMessagePB<net_StringCmd, CNETMsg_StringCmd> layout (command_ at +0x28).
class CNetMessageStringCmd : public CNetMessageHeader, public CNETMsg_StringCmd {
};

// src: public/itestscriptmgr.h ITestScriptMgr (IAppSystem + TestScript virtuals; server.dll:0x74e5f3/0x74e63c)
class ITestScriptSystem {
public:
    virtual bool Connect(void* pFactory);                      // slot 0 (+0x00)
    virtual void Disconnect();                                 // slot 1 (+0x08)
    virtual void* QueryInterface(const char* pName);           // slot 2 (+0x10)
    virtual int32_t Init();                                    // slot 3 (+0x18)
    virtual void Shutdown();                                   // slot 4 (+0x20)
    virtual void PreShutdown();                                // slot 5 (+0x28)
    virtual int32_t GetTier();                                 // slot 6 (+0x30)
    virtual void Reconnect(void* pFactory, const char* pName); // slot 7 (+0x38)
    virtual bool IsSingleton();                                // slot 8 (+0x40)
    virtual void StartTest(const char* pszScript);             // slot 9 (+0x48)
    virtual void StopTest();                                   // slot 10 (+0x50)
    virtual void RunFrame();                                   // slot 11 (+0x58)
    virtual void CheckPoint(const char* pszName);              // slot 12 (+0x60) src: server.dll:0x74e63c
    virtual bool IsTestingActive();                            // slot 13 (+0x68) src: server.dll:0x74e5f3
};

extern ITestScriptSystem* g_pTestScriptSystem; // src: server.dll:0x12542c8, client.dll:0x111bbc8 (ITestScriptMgr; 0x70ce44)

bool OnTestCheckPointConsoleCommand(const CNetMessageStringCmd* pMsg); // server.dll:0x74e5d0, client.dll:0x70ce30 (1ch, 119 B x2)
