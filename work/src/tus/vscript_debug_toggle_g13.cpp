// src: disasm server.dll:0x40d6b0 / client.dll:0x2cca80 (283 B, 4 ch x2);
//      reads source2/vscript_concmd_g13.h.
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/vscript_concmd_g13.h"

extern bool g_bVScriptDebugEnabled; // src: server.dll:0x125e648, client.dll:0x1128498

void VScriptToggleDebugOverlay() { // src: server.dll:0x40d6b0, client.dll:0x2cca80 (283 B, 4 ch)
    if (!g_pVScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
        }
        return;
    }
    g_bVScriptDebugEnabled = !g_bVScriptDebugEnabled;
    if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
        LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "script_debug %s\n",
                          g_bVScriptDebugEnabled ? "ON" : "OFF");
    }
    const char* pszFunc = g_bVScriptDebugEnabled ? "BeginScriptDebug" : "EndScriptDebug";
    void* hFunc = g_pVScriptVM->LookupFunction(pszFunc, nullptr, false);
    if (hFunc) {
        g_pVScriptVM->ExecuteFunction(hFunc, nullptr, 0, nullptr, nullptr, true);
        g_pVScriptVM->ReleaseFunction(hFunc);
    }
}
