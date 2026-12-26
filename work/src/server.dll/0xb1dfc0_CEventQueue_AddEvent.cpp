#include "source2/entity_event_queue_cevent.h"

// src: guess - queue an input for a specific entity handle after a delay.
void CEventQueue::AddEvent(CEntityHandle target, const CUtlSymbolLarge& input,
                           CEntityInstance* activator, CEntityInstance* caller,
                           const CEntFireVariant& value, float delay, int outputID) {
    auto* event = new EventQueuePrioritizedEvent_t;
    event->m_flFireTime = (!g_pEventQueueGlobals ? 0.0f : g_pEventQueueGlobals->GetCurTime()) + delay;
    event->m_iTarget = CUtlSymbolLarge();
    event->m_nTargetType = -1;
    event->m_hTarget = target;
    event->m_iTargetInput = input;
    SetHandlePartsFromEntity(event->m_hActivator, activator);
    SetHandlePartsFromEntity(event->m_hCaller, caller);
    Server_EntFireCopyVariant(&value, &event->m_Value);
    event->m_nOutputID = outputID;
    AddEvent(event);
}
