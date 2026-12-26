// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utllinkedlist.h`, "CUtlLinkedList overflow! (exhausted memory allocator)"), server.dll 0x7e50c0 (642 B chain)
// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`,
//            `CUtlRBTree<T, unsigned short>::NewNode`, server.dll @ 0x09abd0..0x09ae38,
//            616 B coalesced across 3 CHAININFO .pdata entries: 0x09abd0 [114 B], 0x09ac42 [178 B], 0x09acf4 [324 B])
// Reconstructed authentic tier1 `CUtlRBTree<T, unsigned short>::NewNode(const T* pCopyFrom)` using
// Source 2 `CUtlMemory::Grow` binary-backoff order `(nAllocationRequested + nNewAllocationCount) / 2`.

#include <stdint.h>
#include <stddef.h>

enum LoggingSeverity_t {
    LS_MESSAGE = 0,
    LS_WARNING = 1,
    LS_ASSERT = 2,
    LS_ERROR = 3,
    LS_HIGHEST_SEVERITY = 4
};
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

extern "C" __declspec(dllimport) extern int LOG_GENERAL;
extern "C" __declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity);
__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const LeafCodeInfo_t& code, const char* pMessageFormat, ...);
extern "C" __declspec(dllimport) bool Plat_ShouldCollectMiniDumpsForFatalErrors();
extern "C" __declspec(dllimport) uint32_t GetDefaultMiniDumpTypeFlags();
extern "C" __declspec(dllimport) void InvokeMiniDumpHandler(void* pExceptionInfo, const MiniDumpOptions_t& opts, bool bFull);
extern "C" __declspec(dllimport) __declspec(noreturn) void Plat_ExitProcess(int nCode);

int UtlMemory_CalcNewAllocationCount(int nAllocationCount, int nGrowSize, int nNewSize, int nBytesItem);
void* UtlMemory_Realloc(void* pMem, bool bRealloc, int64_t nNewBytes, int64_t nOldBytes);

inline void* operator new(size_t, void* p) noexcept { return p; }

template <class T, class I>
struct CUtlMemory {
    enum {
        EXTERNAL_BUFFER_MARKER = 0x40000000,
        EXTERNAL_CONST_BUFFER_MARKER = 0x80000000,
        GROW_MASK = 0x3FFFFFFF,
        EXTERNAL_FLAGS = 0xC0000000
    };

    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;

    struct Iterator_t {
        Iterator_t() {}
        Iterator_t(I i) : index(i) {}
        I index;
    };

    T* Base() { return m_pMemory; }
    T& operator[](I i) { return m_pMemory[i]; }

    static I InvalidIndex() { return (I)-1; }
    bool IsIdxValid(I i) const { int64_t x = i; return (x >= 0) && (x < m_nAllocationCount); }
    Iterator_t First() const { return Iterator_t(IsIdxValid(0) ? 0 : InvalidIndex()); }
    Iterator_t Next(const Iterator_t& it) const { return Iterator_t(IsIdxValid(it.index + 1) ? it.index + 1 : InvalidIndex()); }
    I GetIndex(const Iterator_t& it) const { return it.index; }
    bool IsValidIterator(const Iterator_t& it) const { return IsIdxValid(it.index); }

    void Grow(int num = 1) {
        if (m_nGrowSize & EXTERNAL_BUFFER_MARKER)
            return;

        int nAllocationRequested = m_nAllocationCount + num;
        int nNewAllocationCount = UtlMemory_CalcNewAllocationCount(
            m_nAllocationCount, m_nGrowSize & GROW_MASK, nAllocationRequested, sizeof(T));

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
            m_pMemory,
            (m_nGrowSize & EXTERNAL_FLAGS) == 0,
            (int64_t)nNewAllocationCount * sizeof(T),
            (int64_t)m_nAllocationCount * sizeof(T));

        if (m_nGrowSize & EXTERNAL_FLAGS) {
            m_nGrowSize &= GROW_MASK;
        }
        m_nAllocationCount = nNewAllocationCount;
    }
};


template <class T, class I = unsigned short>
class CUtlLinkedList {
public:
    struct ListElem_t {
        T m_Element;
        I m_Previous;
        I m_Next;
    };
    static I InvalidIndex() { return (I)~0; }
    I AllocInternal(bool bReserve = false);

    CUtlMemory<ListElem_t, I> m_Memory;
    I m_Head;
    I m_Tail;
    I m_FirstFree;
    I m_ElementCount;
    I m_NumAlloced;
    typename CUtlMemory<ListElem_t, I>::Iterator_t m_LastAlloc;
    ListElem_t* m_pElements;
    ListElem_t& InternalElement(I i) { return m_Memory[i]; }
};

#define LL_ERROR(line, msg) \
    do { \
        if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_HIGHEST_SEVERITY)) { \
            LoggingSystem_Log(LOG_GENERAL, LS_HIGHEST_SEVERITY, \
                LeafCodeInfo_t("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\utllinkedlist.h", line, __FUNCTION__), msg); \
        } \
        if (Plat_ShouldCollectMiniDumpsForFatalErrors()) { \
            MiniDumpOptions_t opts("error", GetDefaultMiniDumpTypeFlags(), MiniDumpUserStream_t(nullptr, 0)); \
            InvokeMiniDumpHandler(nullptr, opts, true); \
        } \
        Plat_ExitProcess(1); \
    } while (0)

template <class T, class I>
I CUtlLinkedList<T, I>::AllocInternal(bool bReserve) {
    I elem;
    if (m_FirstFree == InvalidIndex()) {
        typename CUtlMemory<ListElem_t, I>::Iterator_t it = m_Memory.IsValidIterator(m_LastAlloc) ? m_Memory.Next(m_LastAlloc) : m_Memory.First();
        if (!m_Memory.IsValidIterator(it)) {
            m_Memory.Grow();
            m_pElements = m_Memory.Base();
            it = m_Memory.IsValidIterator(m_LastAlloc) ? m_Memory.Next(m_LastAlloc) : m_Memory.First();
            if (!m_Memory.IsValidIterator(it)) {
                LL_ERROR(0x2b8, "CUtlLinkedList overflow! (exhausted memory allocator)\n");
            }
        }
        if (it.index == InvalidIndex()) {
            LL_ERROR(0x2c1, "CUtlLinkedList overflow! (exhausted index range)\n");
        }
        elem = it.index;
        m_LastAlloc = it;
        ++m_NumAlloced;
    } else {
        elem = m_FirstFree;
        m_FirstFree = InternalElement(m_FirstFree).m_Next;
    }
    InternalElement(elem).m_Next = elem;
    InternalElement(elem).m_Previous = elem;
    return elem;
}


class CBaseCombatWeapon;
struct P12 { uint32_t v[3]; };
struct P16 { uint64_t v[2]; };
struct P24 { uint64_t v[3]; };
struct P32 { uint64_t v[4]; };
struct P40 { uint64_t v[5]; };
struct P48 { uint64_t v[6]; };
#define LL_INST(T) template unsigned short CUtlLinkedList<T, unsigned short>::AllocInternal(bool);
LL_INST(CBaseCombatWeapon*)
LL_INST(uint8_t)
LL_INST(uint16_t)
LL_INST(uint32_t)
LL_INST(uint64_t)
LL_INST(P12)
LL_INST(P16)
LL_INST(P24)
LL_INST(P32)
LL_INST(P40)
LL_INST(P48)
