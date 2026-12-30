#pragma once
// src: imp:tier0.dll!CThreadRWLock_FastRead, server.dll:0xbfebf0 and 0xbfed40.
// The lock word and 0x40-byte span are observed. The writer-side fields are inferred.

#include "tier0_threadtools.h"
#include <intrin.h>

enum RWLockTranstionResult_t : int;

class CThreadRWLock_FastRead {
    static constexpr unsigned int kComplexLockMask = 0xc0000000u;
public:
    void LockForRead(const char* pszFile, int nLine) {
        unsigned int nState = static_cast<unsigned int>(_InterlockedExchangeAdd(&m_nLockState, 1)) + 1u;
        if (nState & kComplexLockMask) {
            EncounteredComplexReadLockOperation(nState, true, pszFile, nLine);
        }
    }

    void UnlockRead(const char* pszFile, int nLine) {
        unsigned int nState = static_cast<unsigned int>(_InterlockedExchangeAdd(&m_nLockState, -1)) - 1u;
        if (nState & kComplexLockMask) {
            UnlockReadAccounting(pszFile, nLine, nState);
        }
    }

    __declspec(dllimport) RWLockTranstionResult_t UnlockRead_LockForWrite(const char* pszFile, int nLine);
    __declspec(dllimport) void UnlockWrite(const char* pszFile, int nLine);

protected:
    __declspec(dllimport) bool EncounteredComplexReadLockOperation(unsigned int nLockState, bool bWait, const char* pszFile, int nLine);
    __declspec(dllimport) void UnlockReadAccounting(const char* pszFile, int nLine, unsigned int nLockState);

    // volatile: interlocked lock word read/modified via _InterlockedExchangeAdd
    volatile long m_nLockState; // +0x00
    uint32_t m_nWriteCount;     // +0x04
    const char* m_pDebugName;   // +0x08
    CThreadMutex m_WriteMutex;  // +0x10..+0x3f
};
static_assert(sizeof(CThreadRWLock_FastRead) == 0x40, "CThreadRWLock_FastRead size");
