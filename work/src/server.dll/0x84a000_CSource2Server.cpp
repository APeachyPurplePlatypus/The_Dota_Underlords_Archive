// src: RTTI (`??_7CSource2Server@@6B@`); str (`"g:l4d2,"`, `"server_cvar"`, `"cvarname"`,
//      `"cvarvalue"`, `"SV:  can't save, no IEntity2SaveRestore\n"`);
//      export (`tier0.dll!V_snprintf`, `tier0.dll!LoggingSystem_IsChannelEnabled`, `tier0.dll!LoggingSystem_Log`).
// Area: engine | Canonical recipe: 14.29.30037 --profile valve (0 extra flags, 0 /d2).
// Reconstructed Source 2 CSource2Server translation unit (gameinterface.cpp).

#include <stddef.h>
#include <stdint.h>
#include <string.h>

extern "C" {
__declspec(dllimport) int V_snprintf(char* pDest, int destLen, const char* pFormat, ...);
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, int severity);
__declspec(dllimport) int LoggingSystem_Log(int channelID, int severity, const char* pszFmt, ...);
}

extern int LOG_SERVER_SAVE;

class CUtlStringServer {
public:
    const char* m_pString;
    CUtlStringServer() : m_pString(nullptr) {}
    ~CUtlStringServer() {
        if (m_pString) {
            Purge();
        }
    }
    void Purge();
};

class IEntity2SaveRestoreServer {
public:
    virtual void SRSlot0(); virtual void SRSlot1(); virtual void SRSlot2(); virtual void SRSlot3();
    virtual void SRSlot4(); virtual void SRSlot5(); virtual void SRSlot6();
    virtual void RestoreTransition(void* pArg1, void* pArg2, CUtlStringServer* pOutStr, bool bFlag, int nArg5, void* pArg6); // slot 7 (+0x38)
    virtual void SRSlot8(); virtual void SRSlot9(); virtual void SRSlot10(); virtual void SRSlot11();
    virtual void SRSlot12(); virtual void SRSlot13(); virtual void SRSlot14(); virtual void SRSlot15();
    virtual void SRSlot16(); virtual void SRSlot17(); virtual void SRSlot18(); virtual void SRSlot19();
    virtual void SRSlot20(); virtual void SRSlot21(); virtual void SRSlot22(); virtual void SRSlot23();
    virtual void SRSlot24(); virtual void SRSlot25();
    virtual bool CanSaveGame(); // slot 26 (+0xd0)
};

struct CServerEngineGlobals {
    // RULE-EXCEPTION: filler-member, non-schema 0x20b8B prefix before m_pSaveRestore (+0x20b8)
    uint64_t m_aPrefix[0x20b8 / 8];
    IEntity2SaveRestoreServer* m_pSaveRestore; // +0x20b8
};
static_assert(offsetof(CServerEngineGlobals, m_pSaveRestore) == 0x20b8, "m_pSaveRestore");
extern CServerEngineGlobals* g_pServerEngineGlobals;

class IGameEventServer {
public:
    virtual void ESlot0(); virtual void ESlot1(); virtual void ESlot2(); virtual void ESlot3();
    virtual void ESlot4(); virtual void ESlot5(); virtual void ESlot6(); virtual void ESlot7();
    virtual void ESlot8(); virtual void ESlot9(); virtual void ESlot10(); virtual void ESlot11();
    virtual void ESlot12(); virtual void ESlot13(); virtual void ESlot14(); virtual void ESlot15();
    virtual void SetString(const char* pszKey, const char* pszVal); // slot 16 (+0x80)
};

class IGameEventManagerServer {
public:
    virtual void MSlot0(); virtual void MSlot1(); virtual void MSlot2();
    virtual void MSlot3(); virtual void MSlot4(); virtual void MSlot5();
    virtual IGameEventServer* CreateEvent(const char* pszName, bool bForce, int* pCookie); // slot 6 (+0x30)
    virtual bool FireEvent(IGameEventServer* pEvent, bool bDontBroadcast);                 // slot 7 (+0x38)
};
extern IGameEventManagerServer* g_pGameEventManagerServer;

class IServerToolsInfo {
public:
    virtual void TSlot0(); virtual void TSlot1(); virtual void TSlot2(); virtual void TSlot3();
    virtual void TSlot4();
    virtual bool IsInToolsMode(); // slot 5 (+0x28)
};
extern IServerToolsInfo* g_pServerToolsInfo;

struct CServerConVarVal {
    // RULE-EXCEPTION: filler-member, non-schema 0x58B ConVar base before m_nValue (+0x58)
    uint64_t m_aConVarPrefix[11];
    int32_t m_nValue; // +0x58
};
struct CServerConVarRef {
    // RULE-EXCEPTION: filler-member, non-schema 0x38B ConVarRef base before m_pConVar (+0x38)
    uint64_t m_aRefPrefix[7];
    CServerConVarVal* m_pConVar; // +0x38
};
extern CServerConVarRef* g_pServerDebugCvar;

struct CServerGlobalMode {
    // RULE-EXCEPTION: filler-member, non-schema 0x50B CGlobalVars prefix before m_nGameMode (+0x50)
    uint64_t m_aGlobalsPrefix[10];
    int32_t m_nGameMode; // +0x50
};
extern CServerGlobalMode* gpGlobalsServerMode;

class IServerEngineService {
public:
    virtual void SvcSlot0(); virtual void SvcSlot1(); virtual void SvcSlot2(); virtual void SvcSlot3();
    virtual void SvcSlot4(); virtual void SvcSlot5(); virtual void SvcSlot6(); virtual void SvcSlot7();
    virtual void SvcSlot8(); virtual void SvcSlot9(); virtual void SvcSlot10(); virtual void SvcSlot11();
    virtual void SvcSlot12(); virtual void SvcSlot13(); virtual void SvcSlot14(); virtual void SvcSlot15();
    virtual void SvcSlot16(); virtual void SvcSlot17(); virtual void SvcSlot18(); virtual void SvcSlot19();
    virtual void SvcSlot20(); virtual void SvcSlot21(); virtual void SvcSlot22(); virtual void SvcSlot23();
    virtual bool IsDedicatedServer(); // slot 24 (+0xc0)
};
extern IServerEngineService* g_pServerEngineService;

class IServerGameConfig {
public:
    virtual void CfgSlot0(); virtual void CfgSlot1(); virtual void CfgSlot2(); virtual void CfgSlot3();
    virtual void CfgSlot4(); virtual void CfgSlot5(); virtual void CfgSlot6(); virtual void CfgSlot7();
    virtual void CfgSlot8(); virtual void CfgSlot9(); virtual void CfgSlot10(); virtual void CfgSlot11();
    virtual void CfgSlot12(); virtual void CfgSlot13(); virtual void CfgSlot14(); virtual void CfgSlot15();
    virtual void CfgSlot16(); virtual void CfgSlot17(); virtual void CfgSlot18(); virtual void CfgSlot19();
    virtual void CfgSlot20(); virtual void CfgSlot21(); virtual void CfgSlot22(); virtual void CfgSlot23();
    virtual void CfgSlot24(); virtual void CfgSlot25(); virtual void CfgSlot26(); virtual void CfgSlot27();
    virtual void CfgSlot28(); virtual void CfgSlot29(); virtual void CfgSlot30(); virtual void CfgSlot31();
    virtual void ApplyConfig(void* pArg, bool bDedicated); // slot 32 (+0x100)
};
extern IServerGameConfig* g_pServerGameConfig;

struct CServerInitHelpers {
    static void ShutdownSubsystems();
    static void ShutdownEntities();
    static void ShutdownScriptVM(void* pVM, int nFlags);
    static void PopScriptScope();
    static void ShutdownTier1();
    static void RegisterFactory(void* pFactory, void* pDesc);
    static void PushScriptScope(void** ppFactory, int nCount);
    static void PushSingleFactoryScope(void* pFactory) { PushScriptScope(&pFactory, 1); }
    static void FinalizeFactory(void* pFactory, void* pDesc, int nFlags);
};

class CSource2Server {
public:
    virtual ~CSource2Server();
    int32_t m_nFlags;      // +0x08
    void* m_pScriptVM;     // +0x10
    void* m_pReserved18;   // +0x18
    int32_t m_nScopeDepth; // +0x20

    // Reconstructed CSource2Server methods (server.dll)
    void RegisterGameFactory(void* pFactory, void* pDesc);                           // 0x769e10 (90 B)
    void GameShutdown();                                                             // 0x84a000 (61 B)
    void RestoreEntities(void* pArg1, void* pArg2, bool bFlag, int nArg5, void* pArg6); // 0x84bc00 (91 B)
    void ApplyServerConfig(void* pConfig);                                           // 0x84bea0 (73 B)
    int GetServerStartupMode();                                                      // 0x84bef0 (86 B)
    void NotifyConVarChanged(const char* pszName, const char* pszValue);             // 0x84d790 (136 B)
    bool CanSaveGame();                                                              // 0x84d820 (87 B)
};
static_assert(offsetof(CSource2Server, m_nFlags) == 0x08, "m_nFlags");
static_assert(offsetof(CSource2Server, m_pScriptVM) == 0x10, "m_pScriptVM");
static_assert(offsetof(CSource2Server, m_nScopeDepth) == 0x20, "m_nScopeDepth");

void CSource2Server::RegisterGameFactory(void* pFactory, void* pDesc) {
    {
        void* pLocal = pFactory;
        CServerInitHelpers::RegisterFactory(pFactory, pDesc);
        CServerInitHelpers::PushScriptScope(&pLocal, 1);
    }
    ++m_nScopeDepth;
    CServerInitHelpers::FinalizeFactory(pFactory, pDesc, 1);
}

void CSource2Server::GameShutdown() {
    CServerInitHelpers::ShutdownSubsystems();
    CServerInitHelpers::ShutdownEntities();
    CServerInitHelpers::ShutdownScriptVM(m_pScriptVM, m_nFlags);
    while (m_nScopeDepth > 0) {
        CServerInitHelpers::PopScriptScope();
        --m_nScopeDepth;
    }
    CServerInitHelpers::ShutdownTier1();
}

void CSource2Server::RestoreEntities(void* pArg1, void* pArg2, bool bFlag, int nArg5, void* pArg6) {
    CUtlStringServer strError;
    g_pServerEngineGlobals->m_pSaveRestore->RestoreTransition(pArg1, pArg2, &strError, bFlag, nArg5, pArg6);
}

void CSource2Server::ApplyServerConfig(void* pConfig) {
    g_pServerGameConfig->ApplyConfig(pConfig, g_pServerEngineService->IsDedicatedServer());
}

int CSource2Server::GetServerStartupMode() {
    if (g_pServerDebugCvar && g_pServerDebugCvar->m_pConVar->m_nValue != 0) {
        return 5;
    }
    if (g_pServerToolsInfo && g_pServerToolsInfo->IsInToolsMode()) {
        return 5;
    }
    if (gpGlobalsServerMode && gpGlobalsServerMode->m_nGameMode == 3) {
        return 5;
    }
    return 1;
}

void CSource2Server::NotifyConVarChanged(const char* pszName, const char* pszValue) {
    IGameEventServer* pEvent = g_pGameEventManagerServer->CreateEvent("server_cvar", false, nullptr);
    if (pEvent) {
        pEvent->SetString("cvarname", pszName);
        pEvent->SetString("cvarvalue", pszValue);
        g_pGameEventManagerServer->FireEvent(pEvent, false);
    }
}

bool CSource2Server::CanSaveGame() {
    IEntity2SaveRestoreServer* pSaveRestore = g_pServerEngineGlobals->m_pSaveRestore;
    if (!pSaveRestore) {
        if (LoggingSystem_IsChannelEnabled(LOG_SERVER_SAVE, 2)) {
            LoggingSystem_Log(LOG_SERVER_SAVE, 2, "SV:  can't save, no IEntity2SaveRestore\n");
        }
        return true;
    }
    return pSaveRestore->CanSaveGame();
}
