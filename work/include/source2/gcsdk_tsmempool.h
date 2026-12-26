#pragma once
// src: gcsdk/steamextra/tier1/tsmempool.h + public/gcsdk/gcsteamdefines.h (Source SDK 2013);
//      str "C:\buildworker\dac_rel_win64\build\src\gcsdk\steamextra\tier1\tsmempool.cpp" (server.dll 0xc72cc0),
//      str "C:\buildworker\dac_rel_win64\build\src\public\gcsdk\gcsteamdefines.h" (server.dll 0xc72d10).
// Member offsets as read by CThreadSafeMemoryPool::Free (server.dll:0xb5a040): lock +0x00, m_cBlocksInUse +0x24,
// m_cubAllocated +0x28, m_vecBlockSets +0x30, m_ptslistFreeBlocks +0x48.

#include <stddef.h>
#include <stdint.h>

#include "tier0_threadtools.h"
#include "tier0_tslist_g13.h"
#include "tier1/utlvector.h"

#define GCSTEAMDEFINES_H_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\gcsdk\\gcsteamdefines.h"

// auto-lock class for read-write locks (public/gcsdk/gcsteamdefines.h; Source 2: the lock calls carry file / line,
// the unlock is line 36 of this header's original)
template <class T>
class CRWLockAutoWrite {
    T& m_RWLock;

public:
    CRWLockAutoWrite(T& RWLock, const char* pFileName, int nLine) : m_RWLock(RWLock) {
        m_RWLock.LockForWrite(pFileName, nLine);
    }

    ~CRWLockAutoWrite() { m_RWLock.UnlockWrite(GCSTEAMDEFINES_H_PATH, 36); }
};

//-----------------------------------------------------------------------------
// Purpose: Optimized pool memory allocator
//-----------------------------------------------------------------------------
class CThreadSafeMemoryPool {
public:
    enum {
        GROW_NONE = 0,         // Don't allow new blobs.
        GROW_FAST = 1,         // New blob size is numElements * (i+1)
        GROW_SLOW = 2,         // New blob size is numElements.
        GROW_TIL_YOU_CANT = 3  // GROW_SLOW til alloc fails - then STOP and dont assert!
    };

    CThreadSafeMemoryPool(int blockSize, int numElements, int growMode = GROW_FAST);
    ~CThreadSafeMemoryPool();

    void* Alloc(); // Allocate the element size you specified in the constructor.
    void* Alloc(unsigned int cubAlloc);
    void Free(void* pMem);
    void Free(void* pMem, int cubAlloc); // src: server.dll:0xb5a040

    // Frees everything
    void Clear();

private:
    // CThreadSpinRWLock needs 8 byte alignment to work but we new() CThreadSafeMemoryPool
    // so simply place it at the start of the class to make sure it fits on the 8-byte boundary
    CThreadSpinRWLock m_threadRWLock; // +0x00

    int m_nGrowMode;    // +0x18
    int m_cubBlockSize; // +0x1C
    int m_nGrowSize;    // +0x20

    void ClearNoLock(); // src: server.dll:0xb59f50

    CInterlockedIntT<int> m_cBlocksInUse; // +0x24
    size_t m_cubAllocated;                // +0x28

    struct BlockSet_t {
        uint8_t* m_pubBlockSet;
        size_t m_cubAllocated;
    };
    CUtlVector<BlockSet_t> m_vecBlockSets; // +0x30

    class CTSListBase* m_ptslistFreeBlocks; // +0x48
};
