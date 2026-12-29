#pragma once
// src: RTTI (.?AVCResponseQueueManager@@ in server.dll, COL off=0x0);
//      reads entity_common.h read-only.
// Standalone Source 2 server CResponseQueueManager header.

#include <stddef.h>
#include <stdint.h>

#define SOURCE2_NO_GLOBAL_DELETE
#include "entity_common.h"

void operator delete(void* pMem, size_t nSize) noexcept; // src: server.dll:0xb7f090

#include "tier1/utlvector.h"
#include "tier1/utlfixedlinkedlist.h"

class Vector;
class CAI_Expresser;

// schema (server.dll): size 0x70, one field; RTTI .?AVCResponseQueue@@ (vtable server.dll:0xf01250)
class CResponseQueue {
public:
    struct CDeferredResponse { // src: RTTI .?AUCDeferredResponse@CResponseQueue@@ (stride 0x260 in server.dll:0x7e2460)
        virtual void Process();
        uint16_t m_nPriority;
        uint16_t m_nFlags;
        int32_t m_nQueueId;
        uint32_t m_CriteriaWords[15]; // +0x10 guess: CDeferredCriteriaSet layout
        int32_t m_nDispatchState;
        int32_t m_nType;
        int32_t m_nSpeakerHandle;
        uint64_t m_ResponseWords[63]; // +0x58 guess: CDeferredResponseResult layout
    };
    static_assert(sizeof(CDeferredResponse) == 0x250, "CResponseQueue::CDeferredResponse size");

    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0, server.dll:0x7ad040

    // src: public Source SDK ai_speechqueue.cpp; inlined in CResponseQueueManager::GameInit (server.dll:0x7b2430)
    CResponseQueue(int nInitialSize = 8)
        : m_Queue(64, 0), m_pActiveDeferred(nullptr), m_ExpresserTargets(nInitialSize, nInitialSize) {}

    void Destroy(); // src: server.dll:0x7b2510

    // public Source SDK ai_speechqueue.cpp; expanded in ~CAI_Expresser (server.dll:0x7aedd0)
    void RemoveExpresserHost(CAI_Expresser* host) {
        int idx = m_ExpresserTargets.Find(host);
        if (idx != -1)
            m_ExpresserTargets.FastRemove(idx);
    }

    CUtlFixedLinkedList<CDeferredResponse> m_Queue; // +0x08 src: RTTI CUtlFixedLinkedList<CResponseQueue::CDeferredResponse>
    void* m_pActiveDeferred;                        // +0x50 guess: zeroed in ctor (server.dll:0x7b24b5)
    CUtlVector<CAI_Expresser*> m_ExpresserTargets;  // +0x58 schema
};
static_assert(offsetof(CResponseQueue, m_ExpresserTargets) == 0x58, "CResponseQueue::m_ExpresserTargets");
static_assert(sizeof(CResponseQueue) == 0x70, "CResponseQueue size");

namespace ResponseQueueManagerDetail {

extern const Vector g_vecResponseOriginDefault;                                 // src: server.dll:0x12557a0
void QueueResponseOriginTarget(void* pTarget, const Vector* pOrigin);           // src: server.dll:0x76b210

} // namespace ResponseQueueManagerDetail

// ---- CResponseQueueManager (sizeof 0x20, inherits frozen CBaseGameSystem 0x18) ----
class CResponseQueueManager : public CBaseGameSystem {
public:
    void GameInit(const EventGameInit_t& msg) override; // slot 3, server.dll:0x7b2430 (222 B)
    virtual ~CResponseQueueManager() override; // server.dll:0x7ad0a0 (90 B, ??_GCResponseQueueManager)

    CResponseQueue* GetQueue() { return m_pQueue; } // public Source SDK

    CResponseQueue* m_pQueue; // +0x18
};
static_assert(offsetof(CResponseQueueManager, m_pQueue) == 0x18, "CResponseQueueManager::m_pQueue");
static_assert(sizeof(CResponseQueueManager) == 0x20, "CResponseQueueManager size");

extern CResponseQueueManager g_ResponseQueueManager; // src: server.dll:0x11f8340; public Source SDK name

bool DispatchQueuedResponseOrigin(void* pCtx, void* pTarget, void* pExtra, const Vector* const* ppOrigin); // server.dll:0x7acea0 (36 B)
