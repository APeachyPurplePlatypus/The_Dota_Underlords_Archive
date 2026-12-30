// client.dll:0x706b80 (623 B): CEntityIONotify::OnConnectionFired
// src: RTTI .?AVCEntityIONotify@@, str "Entity Output (%0.2f): \"%s\"[%s] -> \"%s\".%s(%s)%s\tActivator \"%s\"[%s]\n",
//      str " with %.1fs delay."
#include "source2/client_entities.h"
#include "source2/entity_io_notify.h"
#include "source2/entity_debug_game_system.h"
#include "source2/tier1/fmtstr.h"

extern int g_nLogChannelEntityIO; // src: client.dll:0x111b278

// guess: name; logs entity I/O connection to the entity's debug text overlay (client.dll:0x25ca30)
extern void EntityDebug_LogConnectionFired(CEntityInstance* pCaller, const EntityIOConnection_t* pConnection);

static const uint64_t OVERLAY_MESSAGE_BIT = 0x10; // public Source SDK debugoverlay_shared.h

// src: public Source 2 SDK entity2/entityidentity.h (m_name and m_designerName are CUtlSymbolLarge)
static inline const char* GetEntityName(const CEntityInstance* pEnt) {
    return CUtlSymbolLarge(pEnt->m_pEntity->m_name).String();
}
static inline const char* GetEntityClassname(const CEntityInstance* pEnt) {
    return CUtlSymbolLarge(pEnt->m_pEntity->m_designerName).String();
}

class CEntityIONotify : public IEntityIONotify {
public:
    void OnConnectionFired(CEntityInstance* pActivator, CEntityInstance* pCaller, EntityIOConnection_t* pConnection) override;
    void OnInputFired(CEntityInstance* pTarget, const char* pszInputName, CEntityInstance* pActivator, CEntityInstance* pCaller, const CVariant& value) override;
    void OnConnectionRemoved(CEntityInstance* pActivator, CEntityInstance* pCaller, EntityIOConnection_t* pConnection) override;
    void OnOutputFired(CEntityInstance* pActivator, CEntityInstance* pCaller, EntityIOOutputDesc_t* pOutput) override;
};

void CEntityIONotify::OnConnectionFired(CEntityInstance* pActivator, CEntityInstance* pCaller, EntityIOConnection_t* pConnection) {
    if (LoggingSystem_IsChannelEnabled(g_nLogChannelEntityIO, LS_MESSAGE)) {
        LoggingSystem_Log(
            g_nLogChannelEntityIO,
            LS_MESSAGE,
            "Entity Output (%0.2f): \"%s\"[%s] -> \"%s\".%s(%s)%s\tActivator \"%s\"[%s]\n",
            ReadClientCurTime(),
            pCaller ? GetEntityName(pCaller) : "NULL",
            pCaller ? GetEntityClassname(pCaller) : "NULL",
            pConnection->m_targetDesc.String(),
            pConnection->m_targetInput.String(),
            pConnection->m_valueOverride.String(),
            pConnection->m_flDelay != 0.0f ? CFmtStr(" with %.1fs delay.", pConnection->m_flDelay).Get() : "",
            pActivator ? GetEntityName(pActivator) : "NULL",
            pActivator ? GetEntityClassname(pActivator) : "NULL");
    }

    if (pCaller && (g_pEntityDebugGameSystem->GetDebugOverlayBits(pCaller) & OVERLAY_MESSAGE_BIT)) {
        EntityDebug_LogConnectionFired(pCaller, pConnection);
    }
}
