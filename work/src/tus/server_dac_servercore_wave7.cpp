// src: server.dll:0x39e610 CDACServerCore::OnServerInitialized (517 B)
//      str: "servercfgfile", "lservercfgfile", "SV:  Executing server config file %s\n",
//           "exec %s\n", "status", "Print status of DCG server"
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>
#include <new>

#include "source2/tier0_memalloc.h"
#include "source2/tier1/utlvector.h"
#include "source2/tier1/utlstring.h"

extern "C" {
__declspec(dllimport) void LoggingSystem_Log(int32_t nChannelID, int32_t eSeverity, const char* pszFmt, ...);
}

class IServerInitService {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual void Slot20(); virtual void Slot21(); virtual void Slot22(); virtual void Slot23();
    virtual void Slot24(); virtual void Slot25(); virtual void Slot26(); virtual void Slot27();
    virtual void Slot28(); virtual void Slot29(); virtual void Slot30(); virtual void Slot31();
    virtual void Slot32(); virtual void Slot33(); virtual void Slot34(); virtual void Slot35();
    virtual void Slot36(); virtual void Slot37(); virtual void Slot38(); virtual void Slot39();
    virtual void Slot40(); virtual void Slot41(); virtual void Slot42(); virtual void Slot43();
    virtual void Slot44(); virtual void Slot45(); virtual void Slot46(); virtual void Slot47();
    virtual void Slot48(); virtual void Slot49(); virtual void Slot50(); virtual void Slot51();
    virtual void Slot52(); virtual void Slot53(); virtual void Slot54(); virtual void Slot55();
    virtual void Slot56(); virtual void Slot57(); virtual void Slot58(); virtual void Slot59();
    virtual void Slot60(); virtual void Slot61(); virtual void Slot62(); virtual void Slot63();
    virtual void Slot64(); virtual void Slot65();
    virtual void OnServerActivated(); // slot 66 (+0x210)
};

class IEngineServerCore {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12(); virtual void Slot13(); virtual void Slot14(); virtual void Slot15();
    virtual void Slot16(); virtual void Slot17(); virtual void Slot18(); virtual void Slot19();
    virtual bool IsDedicatedServer(); // slot 20 (+0xa0)
    virtual void Slot21(); virtual void Slot22(); virtual void Slot23(); virtual void Slot24();
    virtual void Slot25(); virtual void Slot26(); virtual void Slot27(); virtual void Slot28();
    virtual void Slot29(); virtual void Slot30(); virtual void Slot31(); virtual void Slot32();
    virtual void Slot33(); virtual void Slot34();
    virtual void ServerCommand(const char* pszCmd); // slot 35 (+0x118)
};

class ConCommandBase {
public:
    virtual ~ConCommandBase();
};

class ConVarValue {
public:
    uint64_t m_aConVarFields[9];
    const char* m_pszString; // +0x48
};
static_assert(offsetof(ConVarValue, m_pszString) == 0x48, "ConVarValue::m_pszString");

class CConVarRefInit {
public:
    explicit CConVarRefInit(const char* pszName); // src: server.dll:0xbdb030
    ~CConVarRefInit();

    void* m_pConVar;
    ConVarValue* m_pConVarState; // +0x08

    const char* GetString() const { return m_pConVarState->m_pszString; }
};
static_assert(sizeof(CConVarRefInit) == 0x10, "CConVarRefInit size");

class ConCommand : public ConCommandBase {
public:
    ConCommand(const char* pName,
               void (*callback)(),
               const char* pHelpString,
               int64_t flags,
               int (*completionFunc)(const char*, CUtlVector<CUtlString>&)); // src: server.dll:0xbda9f0

    uint64_t m_aCmdFields[11];
};
static_assert(sizeof(ConCommand) == 0x60, "ConCommand size");

class ICVarServer {
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09(); virtual void Slot10(); virtual void Slot11();
    virtual void Slot12();
    virtual void UnregisterConCommand(ConCommandBase* pCmd); // slot 13 (+0x68)
    virtual void Slot14(); virtual void Slot15(); virtual void Slot16(); virtual void Slot17();
    virtual void Slot18(); virtual void Slot19(); virtual void Slot20();
    virtual ConCommandBase* FindCommandBase(const char* pszName); // slot 21 (+0xa8)
};

template <int SIZE_BUF, bool QUIET>
class CFmtStrN {
public:
    virtual void Clear() {}

    bool m_bQuietTruncation; // +0x08
    char m_szBuf[SIZE_BUF];  // +0x09
    int32_t m_nLength;       // +0x10c

    CFmtStrN()
        : m_bQuietTruncation(QUIET)
        , m_nLength(0)
    {
        m_szBuf[0] = '\0';
    }

    const char* Format(const char* pszFormat, ...);
    const char* Access() const { return m_szBuf; }
};
using CFmtStr256 = CFmtStrN<256, false>;
static_assert(offsetof(CFmtStr256, m_nLength) == 0x10c, "CFmtStrN<256,false>::m_nLength");

extern IServerInitService* g_pServerInitService; // src: server.dll:0x12544e0
extern IEngineServerCore* engine;       // src: server.dll:0x12b5fb8
extern ICVarServer* g_pCVar;                     // src: server.dll:0x1254248
extern int32_t LOG_SERVER;                       // src: server.dll:0x127ebec
extern ConCommand* g_pDCGStatusCmd;              // src: server.dll:0x12d6800
extern void ConCmd_DCGStatus();                  // src: server.dll:0x39e330

class CDACServerCore {
public:
    void OnServerInitialized();
};

void CDACServerCore::OnServerInitialized()
{
    g_pServerInitService->OnServerActivated();

    static CConVarRefInit servercfgfile("servercfgfile");
    static CConVarRefInit lservercfgfile("lservercfgfile");

    const char* pszCfgFile = engine->IsDedicatedServer()
        ? servercfgfile.GetString()
        : lservercfgfile.GetString();

    if (pszCfgFile && pszCfgFile[0] != '\0') {
        if (LoggingSystem_IsChannelEnabled(LOG_SERVER, static_cast<LoggingSeverity_t>(1))) {
            LoggingSystem_Log(LOG_SERVER, 1, "SV:  Executing server config file %s\n", pszCfgFile);
        }
        CFmtStrN<256, false> fmt;
        fmt.Format("exec %s\n", pszCfgFile);
        engine->ServerCommand(fmt.Access());
    }

    ConCommandBase* pOldStatus = g_pCVar->FindCommandBase("status");
    g_pCVar->UnregisterConCommand(pOldStatus);

    ConCommand* pNewStatus = new ConCommand("status", ConCmd_DCGStatus, "Print status of DCG server", 0, nullptr);
    ConCommand* pPrev = g_pDCGStatusCmd;
    g_pDCGStatusCmd = pNewStatus;
    if (pPrev) {
        delete pPrev;
    }
}
