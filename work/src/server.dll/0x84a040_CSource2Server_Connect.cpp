// src: RTTI (.?AVCSource2Server@@, vtable slot 0, server.dll:0x84a040, 1145 B);
//      str ("ConnectTier1/2/3Libraries - Start", "ConnectTier1/2/3Libraries - Finish",
//           "Source2EngineToServer001", "Factories - Start", "VoiceServer002",
//           "Source2EngineToServerStringTable001", "GameModelInfoServer001",
//           "SaveRestoreDataVersion001", "VFileSystem017", "SoundOpSystem001",
//           "SceneFileCache002", "BlackBoxVersion001", "XboxSystemInterface001",
//           "INETSUPPORT_001", "GameConfigServerV001", "-noscripting",
//           "VScriptManager010", "GameEventSystemServerV001", "Factories - Finish");
//      imp:tier0.dll!COM_TimestampedLog, imp:tier0.dll!LoggingSystem_IsChannelEnabled,
//      imp:tier0.dll!LoggingSystem_Log, imp:tier0.dll!CommandLine.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE

#include "source2/server_gameinterface.h"
#include "source2/interfaces/ivengineserver2.h"
#include "source2/interfaces/ihostutils.h"
#include "source2/curtime_warning_g15.h"

extern "C" {
__declspec(dllimport) void COM_TimestampedLog(const char* pszFmt, ...); // src: imp:tier0.dll!COM_TimestampedLog
__declspec(dllimport) int LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const char* pMessageFormat, ...); // src: imp:tier0.dll!LoggingSystem_Log
}

void InitGlobalAllocatorSingleton(); // src: server.dll:0xbfc990 (engine_entityio_p23.h)
void NotifyLinkedCallbacks(int nEventCode); // src: server.dll:0xb3a540 (tier1_kv3_helpers_p22.h)

class ISerializedEntities : public IAppSystem {
public:
    virtual void* AllocateSerializedEntity() = 0;       // slot 11 (+0x58); src: guess
    virtual void ReleaseSerializedEntity(void* p) = 0;  // slot 12 (+0x60); src: guess
    virtual void* GetFieldChangeRegistry() = 0;         // slot 13 (+0x68); src: guess - server.dll:0x84a457
};

extern void* g_pCVar;                     // src: server.dll:0x1254248
extern void* g_pSource2EngineConnected;   // src: server.dll:0x12545b0; guess: name
extern void* g_pSource2Engine;            // src: server.dll:0x1254578
extern void* g_pSharedSymbolTable;        // src: server.dll:0x12bdab8; guess: name
extern void* g_pVoiceServer;              // src: server.dll:0x12b62f8
extern void* modelinfo;                   // src: server.dll:0x12b6388
extern void* g_pSaveRestoreHost;          // src: server.dll:0x12b3868
extern void* filesystem;                  // src: server.dll:0x12b5f90
extern void* soundopsystem;               // src: server.dll:0x12b62e0
extern void* scenefilecache;              // src: server.dll:0x12b5f98
extern void* blackboxrecorder;            // src: server.dll:0x12b5fb0
extern void* xboxsystem;                  // src: server.dll:0x12b62d0
extern void* netsupport;                  // src: server.dll:0x12b5fa0
extern void* g_pGameConfiguration;        // src: server.dll:0x12a88d0
extern void* g_pScriptManager;            // src: server.dll:0x1254480
extern ISerializedEntities* g_pSerializedEntities; // src: server.dll:0x1254500
extern void* g_pFieldChangeRegistry;      // src: server.dll:0x12b6378; guess: name
extern void* g_pGameEventSystem;          // src: server.dll:0x12be0b0
extern void* g_pFieldChangeCallbackMgr;   // src: server.dll:0x12b6370; guess: name

static bool ConnectTier1Base(CreateInterfaceFn factory) {
    ConnectTier1Libraries(&factory, 1);
    return true;
}

static bool ConnectTier2Base(CSource2Server* pSelf, CreateInterfaceFn factory) {
    if (!ConnectTier1Base(factory)) {
        return false;
    }
    ConnectSchemaModuleBase(&factory, 1);
    pSelf->RecordSchemaConnection();
    return true;
}

static bool ConnectTier3Base(CSource2Server* pSelf, CreateInterfaceFn factory) {
    if (!ConnectTier2Base(pSelf, factory)) {
        return false;
    }
    ConnectTier3Libraries(&factory, 1, 1);
    return true;
}

// server.dll:0x84a040 (1145 B, IAppSystem slot 0)
bool CSource2Server::Connect(CreateInterfaceFn factory) {
    COM_TimestampedLog("ConnectTier1/2/3Libraries - Start");
    InitGlobalAllocatorSingleton();
    ConnectTier3Base(this, factory);

    g_pSharedSymbolTable = g_pHostUtils->GetSharedSymbolTable();
    COM_TimestampedLog("ConnectTier1/2/3Libraries - Finish");

    if (!g_pCVar) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "ERROR: CSource2Server::Connect - 'g_pCVar' is NULL\n");
        }
        return false;
    }

    engine = static_cast<IVEngineServer2*>(factory("Source2EngineToServer001", nullptr));
    if (!engine) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "ERROR: CSource2Server::Connect - Failed to connect to engine\n");
        }
        return false;
    }

    gpGlobals = engine->GetGlobalVars();
    if (gpGlobals) {
        gpGlobals->m_pfnInit = CheckCurtimeSimulationWarning;
    }

    g_pSource2Engine = g_pSource2EngineConnected;
    if (!g_pSource2Engine) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "ERROR: CSource2Server::Connect - No g_pSource2Engine\n");
        }
        return false;
    }

    COM_TimestampedLog("Factories - Start");

    g_pVoiceServer = factory("VoiceServer002", nullptr);
    if (!g_pVoiceServer) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "ERROR: CSource2Server::Connect - Failed to connect to g_pVoiceServer\n");
        }
        return false;
    }

    g_pNetworkStringTableEngine = factory("Source2EngineToServerStringTable001", nullptr);
    if (!g_pNetworkStringTableEngine) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "ERROR: CSource2Server::Connect - Failed to connect to networkstringtable\n");
        }
        return false;
    }

    modelinfo = factory("GameModelInfoServer001", nullptr);
    if (!modelinfo) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "ERROR: CSource2Server::Connect - Failed to connect to modelinfo\n");
        }
        return false;
    }

    g_pSaveRestoreHost = factory("SaveRestoreDataVersion001", nullptr);
    if (!g_pSaveRestoreHost) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "ERROR: CSource2Server::Connect - Failed to connect to saverestore data in host.dll\n");
        }
        return false;
    }

    filesystem = factory("VFileSystem017", nullptr);
    if (!filesystem) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "ERROR: CSource2Server::Connect - Failed to connect to filesystem\n");
        }
        return false;
    }

    soundopsystem = factory("SoundOpSystem001", nullptr);
    if (!soundopsystem) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "ERROR: CSource2Server::Connect - Failed to connect to soundopsystem\n");
        }
        return false;
    }

    scenefilecache = factory("SceneFileCache002", nullptr);
    if (!scenefilecache) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "ERROR: CSource2Server::Connect - Failed to connect to scenefilecache\n");
        }
        return false;
    }

    blackboxrecorder = factory("BlackBoxVersion001", nullptr);
    if (!blackboxrecorder) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "ERROR: CSource2Server::Connect - Failed to connect to blackboxrecorder\n");
        }
        return false;
    }

    xboxsystem = factory("XboxSystemInterface001", nullptr);
    if (!xboxsystem) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "ERROR: CSource2Server::Connect - Failed to connect to xboxsystem\n");
        }
        return false;
    }

    netsupport = factory("INETSUPPORT_001", nullptr);
    if (!netsupport) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "ERROR: CSource2Server::Connect - Failed to connect to netsupport\n");
        }
        return false;
    }

    g_pGameConfiguration = factory("GameConfigServerV001", nullptr);
    if (!g_pGameConfiguration) {
        if (LoggingSystem_IsChannelEnabled(LOG_SPAWNGROUP_MGR, LS_ASSERT)) {
            LoggingSystem_Log(LOG_SPAWNGROUP_MGR, LS_ASSERT,
                              "ERROR: CSource2Server::Connect - Failed to connect to g_pGameConfiguration\n");
        }
        return false;
    }

    if (!CommandLine()->CheckParm("-noscripting")) {
        g_pScriptManager = factory("VScriptManager010", nullptr);
    }

    g_pFieldChangeRegistry = g_pSerializedEntities->GetFieldChangeRegistry();
    if (!g_pGameEventSystem) {
        g_pGameEventSystem = factory("GameEventSystemServerV001", nullptr);
    }

    COM_TimestampedLog("Factories - Finish");
    NotifyLinkedCallbacks(0);

    g_pFieldChangeCallbackMgr = engine->GetFieldChangeCallbackMgr();
    m_Factory = factory;
    return true;
}
