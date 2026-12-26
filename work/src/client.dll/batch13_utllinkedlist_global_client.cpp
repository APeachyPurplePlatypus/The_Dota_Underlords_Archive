// src: str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utllinkedlist.h" (lines 0x2b8, 0x2c1)
// Batch 13: Static global CUtlLinkedList::AllocInternal(bool) (LTCG constant-propagated `this`)
// Out-of-line LeafCodeInfo_t ctor preserves the file/function args on the UTL_ERROR path under /GL.
// Targets:
//   - client.dll:0x815d30 (587 B, 3ch, C_RopeKeyframe*, int, 16 B node)
//   - client.dll:0x853730 (722 B, 5ch, C_CEnvWindShared*, unsigned short, 16 B node)
// src: str `C:\buildworker\dac_rel_win64\build\src\public\tier1\utllinkedlist.h`; RTTI CUtlLinkedList<T,I,ML,I,M>, UtlLinkedListElem_t<T,I>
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

// src: imp:tier0.dll!g_pMemAlloc & Source 2 tier0 IMemAlloc vtable (verified across work/protos/tier0_new.h, CLZSS::Compress, CGameSystemReallocatingFactory, Panorama UI events)
// The allocator interface alone (moved out of tier0_memalloc.h unchanged), so that tier1 containers can call
// g_pMemAlloc without pulling in the global operator new/delete definitions of tier0_memalloc.h.

#include <stddef.h>
#include <stdint.h>
#include <new>

class IMemAlloc {
public:
    virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0; // slot 0 (+0x00)
    virtual void* Alloc(size_t nSize) = 0;                                          // slot 1 (+0x08)
    virtual void* Realloc_Debug(void* pMem, size_t nSize, const char* pFileName, int nLine) = 0; // slot 2 (+0x10)
    virtual void* Realloc(void* pMem, size_t nSize) = 0;                            // slot 3 (+0x18)
    virtual void Free_Debug(void* pMem, const char* pFileName, int nLine) = 0;      // slot 4 (+0x20)
    virtual void Free(void* pMem) = 0;                                              // slot 5 (+0x28)
    // Slots 6..50: map of tier0.dll (build 552) RTTI vtables IMemAlloc 0xcc210 / CStdMemAlloc 0xcd270 / CHeapMemAlloc 0xcc3b0,
    // evidence per slot in work/cal/hs3/memalloc/slots.tsv. Names: public SDK (hl2sdk-dota / hl2sdk-cs2 memalloc.h) where the
    // body or the callers fit, `guess:` otherwise. Stub slots are declared `()`; the public signature is in the comment.
    // Cross-check (hs4 2026-11-29, work/cal/hs4/memalloc/slots_rederived.tsv): the mac552 / linux552 libtier0 vtables of
    // CStdMemAlloc (declaration order, 60 slots = 56 IMemAlloc + 4 IMemAlloc_Internal) give the same order for all 51
    // slots; they have four extra aligned-allocation virtuals (Itanium 1, 5, 9, 13) that this Windows build lacks.
    // Slots 0 / 2 / 4 are really overloads of Alloc / Realloc / Free taking `const AllocInfo_t&` (mac552 string
    // "CStdMemAlloc<...>::NoteAlloc(MemAllocHeader_t *, size_t, const AllocInfo_t &, const CCallStackCapture &)": the
    // second parameter of Itanium slot 4 is forwarded there); the *_Debug spellings above are kept because private
    // IMemAlloc copies under work/src use them.
    virtual void* AllocDirect(size_t nSize) = 0;                 // slot 6 (+0x30) guess: alloc that skips the small-block path of Alloc; CHeapMemAlloc forwards to slot 1; own name (not grouped with Alloc)
    virtual void* ReallocDirect(void* pMem, size_t nSize) = 0;   // slot 7 (+0x38) guess: realloc of the 6/7/8 group; CHeapMemAlloc forwards to slot 3
    virtual void FreeDirect(void* pMem) = 0;                     // slot 8 (+0x40) guess: free of the 6/7/8 group (body folded with Free); CHeapMemAlloc forwards to slot 5
    virtual void* RegionAlloc(uint8_t region, size_t nSize) = 0; // slot 9 (+0x48) public Source 2 SDK; callers: mov dl,0x36 ('6'); r8 = size
    virtual void RegionFree(uint8_t region, void* pMem) = 0;     // slot 10 (+0x50) guess: name (pairs with RegionAlloc; only the community Source 2 header has it and marks its Region names a guess); callers: mov dl,0x37 ('7'); r8 = pMem
    virtual int CrtSetBreakAlloc() = 0;                          // slot 11 (+0x58) stub return 0; public SDK by sequence 11..17 (int32 CrtSetBreakAlloc(int32 lNewBreakAlloc))
    virtual int CrtSetReportMode() = 0;                          // slot 12 (+0x60) stub return 0; public SDK by sequence (int CrtSetReportMode(int nReportType, int nReportMode))
    virtual int CrtIsValidHeapPointer() = 0;                     // slot 13 (+0x68) stub return 1; public SDK by sequence (int CrtIsValidHeapPointer(const void* pMem))
    virtual int CrtIsValidPointer() = 0;                         // slot 14 (+0x70) stub return 1; public SDK by sequence (int CrtIsValidPointer(const void* pMem, unsigned int size, int access))
    virtual int CrtCheckMemory() = 0;                            // slot 15 (+0x78) public SDK; CHeapMemAlloc body = HeapValidate(heap, 0, 0) != 0
    virtual int CrtSetDbgFlag() = 0;                             // slot 16 (+0x80) stub return 0; public SDK by sequence (int CrtSetDbgFlag(int nNewFlag))
    virtual void CrtMemCheckpoint() = 0;                         // slot 17 (+0x88) stub ret; public SDK by sequence (void CrtMemCheckpoint(_CrtMemState* pState))
    virtual void* CrtSetReportFile() = 0;                        // slot 18 (+0x90) guess: stub return 0; one of the three remaining value-returning Crt* virtuals of the public header
    virtual void* CrtSetReportHook() = 0;                        // slot 19 (+0x98) guess: stub return 0; see slot 18
    virtual int CrtDbgReport() = 0;                              // slot 20 (+0xa0) guess: stub return 0; see slot 18
    virtual size_t GetSize(void* pMem) = 0;                      // slot 21 (+0xa8) public SDK; CHeapMemAlloc body = HeapSize(heap, 0, pMem); 20 client / 42 server callers
    virtual void DumpStatsFileBase(const char* pchFileBase) = 0; // slot 22 (+0xb0) public SDK; "memstats_%d.txt", ".txt", "IMemAlloc::DumpStats: could not open output file %s"; caller client.dll:0x20c32b
    virtual void Unk_23() = 0;                                   // slot 23 (+0xb8) uncalled stub: ret
    virtual void Unk_24() = 0;                                   // slot 24 (+0xc0) uncalled stub: xor eax,eax; ret
    virtual void GlobalMemoryStatus(size_t* pUsedMemory, size_t* pFreeMemory) = 0; // slot 25 (+0xc8) guess: body zeroes two 64-bit outs when both non-null (public SDK name, other position)
    virtual void Unk_26() = 0;                                   // slot 26 (+0xd0) uncalled stub: ret
    virtual void Unk_27() = 0;                                   // slot 27 (+0xd8) uncalled stub: ret
    virtual void Unk_28() = 0;                                   // slot 28 (+0xe0) uncalled stub: ret
    virtual int Unk_29() = 0;                                    // slot 29 (+0xe8) uncalled stub: mov eax,-1; ret (unnamed in the public Source 2 header too)
    virtual void Unk_30() = 0;                                   // slot 30 (+0xf0) uncalled stub: ret
    virtual void* LockAllocStatsForCurrentStack(uint32_t& allocid, int nUnknown) = 0; // slot 31 (+0xf8) public Source 2 SDK; body *allocid = -1, return 0; callers: lea rdx,[..]; mov r8d,1 (32-bit load: int, public header says bool)
    virtual void* LockAllocStats(uint32_t allocid) = 0;          // slot 32 (+0x100) public Source 2 SDK; callers: edx = id from slot 31, result used as pointer
    virtual void UnlockAllocStats(uint32_t allocid) = 0;         // slot 33 (+0x108) public Source 2 SDK; callers: edx = same id
    virtual uint32_t GetDebugInfoSize() = 0;                     // slot 34 (+0x110) public SDK; callers test eax
    virtual void SaveDebugInfo(void* pvDebugInfo) = 0;           // slot 35 (+0x118) public SDK; callers: rdx = buffer
    virtual void RestoreDebugInfo(const void* pvDebugInfo) = 0;  // slot 36 (+0x120) public SDK; callers: rdx = buffer
    virtual void InitDebugInfo(void* pvDebugInfo, const char* pchRootFileName, int nLine) = 0; // slot 37 (+0x128) public SDK; callers: rdx = buffer, r8 = name, r9d = 0
    virtual void CompactOnFail() = 0;                            // slot 38 (+0x130) guess: name (community Source 2 header; Valve SDK candidates at this position: CompactHeap / MemoryAllocFailed; no string); body: tail call of the pool compactor with (this, false)
    virtual void CompactIncremental() = 0;                       // slot 39 (+0x138) public SDK; body: round-robin over the 42 small-block pools under the allocator lock
    virtual void OutOfMemory(size_t nBytesAttempted) = 0;        // slot 40 (+0x140) public SDK; "***** OUT OF MEMORY! /+/ attempted allocation size: %llu ****"; noreturn body; callers pass 64-bit rdx
    virtual void* MemSetDbg(void* pMem) = 0;                     // slot 41 (+0x148) public Source 2 SDK; body: return pMem (public: void* MemSetDbg(void* pMem, size_t nSize, MemoryInfoState state))
    virtual int GetMemoryState(void* pMem) = 0;                  // slot 42 (+0x150) public Source 2 SDK; body: pMem && !(pMem & 7) ? 5 : 4 (MemoryState_Operational / MemoryState_Invalid)
    virtual void ReportBadMemory(void* pMem, int state) = 0;     // slot 43 (+0x158) public Source 2 SDK; body: report(pMem, state, GetMemoryState(pMem)), 7-way switch on the state
    virtual int GetMemoryDebugType() = 0;                        // slot 44 (+0x160) guess: uncalled stub return 0; public Source 2 name by position
    virtual size_t SetTotalAllocationSize(size_t nNewSize) = 0;  // slot 45 (+0x168) guess: exchanges this+0x4f68 (large-alloc warning threshold), returns the old value; public Source 2 name by position
    virtual size_t SetAllocationLimitSize(size_t nNewSize) = 0;  // slot 46 (+0x170) guess: exchanges this+0x4f70, returns the old value; public Source 2 name by position
    virtual ~IMemAlloc();                                        // slot 47 (+0x178) scalar deleting destructor (the only non-pure slot of the abstract vtable)
    virtual void GetAllocatorDescription(char* pBuf, int nBufSize) = 0; // slot 48 (+0x180) guess: snprintf(pBuf, nBufSize, "Heap: standard allocator\n") + per-heap text; public Source 2 name, signature from the body
    virtual bool IsStackStatsPoolsDisabled() = 0;                // slot 49 (+0x188) guess: bool stub (xor al,al); one caller per module (pool constructor); public Source 2 name by position
    virtual bool IsStackStatsEnabled() = 0;                      // slot 50 (+0x190) guess: uncalled bool stub; public Source 2 name by position
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;
 // IMemAlloc, g_pMemAlloc (no global operator new)

// ---- tier0 dbg / logging (Error() and Assert machinery as imported by the game modules) ----
enum LoggingSeverity_t { LS_MESSAGE = 0, LS_WARNING = 1, LS_ASSERT = 2, LS_ERROR = 3, LS_HIGHEST_SEVERITY = 4 };
enum LoggingResponse_t { LR_CONTINUE = 0 };

struct LeafCodeInfo_t {
    const char* m_pszFileName;
    int m_nLine;
    const char* m_pszFunctionName;
    // inline as in the tier0 header: ordinary log sites store the three members in place (client.dll:0xa62c15..0xa62c3c,
    // CEntityKeyValues::Serialize); on the fatal-error path the compiler keeps the call (out-of-line copy client.dll:0x090830).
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

    T& operator[](I i) { return m_pMemory[i]; }
    const T& operator[](I i) const { return m_pMemory[i]; }
    T* Base() { return m_pMemory; }
    const T* Base() const { return m_pMemory; }
    int NumAllocated() const { return m_nAllocationCount; }
    int Count() const { return m_nAllocationCount; }
    bool IsExternallyAllocated() const { return (m_nGrowSize & EXTERNAL_FLAGS) != 0; }
    bool IsReadOnly() const { return (m_nGrowSize & EXTERNAL_CONST_BUFFER_MARKER) != 0; }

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

// src: server.dll 0x98e8a0 / client.dll 0x8b9600 (w239) and client.dll 0xb88de0 (w253): the external flags are
//      masked once (`and eax,0xC0000000; test eax,0x7FFFFFFF`) and the masked value feeds the realloc flag
template <class T, class I>
void CUtlMemory<T, I>::EnsureCapacity(int num) {
    if (m_nAllocationCount >= num)
        return;
    uint32_t nFlags = (uint32_t)m_nGrowSize & EXTERNAL_FLAGS;
    if (nFlags & ~(uint32_t)EXTERNAL_CONST_BUFFER_MARKER)
        return;
    m_pMemory = (T*)UtlMemory_Realloc(
        m_pMemory, nFlags == 0,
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
// OPEN (hs2): Purge below is 1 byte per vector away from those destructors (host.dll:0x27e200 comes out 582 B vs
//      586 B: the shipped code keeps the grow size in a register, `and eax,0x3fffffff ... bts eax,0x1f`, as
//      CUtlMemoryKV3 gives through its non-purging SetExternalBuffer; this body folds to and / or on memory).
//      KeyValues3 code keeps using the kv3.h classes until one form serves both.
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
            int nGrowSize = this->m_nGrowSize & BaseClass::GROW_MASK;
            this->m_pMemory = pFixed;
            this->m_nAllocationCount = SIZE;
            this->m_nGrowSize = nGrowSize | BaseClass::EXTERNAL_CONST_BUFFER_MARKER;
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


template <class T, class I>
struct UtlLinkedListElem_t {
    T m_Element;
    I m_Previous;
    I m_Next;
};

template <class T, class S = unsigned short, bool ML = false, class I = S, class M = CUtlMemory<UtlLinkedListElem_t<T, S>, I> >
class CUtlLinkedList {
public:
    typedef T ElemType_t;
    typedef S IndexType_t;
    typedef UtlLinkedListElem_t<T, S> ListElem_t;

    // src: public SDK tier1/utllinkedlist.h constructor (memory, m_LastAlloc, ConstructList, ResetDbgInfo); the two lists
    //      of the CCoJobMgr constructor server.dll:0xbeff04..0xbeff3d and 0xbeff5f..0xbeff9c
    CUtlLinkedList(int growSize = 0, int initSize = 0)
        : m_Memory(growSize, initSize), m_LastAlloc(m_Memory.InvalidIterator())
    {
        ConstructList();
        ResetDbgInfo();
    }
    ~CUtlLinkedList() { RemoveAll(); } // src: public SDK tier1/utllinkedlist.h; server.dll 0x412970 / client.dll 0x2d39c0

    static S InvalidIndex() { return (S)~0; }
    static bool IsUtlMultiList() { return ML; }

    T& Element(I i) { return m_Memory[i].m_Element; }
    const T& Element(I i) const { return m_Memory[i].m_Element; }
    T& operator[](I i) { return m_Memory[i].m_Element; }
    I Count() const { return m_ElementCount; }
    bool IsInList(I i) const { return m_Memory.IsIdxValid(i) && (m_Memory[i].m_Previous != i); }
    I Head() const { return m_Head; }
    I Tail() const { return m_Tail; }
    I Next(I i) const { return InternalElement(i).m_Next; }
    I Previous(I i) const { return InternalElement(i).m_Previous; }
    bool IsValidIndex(I i) const {
        if (!m_Memory.IsIdxValid(i))
            return false;
        return (m_Memory[i].m_Previous != i) || (m_Memory[i].m_Next == i);
    }

    // Allocation
    I AllocInternal(bool bReserve = false);
    void FreeList(I elem);
    I Alloc(bool bReserve = false) { return AllocInternal(bReserve); }
    void Free(I elem);

    // Linkage
    void LinkBefore(I before, I elem);
    void LinkAfter(I after, I elem);
    void Unlink(I elem);
    void LinkToHead(I elem) { LinkAfter(InvalidIndex(), elem); }
    void LinkToTail(I elem) { LinkBefore(InvalidIndex(), elem); }

    void RemoveAll();
    void Purge();

    // src: public SDK ConstructList / ResetDbgInfo
    void ConstructList()
    {
        m_Head = InvalidIndex();
        m_Tail = InvalidIndex();
        m_FirstFree = InvalidIndex();
        m_ElementCount = 0;
        m_NumAlloced = 0;
    }
    void ResetDbgInfo() { m_pElements = m_Memory.Base(); }

    ListElem_t& InternalElement(I i) { return m_Memory[i]; }
    const ListElem_t& InternalElement(I i) const { return m_Memory[i]; }

    M m_Memory;
    S m_Head;
    S m_Tail;
    S m_FirstFree;
    S m_ElementCount;
    S m_NumAlloced;
    typename M::Iterator_t m_LastAlloc;
    ListElem_t* m_pElements;
};

template <class T, class S, bool ML, class I, class M>
I CUtlLinkedList<T, S, ML, I, M>::AllocInternal(bool bReserve) {
    I elem;
    if (m_FirstFree == InvalidIndex()) {
        typename M::Iterator_t it = m_Memory.IsValidIterator(m_LastAlloc) ? m_Memory.Next(m_LastAlloc) : m_Memory.First();
        if (!m_Memory.IsValidIterator(it)) {
            m_Memory.Grow();
            m_pElements = m_Memory.Base();
            it = m_Memory.IsValidIterator(m_LastAlloc) ? m_Memory.Next(m_LastAlloc) : m_Memory.First();
            if (!m_Memory.IsValidIterator(it)) {
                UTL_ERROR(TIER1_PATH "utllinkedlist.h", 0x2b8, __FUNCTION__, "CUtlLinkedList overflow! (exhausted memory allocator)\n");
            }
        }
        if (m_Memory.GetIndex(it) == InvalidIndex()) {
            UTL_ERROR(TIER1_PATH "utllinkedlist.h", 0x2c1, __FUNCTION__, "CUtlLinkedList overflow! (exhausted index range)\n");
        }
        m_LastAlloc = it;
        elem = m_Memory.GetIndex(m_LastAlloc);
        ++m_NumAlloced;
    } else {
        elem = m_FirstFree;
        m_FirstFree = InternalElement(m_FirstFree).m_Next;
    }
    InternalElement(elem).m_Next = elem;
    InternalElement(elem).m_Previous = elem;
    return elem;
}

template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::Free(I elem) {
    Unlink(elem);
    ListElem_t& internalElem = InternalElement(elem);
    Destruct(&internalElem.m_Element);
    internalElem.m_Next = m_FirstFree;
    m_FirstFree = elem;
    internalElem.m_Previous = elem;
}

template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::Unlink(I elem) {
    if (IsInList(elem)) {
        ListElem_t* pList = m_Memory.Base();
        ListElem_t& internalElem = pList[elem];
        if (internalElem.m_Previous != InvalidIndex())
            pList[internalElem.m_Previous].m_Next = internalElem.m_Next;
        else
            m_Head = internalElem.m_Next;
        if (internalElem.m_Next != InvalidIndex())
            pList[internalElem.m_Next].m_Previous = internalElem.m_Previous;
        else
            m_Tail = internalElem.m_Previous;
        internalElem.m_Previous = internalElem.m_Next = elem;
        --m_ElementCount;
    }
}

template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::LinkBefore(I before, I elem) {
    Unlink(elem);
    ListElem_t& newElem = InternalElement(elem);
    newElem.m_Next = before;
    if (before == InvalidIndex()) {
        newElem.m_Previous = m_Tail;
        m_Tail = elem;
    } else {
        ListElem_t& beforeElem = InternalElement(before);
        newElem.m_Previous = beforeElem.m_Previous;
        beforeElem.m_Previous = elem;
    }
    if (newElem.m_Previous != InvalidIndex())
        InternalElement(newElem.m_Previous).m_Next = elem;
    else
        m_Head = elem;
    ++m_ElementCount;
}

template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::LinkAfter(I after, I elem) {
    Unlink(elem);
    ListElem_t& newElem = InternalElement(elem);
    newElem.m_Previous = after;
    if (after == InvalidIndex()) {
        newElem.m_Next = m_Head;
        m_Head = elem;
    } else {
        ListElem_t& afterElem = InternalElement(after);
        newElem.m_Next = afterElem.m_Next;
        afterElem.m_Next = elem;
    }
    if (newElem.m_Next != InvalidIndex())
        InternalElement(newElem.m_Next).m_Previous = elem;
    else
        m_Tail = elem;
    ++m_ElementCount;
}

template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::RemoveAll() {
    if (m_LastAlloc.index == InvalidIndex())
        return;
    // src: public SDK tier1/utllinkedlist.h: a multilist walks the memory (elements are not all linked together);
    //      a plain list walks from the head (server.dll 0x412970 / client.dll 0x2d39c0)
    if (ML) {
        for (typename M::Iterator_t it = m_Memory.First(); m_Memory.IsValidIterator(it); it = m_Memory.Next(it)) {
            I i = m_Memory.GetIndex(it);
            ListElem_t& internalElem = InternalElement(i);
            if (IsValidIndex(i)) {
                Destruct(&internalElem.m_Element);
                internalElem.m_Previous = i;
                internalElem.m_Next = m_FirstFree;
                m_FirstFree = i;
            }
            if (it.index == m_LastAlloc.index)
                break;
        }
    } else {
        I i = Head();
        I next;
        while (i != InvalidIndex()) {
            next = Next(i);
            ListElem_t& internalElem = InternalElement(i);
            Destruct(&internalElem.m_Element);
            internalElem.m_Previous = i;
            internalElem.m_Next = next == InvalidIndex() ? m_FirstFree : next;
            i = next;
        }
        if (Head() != InvalidIndex()) {
            m_FirstFree = Head();
        }
    }
    m_Head = InvalidIndex();
    m_Tail = InvalidIndex();
    m_ElementCount = 0;
}

template <class T, class S, bool ML, class I, class M>
void CUtlLinkedList<T, S, ML, I, M>::Purge() {
    RemoveAll();
    m_FirstFree = InvalidIndex();
    m_Memory.Purge();
    m_NumAlloced = 0;
    m_LastAlloc = typename M::Iterator_t(InvalidIndex());
    m_pElements = m_Memory.Base();
}

class C_CEnvWindShared;
static CUtlLinkedList<C_CEnvWindShared*, unsigned short> s_EnvWindSharedList;
class C_RopeKeyframe;
static CUtlLinkedList<C_RopeKeyframe*, int> s_RopeKeyframeList;

extern "C" __declspec(dllexport) unsigned short LtcgKeep_EnvWind(bool b) { return s_EnvWindSharedList.AllocInternal(b); }
extern "C" __declspec(dllexport) int LtcgKeep_Rope(bool b) { return s_RopeKeyframeList.AllocInternal(b); }
extern "C" __declspec(dllexport) void* LtcgKeep_Ptrs2() { return &s_EnvWindSharedList; }
extern "C" __declspec(dllexport) void* LtcgKeep_Ptrs3() { return &s_RopeKeyframeList; }