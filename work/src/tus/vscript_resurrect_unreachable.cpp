// src: str "script_resurrect_unreachable" (console command, server.dll:0x40e460, client.dll:0x2cd830, 155 B each); str
//      "ResurrectedUnreachables%d", "Scripting disabled or no server running\n"
#include "source2/vscript_concmd_g13.h"
#include "source2/tier1/fmtstr.h"

static int s_nResurrectedNames; // src: server.dll:0x12d8b68, client.dll:0x11975d4; guess: name

// guess: name, after the command and its neighbour CC_VScript_ReloadCode
void CC_VScript_ResurrectUnreachable(const CCommandContext& ctx, const CCommand& args) {
    (void)ctx;
    if (!g_pVScriptVM) {
        if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, LS_WARNING))
            LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, LS_WARNING, "Scripting disabled or no server running\n");
        return;
    }

    // The shipped code passes the first character itself, widened to a pointer (movsx rdx, byte ptr [rax]), not the string.
    const char* pszArg = args.Arg(1);
    g_pVScriptVM->CollectGarbage(*pszArg ? (const char*)*pszArg : CFmtStr("ResurrectedUnreachables%d", ++s_nResurrectedNames).Get(), true);
}
