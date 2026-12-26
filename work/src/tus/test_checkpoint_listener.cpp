// src: str `"Test_CheckPoint "` (server.dll:0xeeaf00, client.dll:0xdede70);
//      imp:tier0.dll!_V_strnicmp_fast;
//      proto work/protos/gen/networkbasetypes.pb.h (CNETMsg_StringCmd::command());
//      disasm server.dll:0x74e5d0 / client.dll:0x70ce30 (OnTestCheckPointConsoleCommand, 1ch 119 B x2).
// Reconstructed Source 2 TestScript console-command checkpoint listener.
// Compiler: MSVC 14.29.30037 (`--profile valve -- /Iwork/include /Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src`).

#include <stddef.h>
#include <stdint.h>

#include "source2/test_checkpoint_listener.h"

// server.dll:0x74e5d0 / client.dll:0x70ce30 (1ch, 119 B x2)
bool OnTestCheckPointConsoleCommand(const CNetMessageStringCmd* pMsg) {
    const char* pszCmd = pMsg->command().c_str();
    if (g_pTestScriptSystem && g_pTestScriptSystem->IsTestingActive()) {
        char szPrefix[] = "Test_CheckPoint ";
        if (pszCmd && _V_strnicmp_fast(pszCmd, szPrefix, sizeof(szPrefix) - 1) == 0) {
            g_pTestScriptSystem->CheckPoint(pszCmd + (sizeof(szPrefix) - 1));
        }
    }
    return true;
}
