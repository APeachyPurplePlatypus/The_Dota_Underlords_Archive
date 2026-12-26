// src: guess - allocates a prioritized entity event by target and input tokens, computes fire time and packed entity handles, copies variant payload, and inserts it into the queue
// server.dll:0xb1e340 (373 B), twin: client.dll:0xa4c500 (373 B)

#include "source2/entity_handle_parts.h"

extern void* AllocEventMem(size_t nBytes); // src: server.dll:0x993470
extern void CopyEventVariant(const void* pSrc, void* pDst); // src: server.dll:0x0a3130

// Layout matches CGlobalVarsBase (work/include/source2/server_entities.h).
struct CEventQueueGlobalVars {
    float m_flRealTime;     // +0x00
    int32_t m_nFrameCount;  // +0x04
    float m_flAbsFrameTime; // +0x08
    float m_flFrameTime;    // +0x0c
    float m_flCurTime;      // +0x10
    int32_t m_nMaxClients;  // +0x14
    int32_t m_nTickCount;   // +0x18
    float m_flTickInterval; // +0x1c
    void* m_pReserved20;    // +0x20
    void (*m_pfnInit)(int); // +0x28
    bool m_bInSimulation;   // +0x30
    bool m_bTimeValid;      // +0x31

    float GetCurTime() {
        if (!m_bTimeValid && !m_bInSimulation && m_pfnInit) {
            m_pfnInit(1);
        }
        return m_flCurTime;
    }
};

extern CEventQueueGlobalVars* g_pGlobalsTime; // src: server.dll:0x12538a8

inline float GetGlobalsCurTime() {
    if (!g_pGlobalsTime) {
        return 0.0f;
    }
    return g_pGlobalsTime->GetCurTime();
}

struct CEventQueueEntry {
    float m_flFireTime;         // +0x00
    int32_t m_iTargetType;      // +0x04
    uint64_t m_Target;          // +0x08
    uint64_t m_TargetInput;     // +0x10
    CEntityHandle m_hActivator; // +0x18
    CEntityHandle m_hCaller;    // +0x1c
    int32_t m_iOutputID;        // +0x20
    int32_t m_iTargetSlot;      // +0x24
    uint64_t m_VariantData;     // +0x28
    int32_t m_VariantType;      // +0x30
    uint8_t m_Opaque34[0x14];   // +0x34..+0x48 // RULE-EXCEPTION: filler-member, opaque event queue link/tail fields

    static void* operator new(size_t nSize) { return AllocEventMem(nSize); }

    CEventQueueEntry()
        : m_Target(0),
          m_TargetInput(0),
          m_iTargetSlot(-1) {
        m_VariantType = 0;
        m_VariantData = 0;
    }
};

struct CEventQueue {
    void InsertEvent(CEventQueueEntry* pEvent); // src: server.dll:0xb1da40
    void AddEventByTarget(int32_t nTargetType, const uint64_t* pTarget, const uint64_t* pTargetInput, CEntityInstance* pActivator, CEntityInstance* pCaller, const void* pVariant, float flDelay, int32_t nOutputID);
};

void CEventQueue::AddEventByTarget(int32_t nTargetType, const uint64_t* pTarget, const uint64_t* pTargetInput, CEntityInstance* pActivator, CEntityInstance* pCaller, const void* pVariant, float flDelay, int32_t nOutputID) {
    CEventQueueEntry* pEvent = new CEventQueueEntry();
    pEvent->m_flFireTime = GetGlobalsCurTime() + flDelay;
    pEvent->m_iTargetType = nTargetType;
    pEvent->m_Target = *pTarget;
    pEvent->m_iTargetSlot = -1;
    pEvent->m_TargetInput = *pTargetInput;
    SetHandlePartsFromEntity(pEvent->m_hActivator, pActivator);
    SetHandlePartsFromEntity(pEvent->m_hCaller, pCaller);
    CopyEventVariant(pVariant, &pEvent->m_VariantData);
    pEvent->m_iOutputID = nOutputID;
    InsertEvent(pEvent);
}
