#include "source2/entity_event_queue_cevent.h"

// src: guess - queue the named entity input fired by CEntityIOOutput (server.dll:0xb34e03).
void CEventQueue::AddEvent(int targetType, const CUtlSymbolLarge& target, const CUtlSymbolLarge& input,
                           CEntityInstance* activator, CEntityInstance* caller, const CEntFireVariant& value,
                           float delay, int outputID) {
    auto* event = new EventQueuePrioritizedEvent_t;
    event->m_flFireTime = (!g_pEventQueueGlobals ? 0.0f : g_pEventQueueGlobals->GetCurTime()) + delay;
    event->m_nTargetType = targetType;
    event->m_iTarget = target;
    event->m_hTarget = CEntityHandle();
    event->m_iTargetInput = input;
    SetHandlePartsFromEntity(event->m_hActivator, activator);
    SetHandlePartsFromEntity(event->m_hCaller, caller);
    Server_EntFireCopyVariant(&value, &event->m_Value);
    event->m_nOutputID = outputID;
    AddEvent(event);
}
