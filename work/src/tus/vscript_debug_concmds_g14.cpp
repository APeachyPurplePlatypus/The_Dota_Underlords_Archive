// src: disasm server.dll:0x40dbf0..0x40e160, 0x40e800 &
//             client.dll:0x2ccfc0..0x2cd530, 0x2cdc20 (11 paired roots = 22 .pdata rows).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/vscript_debug_concmds_g14.h"

void CC_VScript_DebugAddWatch(const CCommandContext& ctx, const CCommand& args) { // src: server.dll:0x40dbf0, client.dll:0x2ccfc0 (136 B x2)
    (void)ctx;
    if (!g_pVScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
        }
        return;
    }
    g_pVScriptVM->Run(CFmtStrN256("ScriptDebugAddWatch( \"%s\" )", args.Arg(1)).Access(), true);
}

void CC_VScript_DebugRemoveWatch(const CCommandContext& ctx, const CCommand& args) { // src: server.dll:0x40dc80, client.dll:0x2cd050 (136 B x2)
    (void)ctx;
    if (!g_pVScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
        }
        return;
    }
    g_pVScriptVM->Run(CFmtStrN256("ScriptDebugRemoveWatch( \"%s\" )", args.Arg(1)).Access(), true);
}

void CC_VScript_DebugAddWatchPattern(const CCommandContext& ctx, const CCommand& args) { // src: server.dll:0x40dd10, client.dll:0x2cd0e0 (136 B x2)
    (void)ctx;
    if (!g_pVScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
        }
        return;
    }
    g_pVScriptVM->Run(CFmtStrN256("ScriptDebugAddWatchPattern( \"%s\" )", args.Arg(1)).Access(), true);
}

void CC_VScript_DebugRemoveWatchPattern(const CCommandContext& ctx, const CCommand& args) { // src: server.dll:0x40dda0, client.dll:0x2cd170 (136 B x2)
    (void)ctx;
    if (!g_pVScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
        }
        return;
    }
    g_pVScriptVM->Run(CFmtStrN256("ScriptDebugRemoveWatchPattern( \"%s\" )", args.Arg(1)).Access(), true);
}

void CC_VScript_DebugAddTextFilter(const CCommandContext& ctx, const CCommand& args) { // src: server.dll:0x40de30, client.dll:0x2cd200 (136 B x2)
    (void)ctx;
    if (!g_pVScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
        }
        return;
    }
    g_pVScriptVM->Run(CFmtStrN256("ScriptDebugAddTextFilter( \"%s\" )", args.Arg(1)).Access(), true);
}

void CC_VScript_DebugRemoveTextFilter(const CCommandContext& ctx, const CCommand& args) { // src: server.dll:0x40dec0, client.dll:0x2cd290 (136 B x2)
    (void)ctx;
    if (!g_pVScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
        }
        return;
    }
    g_pVScriptVM->Run(CFmtStrN256("ScriptDebugRemoveTextFilter( \"%s\" )", args.Arg(1)).Access(), true);
}

void CC_VScript_DebugAddTrace(const CCommandContext& ctx, const CCommand& args) { // src: server.dll:0x40df50, client.dll:0x2cd320 (167 B x2)
    (void)ctx;
    if (!g_pVScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
        }
        return;
    }
    if (args.ArgC() > 1 && args.Arg(1)[0] != '\0') {
        g_pVScriptVM->Run(CFmtStrN256("ScriptDebugAddTrace( \"%s\" )", args.Arg(1)).Access(), true);
    } else if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
        LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "No key specified\n");
    }
}

void CC_VScript_DebugRemoveTrace(const CCommandContext& ctx, const CCommand& args) { // src: server.dll:0x40e000, client.dll:0x2cd3d0 (167 B x2)
    (void)ctx;
    if (!g_pVScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
        }
        return;
    }
    if (args.ArgC() > 1 && args.Arg(1)[0] != '\0') {
        g_pVScriptVM->Run(CFmtStrN256("ScriptDebugRemoveTrace( \"%s\" )", args.Arg(1)).Access(), true);
    } else if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
        LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "No key specified\n");
    }
}

void CC_VScript_DebugAddTraceExpr(const CCommandContext& ctx, const CCommand& args) { // src: server.dll:0x40e0b0, client.dll:0x2cd480 (167 B x2)
    (void)ctx;
    if (!g_pVScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
        }
        return;
    }
    if (args.ArgC() > 1 && args.Arg(1)[0] != '\0') {
        g_pVScriptVM->Run(CFmtStrN256("ScriptDebugAddTrace( %s )", args.Arg(1)).Access(), true);
    } else if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
        LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "No key specified\n");
    }
}

void CC_VScript_DebugRemoveTraceExpr(const CCommandContext& ctx, const CCommand& args) { // src: server.dll:0x40e160, client.dll:0x2cd530 (167 B x2)
    (void)ctx;
    if (!g_pVScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
        }
        return;
    }
    if (args.ArgC() > 1 && args.Arg(1)[0] != '\0') {
        g_pVScriptVM->Run(CFmtStrN256("ScriptDebugRemoveTrace( %s )", args.Arg(1)).Access(), true);
    } else if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
        LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "No key specified\n");
    }
}

void CC_VScript_Help(const CCommandContext& ctx, const CCommand& args) { // src: server.dll:0x40e800, client.dll:0x2cdc20 (143 B x2)
    (void)ctx;
    if (!g_pVScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING)) {
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
        }
        return;
    }
    const char* pszTopic = "";
    if (args.ArgC() > 1) {
        const char* pszArg = args.Arg(1);
        if (pszArg[0] != '\0') {
            pszTopic = pszArg;
        }
    }
    g_pVScriptVM->Run(CFmtStrN256("ScriptFunctionHelp( \"%s\" )", pszTopic).Access(), true);
}
