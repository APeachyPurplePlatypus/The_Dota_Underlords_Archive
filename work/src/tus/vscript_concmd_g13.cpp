// src: disasm server.dll:0x40e8f0 / client.dll:0x2cdd10 (83 B x2),
//             server.dll:0x40e500 / client.dll:0x2cd8d0 (127 B x2),
//             server.dll:0x40db50 / client.dll:0x2ccf20 (156 B x2).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/vscript_concmd_g13.h"

void CC_VScript_DumpState(const CCommandContext& ctx, const CCommand& args) { // src: server.dll:0x40e8f0, client.dll:0x2cdd10 (83 B)
    (void)ctx;
    (void)args;
    if (!g_pVScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
        }
        return;
    }
    g_pVScriptVM->DumpState();
}

void CC_VScript_ReloadCode(const CCommandContext& ctx, const CCommand& args) { // src: server.dll:0x40e500, client.dll:0x2cd8d0 (127 B)
    (void)ctx;
    if (args.ArgC() > 1 && args.Arg(1)[0] != '\0') {
        if (!g_pVScriptVM) {
            if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
                LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
            }
            return;
        }
        VScriptReplaceClosures(args.Arg(1), nullptr);
    } else if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
        LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "No script specified\n");
    }
}

void CC_VScript_DebugToggle(const CCommandContext& ctx, const CCommand& args) { // src: server.dll:0x40db50, client.dll:0x2ccf20 (156 B)
    (void)ctx;
    if (tolower(args.Arg(1)[0]) == 'w') {
        g_pVScriptVM->Run("ScriptDebugDrawWatchesEnabled = !ScriptDebugDrawWatchesEnabled", true);
    } else if (tolower(args.Arg(1)[0]) == 'm') {
        g_pVScriptVM->Run("ScriptDebugDrawTextEnabled = !ScriptDebugDrawTextEnabled", true);
    } else {
        VScriptToggleDebugOverlay();
    }
}
