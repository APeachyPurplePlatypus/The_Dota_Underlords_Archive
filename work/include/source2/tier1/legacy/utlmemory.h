#pragma once
#ifndef SOURCE2_TIER1_UTLMEMORY_H
#define SOURCE2_TIER1_UTLMEMORY_H
#define SOURCE2_TIER1_LEGACY_CONTAINERS 1 // tells tier1/utlbuffer.h to keep its explicit destructor for this CUtlMemory
// LEGACY copy (2026-11-28, i6) of the pre-change shared tier1/utlmemory.h: plain zero-init constructor, no destructors,
// Purge through UtlMemory_Free with the m_nGrowSize mask. Kept only for the recorded sources listed in
// work/notes/legacy-header-users.md; include it FIRST (before any header that includes tier1/utlmemory.h) so that it
// takes the shared include guard. Do not use it in new code; convert users to ../utlmemory.h.
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlmemory.h` (Source 2 tier1 CUtlMemory<T, I>)
// Shared tier1 header set (utlmemory.h, utlvector.h, utlrbtree.h, utllinkedlist.h), structured as the public
// Source SDK tier1 headers. Verified by: server.dll 0x09abd0 (CUtlRBTree<T,unsigned short>::NewNode) and
// 0x7e50c0 (CUtlLinkedList<T,unsigned short>::AllocInternal), toolset 14.29.30037, no extra flags.
// Standalone or co-includable with ../tier1_containers.h (which includes tier1/utlvector.h).

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>

// ---- tier0 dbg / logging (Error() and Assert machinery as imported by the game modules) ----
enum LoggingSeverity_t { LS_MESSAGE = 0, LS_WARNING = 1, LS_ASSERT = 2, LS_ERROR = 3, LS_HIGHEST_SEVERITY = 4 };
enum LoggingResponse_t { LR_CONTINUE = 0 };

struct LeafCodeInfo_t {
    const char* m_pszFileName;
    int m_nLine;
    const char* m_pszFunctionName;
    LeafCodeInfo_t(const char* f, int l, const char* fn);
};
struct MiniDumpUserStream_t {
    const void* m_pData;
    size_t m_nSize;
    MiniDumpUserStream_t(const void* pData, size_t nSize);
};
struct MiniDumpOptions_t {
    const char* m_pszPrefix;
    uint32_t m_nFlags;
    MiniDumpUserStream_t m_Stream;
    void* m_pReserved;
    MiniDumpOptions_t(const char* pszPrefix, uint32_t nFlags, const MiniDumpUserStream_t& stream);
};

extern "C" {
extern "C" __declspec(dllimport) extern int LOG_GENERAL;
extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity);
extern "C" __declspec(dllimport) bool Plat_ShouldCollectMiniDumpsForFatalErrors();
extern "C" __declspec(dllimport) uint32_t GetDefaultMiniDumpTypeFlags();
extern "C" __declspec(dllimport) void InvokeMiniDumpHandler(void* pExceptionInfo, const MiniDumpOptions_t& opts, bool bFull);
extern "C" __declspec(dllimport) __declspec(noreturn) void Plat_ExitProcess(int nCode);
}
__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const LeafCodeInfo_t& code, const char* pMessageFormat, ...);

// Error(): log at LS_HIGHEST_SEVERITY, write a minidump if the platform wants one, then exit.
#define UTL_ERROR(file, line, func, ...) \
    do { \
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_HIGHEST_SEVERITY)) { \
            LoggingSystem_Log(LOG_GENERAL, LS_HIGHEST_SEVERITY, LeafCodeInfo_t(file, line, func), __VA_ARGS__); \
        } \
        if (Plat_ShouldCollectMiniDumpsForFatalErrors()) { \
            MiniDumpOptions_t opts("error", GetDefaultMiniDumpTypeFlags(), MiniDumpUserStream_t(nullptr, 0)); \
            InvokeMiniDumpHandler(nullptr, opts, true); \
        } \
        Plat_ExitProcess(1); \
    } while (0)

#define TIER1_PATH "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\"

template <class T> inline T* Construct(T* pMemory) { return ::new (pMemory) T; }
template <class T> inline T* CopyConstruct(T* pMemory, const T& src) { return ::new (pMemory) T(src); }
template <class T> inline void Destruct(T* pMemory) { pMemory->~T(); }

// allocator thunks (g_pMemAlloc based in the shipped binaries)
int UtlMemory_CalcNewAllocationCount(int nAllocationCount, int nGrowSize, int nNewSize, int nBytesItem);
void* UtlMemory_Realloc(void* pMem, bool bRealloc, int64_t nNewBytes, int64_t nOldBytes);
void UtlMemory_Free(void* pMem);

// ---- CUtlMemory ----
template <class T, class I = int>
class CUtlMemory {
public:
    enum {
        EXTERNAL_BUFFER_MARKER = 0x40000000,
        EXTERNAL_CONST_BUFFER_MARKER = 0x80000000,
        GROW_MASK = 0x3FFFFFFF,
        EXTERNAL_FLAGS = 0xC0000000
    };

    // Iterator_t wraps the index; First/Next/IsValidIterator are what the shipped linked list / rbtree call.
    class Iterator_t {
    public:
        Iterator_t() {}
        Iterator_t(I i) : index(i) {}
        I index;
    };

    CUtlMemory() : m_pMemory(nullptr), m_nAllocationCount(0), m_nGrowSize(0) {}

    T& operator[](I i) { return m_pMemory[i]; }
    const T& operator[](I i) const { return m_pMemory[i]; }
    T* Base() { return m_pMemory; }
    const T* Base() const { return m_pMemory; }
    int NumAllocated() const { return m_nAllocationCount; }
    int Count() const { return m_nAllocationCount; }
    bool IsExternallyAllocated() const { return (m_nGrowSize & EXTERNAL_FLAGS) != 0; }

    static I InvalidIndex() { return (I)-1; }
    bool IsIdxValid(I i) const {
        // Source 2 widens before comparing so that unsigned index types still test >= 0
        int64_t x = i;
        return (x >= 0) && (x < m_nAllocationCount);
    }
    Iterator_t First() const { return Iterator_t(IsIdxValid(0) ? 0 : InvalidIndex()); }
    Iterator_t Next(const Iterator_t& it) const { return Iterator_t(IsIdxValid(it.index + 1) ? it.index + 1 : InvalidIndex()); }
    I GetIndex(const Iterator_t& it) const { return it.index; }
    bool IsValidIterator(const Iterator_t& it) const { return IsIdxValid(it.index); }
    Iterator_t InvalidIterator() const { return Iterator_t(InvalidIndex()); }

    inline void Grow(int num = 1);
    void EnsureCapacity(int num);
    void Purge();

    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;
};

template <class T, class I>
inline void CUtlMemory<T, I>::Grow(int num) {
    if (m_nGrowSize & EXTERNAL_BUFFER_MARKER)
        return;
    int nAllocationRequested = m_nAllocationCount + num;
    int nNewAllocationCount = UtlMemory_CalcNewAllocationCount(
        m_nAllocationCount, m_nGrowSize & GROW_MASK, nAllocationRequested, sizeof(T));

    // If the index type can't hold the new count, back off (binary search) toward the request
    if ((int)(I)nNewAllocationCount < nAllocationRequested) {
        if ((int)(I)nNewAllocationCount == 0 && (int)(I)(nNewAllocationCount - 1) >= nAllocationRequested) {
            --nNewAllocationCount;
        } else {
            if ((int)(I)nAllocationRequested != nAllocationRequested) {
                return;
            }
            while ((int)(I)nNewAllocationCount < nAllocationRequested) {
                nNewAllocationCount = (nAllocationRequested + nNewAllocationCount) / 2;
            }
        }
    }

    m_pMemory = (T*)UtlMemory_Realloc(
        m_pMemory, (m_nGrowSize & EXTERNAL_FLAGS) == 0,
        (int64_t)nNewAllocationCount * sizeof(T), (int64_t)m_nAllocationCount * sizeof(T));
    if (m_nGrowSize & EXTERNAL_FLAGS) {
        m_nGrowSize &= GROW_MASK;
    }
    m_nAllocationCount = nNewAllocationCount;
}

template <class T, class I>
void CUtlMemory<T, I>::EnsureCapacity(int num) {
    if (m_nAllocationCount >= num)
        return;
    if (m_nGrowSize & EXTERNAL_BUFFER_MARKER)
        return;
    m_pMemory = (T*)UtlMemory_Realloc(
        m_pMemory, (m_nGrowSize & EXTERNAL_FLAGS) == 0,
        (int64_t)num * sizeof(T), (int64_t)m_nAllocationCount * sizeof(T));
    if (m_nGrowSize & EXTERNAL_FLAGS) {
        m_nGrowSize &= GROW_MASK;
    }
    m_nAllocationCount = num;
}

template <class T, class I>
void CUtlMemory<T, I>::Purge() {
    if (!IsExternallyAllocated()) {
        if (m_pMemory) {
            UtlMemory_Free(m_pMemory);
            m_pMemory = nullptr;
        }
        m_nAllocationCount = 0;
    }
    m_nGrowSize &= GROW_MASK;
}

#endif // SOURCE2_TIER1_UTLMEMORY_H
