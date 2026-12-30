#define GAME_DLL
// server.dll:0x747ba0 (678 B): CEntityIONotify::OnConnectionFired
// src: RTTI .?AVCEntityIONotify@@, str "Entity Output (%0.2f): \"%s\"[%s] -> \"%s\".%s(%s)%s\tActivator \"%s\"[%s]\n",
//      str " with %.1fs delay.", str "GetDebugHistoryWritable not available during restore.\n"
#include "source2/server_curtime.h"
#include "source2/server_world_gamesystem.h"
#include "source2/server_engine_dac_concommands.h"
#include "source2/entity_io_notify.h"
#include "source2/entity_debug_game_system.h"
#include "source2/tier1/fmtstr.h"

using namespace ServerEngineCmdDetail;

extern int g_nLogChannelEntityIO; // src: server.dll:0x1253a4c
extern int V_sprintf_safe(char (&pDest)[512], const char* pFormat, ...); // src: server.dll:0x3c6800
// guess: name; logs entity I/O connection to the entity's debug text overlay (server.dll:0x3a6920)
extern void EntityDebug_LogConnectionFired(CEntityInstance* pCaller, const EntityIOConnection_t* pConnection);

static const uint64_t OVERLAY_MESSAGE_BIT = 0x10; // public Source SDK debugoverlay_shared.h
static const int HISTORY_ENTITY_IO = 0;           // public SDK debug history category

// src: public Source 2 SDK entity2/entityidentity.h (m_name and m_designerName are CUtlSymbolLarge)
static inline const char* GetEntityName(const CEntityInstance* pEnt) {
    return CUtlSymbolLarge(pEnt->m_pEntity->m_name).String();
}
static inline const char* GetEntityClassname(const CEntityInstance* pEnt) {
    return CUtlSymbolLarge(pEnt->m_pEntity->m_designerName).String();
}

// src: public SDK macro ADD_DEBUG_HISTORY (same expansion as server.dll:0x936ed0 ScenePrintf)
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

class CEntityIONotify : public IEntityIONotify {
public:
    void OnConnectionFired(CEntityInstance* pActivator, CEntityInstance* pCaller, EntityIOConnection_t* pConnection) override;
    void OnInputFired(CEntityInstance* pTarget, const char* pszInputName, CEntityInstance* pActivator, CEntityInstance* pCaller, const CVariant& value) override;
    void OnConnectionRemoved(CEntityInstance* pActivator, CEntityInstance* pCaller, EntityIOConnection_t* pConnection) override;
    void OnOutputFired(CEntityInstance* pActivator, CEntityInstance* pCaller, EntityIOOutputDesc_t* pOutput) override;
};

void CEntityIONotify::OnConnectionFired(CEntityInstance* pActivator, CEntityInstance* pCaller, EntityIOConnection_t* pConnection) {
    char szBuffer[512];
    V_sprintf_safe(
        szBuffer,
        "Entity Output (%0.2f): \"%s\"[%s] -> \"%s\".%s(%s)%s\tActivator \"%s\"[%s]\n",
        CurTime(),
        pCaller ? GetEntityName(pCaller) : "NULL",
        pCaller ? GetEntityClassname(pCaller) : "NULL",
        pConnection->m_targetDesc.String(),
        pConnection->m_targetInput.String(),
        pConnection->m_valueOverride.String(),
        pConnection->m_flDelay != 0.0f ? CFmtStr(" with %.1fs delay.", pConnection->m_flDelay).Get() : "",
        pActivator ? GetEntityName(pActivator) : "NULL",
        pActivator ? GetEntityClassname(pActivator) : "NULL");

    if (LoggingSystem_IsChannelEnabled(g_nLogChannelEntityIO, LS_MESSAGE)) {
        LoggingSystem_Log(g_nLogChannelEntityIO, LS_MESSAGE, "%s", szBuffer);
    }

    AddDebugHistoryLine(HISTORY_ENTITY_IO, szBuffer);

    if (pCaller && (g_pEntityDebugGameSystem->GetDebugOverlayBits(pCaller) & OVERLAY_MESSAGE_BIT)) {
        EntityDebug_LogConnectionFired(pCaller, pConnection);
    }
}
