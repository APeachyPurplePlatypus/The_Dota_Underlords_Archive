// src: str "%8.3f[%d] %s:  %s" (client.dll:0xe94190), str "ScenePrint" logging channel (dyninit 0x054b90),
//      str "scene_print" ConVar (object client.dll:0x1179400, dyninit 0x054b10)
// Source 2 game/shared/sceneentity_shared.cpp: Scene_Printf (client.dll:0x88fd90, chained 262 B).
// The ConVar and the logging channel are defined in this TU in the original source; their registration
// initializers are recorded elsewhere, so they are referenced as externs here.
#include <stdarg.h>
#include "../../include/source2/tier1/convar.h"
#include "../../include/source2/client_entities.h"

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int maxLen, const char* pFormat, va_list params);

extern ConVar scene_print;         // src: str "scene_print" (client.dll:0x1179400)
extern int LOG_SCENE_PRINT;        // src: str "ScenePrint" (client.dll:0x115de9c, registered by dyninit 0x054b90)

// src: str "%8.3f[%d] %s:  %s" (client.dll:0x88fd90)
void Scene_Printf(const char* pFormat, ...) {
    int val = scene_print.GetInt();
    if (!val)
        return;

    if (val >= 2) {
        // client build: CBaseEntity::IsServer() is false
        if (val != 3)
            return;
    }

    va_list marker;
    char msg[8192];

    va_start(marker, pFormat);
    V_vsnprintf(msg, sizeof(msg), pFormat, marker);
    va_end(marker);

    // Log_Msg-style call at severity 1, the value the binary passes (LS_WARNING in the shared LoggingSeverity_t)
    if (LoggingSystem_IsChannelEnabled(LOG_SCENE_PRINT, LS_WARNING)) {
        LoggingSystem_Log(LOG_SCENE_PRINT, LS_WARNING, "%8.3f[%d] %s:  %s", ReadClientCurTime(),
                          g_pClientGlobalVars->m_nTickCount, "cl", msg);
    }
}
