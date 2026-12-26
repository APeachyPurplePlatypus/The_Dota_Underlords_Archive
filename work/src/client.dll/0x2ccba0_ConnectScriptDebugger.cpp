// src: str "Scripting disabled or no server running\n", "Debugger connected\n", "Unable to connect to debugger\n";
//      called by the command "cl_script_attach_debugger" (0x2ccf10).
#include "../../include/source2/interfaces/iscriptmanager.h"
#include "../../include/source2/vscript/script_scope.h"
#include "../../include/source2/entity_common.h"

extern "C" __declspec(dllimport) void Msg(const char* pMsg, ...);
extern int LOG_VScript; // src: client.dll:0x112df14

// client.dll:0x2ccba0 (200 B)
void ConnectScriptDebugger() { // guess: name
    if (!g_pScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VScript, LS_WARNING)) {
            LoggingSystem_Log(LOG_VScript, LS_WARNING, "Scripting disabled or no server running\n");
        }
        return;
    }
    IScriptDebugger* pDebugger = scriptmanager->GetDebugger();
    if (pDebugger->Connect("client")) {
        pDebugger->AttachToVM(g_pScriptVM->GetInternalVM());
        Msg("Debugger connected\n");
    } else {
        Msg("Unable to connect to debugger\n");
    }
}
