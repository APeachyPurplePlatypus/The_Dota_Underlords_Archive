// src: gcsdk/steamextra/tier1/tsmempool.cpp (Source SDK 2013);
//      str "C:\buildworker\dac_rel_win64\build\src\gcsdk\steamextra\tier1\tsmempool.cpp" (server.dll:0xc72cc0, lines 109/113/117/122),
//      str "C:\buildworker\dac_rel_win64\build\src\public\gcsdk\gcsteamdefines.h" (server.dll:0xc72d10, line 36);
//      CThreadSafeMemoryPool::Alloc (server.dll:0xb59bb0 / client.dll:0xaa4910, 923 B x2 = 1,846 B).
// Canonical recipe: tier1 (14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include).

#define TIER0_TSLIST_INLINE_OPS
#include <intrin.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/gcsdk_tsmempool.h"
#include "source2/interpolated_var_history.h"

#define TSMEMPOOL_CPP_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\gcsdk\\steamextra\\tier1\\tsmempool.cpp"

typedef TSLNodeBase_t FreeListItem_t;

void* CThreadSafeMemoryPool::Alloc() {
    for (int nTries = 999; nTries != 0; nTries--) {
        m_threadRWLock.LockForRead(TSMEMPOOL_CPP_PATH, 109);
        FreeListItem_t* pItem = m_ptslistFreeBlocks->Pop();
        if (pItem) {
            m_threadRWLock.UnlockRead(TSMEMPOOL_CPP_PATH, 113);
            m_cBlocksInUse++;
            return pItem;
        }
        m_threadRWLock.UnlockRead(TSMEMPOOL_CPP_PATH, 117);

        CRWLockAutoWrite<CThreadSpinRWLock> lock(m_threadRWLock, TSMEMPOOL_CPP_PATH, 122);
        if (static_cast<uint16_t>(m_ptslistFreeBlocks->m_Head.m_nDepthSeq) <= 0) {
            size_t cubAlloc = static_cast<size_t>(m_nGrowSize * m_cubBlockSize);
            if (m_nGrowMode == GROW_FAST) {
                cubAlloc *= (m_vecBlockSets.Count() + 1);
            } else if (m_nGrowMode == GROW_NONE) {
                if (m_vecBlockSets.Count() == 1) {
                    return nullptr;
                }
            }
            if (cubAlloc == 0) {
                return nullptr;
            }

            uint8_t* pubBlockSet = static_cast<uint8_t*>(MemAlloc_AllocAligned16(cubAlloc));
            uint8_t* pubBlock = pubBlockSet;
            uint8_t* pubEnd = pubBlockSet + cubAlloc;
            while (pubBlock < pubEnd) {
                m_ptslistFreeBlocks->Push(reinterpret_cast<FreeListItem_t*>(pubBlock));
                pubBlock += m_cubBlockSize;
            }

            m_cubAllocated += cubAlloc;
            BlockSet_t blockSet;
            blockSet.m_pubBlockSet = pubBlockSet;
            blockSet.m_cubAllocated = cubAlloc;
            m_vecBlockSets.AddToTail(blockSet);
        }
    }
    return nullptr;
}
