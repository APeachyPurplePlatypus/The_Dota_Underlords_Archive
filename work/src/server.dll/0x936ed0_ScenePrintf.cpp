#define GAME_DLL
// server.dll:0x936ed0 (266 B): the print function of the scene entities; public SDK sceneentity.cpp LocalScene_Printf
// (the shared header and its users still carry the name ScenePrintf).
// src: str "(%0.2f) %s"; str "GetDebugHistoryWritable not available during restore.\n"
#include <stdarg.h>

#include "../../include/source2/server_curtime.h"
#include "../../include/source2/server_world_gamesystem.h"
#include "../../include/source2/server_engine_dac_concommands.h"
#include "../../include/source2/shared_exact_utils_g16.h"

using namespace ServerEngineCmdDetail;

void Scene_Printf(const char* pFormat, ...); // server.dll:0x948100

const int HISTORY_SCENE_PRINT = 2; // public SDK debug history category

// src: public SDK macro ADD_DEBUG_HISTORY; the same text is expanded a second time in server.dll:0x81c0b0 (dbghist_addline)
inline void AddDebugHistoryLine(int nCategory, const char* pszLine) {
    IEntity2SaveRestore* pSave = static_cast<IEntity2SaveRestore*>(g_pWorldEntitySystem->m_pListenerAux);
    if (pSave && pSave->IsRestoring()) {
        if (LoggingSystem_IsChannelEnabled(g_nLogDbgHist, LS_MESSAGE))
            LoggingSystem_Log(g_nLogDbgHist, LS_MESSAGE, "GetDebugHistoryWritable not available during restore.\n");
        return;
    }
    CDebugHistory* pHist = ServerEngineCmdDetail::GetDebugHistoryWritable();
    if (pHist)
        DebugHistory_AddLine(pHist, nCategory, pszLine);
}

void ScenePrintf(const char* pFormat, ...) {
    va_list marker;
    char msg[8192];

    va_start(marker, pFormat);
    V_vsnprintf(msg, sizeof(msg), pFormat, marker);
    va_end(marker);

    Scene_Printf("%s", msg);
    AddDebugHistoryLine(HISTORY_SCENE_PRINT, SharedVarArgs("(%0.2f) %s", CurTime(), msg));
}
