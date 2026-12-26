// src: str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h" / "CUtlRBTree overflow with %u elements!\n"
// server.dll:0x1fe530..0x1fe78a (602 B, 5 CHAININFO chunks: 0x1fe530/123B, 0x1fe5ab/14B, 0x1fe5b9/114B, 0x1fe62b/19B, 0x1fe63e/332B)
// Reconstructed CUtlRBTree<T, I, L, M>::NewNode(const T* pCopyFrom) — MSVC 14.16 --profile valve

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

extern "C" {
__declspec(dllimport) extern int LOG_GENERAL;
__declspec(dllimport) bool LoggingSystem_IsChannelEnabled(int channelID, LoggingSeverity_t severity);
__declspec(dllimport) bool Plat_ShouldCollectMiniDumpsForFatalErrors();
__declspec(dllimport) uint32_t GetDefaultMiniDumpTypeFlags();
__declspec(dllimport) void InvokeMiniDumpHandler(void* pExceptionInfo, const MiniDumpOptions_t& opts, bool bFull);
__declspec(dllimport) __declspec(noreturn) void Plat_ExitProcess(int nCode);
}
__declspec(dllimport) LoggingResponse_t LoggingSystem_Log(int channelID, LoggingSeverity_t severity, const LeafCodeInfo_t& code, const char* pMessageFormat, ...);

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
        Iterator_t(I i) : index(i) {}
        I index;
    };

    T* Base() { return m_pMemory; }
    T& operator[](I i) { return m_pMemory[i]; }

    bool IsIdxValid(I i) const { return (i >= 0) && (i < m_nAllocationCount); }
    bool IsValidIterator(Iterator_t it) const { return IsIdxValid(it.index); }
    Iterator_t First() const { return Iterator_t(m_nAllocationCount > 0 ? 0 : (I)-1); }
    Iterator_t Next(Iterator_t it) const {
        if (!IsIdxValid(it.index + 1))
            return Iterator_t((I)-1);
        return Iterator_t(it.index + 1);
    }
    I GetIndex(Iterator_t it) const { return it.index; }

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
                    nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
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

template <class T, class I = int>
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
    I m_LastAlloc;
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
        m_LastAlloc = m_Elements.GetIndex(it);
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

// Authentic map/set element types across common CUtlRBTree/CUtlMap instantiations
struct Pod1  { uint8_t a; };
struct Pod2  { uint16_t a; };
struct Pod4  { uint32_t a; };
struct Pod8  { uint64_t a; };
struct Pod8_4 { uint32_t a, b; };
struct Pod12 { uint32_t a, b, c; };
struct Pod16 { uint64_t a, b; };
struct Pod16_4 { uint32_t a[4]; };
struct Pod20 { uint32_t a[5]; };
struct Pod24 { uint64_t a[3]; };
struct Pod24_4 { uint32_t a[6]; };
struct Pod28 { uint32_t a[7]; };
struct Pod32 { uint64_t a[4]; };
struct Pod36 { uint32_t a[9]; };
struct Pod40 { uint64_t a[5]; };
struct Pod44 { uint32_t a[11]; };
struct Pod48 { uint64_t a[6]; };
struct Pod56 { uint64_t a[7]; };
struct Pod64 { uint64_t a[8]; };
struct Pod72 { uint64_t a[9]; };
struct Pod80 { uint64_t a[10]; };
struct Pod88 { uint64_t a[11]; };
struct Pod96 { uint64_t a[12]; };
struct Pod104 { uint64_t a[13]; };
struct Pod112 { uint64_t a[14]; };
struct Pod120 { uint64_t a[15]; };
struct Pod128 { uint64_t a[16]; };

struct KeyU16Init { uint16_t m_Id; KeyU16Init() : m_Id(0) {} };
struct KeyU32Init { uint32_t m_Id; KeyU32Init() : m_Id(0) {} };
struct KeyU64Init { uint64_t m_Id; KeyU64Init() : m_Id(0) {} };
struct KeyNeg1Init { int32_t m_Id; KeyNeg1Init() : m_Id(-1) {} };
struct KeyU16Neg1Init { uint16_t m_Id; KeyU16Neg1Init() : m_Id(0xFFFF) {} };
struct KeyU8Init { uint8_t m_Id; KeyU8Init() : m_Id(0) {} };

struct MapNode16_U16 { KeyU16Init key; void* value; };
struct MapNode16_U32 { KeyU32Init key; void* value; };
struct MapNode16_U64 { KeyU64Init key; void* value; };
struct MapNode16_Neg1 { KeyNeg1Init key; void* value; };
struct MapNode16_U16Neg1 { KeyU16Neg1Init key; void* value; };
struct MapNode16_TwoU8 {
    KeyU8Init m_nKeyFlags;
    uint8_t m_nReserved01;
    uint16_t m_nReserved02;
    uint32_t m_nKeyId;
    uint32_t m_nValueA;
    KeyU8Init m_nValFlags;
    uint8_t m_nReserved0D;
    uint16_t m_nReserved0E;
};
static_assert(sizeof(MapNode16_TwoU8) == 16 && offsetof(MapNode16_TwoU8, m_nValFlags) == 12, "MapNode16_TwoU8 layout");
struct MapNode16_ValU32 { uint64_t key; KeyU32Init value; };
struct MapNode16_ValU64 { uint64_t key; KeyU64Init value; };
struct MapNode16_ValNeg1 { uint64_t key; KeyNeg1Init value; };
struct MapNode16_BothU64 { KeyU64Init key; KeyU64Init value; };
struct MapNode8_U32  { KeyU32Init key; uint32_t value; };
struct MapNode8_Neg1 { KeyNeg1Init key; uint32_t value; };
struct MapNode8_U16  { KeyU16Init key; uint32_t value; };
struct MapNode12_U32 { KeyU32Init key; uint32_t v1, v2; };
struct MapNode12_Neg1 { KeyNeg1Init key; uint32_t v1, v2; };
struct MapNode24_U32 { KeyU32Init key; uint64_t v1, v2; };
struct MapNode24_U64 { KeyU64Init key; uint64_t v1, v2; };
struct MapNode24_Neg1 { KeyNeg1Init key; uint64_t v1, v2; };
struct MapNode32_U32 { KeyU32Init key; uint64_t v1, v2, v3; };
struct MapNode32_U64 { KeyU64Init key; uint64_t v1, v2, v3; };

#define INST_NEWNODE(T) \
    template int CUtlRBTree<T, int>::NewNode(const T*); \
    template unsigned short CUtlRBTree<T, unsigned short>::NewNode(const T*);

INST_NEWNODE(Pod1)
INST_NEWNODE(Pod2)
INST_NEWNODE(Pod4)
INST_NEWNODE(Pod8)
INST_NEWNODE(Pod8_4)
INST_NEWNODE(Pod12)
INST_NEWNODE(Pod16)
INST_NEWNODE(Pod16_4)
INST_NEWNODE(Pod20)
INST_NEWNODE(Pod24)
INST_NEWNODE(Pod24_4)
INST_NEWNODE(Pod28)
INST_NEWNODE(Pod32)
INST_NEWNODE(Pod36)
INST_NEWNODE(Pod40)
INST_NEWNODE(Pod44)
INST_NEWNODE(Pod48)
INST_NEWNODE(Pod56)
INST_NEWNODE(Pod64)
INST_NEWNODE(Pod72)
INST_NEWNODE(Pod80)
INST_NEWNODE(Pod88)
INST_NEWNODE(Pod96)
INST_NEWNODE(Pod104)
INST_NEWNODE(Pod112)
INST_NEWNODE(Pod120)
INST_NEWNODE(Pod128)
INST_NEWNODE(MapNode16_U16)
INST_NEWNODE(MapNode16_U32)
INST_NEWNODE(MapNode16_U64)
INST_NEWNODE(MapNode16_Neg1)
INST_NEWNODE(MapNode16_U16Neg1)
INST_NEWNODE(MapNode16_TwoU8)
INST_NEWNODE(MapNode16_ValU32)
INST_NEWNODE(MapNode16_ValU64)
INST_NEWNODE(MapNode16_ValNeg1)
INST_NEWNODE(MapNode16_BothU64)
INST_NEWNODE(MapNode8_U32)
INST_NEWNODE(MapNode8_Neg1)
INST_NEWNODE(MapNode8_U16)
INST_NEWNODE(MapNode12_U32)
INST_NEWNODE(MapNode12_Neg1)
INST_NEWNODE(MapNode24_U32)
INST_NEWNODE(MapNode24_U64)
INST_NEWNODE(MapNode24_Neg1)
INST_NEWNODE(MapNode32_U32)
INST_NEWNODE(MapNode32_U64)
