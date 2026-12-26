// src: str "scripts/vscripts/", "Script not found (%s) \n", "Error running script named %s\n", "IncludeScript stack overflow\n";
//      public Source SDK vscript_shared.cpp (VScriptCompileScript, VScriptRunScript), vscript_server.cpp (IncludeScript)
// server.dll:0xb3da80, client.dll:0xa6f1f0 (533 B)
#include <string.h>
#include "source2/shared_exact_utils_g16.h"
#include "source2/vscript/script_scope.h"
#include "source2/vscript_concmd_g13.h"

// src: RTTI .?AV?$CFmtStrN@$0BAA@$0A@@@ (vftable server.dll:0xc6a280)
template <int SIZE_BUF, bool QUIET_TRUNCATION = false>
class CFmtStrN : public CFmtStrQuietN<SIZE_BUF> {
public:
    CFmtStrN() {
        this->m_bQuietTruncation = QUIET_TRUNCATION;
        this->m_szBuf[0] = 0;
        this->m_nLength = 0;
    }
    void Clear() override;
    operator const char*() const { return this->m_szBuf; }
};
typedef CFmtStrN<256> CFmtStr;

// severity 2 (the shared LoggingSeverity_t has no name for it that fits; public Source 2 SDK: LS_WARNING). guess: name
static const LoggingSeverity_t SCRIPT_LOG_WARNING = static_cast<LoggingSeverity_t>(2);

extern int g_nScriptRunDepth;  // guess: name; src: server.dll:0x1253b3c, client.dll:0x111b36c
extern bool g_bScriptNotFound; // guess: name; src: server.dll:0x1253b49

static inline void ScriptWarning(const char* pszMessage) {
    if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, SCRIPT_LOG_WARNING))
        LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, SCRIPT_LOG_WARNING, pszMessage);
}
static inline void ScriptWarning(const char* pszFormat, const char* pszScriptName) {
    if (LoggingSystem_IsChannelEnabled(LOG_VSCRIPT_CHANNEL, SCRIPT_LOG_WARNING))
        LoggingSystem_Log(LOG_VSCRIPT_CHANNEL, SCRIPT_LOG_WARNING, pszFormat, pszScriptName);
}

// public SDK VScriptCompileScript
static inline HSCRIPT VScriptCompileScript(const char* pszScriptName, bool bWarnMissing) {
    g_bScriptNotFound = false;
    CFmtStr scriptPath;
    if (!strstr(pszScriptName, "scripts/vscripts/")) {
        scriptPath.Format("scripts/vscripts/%s", pszScriptName);
        pszScriptName = scriptPath;
    }

    HSCRIPT hScript;
    if (g_pScriptVM->LoadScriptFile(pszScriptName, "GAME", &hScript) == 1) {
        if (bWarnMissing)
            ScriptWarning("Script not found (%s) \n", pszScriptName);
        g_bScriptNotFound = true;
    }
    return hScript;
}

class CEntitySystem {
public:
    bool RunScriptFile(const char* pszScriptName, HSCRIPT hScope, bool bWarnMissing); // guess: name
};

bool CEntitySystem::RunScriptFile(const char* pszScriptName, HSCRIPT hScope, bool bWarnMissing) {
    if (!g_pScriptVM) {
        ScriptWarning("Scripting disabled or no server running\n");
        return false;
    }
    if (!pszScriptName || !*pszScriptName) {
        ScriptWarning("Cannot run script: NULL script name\n");
        return false;
    }
    if (g_nScriptRunDepth > 16) {
        ScriptWarning("IncludeScript stack overflow\n");
        return false;
    }

    g_nScriptRunDepth++;
    HSCRIPT hScript = VScriptCompileScript(pszScriptName, bWarnMissing);
    bool bSuccess = false;
    if (hScript) {
        bSuccess = g_pScriptVM->Run(hScript, hScope, true) != SCRIPT_ERROR;
        if (!bSuccess)
            ScriptWarning("Error running script named %s\n", pszScriptName);
        g_pScriptVM->ReleaseScript(hScript);
    }
    g_nScriptRunDepth--;
    return bSuccess;
}
