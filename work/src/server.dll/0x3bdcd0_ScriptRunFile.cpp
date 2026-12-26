// src: str "scripts/vscripts/", "Script not found (%s) \n", "Error running script named %s\n";
//      public Source SDK game/shared/vscript_shared.cpp (VScriptRunScript)
// server.dll:0x3bdcd0 (256 B)
#include <string.h>
#include "../../include/source2/shared_exact_utils_g16.h"
#include "../../include/source2/vscript/hscript.h"

__declspec(dllimport) void DevWarning(const char* pMsg, ...);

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

enum ScriptStatus_t { SCRIPT_ERROR = -1, SCRIPT_DONE, SCRIPT_RUNNING }; // public SDK

// The script machine of the server's own scripts. Only the slots called here have a name. guess: names
class IGameScriptVM {
public:
    virtual void Slot00() = 0; virtual void Slot01() = 0; virtual void Slot02() = 0; virtual void Slot03() = 0;
    virtual void Slot04() = 0; virtual void Slot05() = 0; virtual void Slot06() = 0; virtual void Slot07() = 0;
    virtual void Slot08() = 0; virtual void Slot09() = 0; virtual void Slot10() = 0;
    virtual ScriptStatus_t Run(HSCRIPT hScript, HSCRIPT hScope, bool bWait) = 0; // slot 11 (+0x58)
    virtual void Slot12() = 0; virtual void Slot13() = 0; virtual void Slot14() = 0; virtual void Slot15() = 0;
    virtual void Slot16() = 0;
    virtual void ReleaseScript(HSCRIPT hScript) = 0; // slot 17 (+0x88)
    virtual void Slot18() = 0;
    virtual void Slot19() = 0;
    virtual void Slot20() = 0;
    virtual void Slot21() = 0;
    virtual void Slot22() = 0;
    virtual void Slot23() = 0;
    virtual void Slot24() = 0;
    virtual void Slot25() = 0;
    virtual void Slot26() = 0;
    virtual void Slot27() = 0;
    virtual void Slot28() = 0;
    virtual void Slot29() = 0;
    virtual void Slot30() = 0;
    virtual void Slot31() = 0;
    virtual void Slot32() = 0;
    virtual void Slot33() = 0;
    virtual void Slot34() = 0;
    virtual void Slot35() = 0;
    virtual void Slot36() = 0;
    virtual void Slot37() = 0;
    virtual void Slot38() = 0;
    virtual void Slot39() = 0;
    virtual void Slot40() = 0;
    virtual void Slot41() = 0;
    virtual void Slot42() = 0;
    virtual void Slot43() = 0;
    virtual void Slot44() = 0;
    virtual void Slot45() = 0;
    virtual void Slot46() = 0;
    virtual void Slot47() = 0;
    virtual void Slot48() = 0;
    virtual void Slot49() = 0;
    virtual void Slot50() = 0;
    virtual void Slot51() = 0;
    virtual void Slot52() = 0;
    virtual void Slot53() = 0;
    virtual void Slot54() = 0;
    virtual void Slot55() = 0;
    virtual void Slot56() = 0;
    virtual void Slot57() = 0;
    virtual int LoadScriptFile(const char* pszPath, const char* pszPathID, HSCRIPT* phScript) = 0; // slot 58 (+0x1d0), 1: loaded
};
extern IGameScriptVM* g_pGameScriptVM; // src: server.dll:0x12a77f8

// public SDK VScriptCompileScript; expanded in its only caller
static inline HSCRIPT VScriptCompileScript(IGameScriptVM* pVM, const char* pszScriptName) {
    CFmtStr scriptPath;
    if (!strstr(pszScriptName, "scripts/vscripts/")) {
        scriptPath.Format("scripts/vscripts/%s", pszScriptName);
        pszScriptName = scriptPath;
    }

    HSCRIPT hScript;
    if (pVM->LoadScriptFile(pszScriptName, "GAME", &hScript) == 1)
        DevWarning("Script not found (%s) \n", pszScriptName);
    return hScript;
}

// server.dll:0x3bdcd0
bool VScriptRunScript(const char* pszScriptName, HSCRIPT hScope) {
    IGameScriptVM* pVM = g_pGameScriptVM;
    HSCRIPT hScript = VScriptCompileScript(pVM, pszScriptName);
    if (hScript && pVM->Run(hScript, hScope, true) == SCRIPT_ERROR)
        DevWarning("Error running script named %s\n", pszScriptName);

    pVM->ReleaseScript(hScript);
    return true;
}
