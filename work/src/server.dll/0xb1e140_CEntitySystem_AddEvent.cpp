// src: public Source SDK 2013 game/server/cbase.cpp CEventQueue::AddEvent (string target/input overload on CEntitySystem, server.dll:0xb1e140)
// Area: tier1 | Canonical recipe: 14.29.30148 --profile valve /Ob3 /fp:fast /Iwork/include.

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <string.h>
#include "source2/entity_event_queue.h"

struct EntityGlobalVars_t {
    float m_flRealTime;        // +0x00
    int32_t m_nFrameCount;     // +0x04
    float m_flAbsFrameTime;    // +0x08
    float m_flFrameTime;       // +0x0c
    float m_flCurTime;         // +0x10
    int32_t m_nMaxClients;     // +0x14
    int32_t m_nTickCount;      // +0x18
    float m_flTickInterval;    // +0x1c
    void* m_pReserved20;       // +0x20
    void (*m_pfnWarning)(int); // +0x28
    bool m_bInSimulation;      // +0x30
    bool m_bTimeValid;         // +0x31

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

// src: guess - CEntitySystem string-target AddEvent overload using inherited m_SymbolTable and AddEvent(EventQueuePrioritizedEvent_t*)
class CEntitySystemEventQueueStr : public CEntitySystemEventQueue {
public:
    CUtlSymbolLarge AllocPooledStringLocal(const char* pszValue) {
        if (pszValue && pszValue[0] == '\0') {
            return CUtlSymbolLarge();
        }
        return m_SymbolTable.AddString(pszValue, pszValue ? static_cast<int32_t>(strlen(pszValue)) : 0);
    }

    void AddEvent(int32_t nTargetType, const char* pszTarget, const char* pszTargetInput,
                  CEntityInstance* pActivator, CEntityInstance* pCaller, const CVariant& value,
                  float flDelay, int nOutputID);
};

// server.dll:0xb1e140 (500 B)
void CEntitySystemEventQueueStr::AddEvent(int32_t nTargetType, const char* pszTarget, const char* pszTargetInput,
                                          CEntityInstance* pActivator, CEntityInstance* pCaller, const CVariant& value,
                                          float flDelay, int nOutputID) {
    EventQueuePrioritizedEvent_t* pEvent = new EventQueuePrioritizedEvent_t;
    pEvent->m_flFireTime = GetEntitySystemTime() + flDelay;
    pEvent->m_nTargetType = nTargetType;
    pEvent->m_iTarget = AllocPooledStringLocal(pszTarget);
    pEvent->m_pEntTarget = CEntityHandle();
    pEvent->m_iTargetInput = AllocPooledStringLocal(pszTargetInput);
    SetHandlePartsFromEntity(pEvent->m_pActivator, pActivator);
    SetHandlePartsFromEntity(pEvent->m_pCaller, pCaller);
    value.FUN_000a3130(&pEvent->m_VariantValue);
    pEvent->m_iOutputID = nOutputID;
    CEntitySystemEventQueue::AddEvent(pEvent);
}
