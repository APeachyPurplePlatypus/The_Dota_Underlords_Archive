// src: RTTI .?AVCSource2Server@@ vtable slot 6 (server.dll:0x849da0); str "SoundSystem001", "SoundOpSystem001",
//      "SceneFileCache002", ... "DACGameManager001", "Source2ServerConfig001".
// IAppSystem::GetDependencies: the module / interface pairs this app system needs connected first.
// Recipe: game area, toolset 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast (function-local static table).
#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_gameinterface.h"

const AppSystemInfo_t* CSource2Server::GetDependencies() {
    static AppSystemInfo_t appSystems[] = {
        { "soundsystem", "SoundSystem001" },
        { "soundsystem", "SoundOpSystem001" },
        { "scenefilecache", "SceneFileCache002" },
        { "scenefilecache", "ResponseRulesCache001" },
        { "particles", "ParticleSystemMgr003" },
        { "networksystem", "NetworkSystemVersion001" },
        { "host", "PredictionDiffManager001" },
        { "host", "DebugDrawQueueManager001" },
        { "host", "GameModelInfoServer001" },
        { "host", "SaveRestoreDataVersion001" },
        { "host", "HostUtils001" },
        { "vphysics2", "VPhysics2_Interface_001" },
        { "navsystem", "NavSystem001" },
        { "engine2", "Source2EngineToServer001" },
        { "engine2", "VoiceServer002" },
        { "engine2", "Source2EngineToServerStringTable001" },
        { "engine2", "BlackBoxVersion001" },
        { "engine2", "XboxSystemInterface001" },
        { "engine2", "GameEventSystemServerV001" },
        { "host", "DACGameManager001" },
        { "server", "Source2ServerConfig001" },
        { NULL, NULL },
    };
    return appSystems;
}
