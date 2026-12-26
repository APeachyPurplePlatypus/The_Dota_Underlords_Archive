// src: RTTI (`??_7CSource2Server@@6B@`, `??_7CSource2GameClients@@6B@`, `??_7CSpawnGroupMgrGameSystem@@6B@`);
//      str (`"g:l4d2,"`, `"player_connect"`, `"userid"`, `"index"`, `"name"`, `"xuid"`, `"networkid"`,
//           `"address"`, `"bot"`, `"CSpawnGroupMgrGameSystem: flushed %d queued entity calls\n"`);
//      imp:tier0.dll!V_snprintf, imp:steam_api64.dll!SteamInternal_ContextInit,
//      imp:tier0.dll!LoggingSystem_IsChannelEnabled, imp:tier0.dll!LoggingSystem_Log, imp:tier0.dll!g_pMemAlloc.
// Area: engine | Canonical recipe: 14.29.30037 --profile valve (0 extra flags, 0 /d2).
// Reconstructed Source 2 CSource2Server, CSource2GameClients, and CSpawnGroupMgrGameSystem translation unit.

#include "../../include/source2/server_entities.h"
#include "../../include/source2/gameeventmanager.h"
#include "../../include/source2/server_world_gamesystem.h" // g_pWorldEntitySystem

extern "C" {
__declspec(dllimport) void** SteamInternal_ContextInit(void* pContextInitData);
}

extern int LOG_SPAWNGROUP_MGR; // server.dll:0x127ebec

struct CSteamContextInitData {
    void* m_pFn;
    size_t m_nCounter;
    void* m_pInterface;
};

extern CSteamContextInitData g_SteamCtxGameServer;            // server.dll:0x11723f8
extern CSteamContextInitData g_SteamCtxGameServerUtils;       // server.dll:0x11a5918
extern CSteamContextInitData g_SteamCtxGameServerNetworking;  // server.dll:0x11a5a98
extern CSteamContextInitData g_SteamCtxGameServerStats;       // server.dll:0x11a5990
extern CSteamContextInitData g_SteamCtxGameServerHTTP;        // server.dll:0x11a5900
extern CSteamContextInitData g_SteamCtxGameServerInventory;   // server.dll:0x11a5930
extern CSteamContextInitData g_SteamCtxGameServerUGC;         // server.dll:0x11a5a20
extern CSteamContextInitData g_SteamCtxGameServerApps;        // server.dll:0x11a5a38

struct CSteamGameServerAPIContext {
    void* m_pSteamGameServer;           // +0x00 (0x1282f60)
    void* m_pSteamGameServerUtils;      // +0x08 (0x1282f68)
    void* m_pSteamGameServerNetworking; // +0x10 (0x1282f70)
    void* m_pSteamGameServerStats;      // +0x18 (0x1282f78)
    void* m_pSteamGameServerHTTP;       // +0x20 (0x1282f80)
    void* m_pSteamGameServerInventory;  // +0x28 (0x1282f88)
    void* m_pSteamGameServerUGC;        // +0x30 (0x1282f90)
    void* m_pSteamGameServerApps;       // +0x38 (0x1282f98)
};
extern CSteamGameServerAPIContext g_SteamGameServerAPI; // server.dll:0x1282f60

class IEntitySystemAuxListener {
public:
    virtual void AuxSlot0(); virtual void AuxSlot1(); virtual void AuxSlot2(); virtual void AuxSlot3();
    virtual void AuxSlot4(); virtual void AuxSlot5(); virtual void AuxSlot6(); virtual void AuxSlot7();
    virtual void AuxSlot8(); virtual void AuxSlot9(); virtual void AuxSlot10(); virtual void AuxSlot11();
    virtual void AuxSlot12(); virtual void AuxSlot13();
    virtual CUtlStringOwned GetEntityKVString(const char* pszKey); // slot 14 (+0x70)
    virtual void AuxSlot15(); virtual void AuxSlot16(); virtual void AuxSlot17(); virtual void AuxSlot18();
    virtual void AuxSlot19(); virtual void AuxSlot20(); virtual void AuxSlot21(); virtual void AuxSlot22();
    virtual void AuxSlot23(); virtual void AuxSlot24(); virtual void AuxSlot25(); virtual void AuxSlot26();
    virtual void AuxSlot27(); virtual void AuxSlot28(); virtual void AuxSlot29(); virtual void AuxSlot30();
    virtual void AuxSlot31(); virtual void AuxSlot32(); virtual void AuxSlot33(); virtual void AuxSlot34();
    virtual void AuxSlot35();
    virtual CUtlStringOwned GetSpawnGroupDesc(); // slot 36 (+0x120)
};

class CSource2Server {
public:
    bool GetEntityKVString(const char* pszKey, CUtlStringOwned* pOutStr); // server.dll:0x84bd60 (146 B)
    void InitSteamGameServer();                                           // server.dll:0x84acd0 (202 B)
};

class CSource2GameClients {
public:
    bool ClientConnect(int nSlot, const char* pszName, void* pArg3, void* pArg4, void* pArg5, int nArg6); // server.dll:0x84eb30 (67 B)
};

class CSpawnGroupMgrGameSystem {
public:
    CUtlStringOwned GetEntityDesc(); // server.dll:0x40cfc0 (67 B)
    void FlushQueuedCalls();         // server.dll:0x407eb0 (147 B)

    void* m_pVTable;                          // +0x000
    uint64_t m_aSpawnGroupState[0x270 / 8];   // +0x008..+0x278
    CUtlVectorMemAlloc<void*> m_QueuedCalls;  // +0x278..+0x290
};
static_assert(offsetof(CSpawnGroupMgrGameSystem, m_QueuedCalls) == 0x278, "CSpawnGroupMgrGameSystem::m_QueuedCalls");

// server.dll:0x84bd60 (146 B)
bool CSource2Server::GetEntityKVString(const char* pszKey, CUtlStringOwned* pOutStr) {
    IEntitySystemAuxListener* pAux = static_cast<IEntitySystemAuxListener*>(g_pWorldEntitySystem->m_pListenerAux);
    *pOutStr = pAux->GetEntityKVString(pszKey);
    return pOutStr->Length() > 0;
}

// server.dll:0x84acd0 (202 B)
void CSource2Server::InitSteamGameServer() {
    g_SteamGameServerAPI.m_pSteamGameServer = *SteamInternal_ContextInit(&g_SteamCtxGameServer);
    if (!g_SteamGameServerAPI.m_pSteamGameServer) {
        return;
    }
    g_SteamGameServerAPI.m_pSteamGameServerUtils = *SteamInternal_ContextInit(&g_SteamCtxGameServerUtils);
    g_SteamGameServerAPI.m_pSteamGameServerNetworking = *SteamInternal_ContextInit(&g_SteamCtxGameServerNetworking);
    g_SteamGameServerAPI.m_pSteamGameServerStats = *SteamInternal_ContextInit(&g_SteamCtxGameServerStats);
    g_SteamGameServerAPI.m_pSteamGameServerHTTP = *SteamInternal_ContextInit(&g_SteamCtxGameServerHTTP);
    g_SteamGameServerAPI.m_pSteamGameServerInventory = *SteamInternal_ContextInit(&g_SteamCtxGameServerInventory);
    g_SteamGameServerAPI.m_pSteamGameServerUGC = *SteamInternal_ContextInit(&g_SteamCtxGameServerUGC);
    g_SteamGameServerAPI.m_pSteamGameServerApps = *SteamInternal_ContextInit(&g_SteamCtxGameServerApps);
}

// server.dll:0x84eb30 (67 B)
bool CSource2GameClients::ClientConnect(int nSlot, const char* pszName, void* pArg3, void* pArg4, void* pArg5, int nArg6) {
    (void)pszName;
    if (!g_pGameRules) {
        return true;
    }
    return g_pGameRules->ClientConnect(nSlot, static_cast<const char*>(pArg3), pArg4, pArg5, nArg6);
}

// server.dll:0x40cfc0 (67 B)
CUtlStringOwned CSpawnGroupMgrGameSystem::GetEntityDesc() {
    if (g_pWorldEntitySystem) {
        IEntitySystemAuxListener* pAux = static_cast<IEntitySystemAuxListener*>(g_pWorldEntitySystem->m_pListenerAux);
        if (pAux) {
            return pAux->GetSpawnGroupDesc();
        }
    }
    return CUtlStringOwned();
}

// server.dll:0x407eb0 (147 B)
void CSpawnGroupMgrGameSystem::FlushQueuedCalls() {
    if (m_QueuedCalls.Count() > 0) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "CSpawnGroupMgrGameSystem: flushed %d queued entity calls\n",
                              m_QueuedCalls.Count());
        }
        m_QueuedCalls.Purge();
    }
}
