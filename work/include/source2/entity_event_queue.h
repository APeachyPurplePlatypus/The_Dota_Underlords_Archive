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
    // The names are passed by value: the caller makes a copy of each (client.dll:0xa6b688, 0xa6b6dc). CUtlSymbolLarge has a copy
    // constructor in the public SDK; a source that calls or defines these two needs SOURCE2_UTLSYMBOLLARGE_USER_COPY.
    void AddEvent(CEntityHandle hTarget, CUtlSymbolLarge iszTargetInput, CEntityInstance* pActivator,
                  CEntityInstance* pCaller, const CVariant& value, float flDelay, int nOutputID);
    void AddEvent(int32_t nTargetType, CUtlSymbolLarge iszTarget, CUtlSymbolLarge iszTargetInput,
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
