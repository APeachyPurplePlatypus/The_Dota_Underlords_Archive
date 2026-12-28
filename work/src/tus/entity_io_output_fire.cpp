// src: client.dll:0xa6b510, server.dll:0xb34c20 (732 B); str "Activator", "Caller", "Output", "Param", "Delay"; RTTI CStackAnnotation<...>;
//      public Source SDK 2013 game/server/cbase.cpp (CBaseEntityOutput::FireOutput: the list walk and the removal)
// The bodies in variant_impl.h stand before the function: AssignTo keeps no pointer to the value.
#define SOURCE2_NO_GLOBAL_DELETE // the shipped function calls the sized delete (client.dll:0xa6b78a)
#define SOURCE2_UTLSYMBOLLARGE_USER_COPY
#include "source2/variant.h"
#include "source2/variant_impl.h"
#include "source2/entity_event_queue.h"
#include "source2/entity_io_notify.h"
#include "source2/entity_io_output.h"
#include "source2/entity2_stack_annotation.h"

void CEntityIOOutput::FireOutputInternal(CEntityInstance* pActivator, CEntityInstance* pCaller, const CVariant* pValue, float flDelay) {
    if (!m_pConnections)
        return;

    CStackAnnotation<CEntityInstance*, CEntityInstance*, EntityIOOutputDesc_t*, CVariant*, float> annotation(
        "Activator", pActivator, "Caller", pCaller, "Output", m_pDesc, "Param", const_cast<CVariant*>(pValue), "Delay", flDelay);

    EntityIOConnection_t* pPrev = nullptr;
    EntityIOConnection_t* pConnection = m_pConnections;
    IEntityIONotify* pNotify = static_cast<IEntityIONotify*>(g_pEntitySystem->m_pWorldEntity);
    if (pNotify)
        pNotify->OnOutputFired(pActivator, pCaller, m_pDesc);

    while (pConnection) {
        bool bRemove = pConnection->m_bMarkedForRemoval;
        if (!bRemove) {
            CVariant value(*pValue);
            if (pConnection->m_valueOverride.m_pString)
                value.CopyData(pConnection->m_valueOverride.m_pString);

            if (pConnection->m_nTargetType == ENTITY_IO_TARGET_INVALID) {
                static_cast<CEntitySystemEventQueue*>(static_cast<CEntitySystem*>(g_pEntitySystem))->AddEvent(pConnection->m_hTarget, pConnection->m_targetInput, pActivator, pCaller, value,
                                          flDelay + pConnection->m_flDelay, 0);
            } else {
                static_cast<CEntitySystemEventQueue*>(static_cast<CEntitySystem*>(g_pEntitySystem))->AddEvent(pConnection->m_nTargetType, pConnection->m_targetDesc, pConnection->m_targetInput, pActivator, pCaller,
                                          value, flDelay + pConnection->m_flDelay, 0);
            }
            if (pNotify)
                pNotify->OnConnectionFired(pActivator, pCaller, pConnection);
        }

        if (pConnection->m_nTimesToFire != -1) {
            pConnection->m_nTimesToFire--;
            if (pConnection->m_nTimesToFire == 0)
                bRemove = true;
        }

        if (!bRemove) {
            pPrev = pConnection;
            pConnection = pConnection->m_pNext;
        } else {
            if (pNotify)
                pNotify->OnConnectionRemoved(pActivator, pCaller, pConnection);
            if (pPrev)
                pPrev->m_pNext = pConnection->m_pNext;
            else
                m_pConnections = pConnection->m_pNext;
            EntityIOConnection_t* pNext = pConnection->m_pNext;
            delete pConnection;
            pConnection = pNext;
        }
    }
}
