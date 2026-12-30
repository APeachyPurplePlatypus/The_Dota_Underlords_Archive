#pragma once
// src: imp:tier0.dll!??0CThreadMutex@@QEAA@PEBD@Z, ??1CThreadMutex@@QEAA@XZ,
//      ?Lock@CThreadMutex@@QEAAXPEBDH@Z; imp:KERNEL32.dll!LeaveCriticalSection
// Canonical Source 2 tier0 CThreadMutex header shared across
// server.dll/{0x051ef0,0xb445e0} and client.dll/0x1f3970_CDACPortraitWorldSystem.cpp.

#include <stddef.h>
#include <stdint.h>

// src: public Source SDK 2013 public/tier0/threadtools.h, the types of <windows.h>
typedef struct _RTL_CRITICAL_SECTION RTL_CRITICAL_SECTION;
typedef RTL_CRITICAL_SECTION CRITICAL_SECTION;
extern "C" __declspec(dllimport) void __stdcall LeaveCriticalSection(CRITICAL_SECTION* pCriticalSection); // src: imp:KERNEL32.dll

class CThreadMutex {
public:
    __declspec(dllimport) CThreadMutex(const char* pDebugName = nullptr);
    __declspec(dllimport) ~CThreadMutex();
    __declspec(dllimport) void Lock(const char* pFileName, int nLine);
    __declspec(dllimport) bool TryLock(const char* pFileName, int nLine); // src: imp:tier0.dll!?TryLock@CThreadMutex@@QEAA_NPEBDH@Z
    __declspec(dllimport) void Unlock(const char* pFileName, int nLine); // src: tier0.dll!?Unlock@CThreadMutex@@QEAAXPEBDH@Z (callers pass nullptr, -1)

    inline void Unlock() {
        m_nLockCount += 0xFFFFu;
        if (m_nLockCount == 0) {
            m_nOwner = 0;
        }
        LeaveCriticalSection((CRITICAL_SECTION*)&m_CriticalSection);
    }

    char m_CriticalSection[0x28]; // +0x00..+0x28 (Win64 CRITICAL_SECTION)
    uint32_t m_nOwner;     // +0x28
    uint16_t m_nLockCount; // +0x2c
    // src: guess - the constructor takes a debug name. The three locks at
    // client.dll:0x1009b5, 0x1009c4 and 0x1009d3 establish the stride.
    const char* m_pszDebugName;
};
static_assert(offsetof(CThreadMutex, m_pszDebugName) == 0x30, "mutex name");
static_assert(sizeof(CThreadMutex) == 0x38, "CThreadMutex size");

// src: imp:tier0.dll!??0CThread@@QEAA@XZ, ?Start@CThread@@UEAA_NIW4ThreadPriorityEnum_t@@@Z, ?Init@CThread@@MEAA_NXZ,
//      ?WaitForCreateComplete@CThread@@MEAA_NPEAVCThreadEvent@@@Z, ?IsThreadRunning@CThread@@MEAA_NXZ; slots in the vtable of
//      GCSDK::CWorkThread (server.dll:0xc72958), names of the others: public SDK tier0/threadtools.h.
enum ThreadPriorityEnum_t : int;

class CThreadEvent {
public:
    __declspec(dllimport) explicit CThreadEvent(bool bManualReset = false); // src: imp:tier0.dll!??0CThreadEvent@@QEAA@_N@Z
    __declspec(dllimport) ~CThreadEvent();                                  // public SDK
    __declspec(dllimport) bool Set();                                       // src: imp:tier0.dll!?Set@CThreadEvent@@QEAA_NXZ
    __declspec(dllimport) bool Reset();                                     // src: imp:tier0.dll!?Reset@CThreadEvent@@QEAA_NXZ

private:
    void* m_hSyncObject;        // +0x00 public SDK name
    bool m_bCreatedHandle;      // +0x08 public SDK name
};
static_assert(sizeof(CThreadEvent) == 0x10, "CThreadEvent size"); // GCSDK::CWorkThreadPool +0x110..+0x120
class CThread {
public:
    __declspec(dllimport) CThread();
    __declspec(dllimport) virtual ~CThread();                                                // slot 0
    __declspec(dllimport) virtual bool Start(unsigned nBytesStack, ThreadPriorityEnum_t nPriority); // slot 1
    __declspec(dllimport) bool Join(unsigned nTimeoutMs);  // src: imp:tier0.dll!?Join@CThread@@QEAA_NI@Z
    __declspec(dllimport) const char* GetName();           // src: imp:tier0.dll!?GetName@CThread@@QEAAPEBDXZ
    unsigned GetThreadId() const { return m_threadId; }    // public SDK name; expanded at server.dll:0xb59819

protected:
    __declspec(dllimport) virtual bool Init();                                        // slot 2
    virtual int Run() = 0;                                                            // slot 3
    virtual void OnExit();                                                            // slot 4
    __declspec(dllimport) virtual bool WaitForCreateComplete(CThreadEvent* pEvent);   // slot 5
    __declspec(dllimport) virtual bool IsThreadRunning();                             // slot 6

    uint64_t m_aThreadState[8];  // +0x08..+0x48 // RULE-EXCEPTION: filler-member, private tier0.dll CThread layout
    unsigned m_threadId;         // +0x48 public SDK name
    uint64_t m_aThreadState50[9]; // +0x50..+0x98 // RULE-EXCEPTION: filler-member, private tier0.dll CThread layout
};
static_assert(sizeof(CThread) == 0x98, "CThread size");

#include <intrin.h>

#ifndef ThreadMemoryBarrier
// src: public/tier0/threadtools.h:167 (#define ThreadMemoryBarrier() _ReadWriteBarrier())
// RULE-EXCEPTION: pragma-steering, public/tier0/threadtools.h:167 ThreadMemoryBarrier()
#define ThreadMemoryBarrier() _ReadWriteBarrier()
#endif

#ifndef _PROCESSTHREADSAPI_H_ // <windows.h> before this header declares it with DWORD
extern "C" __declspec(dllimport) uint32_t __stdcall GetCurrentThreadId(); // src: imp:KERNEL32.dll!GetCurrentThreadId
#endif

// src: public/tier0/threadtools.h CInterlockedIntT (Source SDK 2013). The SDK typedef CInterlockedInt is not made here:
//      resource_strong_handle.h declares a reduced class of that name.
template <typename T>
class CInterlockedIntT {
public:
    CInterlockedIntT() : m_value(0) {}
    CInterlockedIntT(T value) : m_value(value) {}

    operator T() const { return m_value; }

    T operator++() { return (T)_InterlockedIncrement((long*)&m_value); }
    T operator++(int) { return operator++() - 1; }

    T operator--() { return (T)_InterlockedDecrement((long*)&m_value); }
    T operator--(int) { return operator--() + 1; }

    T operator=(T newValue) {
        _InterlockedExchange((long*)&m_value, newValue);
        return m_value;
    }

private:
    // volatile: public SDK CInterlockedIntT::m_value (re-read after the unlock at server.dll:0xb5a089)
    volatile T m_value;
};

// src: public/tier0/threadtools.h CThreadSpinRWLock; imp:tier0.dll!?LockForRead@CThreadSpinRWLock@@QEAAXPEBDH@Z,
//      ?UnlockRead@CThreadSpinRWLock@@QEAAXPEBDH@Z, ?UnlockWrite@CThreadSpinRWLock@@QEAAXPEBDH@Z,
//      ?SpinLockForWrite@CThreadSpinRWLock@@AEAAXPEBDHI@Z (Source 2: the lock calls take the caller's file / line).
//      sizeof 0x18: zero-filled at +0x80..+0x98 of the 0x98-byte CUtlSymbolTableMT (client.dll:0xc0a384..0xc0a391).
//      LockForWrite / TryLockForWrite are header inlines (expanded at server.dll:0xb5a0a4..0xb5a0ef).
class CThreadSpinRWLock {
public:
    __declspec(dllimport) void LockForRead(const char* pFileName, int nLine);
    __declspec(dllimport) void UnlockRead(const char* pFileName, int nLine);
    void LockForWrite(const char* pFileName, int nLine);
    __declspec(dllimport) void UnlockWrite(const char* pFileName, int nLine);

    void LockForRead(const char* pFileName, int nLine) const {
        const_cast<CThreadSpinRWLock*>(this)->LockForRead(pFileName, nLine);
    }
    void UnlockRead(const char* pFileName, int nLine) const {
        const_cast<CThreadSpinRWLock*>(this)->UnlockRead(pFileName, nLine);
    }

private:
    // src: public/tier0/threadtools.h
    union LockInfo_t {
        struct {
            uint32_t m_writerId;
            int m_nReaders;
        };
        int64_t m_i64;
    };

    bool AssignIf(const LockInfo_t& newValue, const LockInfo_t& comperand);
    bool TryLockForWrite(const uint32_t threadId);
    __declspec(dllimport) void SpinLockForWrite(const char* pFileName, int nLine, const uint32_t threadId);

    LockInfo_t m_lockInfo;      // +0x00 (not volatile here: one load serves both tests at server.dll:0xb5a0b8)
    int m_nWriters;             // +0x08
    const char* m_pDebugName;   // +0x10 guess: name; Source 2 addition (8 more bytes zeroed by the constructor, not read in these modules)
};
static_assert(sizeof(CThreadSpinRWLock) == 0x18, "CThreadSpinRWLock size");

inline bool CThreadSpinRWLock::AssignIf(const LockInfo_t& newValue, const LockInfo_t& comperand) {
    return _InterlockedCompareExchange64(&m_lockInfo.m_i64, newValue.m_i64, comperand.m_i64) == comperand.m_i64;
}

inline bool CThreadSpinRWLock::TryLockForWrite(const uint32_t threadId) {
    // src: public/tier0/threadtools.h CThreadSpinRWLock::TryLockForWrite (ThreadMemoryBarrier before lock state read in Underlords)
    ThreadMemoryBarrier();

    // In order to grab a write lock, there can be no readers and no owners of the write lock
    if (m_lockInfo.m_nReaders > 0 || (m_lockInfo.m_writerId && m_lockInfo.m_writerId != threadId)) {
        return false;
    }

    static const LockInfo_t oldValue = {{0, 0}};
    LockInfo_t newValue = {{threadId, 0}};
    if (AssignIf(newValue, oldValue)) {
        // src: public/tier0/threadtools.h CThreadSpinRWLock::TryLockForWrite (ThreadMemoryBarrier on lock acquisition)
        ThreadMemoryBarrier();
        return true;
    }
    return false;
}

inline void CThreadSpinRWLock::LockForWrite(const char* pFileName, int nLine) {
    const uint32_t threadId = GetCurrentThreadId(); // ThreadGetCurrentId()

    _InterlockedIncrement((long*)&m_nWriters);

    if (!TryLockForWrite(threadId)) {
        _mm_pause(); // ThreadPause()
        SpinLockForWrite(pFileName, nLine, threadId);
    }
}
