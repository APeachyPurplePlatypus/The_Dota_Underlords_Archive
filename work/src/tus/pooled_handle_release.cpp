// src: server.dll:0x753420 (7ch, 294 B) / client.dll:0x7107a0 (7ch, 294 B)
//      (pooled uint16 handle release into CUtlVector<uint32_t> free list).

#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include "source2/pooled_handle_release.h"

void ReleasePooledHandle(void* pPool, uint16_t nHandle) {
    (void)pPool;
    if (static_cast<uint16_t>(0xFFFFu) == nHandle) {
        return;
    }
    uint32_t idx = nHandle;
    g_pHandleRefCounts[idx] = 0;
    g_vecFreeHandleIds.AddToTail(idx);
}
