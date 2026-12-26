// src: str "__ReplaceClosures"; public Source SDK vscript_server.cpp VScriptServerReplaceClosures
// server.dll:0x40d8a0, client.dll:0x2ccc70 (356 B)
#include "source2/vscript/script_scope.h"

// guess: name. The interface at server.dll:0x12a9770 / client.dll:0x1184010; only the called slot is known.
class IScriptManager {
public:
    virtual void SmSlot0() = 0; virtual void SmSlot1() = 0; virtual void SmSlot2() = 0; virtual void SmSlot3() = 0;
    virtual void SmSlot4() = 0;
    virtual HSCRIPT CompileScript(const char* pszScriptName, bool bWarnMissing) = 0; // slot 5 (+0x28)
};
extern IScriptManager* g_pScriptManager; // src: server.dll:0x12a9770, client.dll:0x1184010

bool VScriptReplaceClosures(const char* pszScriptName, HSCRIPT hScope) {
    if (!g_pScriptVM)
        return false;

    HSCRIPT hReplaceClosuresFunc = g_pScriptVM->LookupFunction("__ReplaceClosures", nullptr);
    if (!hReplaceClosuresFunc)
        return false;

    HSCRIPT hNewScript = g_pScriptManager->CompileScript(pszScriptName, true);
    if (!hNewScript) {
        g_pScriptVM->ReleaseFunction(hReplaceClosuresFunc);
        return false;
    }

    g_pScriptVM->Call(hReplaceClosuresFunc, nullptr, true, nullptr, hNewScript, hScope);
    g_pScriptVM->ReleaseFunction(hReplaceClosuresFunc);
    g_pScriptVM->ReleaseScript(hNewScript);
    return true;
}
