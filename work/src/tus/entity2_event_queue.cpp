// src: public Source SDK 2013 game/server/cbase.cpp CEventQueue::AddEvent, both overloads (server.dll:0xb1dfc0, 0xb1e340)

// the module calls its out-of-line operator new here (server.dll:0x993470)
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#define SOURCE2_UTLSYMBOLLARGE_USER_COPY
#include "source2/entity_event_queue.h"

// guess: name. The entity2 library's own pointer to the global variables (same layout as CGlobalVarsBase)
struct EntityGlobalVars_t {
    float m_flRealTime;       // +0x00
    int32_t m_nFrameCount;    // +0x04
    float m_flAbsFrameTime;   // +0x08
    float m_flFrameTime;      // +0x0c
    float m_flCurTime;        // +0x10
    int32_t m_nMaxClients;    // +0x14
    int32_t m_nTickCount;     // +0x18
    float m_flTickInterval;   // +0x1c
    void* m_pReserved20;      // +0x20
    void (*m_pfnWarning)(int); // +0x28
    bool m_bInSimulation;     // +0x30
    bool m_bTimeValid;        // +0x31

    float GetCurTime() const {
        if (!m_bTimeValid && !m_bInSimulation && m_pfnWarning) {
            m_pfnWarning(1);
        }
        return m_flCurTime;
    }
};
extern EntityGlobalVars_t* g_pEntitySystemGlobals; // src: server.dll:0x12538a8

static float GetEntitySystemTime() {
    if (!g_pEntitySystemGlobals) {
        return 0.0f;
    }
    return g_pEntitySystemGlobals->GetCurTime();
}

void CEntitySystemEventQueue::AddEvent(CEntityHandle hTarget, CUtlSymbolLarge iszTargetInput, CEntityInstance* pActivator,
                                       CEntityInstance* pCaller, const CVariant& value, float flDelay, int nOutputID) {
    EventQueuePrioritizedEvent_t* pEvent = new EventQueuePrioritizedEvent_t;
    pEvent->m_flFireTime = GetEntitySystemTime() + flDelay;
    pEvent->m_iTarget = CUtlSymbolLarge();
    pEvent->m_nTargetType = -1;
    pEvent->m_pEntTarget = hTarget;
    pEvent->m_iTargetInput = iszTargetInput;
    SetHandlePartsFromEntity(pEvent->m_pActivator, pActivator);
    SetHandlePartsFromEntity(pEvent->m_pCaller, pCaller);
    value.AssignTo(&pEvent->m_VariantValue);
    pEvent->m_iOutputID = nOutputID;
    AddEvent(pEvent);
}

void CEntitySystemEventQueue::AddEvent(int32_t nTargetType, CUtlSymbolLarge iszTarget, CUtlSymbolLarge iszTargetInput,
                                       CEntityInstance* pActivator, CEntityInstance* pCaller, const CVariant& value, float flDelay,
                                       int nOutputID) {
    EventQueuePrioritizedEvent_t* pEvent = new EventQueuePrioritizedEvent_t;
    pEvent->m_flFireTime = GetEntitySystemTime() + flDelay;
    pEvent->m_nTargetType = nTargetType;
    pEvent->m_iTarget = iszTarget;
    pEvent->m_pEntTarget = CEntityHandle();
    pEvent->m_iTargetInput = iszTargetInput;
    SetHandlePartsFromEntity(pEvent->m_pActivator, pActivator);
    SetHandlePartsFromEntity(pEvent->m_pCaller, pCaller);
    value.AssignTo(&pEvent->m_VariantValue);
    pEvent->m_iOutputID = nOutputID;
    AddEvent(pEvent);
}
