// src: str "scripts/vscripts/", "scripts/vscripts/%s", "Script not found (%s) \n", "Error running script named %s\n";
//      imp:tier0.dll!?DevWarning@@YAXPEBDZZ; public Source SDK vscript_shared.cpp (VScriptCompileScript / VScriptRunScript)
// client.dll:0x277cf0 (250 B)
#include <string.h>
#include "source2/tier1/fmtstr.h"
#include "source2/vscript/script_scope.h"

__declspec(dllimport) void DevWarning(const char* pMsg, ...); // src: imp:tier0.dll!?DevWarning@@YAXPEBDZZ

static inline HSCRIPT VScriptCompileScript(const char* pszScriptName, IScriptVM* pVM) {
    CFmtStr scriptPath;
    if (!strstr(pszScriptName, "scripts/vscripts/")) {
        scriptPath.sprintf("scripts/vscripts/%s", pszScriptName);
        pszScriptName = scriptPath;
    }

    HSCRIPT hScript;
    if (pVM->LoadScriptFile(pszScriptName, "GAME", &hScript) == 1) {
        DevWarning("Script not found (%s) \n", pszScriptName);
    }
    return hScript;
}

// src: guess - compiles and runs a VScript file in a given scope on an explicit IScriptVM
void VScriptRunScript(const char* pszScriptName, HSCRIPT hScope, IScriptVM* pVM) {
    HSCRIPT hScript = VScriptCompileScript(pszScriptName, pVM);
    if (hScript) {
        if (pVM->Run(hScript, hScope, true) == SCRIPT_ERROR) {
            DevWarning("Error running script named %s\n", pszScriptName);
        }
    }
    pVM->ReleaseScope(hScript);
}
