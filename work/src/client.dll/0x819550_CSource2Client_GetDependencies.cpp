// src: RTTI .?AVCSource2Client@@ (vtable client.dll:0xe82b28 slot 6); str "SceneFileCache002", "ResponseRulesCache001", ...
//      IAppSystem::GetDependencies: the module / interface pairs this app system needs connected first; server twin 0x849da0.
#include "../../include/source2/appsysteminfo.h"
#include "../../include/source2/client_entities.h"

// client.dll:0x819550 (502 B)
const AppSystemInfo_t* CSource2Client::GetDependencies() {
    static AppSystemInfo_t appSystems[] = {
        { "scenefilecache", "SceneFileCache002" },
        { "scenefilecache", "ResponseRulesCache001" },
        { "networksystem", "NetworkSystemVersion001" },
        { "host", "PredictionDiffManager001" },
        { "host", "DebugDrawQueueManager001" },
        { "host", "GameModelInfoClient001" },
        { "host", "SaveRestoreDataVersion001" },
        { "host", "HostUtils001" },
        { "vphysics2", "VPhysics2_Interface_001" },
        { "materialsystem2", "FontManager_001" },
        { "materialsystem2", "MaterialUtils_001" },
        { "engine2", "VEngineEffects001" },
        { "engine2", "Source2EngineToClientStringTable001" },
        { "engine2", "VENGINE_GAMEUIFUNCS_VERSION005" },
        { "engine2", "GameEventSystemClientV001" },
        { "engine2", "KeyValueCache001" },
        { "host", "DACGameManager001" },
        { nullptr, nullptr },
    };
    return appSystems;
}
