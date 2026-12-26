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

class Vector;
class CAI_Expresser;

// schema (server.dll): size 0x70, one field
class CResponseQueue {
public:
    void Destroy(); // src: server.dll:0x7b2510

    // public Source SDK ai_speechqueue.cpp; expanded in ~CAI_Expresser (server.dll:0x7aedd0)
    void RemoveExpresserHost(CAI_Expresser* host) {
        int idx = m_ExpresserTargets.Find(host);
        if (idx != -1)
            m_ExpresserTargets.FastRemove(idx);
    }

    uint8_t m_OpaqueQueue[0x58];                    // +0x00 // RULE-EXCEPTION: filler-member, the deferred responses, not in the schema
    CUtlVector<CAI_Expresser*> m_ExpresserTargets;  // +0x58 schema
};
static_assert(sizeof(CResponseQueue) == 0x70, "CResponseQueue size");

namespace ResponseQueueManagerDetail {

extern const Vector g_vecResponseOriginDefault;                                 // src: server.dll:0x12557a0
void QueueResponseOriginTarget(void* pTarget, const Vector* pOrigin);           // src: server.dll:0x76b210

} // namespace ResponseQueueManagerDetail

// ---- CResponseQueueManager (sizeof 0x20, inherits frozen CBaseGameSystem 0x18) ----
class CResponseQueueManager : public CBaseGameSystem {
public:
    virtual ~CResponseQueueManager() override; // server.dll:0x7ad0a0 (90 B, ??_GCResponseQueueManager)

    CResponseQueue* GetQueue() { return m_pQueue; } // public Source SDK

    CResponseQueue* m_pQueue; // +0x18
};
static_assert(offsetof(CResponseQueueManager, m_pQueue) == 0x18, "CResponseQueueManager::m_pQueue");
static_assert(sizeof(CResponseQueueManager) == 0x20, "CResponseQueueManager size");

extern CResponseQueueManager g_ResponseQueueManager; // src: server.dll:0x11f8340; public Source SDK name

bool DispatchQueuedResponseOrigin(void* pCtx, void* pTarget, void* pExtra, const Vector* const* ppOrigin); // server.dll:0x7acea0 (36 B)
