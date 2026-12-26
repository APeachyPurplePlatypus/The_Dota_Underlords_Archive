#pragma once
// src: guess - entity I/O event layout from the symbol overload and its caller in server.dll.
#include "source2/server_entfire_autocomp.h"
#include "source2/server_entities.h"
#include "source2/entity_handle_parts.h"

extern CGlobalVarsBase* g_pEventQueueGlobals; // server.dll:0x12538a8

struct EventQueuePrioritizedEvent_t {
    float m_flFireTime;
    int m_nTargetType;
    CUtlSymbolLarge m_iTarget;
    CUtlSymbolLarge m_iTargetInput;
    CEntityHandle m_hActivator;
    CEntityHandle m_hCaller;
    int m_nOutputID;
    CEntityHandle m_hTarget;
    CEntFireVariant m_Value;
    EventQueuePrioritizedEvent_t* m_pNext;
    EventQueuePrioritizedEvent_t* m_pPrev;

    EventQueuePrioritizedEvent_t() {
        m_Value.m_nType = 0;
        m_Value.m_nFlags = 0;
        m_Value.m_pData = nullptr;
    }
};
static_assert(sizeof(EventQueuePrioritizedEvent_t) == 0x48, "event size");

class CEventQueue {
public:
    void AddEvent(CEntityHandle target, const CUtlSymbolLarge& input,
                  CEntityInstance* activator, CEntityInstance* caller, const CEntFireVariant& value,
                  float delay, int outputID);
    void AddEvent(int targetType, const CUtlSymbolLarge& target, const CUtlSymbolLarge& input,
                  CEntityInstance* activator, CEntityInstance* caller, const CEntFireVariant& value,
                  float delay, int outputID);
    void AddEvent(EventQueuePrioritizedEvent_t* event); // server.dll:0xb1da40
};
