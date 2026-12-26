// src: RTTI (.?AVCResponseQueueManager@@ in server.dll, COL off=0x0);
//      reads entity_common.h read-only.
// Reconstructed Source 2 server CResponseQueueManager methods (2 RVAs / 126 B):
//   ~CResponseQueueManager       (0x7ad0a0, 90 B)
//   DispatchQueuedResponseOrigin (0x7acea0, 36 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#include "../../include/source2/server_response_queue_manager.h"

// server.dll:0x7ad0a0 (90 B, ??_GCResponseQueueManager@@UEAAPEAXI@Z)
CResponseQueueManager::~CResponseQueueManager() {
    if (m_pQueue) {
        m_pQueue->Destroy();
        m_pQueue = nullptr;
    }
}

// server.dll:0x7acea0 (36 B)
bool DispatchQueuedResponseOrigin(void* /*pCtx*/, void* pTarget, void* /*pExtra*/, const Vector* const* ppOrigin) {
    const Vector* pOrigin = *ppOrigin ? *ppOrigin : &ResponseQueueManagerDetail::g_vecResponseOriginDefault;
    ResponseQueueManagerDetail::QueueResponseOriginTarget(pTarget, pOrigin);
    return true;
}
