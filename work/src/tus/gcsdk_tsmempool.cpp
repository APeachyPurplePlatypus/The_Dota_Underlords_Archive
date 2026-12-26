// gcsdk/steamextra/tier1/tsmempool.cpp - CThreadSafeMemoryPool.
// src: gcsdk/steamextra/tier1/tsmempool.cpp (Source SDK 2013); str
//      "C:\buildworker\dac_rel_win64\build\src\gcsdk\steamextra\tier1\tsmempool.cpp" (server.dll 0xc72cc0), whose line
//      arguments 173 / 179 / 186 are the SDK file's lock lines in Free.
// Recipe: gcsdk library range, built like its tier1 neighbours (14.29.30148 valve /Ob3 /fp:fast).

#include "../../include/source2/gcsdk_tsmempool.h"

#define TSMEMPOOL_CPP_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\gcsdk\\steamextra\\tier1\\tsmempool.cpp"

static const unsigned int k_cubBytesAllocatedToConsiderFreeingMemory = 5 * 1024 * 1024; // 5 * k_nMegabyte
static const int k_cBlocksAllocatedToConsiderFreeingMemory = 10;

typedef TSLNodeBase_t FreeListItem_t;

//-----------------------------------------------------------------------------
// Purpose: Frees a block of memory
//-----------------------------------------------------------------------------
// ---- server.dll:0xb5a040 (223 B) ----
void CThreadSafeMemoryPool::Free(void* pMem, int cubAlloc) {
    m_threadRWLock.LockForRead(TSMEMPOOL_CPP_PATH, 173);

    // push the item back onto the free list
    m_ptslistFreeBlocks->Push((FreeListItem_t*)pMem);
    m_cBlocksInUse--;

    m_threadRWLock.UnlockRead(TSMEMPOOL_CPP_PATH, 179);

    // if we're completely free, and have too much memory allocated, free some
    if (m_cBlocksInUse == 0 && m_cubAllocated >= k_cubBytesAllocatedToConsiderFreeingMemory &&
        m_vecBlockSets.Count() >= k_cBlocksAllocatedToConsiderFreeingMemory) {
        CRWLockAutoWrite<CThreadSpinRWLock> lock(m_threadRWLock, TSMEMPOOL_CPP_PATH, 186); // AUTO_LOCK_SPIN_WRITE

        // check again nothing is in use
        if (m_cBlocksInUse == 0) {
            // free all the blocks
            ClearNoLock();
        }
    }
}
