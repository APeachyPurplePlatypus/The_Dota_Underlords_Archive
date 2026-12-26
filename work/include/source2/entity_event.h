#pragma once
// src: public Source SDK 2013 game/server/eventqueue.h (EventQueuePrioritizedEvent_t). An input that waits in the event queue
//      of CEntitySystem; the head of the list is an event of its own (server.dll:0xb21020, 0xb1da40).
#include <stddef.h>
#include <stdint.h>

#include "tier1_containers.h"
#include "variant.h"

struct EventQueuePrioritizedEvent_t {
    EventQueuePrioritizedEvent_t() {}

    float m_flFireTime;                    // +0x00
    int32_t m_nTargetType;                 // +0x04 guess: name; -1 when the target is an entity (EntityIOTargetType_t)
    CUtlSymbolLarge m_iTarget;             // +0x08
    CUtlSymbolLarge m_iTargetInput;        // +0x10
    CEntityHandle m_pActivator;            // +0x18
    CEntityHandle m_pCaller;               // +0x1c
    int m_iOutputID;                       // +0x20
    CEntityHandle m_pEntTarget;            // +0x24
    CVariant m_VariantValue;               // +0x28
    EventQueuePrioritizedEvent_t* m_pNext; // +0x38
    EventQueuePrioritizedEvent_t* m_pPrev; // +0x40
};
static_assert(offsetof(EventQueuePrioritizedEvent_t, m_VariantValue) == 0x28, "EventQueuePrioritizedEvent_t::m_VariantValue");
static_assert(sizeof(EventQueuePrioritizedEvent_t) == 0x48, "EventQueuePrioritizedEvent_t size");
