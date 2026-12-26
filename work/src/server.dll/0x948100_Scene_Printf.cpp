// src: str "%8.3f[%d] %s:  %s" (server.dll:0xf73df8), str "ScenePrint" logging channel (dyninit 0x080ea0),
//      str "scene_print" ConVar (object server.dll:0x128c870, dyninit 0x080e20)
// Source 2 game/shared/sceneentity_shared.cpp: Scene_Printf (server.dll:0x948100, chained 257 B).
// The ConVar and the logging channel are defined in this TU in the original source; their registration
// initializers are recorded elsewhere, so they are referenced as externs here.
#include <stdarg.h>
#include "../../include/source2/server_entities.h"

extern "C" __declspec(dllimport) int V_vsnprintf(char* pDest, int maxLen, const char* pFormat, va_list params);

extern ConVar scene_print;         // src: str "scene_print" (server.dll:0x128c870)
extern int LOG_SCENE_PRINT;        // src: str "ScenePrint" (server.dll:0x1286438, registered by dyninit 0x080ea0)

// src: str "%8.3f[%d] %s:  %s" (server.dll:0x948100)
void Scene_Printf(const char* pFormat, ...) {
    int val = scene_print.m_pParent->m_nValue; // ConVar::GetInt()
    if (!val)
        return;

    if (val >= 2) {
        // server build: CBaseEntity::IsServer() is true
        if (val != 2)
            return;
    }

    va_list marker;
    char msg[8192];

    va_start(marker, pFormat);
    V_vsnprintf(msg, sizeof(msg), pFormat, marker);
    va_end(marker);

    // Log_Msg-style call at severity 1, the value the binary passes (LS_WARNING in the shared LoggingSeverity_t)
    if (LoggingSystem_IsChannelEnabled(LOG_SCENE_PRINT, LS_WARNING)) {
        CGlobalVarsBase* pGlobals = gpGlobals;
        LoggingSystem_Log(LOG_SCENE_PRINT, LS_WARNING, "%8.3f[%d] %s:  %s", !pGlobals ? 0.0f : pGlobals->GetCurTime(),
                          gpGlobals->m_nTickCount, "sv", msg);
    }
}
