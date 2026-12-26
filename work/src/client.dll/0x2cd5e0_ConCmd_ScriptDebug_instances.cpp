// src: str "ScriptDebugTraceAll( true )" / "ScriptDebugTraceAll( false )" / "ScriptDebugClearWatches()" / "DumpScriptBindings()"
// concommand handlers that forward a one-line script to the script VM (instances of the 0x40e210 handler shape, one per command)
enum LoggingSeverity_t { LS_MESSAGE = 0, LS_WARNING = 1, LS_ASSERT = 2, LS_ERROR = 3 };
extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity);
extern "C" __declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...);
extern int LOG_VScript;
struct IScriptVM {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void Run(const char* pScript, bool bWait);
};
extern IScriptVM* g_pScriptVM;
struct CCommandContext; struct CCommand;
#define SCRIPT_CONCMD(name, text) \
void name(const CCommandContext&, const CCommand&) { \
    if (!g_pScriptVM) { \
        if (LoggingSystem_IsChannelEnabled(LOG_VScript, LS_WARNING)) \
            LoggingSystem_Log(LOG_VScript, LS_WARNING, "Scripting disabled or no server running\n"); \
        return; \
    } \
    g_pScriptVM->Run(text, true); \
}
SCRIPT_CONCMD(ScriptDebugTraceAllOn, "ScriptDebugTraceAll( true )")
SCRIPT_CONCMD(ScriptDebugTraceAllOff, "ScriptDebugTraceAll( false )")
SCRIPT_CONCMD(ScriptDebugClearWatches, "ScriptDebugClearWatches()")
SCRIPT_CONCMD(DumpScriptBindings, "DumpScriptBindings()")
