#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
// server.dll:0x747f70 (1205 B, 5 chunks: 0x747f70, 0x747f9f, 0x747fc4, 0x74819f, 0x74830c): CEntityIONotify::OnInputFired
// src: RTTI .?AVCEntityIONotify@@ (vtable 0xef2d48 slot 1),
//      str "Entity Input  (%0.2f): \"%s\"[%s].%s(%s) <- Caller \"%s\"[%s] <- Activator \"%s\"[%s]\n",
//      str "ent_messages_draw", str "GetDebugHistoryWritable not available during restore.\n"
#include "source2/server_curtime.h"
#include "source2/server_world_gamesystem.h"
#include "source2/server_engine_dac_concommands.h"
#include "source2/entity_io_notify.h"
#include "source2/entity_debug_game_system.h"
#include "source2/collision_property_inlines.h"
#include "source2/interfaces/idebugoverlay.h"

using namespace ServerEngineCmdDetail;

extern ConVar ent_messages_draw; // src: server.dll:0x127d1f0 ("ent_messages_draw")
extern int g_nLogChannelEntityIO; // src: server.dll:0x1253a4c
extern int V_sprintf_safe(char (&pDest)[512], const char* pFormat, ...); // src: server.dll:0x3c6800
// guess: name; logs entity I/O input to the entity's debug text overlay (server.dll:0x3a6650)
extern void EntityDebug_LogInputFired(CEntityInstance* pTarget, const char* pszInputName, CEntityInstance* pCaller, CVariant value);

static const uint64_t OVERLAY_MESSAGE_BIT = 0x10; // public Source SDK debugoverlay_shared.h
static const int HISTORY_ENTITY_IO = 0;           // public SDK debug history category

// src: public Source 2 SDK entity2/entityidentity.h (m_name and m_designerName are CUtlSymbolLarge)
static inline const char* GetEntityName(const CEntityInstance* pEnt) {
    return CUtlSymbolLarge(pEnt->m_pEntity->m_name).String();
}
static inline const char* GetEntityClassname(const CEntityInstance* pEnt) {
    return CUtlSymbolLarge(pEnt->m_pEntity->m_designerName).String();
}

// src: public Source SDK game/server/ndebugoverlay.cpp
namespace NDebugOverlay {
inline void Line(const Vector& origin, const Vector& target, int r, int g, int b, bool noDepthTest, double flDuration) {
    if (g_pDebugOverlay) {
        g_pDebugOverlay->AddLineOverlayRGB(origin, target, r, g, b, noDepthTest, flDuration);
    }
}
inline void Box(const Vector& origin, const Vector& mins, const Vector& maxs, int r, int g, int b, int a, double flDuration) {
    if (g_pDebugOverlay) {
        g_pDebugOverlay->AddBoxOverlayLegacy(origin, mins, maxs, &vec3_angle, r, g, b, a, flDuration);
    }
}
inline void Text(const Vector& origin, const char* text, double flDuration) {
    if (g_pDebugOverlay) {
        g_pDebugOverlay->AddTextOverlay(origin, flDuration, "%s", text);
    }
}
} // namespace NDebugOverlay

// src: public SDK macro ADD_DEBUG_HISTORY (same expansion as server.dll:0x747ba0)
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

void CEntityIONotify::OnInputFired(CEntityInstance* pTarget, const char* pszInputName, CEntityInstance* pActivator, CEntityInstance* pCaller, const CVariant& value) {
    if (ent_messages_draw.GetBool() && pTarget) {
        CBaseEntity* pTargetEnt = static_cast<CBaseEntity*>(pTarget);
        if (pCaller) {
            CBaseEntity* pCallerEnt = static_cast<CBaseEntity*>(pCaller);
            NDebugOverlay::Line(
                pCallerEnt->m_pGameSceneNode->GetAbsOrigin(),
                pTargetEnt->m_pGameSceneNode->GetAbsOrigin(),
                255, 255, 255, false, 3.0);
            NDebugOverlay::Box(
                pCallerEnt->m_pGameSceneNode->GetAbsOrigin(),
                Vector(-4.0f, -4.0f, -4.0f),
                Vector(4.0f, 4.0f, 4.0f),
                255, 0, 0, 0, 3.0);
        }
        NDebugOverlay::Text(pTargetEnt->m_pGameSceneNode->GetAbsOrigin(), pszInputName, 3.0);
        NDebugOverlay::Box(
            pTargetEnt->m_pGameSceneNode->GetAbsOrigin(),
            Vector(-4.0f, -4.0f, -4.0f),
            Vector(4.0f, 4.0f, 4.0f),
            0, 255, 0, 0, 3.0);
    }

    char szValue[512];
    if (!value.ToString(szValue, sizeof(szValue))) {
        szValue[0] = '\0';
    }

    char szBuffer[512];
    V_sprintf_safe(
        szBuffer,
        "Entity Input  (%0.2f): \"%s\"[%s].%s(%s) <- Caller \"%s\"[%s] <- Activator \"%s\"[%s]\n",
        CurTime(),
        GetEntityName(pTarget),
        GetEntityClassname(pTarget),
        pszInputName,
        szValue,
        pCaller ? GetEntityName(pCaller) : "NULL",
        pCaller ? GetEntityClassname(pCaller) : "NULL",
        pActivator ? GetEntityName(pActivator) : "NULL",
        pActivator ? GetEntityClassname(pActivator) : "NULL");

    if (LoggingSystem_IsChannelEnabled(g_nLogChannelEntityIO, LS_MESSAGE)) {
        LoggingSystem_Log(g_nLogChannelEntityIO, LS_MESSAGE, "%s", szBuffer);
    }

    AddDebugHistoryLine(HISTORY_ENTITY_IO, szBuffer);

    if (g_pEntityDebugGameSystem->GetDebugOverlayBits(pTarget) & OVERLAY_MESSAGE_BIT) {
        EntityDebug_LogInputFired(pTarget, pszInputName, pCaller, value);
    }
}
