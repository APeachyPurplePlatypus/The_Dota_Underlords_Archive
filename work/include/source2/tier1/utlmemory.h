#pragma once
#ifndef SOURCE2_TIER1_UTLMEMORY_H // guard shared with tier1/legacy/utlmemory.h (only one of the two may define the classes)
#define SOURCE2_TIER1_UTLMEMORY_H
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlmemory.h` (Source 2 tier1 CUtlMemory<T, I>)
// Shared tier1 header set (utlmemory.h, utlvector.h, utlrbtree.h, utllinkedlist.h), structured as the public
// Source SDK tier1 headers. Verified by: server.dll 0x09abd0 (CUtlRBTree<T,unsigned short>::NewNode) and
// 0x7e50c0 (CUtlLinkedList<T,unsigned short>::AllocInternal), toolset 14.29.30037, no extra flags.
// Standalone or co-includable with ../tier1_containers.h (which includes tier1/utlvector.h).
// 2026-11-28 (i6): public SDK constructor CUtlMemory(int nGrowSize = 0, int nInitAllocationCount = 0) and the
// external-buffer constructors, ~CUtlMemory() { Purge(); }, Purge() freeing through g_pMemAlloc inline without
// touching m_nGrowSize, EnsureCapacity testing the external flags once. Evidence in work/notes/shared-header-changes.md.

#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <new>

#include "../tier0_memalloc_iface.h" // IMemAlloc, g_pMemAlloc (no global operator new)

// ---- tier0 dbg / logging (Error() and Assert machinery as imported by the game modules) ----
enum LoggingSeverity_t { LS_MESSAGE = 0, LS_WARNING = 1, LS_ASSERT = 2, LS_ERROR = 3, LS_HIGHEST_SEVERITY = 4 };
enum LoggingResponse_t { LR_CONTINUE = 0 };

struct LeafCodeInfo_t {
    const char* m_pszFileName;
    int m_nLine;
    const char* m_pszFunctionName;
    // inline as in the tier0 header: ordinary log sites store the three members in place (client.dll:0xa62c15..0xa62c3c,
    // CEntityKeyValues::Serialize); on the fatal-error path the compiler keeps the call (out-of-line copy client.dll:0x090830).
    LeafCodeInfo_t(const char* f, int l, const char* fn) : m_pszFileName(f), m_nLine(l), m_pszFunctionName(fn) {}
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
extern "C" __declspec(dllimport) void CMemAllocSystemInitialize(); // src: imp:tier0.dll!CMemAllocSystemInitialize
extern "C" __declspec(dllimport) int Plat_IsInDebugSession(int); // src: imp:tier0.dll!Plat_IsInDebugSession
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

// guess: tier0 memalloc.h allocation entry used by tier1 containers' malloc: makes sure the allocator exists first
// (static constructors run before tier0 initialises it). src: host.dll 0x001800 / 0x001840 (CUtlVector(0, N) global
// initialisers: `call CMemAllocSystemInitialize; mov rax,[g_pMemAlloc]; ... call [rax+8]`); frees use g_pMemAlloc
// directly (client.dll 0xc70750: no initialise call before `call [rax+0x28]`).
inline IMemAlloc* UtlMemory_GetInitializedAlloc() {
    CMemAllocSystemInitialize();
    return g_pMemAlloc;
}

// ---- CUtlMemory ----
// src: public SDK public/mathlib/mathlib.h V_swap (Source SDK 2013; FORCEINLINE there)
#ifndef SOURCE2_V_SWAP_DEFINED
#define SOURCE2_V_SWAP_DEFINED
template <class T>
inline void V_swap(T& x, T& y) {
    T temp = x;
    x = y;
    y = temp;
}
#endif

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
        // public SDK; server.dll:0x1f3560 (CUtlRBTree::RemoveAll compares with the last allocated iterator)
        bool operator==(const Iterator_t it) const { return index == it.index; }
        bool operator!=(const Iterator_t it) const { return index != it.index; }
    };

    // src: public SDK CUtlMemory(int nGrowSize, int nInitAllocationCount); server.dll 0x441020 / 0x87e5a0 store order
    //      (w212), host.dll 0x001800 (allocation when the initial count is non-zero)
    //      grow size masked to GROW_MASK: host.dll 0x2a0290 (CUtlBuffer(int growSize, int initSize, int nFlags), i5)
    CUtlMemory(int nGrowSize = 0, int nInitAllocationCount = 0)
        : m_pMemory(nullptr), m_nAllocationCount(nInitAllocationCount), m_nGrowSize(nGrowSize & GROW_MASK) {
        if (m_nAllocationCount) {
            m_pMemory = (T*)UtlMemory_GetInitializedAlloc()->Alloc(m_nAllocationCount * sizeof(T));
        }
    }
    // src: public SDK external-buffer constructors (modifiable / const memory); host.dll 0x2a0370
    //      (CUtlBuffer(const void* pBuffer, int nSize, int nFlags), i5)
    CUtlMemory(T* pMemory, int numElements) : m_pMemory(pMemory), m_nAllocationCount(numElements) {
        // Special marker indicating externally supplied modifiable memory
        m_nGrowSize = EXTERNAL_BUFFER_MARKER;
    }
    CUtlMemory(const T* pMemory, int numElements) : m_pMemory((T*)pMemory), m_nAllocationCount(numElements) {
        // Special marker indicating externally supplied const memory
        m_nGrowSize = EXTERNAL_CONST_BUFFER_MARKER;
    }
    // src: public SDK; client.dll 0xc70750 / host.dll 0x2cbfa0 (~CUtlVector -> Purge, then ~CUtlMemory -> Purge)
    ~CUtlMemory() { Purge(); }
    // src: public SDK tier1/utlmemory.h CUtlMemory::Swap (Source SDK 2013), same member order
    void Swap(CUtlMemory& mem) {
        V_swap(m_nGrowSize, mem.m_nGrowSize);
        V_swap(m_pMemory, mem.m_pMemory);
        V_swap(m_nAllocationCount, mem.m_nAllocationCount);
    }

    T& operator[](I i) { return m_pMemory[i]; }
    const T& operator[](I i) const { return m_pMemory[i]; }
    T* Base() { return m_pMemory; }
    const T* Base() const { return m_pMemory; }
    int NumAllocated() const { return m_nAllocationCount; }
    int Count() const { return m_nAllocationCount; }
    bool IsExternallyAllocated() const { return (m_nGrowSize & EXTERNAL_FLAGS) != 0; }
    bool IsReadOnly() const { return (m_nGrowSize & EXTERNAL_CONST_BUFFER_MARKER) != 0; }
    // Owned memory grows in place; memory supplied as const is copied into an own block by the first Grow. Only external
    // memory that the caller may modify stays as it is.
    // guess: name and spelling. Evidence: one source gives both shipped shapes of the test in Grow: `bt [m_nGrowSize],30`
    // for a vector in memory, `and r,0xC0000000; test r,0x7FFFFFFF` for a local one (work/notes/utlmemory-grow-form-i8d.md).
    bool CanGrow() const { return !IsExternallyAllocated() || (m_nGrowSize & EXTERNAL_FLAGS) == EXTERNAL_CONST_BUFFER_MARKER; }

    static I InvalidIndex() { return (I)-1; }
    bool IsIdxValid(I i) const {
        // Source 2 widens before comparing so that unsigned index types still test >= 0
        int64_t x = i;
        return (x >= 0) && (x < m_nAllocationCount);
    }
    Iterator_t First() const { return Iterator_t(IsIdxValid(0) ? 0 : InvalidIndex()); }
    Iterator_t Next(const Iterator_t& it) const { return Iterator_t(IsIdxValid(it.index + 1) ? it.index + 1 : InvalidIndex()); }
    I GetIndex(const Iterator_t& it) const { return it.index; }
    bool IsIdxAfter(I i, const Iterator_t& it) const { return i > it.index; } // public SDK utlmemory.h
    bool IsValidIterator(const Iterator_t& it) const { return IsIdxValid(it.index); }
    Iterator_t InvalidIterator() const { return Iterator_t(InvalidIndex()); }

    inline void Grow(int num = 1);
    void EnsureCapacity(int num);
    void Purge();

    // src: public SDK external-memory members; host.dll 0x2a0490 (CUtlBuffer::AssumeMemory) / 0x2a0bd0-area
    //      SetExternalBuffer, 0x2a1560 (OnPutOverflow -> ConvertToGrowableMemory) (i5). Purging before taking
    //      the new memory also drops the external flags (`and 0x3fffffff` after the free, host.dll 0x2a04d8).
    void SetExternalBuffer(T* pMemory, int numElements);
    void SetExternalBuffer(const T* pMemory, int numElements);
    void AssumeMemory(T* pMemory, int numElements);
    void ConvertToGrowableMemory(int nGrowSize);

    T* m_pMemory;
    int m_nAllocationCount;
    // Bitfield overlay for CUtlMemoryFixedGrowable::Purge(): setting m_bConstBuffer = 1 then
    // m_bExternalBuffer = 0 makes MSVC 14.29 emit `and eax, 0x3fffffff; ... bts eax, 0x1f; mov [mem], eax`
    // in register for both `this->Purge()` and stack-local `m.Purge()` (resolves hs2 OPEN note below).
    union {
        unsigned int m_nGrowSize;
        struct {
            uint32_t m_nGrowBits : 30;
            uint32_t m_bExternalBuffer : 1;
            uint32_t m_bConstBuffer : 1;
        };
    };
};

template <class T, class I>
inline void CUtlMemory<T, I>::Grow(int num) {
    if (!CanGrow())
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

// src: server.dll 0x98e8a0 / client.dll 0x8b9600 (w239) and client.dll 0xb88de0 (w253): the external flags are
//      masked once (`and eax,0xC0000000; test eax,0x7FFFFFFF`) and the masked value feeds the realloc flag
//      The test is the one of Grow: with CanGrow() the count stays in one register, as in client.dll 0xb41140, 0xb4dd70,
//      0xb4e0c0 and 0xb0a5f0 (a local copy of the flags gives the same instructions, but copies the count)
template <class T, class I>
void CUtlMemory<T, I>::EnsureCapacity(int num) {
    if (m_nAllocationCount >= num)
        return;
    if (!CanGrow())
        return;
    m_pMemory = (T*)UtlMemory_Realloc(
        m_pMemory, !IsExternallyAllocated(),
        (int64_t)num * sizeof(T), (int64_t)m_nAllocationCount * sizeof(T));
    if (m_nGrowSize & EXTERNAL_FLAGS) {
        m_nGrowSize &= GROW_MASK;
    }
    m_nAllocationCount = num;
}

// src: public SDK; client.dll 0xc70750, host.dll 0x2a2870 (ConVar, w231), server.dll 0xb1ce80 (w242): the memory is
//      freed through g_pMemAlloc inline and m_nGrowSize is left alone
template <class T, class I>
void CUtlMemory<T, I>::Purge() {
    if (!IsExternallyAllocated()) {
        if (m_pMemory) {
            g_pMemAlloc->Free((void*)m_pMemory);
            m_pMemory = nullptr;
        }
        m_nAllocationCount = 0;
    }
}

template <class T, class I>
void CUtlMemory<T, I>::SetExternalBuffer(T* pMemory, int numElements) {
    // Blow away any existing allocated memory
    Purge();
    m_pMemory = pMemory;
    m_nAllocationCount = numElements;
    // Indicate that we don't own the memory
    m_nGrowSize = EXTERNAL_BUFFER_MARKER;
}

template <class T, class I>
void CUtlMemory<T, I>::SetExternalBuffer(const T* pMemory, int numElements) {
    Purge();
    m_pMemory = (T*)pMemory;
    m_nAllocationCount = numElements;
    m_nGrowSize = EXTERNAL_CONST_BUFFER_MARKER;
}

template <class T, class I>
void CUtlMemory<T, I>::AssumeMemory(T* pMemory, int numElements) {
    // Blow away any existing allocated memory
    Purge();
    m_nGrowSize &= GROW_MASK;
    // Simply take the pointer but don't mark us as external
    m_pMemory = pMemory;
    m_nAllocationCount = numElements;
}

template <class T, class I>
void CUtlMemory<T, I>::ConvertToGrowableMemory(int nGrowSize) {
    if (!IsExternallyAllocated())
        return;
    m_nGrowSize = nGrowSize;
    if (m_nAllocationCount) {
        int nNumBytes = m_nAllocationCount * sizeof(T);
        T* pMemory = (T*)g_pMemAlloc->Alloc(nNumBytes);
        memcpy(pMemory, m_pMemory, nNumBytes);
        m_pMemory = pMemory;
    } else {
        m_pMemory = nullptr;
    }
}

// ---- CUtlMemoryFixedGrowable ----
// src: public SDK tier1/utlmemory.h (memory that starts in an in-place buffer of SIZE elements and moves to the heap
//      when it has to grow), in the form this build has it (the same code as tier1/kv3.h CUtlMemoryFixedGrowableKV3,
//      whose recorded users are the evidence): no m_nMallocGrowSize member (sizeof(CUtlVectorFixedGrowable<void*, 1>)
//      is 0x20: gcsdk CGCJob::m_vecLocks +0x58..+0x78); the in-place buffer is tagged EXTERNAL_CONST_BUFFER_MARKER,
//      so CUtlMemory::Grow / EnsureCapacity copy out of it through UtlMemory_Realloc(bRealloc = false) and nothing
//      ever frees it; the constructor checks the alignment of the object (host.dll:0x27df40 CKV3Table constructor:
//      `test cl,3 / 7; call Plat_IsInDebugSession; int3` per vector); Purge goes back to the in-place buffer
//      (host.dll:0x28cce0, 0x27e200 destructors: free unless equal to the buffer, count = SIZE, grow size keeps its
//      low bits and gets 0x80000000).
// 2026-12-23 (agy-coord): Purge now sets m_bConstBuffer = 1; m_bExternalBuffer = 0 through the m_nGrowSize
//      bitfield union, emitting exact `and eax, 0x3fffffff; ... bts eax, 0x1f` on both member and stack-local
//      Purge() calls (verified on GCSDK::CSharedObjectTypeCache::~CSharedObjectTypeCache server:0xb544a0 &
//      client:0xa95f40, 298/298 B exact-refs).
template <class T, size_t SIZE, class I = int>
class CUtlMemoryFixedGrowable : public CUtlMemory<T, I> {
    typedef CUtlMemory<T, I> BaseClass;

public:
    CUtlMemoryFixedGrowable(int nGrowSize = 0, int nInitSize = SIZE) : BaseClass((const T*)nullptr, SIZE) {
        if (((uintptr_t)this & (alignof(T) - 1)) != 0) {
            if (Plat_IsInDebugSession(0)) {
                __debugbreak();
            }
        }
        this->m_pMemory = (T*)m_pFixedMemory;
    }

    void Purge() {
        T* pFixed = (T*)m_pFixedMemory;
        if (this->m_nAllocationCount >= 0 && this->m_pMemory != pFixed) {
            if (this->m_pMemory && !this->IsExternallyAllocated()) {
                g_pMemAlloc->Free((void*)this->m_pMemory);
            }
            this->m_pMemory = pFixed;
            this->m_nAllocationCount = SIZE;
            this->m_bConstBuffer = 1;
            this->m_bExternalBuffer = 0;
        }
    }

private:
    alignas(T) uint8_t m_pFixedMemory[SIZE * sizeof(T)];
};

// ---- CUtlMemoryFixed ----
// src: public SDK tier1/utlmemory.h (fixed in-place storage for SIZE elements, never grows). Layout from the schema:
//      a `CUtlVectorFixed<CTimeOfDayDynamicValues, 9>` field is registered with size 0x9e0 = 8 + 9 * 0x118 and
//      alignment 8 (client.dll:0x27e200, server.dll:0x3befc0), DACUnitDef keywords = count + four ints at +0x088
//      (dac_definitions.h): the storage is aligned as T and has no extra alignment bytes.
template <typename T, size_t SIZE>
class CUtlMemoryFixed {
public:
    // The constructor checks the alignment of the storage, as CUtlMemoryFixedGrowable does (server.dll:0x32758a
    // `test dil,7`, 0x3275a7 `test sil,3`: one check per fixed vector constructed by CDACPlayerState::CDACPlayerState).
    CUtlMemoryFixed(int nGrowSize = 0, int nInitSize = 0) {
        if (((uintptr_t)this & (alignof(T) - 1)) != 0) {
            if (Plat_IsInDebugSession(0)) {
                __debugbreak();
            }
        }
    }
    CUtlMemoryFixed(T* pMemory, int numElements) {}

    bool IsIdxValid(int i) const { return (i >= 0) && (i < (int)SIZE); }
    static int InvalidIndex() { return -1; }

    T* Base() { return (T*)&m_Memory[0]; }
    const T* Base() const { return (const T*)&m_Memory[0]; }
    T& operator[](int i) { return Base()[i]; }
    const T& operator[](int i) const { return Base()[i]; }
    T& Element(int i) { return Base()[i]; }
    const T& Element(int i) const { return Base()[i]; }

    void SetExternalBuffer(T* pMemory, int numElements) {}
    int NumAllocated() const { return SIZE; }
    int Count() const { return SIZE; }
    void Grow(int num = 1) {}
    void EnsureCapacity(int num) {}
    void Purge() {}
    void Purge(int numElements) {}
    bool IsExternallyAllocated() const { return false; }
    void SetGrowSize(int size) {}

    class Iterator_t {
    public:
        Iterator_t(int i) : index(i) {}
        int index;
        bool operator==(const Iterator_t it) const { return index == it.index; }
        bool operator!=(const Iterator_t it) const { return index != it.index; }
    };
    Iterator_t First() const { return Iterator_t(IsIdxValid(0) ? 0 : InvalidIndex()); }
    Iterator_t Next(const Iterator_t& it) const { return Iterator_t(IsIdxValid(it.index + 1) ? it.index + 1 : InvalidIndex()); }
    int GetIndex(const Iterator_t& it) const { return it.index; }
    bool IsIdxAfter(int i, const Iterator_t& it) const { return i > it.index; }
    bool IsValidIterator(const Iterator_t& it) const { return IsIdxValid(it.index); }
    Iterator_t InvalidIterator() const { return Iterator_t(InvalidIndex()); }

private:
    alignas(T) char m_Memory[SIZE * sizeof(T)];
};

#endif // SOURCE2_TIER1_UTLMEMORY_H
