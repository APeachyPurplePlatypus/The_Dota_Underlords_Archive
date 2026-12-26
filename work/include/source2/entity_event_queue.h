#pragma once
// src: public Source SDK 2013 game/server/eventqueue.h (CEventQueue; the event itself is in entity_event.h). In Source 2 the queue
//      is part of CEntitySystem: mutex at +0xd18, list head at +0xd50 (server.dll:0xb1da40).

#include "source2/entity_common.h"
#include "source2/entity_handle_parts.h"
#include "source2/variant.h"

// guess: name; the methods belong to CEntitySystem
class CEntitySystemEventQueue : public CEntitySystem {
public:
    // public SDK CEventQueue::AddEvent. src: server.dll:0xb1dfc0, 0xb1e340, 0xb1da40
    void AddEvent(CEntityHandle hTarget, const CUtlSymbolLarge& iszTargetInput, CEntityInstance* pActivator,
                  CEntityInstance* pCaller, const CVariant& value, float flDelay, int nOutputID);
    void AddEvent(int32_t nTargetType, const CUtlSymbolLarge& iszTarget, const CUtlSymbolLarge& iszTargetInput,
                  CEntityInstance* pActivator, CEntityInstance* pCaller, const CVariant& value, float flDelay, int nOutputID);
    // An input without a value; the name goes through the string pool. src: server.dll:0xb1dda0
    void AddEvent(CEntityInstance* pTarget, const char* pszTargetInput, CEntityInstance* pActivator, CEntityInstance* pCaller,
                  float flDelay, int nOutputID);
    // The same with a value. src: client.dll:0xa4c080 (called by 0x674c40)
    void AddEvent(CEntityInstance* pTarget, const char* pszTargetInput, CEntityInstance* pActivator, CEntityInstance* pCaller,
                  const CVariant& value, float flDelay, int nOutputID);
    void AddEvent(EventQueuePrioritizedEvent_t* pEvent);
};
static_assert(sizeof(CEntitySystemEventQueue) == sizeof(CEntitySystem), "CEntitySystemEventQueue size");
