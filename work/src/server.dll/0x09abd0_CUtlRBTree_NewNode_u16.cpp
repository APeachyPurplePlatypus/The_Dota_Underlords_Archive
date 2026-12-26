// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h`,
//            `CUtlRBTree<T, unsigned short>::NewNode`, server.dll @ 0x09abd0..0x09ae38,
//            616 B coalesced across 3 CHAININFO .pdata entries: 0x09abd0 [114 B], 0x09ac42 [178 B], 0x09acf4 [324 B])
// MATCHED on --toolset 14.29.30037 (no extra flags), w48: CUtlMemory::Iterator_t m_LastAlloc, IsIdxValid(I) with int64 compare.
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
class CUtlRBTree {
public:
    typedef bool (*LessFunc_t)(const T&, const T&);

    struct Node_t {
        I m_Left;
        I m_Right;
        I m_Parent;
        I m_Tag;
        T m_Data;
    };

    static I InvalidIndex() { return (I)~0; }
    unsigned int Count() const;

    I NewNode(const T* pCopyFrom);

    LessFunc_t m_LessFunc;
    CUtlMemory<Node_t, I> m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    typename CUtlMemory<Node_t, I>::Iterator_t m_LastAlloc;
    Node_t* m_pElements;
};

template <class T, class I>
I CUtlRBTree<T, I>::NewNode(const T* pCopyFrom) {
    I elem;
    if (m_FirstFree == InvalidIndex()) {
        typename CUtlMemory<Node_t, I>::Iterator_t it = m_Elements.IsValidIterator(m_LastAlloc) ? m_Elements.Next(m_LastAlloc) : m_Elements.First();
        if (!m_Elements.IsValidIterator(it)) {
            m_Elements.Grow();
            it = m_Elements.IsValidIterator(m_LastAlloc) ? m_Elements.Next(m_LastAlloc) : m_Elements.First();
            if (!m_Elements.IsValidIterator(it)) {
                if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_HIGHEST_SEVERITY)) {
                    unsigned int nCount = Count();
                    LoggingSystem_Log(
                        LOG_GENERAL,
                        LS_HIGHEST_SEVERITY,
                        LeafCodeInfo_t("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\utlrbtree.h", 0x322, __FUNCTION__),
                        "CUtlRBTree overflow with %u elements!\n",
                        nCount);
                }
                if (Plat_ShouldCollectMiniDumpsForFatalErrors()) {
                    MiniDumpOptions_t opts("error", GetDefaultMiniDumpTypeFlags(), MiniDumpUserStream_t(nullptr, 0));
                    InvokeMiniDumpHandler(nullptr, opts, true);
                }
                Plat_ExitProcess(1);
            }
        }
        m_LastAlloc = it;
        elem = m_Elements.GetIndex(it);
    } else {
        elem = m_FirstFree;
        m_FirstFree = m_Elements[m_FirstFree].m_Right;
    }

    if (pCopyFrom) {
        new (&m_Elements[elem].m_Data) T(*pCopyFrom);
    } else {
        new (&m_Elements[elem].m_Data) T;
    }
    m_pElements = m_Elements.Base();
    return elem;
}

template <class K, class V>
struct CUtlMapNode {
    K key;
    V elem;
};

struct Value12 { uint32_t m_a, m_b, m_c; };
struct Value16 { uint64_t m_lo, m_hi; };
struct Value20 { uint32_t m_v[5]; };
struct Value24 { uint64_t m_v[3]; };
struct Value28 { uint32_t m_v[7]; };
struct Value32 { uint64_t m_v[4]; };
struct Value36 { uint32_t m_v[9]; };
struct Value40 { uint64_t m_v[5]; };
struct Value48 { uint64_t m_v[6]; };
struct Value56 { uint64_t m_v[7]; };
struct Value64 { uint64_t m_v[8]; };
struct Value72 { uint64_t m_v[9]; };
struct Value80 { uint64_t m_v[10]; };
struct Value96 { uint64_t m_v[12]; };
struct Value112 { uint64_t m_v[14]; };
struct Value128 { uint64_t m_v[16]; };

struct KeyZeroU32 { uint32_t m_Id; KeyZeroU32() : m_Id(0) {} };
struct KeyZeroU64 { uint64_t m_Id; KeyZeroU64() : m_Id(0) {} };
struct KeyInvalidI32 { int32_t m_Id; KeyInvalidI32() : m_Id(-1) {} };
struct KeyInvalidU16 { uint16_t m_Id; KeyInvalidU16() : m_Id(0xFFFF) {} };

#define INST_U16_NEWNODE(T) \
    template unsigned short CUtlRBTree<T, unsigned short>::NewNode(const T*);
#define INST_U16_MAP(K, V) \
    template unsigned short CUtlRBTree<CUtlMapNode<K, V>, unsigned short>::NewNode(const CUtlMapNode<K, V>*);

INST_U16_NEWNODE(uint8_t)
INST_U16_NEWNODE(uint16_t)
INST_U16_NEWNODE(uint32_t)
INST_U16_NEWNODE(uint64_t)
INST_U16_NEWNODE(Value12)
INST_U16_NEWNODE(Value16)
INST_U16_NEWNODE(Value20)
INST_U16_NEWNODE(Value24)
INST_U16_NEWNODE(Value28)
INST_U16_NEWNODE(Value32)
INST_U16_NEWNODE(Value36)
INST_U16_NEWNODE(Value40)
INST_U16_NEWNODE(Value48)
INST_U16_NEWNODE(Value56)
INST_U16_NEWNODE(Value64)
INST_U16_NEWNODE(Value72)
INST_U16_NEWNODE(Value80)
INST_U16_NEWNODE(Value96)
INST_U16_NEWNODE(Value112)
INST_U16_NEWNODE(Value128)
INST_U16_MAP(int32_t, void*)
INST_U16_MAP(int32_t, int32_t)
INST_U16_MAP(uint64_t, uint32_t)
INST_U16_MAP(uint64_t, uint64_t)
INST_U16_MAP(KeyZeroU32, void*)
INST_U16_MAP(KeyZeroU64, void*)
INST_U16_MAP(KeyInvalidI32, void*)
INST_U16_MAP(KeyInvalidU16, void*)
INST_U16_MAP(KeyZeroU32, uint32_t)
INST_U16_MAP(KeyInvalidI32, uint32_t)
INST_U16_MAP(uint64_t, KeyZeroU32)
INST_U16_MAP(uint64_t, KeyZeroU64)
INST_U16_MAP(uint64_t, KeyInvalidI32)
INST_U16_MAP(KeyZeroU64, KeyZeroU64)
