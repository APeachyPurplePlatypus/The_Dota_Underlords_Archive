#pragma once
// src: public/tier0/threadtools.h (alliedmodders/hl2sdk@f7ed6a0086 lines 167, 709-802):
//      ThreadMemoryBarrier() == _ReadWriteBarrier(), CThreadFastMutex, CAutoLockT;
//      imp:tier0.dll!?Lock@CThreadFastMutex@@AECAXPEBDHII@Z;
//      imp:KERNEL32.dll!GetCurrentThreadId
//
// Canonical Source 2 tier0 CThreadFastMutex / CAutoLockT header.
// Underlords build 552 places ThreadMemoryBarrier() (_ReadWriteBarrier()) at entry to TryLockInline()
// and before ThreadInterlockedExchange() in Unlock() (verified across 182/182 sites and PE
// IMAGE_LOAD_CONFIG_DIRECTORY64.VolatileMetadataPointer across host.dll, server.dll, client.dll):
// - Static libraries (bonesetup, gcsdk, kv3lib, panorama, tier1, mathlib) are inside PE
//   VolatileInfoRangeTable (default /volatileMetadata) and emit a literal 0x90 nop anchor at each barrier.
// - Game/engine TUs (server < 0xaff3e0, client < 0xa1d100, host < 0x27b600) are outside
//   VolatileInfoRangeTable (/volatileMetadata-) and elide the nop while keeping the barrier schedule.

#include <intrin.h>
#include <stdint.h>

#ifndef _PROCESSTHREADSAPI_H_ // <windows.h> before this header declares it with DWORD
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId(); // src: imp:KERNEL32.dll!GetCurrentThreadId
#endif

// src: public/tier0/threadtools.h:167 (#define ThreadMemoryBarrier() _ReadWriteBarrier())
// RULE-EXCEPTION: pragma-steering, public/tier0/threadtools.h:167 ThreadMemoryBarrier()
#define ThreadMemoryBarrier() _ReadWriteBarrier()

// src: imp:tier0.dll!?Lock@CThreadFastMutex@@AECAXPEBDHII@Z
class CThreadFastMutex {
public:
    // src: public/tier0/threadtools.h:712 CThreadSpinMutex (CThreadFastMutex is a typedef of it): it clears all three members
    CThreadFastMutex(const char* pDebugName = nullptr) : m_ownerID(0), m_depth(0), m_pDebugName(nullptr) {}

    // volatile: imp:tier0.dll!?Lock@CThreadFastMutex@@AECAXPEBDHII@Z (CThreadFastMutex volatile this)
    inline bool TryLockInline(uint32_t threadId) volatile {
        // src: public/tier0/threadtools.h CThreadFastMutex::TryLockInline (ThreadMemoryBarrier before m_ownerID in Underlords)
        ThreadMemoryBarrier();
        // volatile: atomic CAS target for CThreadFastMutex::m_ownerID
        if (threadId != m_ownerID && (m_ownerID != 0 || _InterlockedCompareExchange(reinterpret_cast<volatile long*>(&m_ownerID), static_cast<long>(threadId), 0) != 0)) {
            return false;
        }
        m_depth = m_depth + 1;
        return true;
    }

    // volatile: imp:tier0.dll!?Lock@CThreadFastMutex@@AECAXPEBDHII@Z (CThreadFastMutex volatile this)
    void Lock(const char* pFileName, int nLine, unsigned nSpinSleepTime = 0) volatile {
        uint32_t threadId = GetCurrentThreadId();
        if (!TryLockInline(threadId)) {
            _mm_pause();
            Lock(pFileName, nLine, threadId, nSpinSleepTime);
        }
    }

    // volatile: imp:tier0.dll!?Lock@CThreadFastMutex@@AECAXPEBDHII@Z (CThreadFastMutex volatile this)
    void Unlock() volatile {
        m_depth = m_depth - 1;
        if (!m_depth) {
            // src: public/tier0/threadtools.h:795 CThreadFastMutex::Unlock (ThreadMemoryBarrier before ThreadInterlockedExchange)
            ThreadMemoryBarrier();
            // volatile: atomic release exchange for CThreadFastMutex::m_ownerID
            _InterlockedExchange(reinterpret_cast<volatile long*>(&m_ownerID), 0);
        }
    }

private:
    // volatile: imp:tier0.dll!?Lock@CThreadFastMutex@@AECAXPEBDHII@Z (exact MSVC volatile-this mangling)
    __declspec(dllimport) void Lock(const char* pFileName, int nLine, uint32_t threadId, unsigned nSpinSleepTime) volatile;

    // Departs from the SDK text, which declares m_ownerID volatile. The shipped constructors clear it together with m_depth in
    // one 8-byte store (server.dll:0xbf872d CMemoryStack, 0x756cdb CGameSceneNode); the compiler does not merge volatile stores.
    // The locking methods are volatile themselves, so the member needs no volatile of its own there.
    uint32_t m_ownerID;          // src: gameeventmanager.cpp lock cmpxchg [mutex+0]
    int m_depth;                 // src: gameeventmanager.cpp inc/dec [mutex+4]
    const char* m_pDebugName;    // src: public/tier0/threadtools.h:818; server.dll:0xbf8731 clears it in the CMemoryStack constructor
};
static_assert(sizeof(CThreadFastMutex) == 0x10, "CThreadFastMutex size");

// src: public SDK tier0/threadtools.h CAutoLockT (AUTO_LOCK_FM passes __FILE__ / __LINE__ to CThreadFastMutex::Lock;
//      gameeventmanager.cpp lines 0x31e FindListener, 0x3b6 AddListener). Use as CAutoLockT<volatile CThreadFastMutex>.
template <class MUTEX_TYPE>
class CAutoLockT {
public:
    CAutoLockT(MUTEX_TYPE& lock, const char* pFileName, int nLine) : m_lock(lock) { m_lock.Lock(pFileName, nLine); }
    ~CAutoLockT() { m_lock.Unlock(); }

private:
    MUTEX_TYPE& m_lock;
    CAutoLockT(const CAutoLockT<MUTEX_TYPE>&);
    CAutoLockT& operator=(const CAutoLockT<MUTEX_TYPE>&);
};
