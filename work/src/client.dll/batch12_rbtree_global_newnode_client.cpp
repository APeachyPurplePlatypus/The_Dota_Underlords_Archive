// src: str "C:\buildworker\dac_rel_win64\build\src\public\tier1\utlrbtree.h" (line 0x322, CUtlRBTree overflow)
// Batch 12: Static global CUtlRBTree::NewNode (LTCG constant-propagated `this`) - client.dll
// Targets:
//   client.dll:0x127f40 (642 B, 3ch) EventID_t -> EventDiffCache_t*
//   client.dll:0x1281d0 (642 B, 3ch) EventID_t -> AutoClaimState_t::EventCache_t*
//   client.dll:0x128920 (642 B, 3ch) EventID_t -> CDAC_SeasonController*
//   client.dll:0x2ecec0 (657 B, 3ch) CUtlStringToken -> SecondarySceneWorld_t
//   client.dll:0x5d6230 (614 B, 3ch) const char* -> C_GlobalLight*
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

template <class T> inline void Construct(T* pMem) { ::new (pMem) T; }
template <class T> inline void CopyConstruct(T* pMem, const T& src) { ::new (pMem) T(src); }

template <class T, class I = int>
class CUtlMemory {
public:
    enum {
        EXTERNAL_BUFFER_MARKER = 0x40000000,
        EXTERNAL_CONST_BUFFER_MARKER = 0x80000000,
        GROW_MASK = 0x3FFFFFFF,
        EXTERNAL_FLAGS = 0xC0000000
    };
    struct Iterator_t {
        Iterator_t(I i) : index(i) {}
        I index;
    };
    T* m_pMemory;
    int m_nAllocationCount;
    int m_nGrowSize;

    CUtlMemory(int nGrowSize = 0, int nInitSize = 0) : m_pMemory(nullptr), m_nAllocationCount(nInitSize), m_nGrowSize(nGrowSize) {}
    T* Base() { return m_pMemory; }
    T& operator[](I i) { return m_pMemory[i]; }
    bool IsIdxValid(I i) const { return (i >= 0) && (i < m_nAllocationCount); }
    bool IsValidIterator(Iterator_t it) const { return IsIdxValid(it.index); }
    static Iterator_t InvalidIterator() { return Iterator_t((I)-1); }
    Iterator_t First() const { return Iterator_t(m_nAllocationCount > 0 ? 0 : (I)-1); }
    Iterator_t Next(Iterator_t it) const { return Iterator_t(IsIdxValid(it.index + 1) ? (it.index + 1) : (I)-1); }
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
                if ((int)(I)nAllocationRequested != nAllocationRequested)
                    return;
                while ((int)(I)nNewAllocationCount < nAllocationRequested)
                    nNewAllocationCount = (nNewAllocationCount + nAllocationRequested) / 2;
            }
        }
        m_pMemory = (T*)UtlMemory_Realloc(
            m_pMemory,
            (m_nGrowSize & EXTERNAL_FLAGS) == 0,
            (int64_t)nNewAllocationCount * sizeof(T),
            (int64_t)m_nAllocationCount * sizeof(T));
        if (m_nGrowSize & EXTERNAL_FLAGS)
            m_nGrowSize &= GROW_MASK;
        m_nAllocationCount = nNewAllocationCount;
    }
};

template <class I>
struct UtlRBTreeLinks_t {
    I m_Left, m_Right, m_Parent, m_Tag;
};

template <class T, class I>
struct UtlRBTreeNode_t : public UtlRBTreeLinks_t<I> {
    T m_Data;
};

template <class T, class I = unsigned short, typename L = bool (*)(const T&, const T&), class M = CUtlMemory<UtlRBTreeNode_t<T, I>, I> >
class CUtlRBTree {
public:
    typedef UtlRBTreeNode_t<T, I> Node_t;
    CUtlRBTree(int growSize, int initSize, const L& lessfunc)
        : m_LessFunc(lessfunc), m_Elements(growSize, initSize), m_Root(InvalidIndex()), m_NumElements(0),
          m_FirstFree(InvalidIndex()), m_LastAlloc(m_Elements.InvalidIterator()), m_pElements(nullptr) {}
    static I InvalidIndex() { return (I)~0; }
    unsigned int Count() const { return m_NumElements; }
    T& Element(I i) { return m_Elements[i].m_Data; }
    I NewNode(const T* pCopyFrom);

    L m_LessFunc;
    M m_Elements;
    I m_Root;
    I m_NumElements;
    I m_FirstFree;
    typename M::Iterator_t m_LastAlloc;
    Node_t* m_pElements;
};

template <class T, class I, typename L, class M>
I CUtlRBTree<T, I, L, M>::NewNode(const T* pCopyFrom) {
    I elem;
    if (m_FirstFree == InvalidIndex()) {
        typename M::Iterator_t it = m_Elements.IsValidIterator(m_LastAlloc) ? m_Elements.Next(m_LastAlloc) : m_Elements.First();
        if (!m_Elements.IsValidIterator(it)) {
            m_Elements.Grow();
            it = m_Elements.IsValidIterator(m_LastAlloc) ? m_Elements.Next(m_LastAlloc) : m_Elements.First();
            if (!m_Elements.IsValidIterator(it)) {
                if (LoggingSystem_IsChannelEnabled(LOG_GENERAL, LS_HIGHEST_SEVERITY)) {
                    LoggingSystem_Log(
                        LOG_GENERAL,
                        LS_HIGHEST_SEVERITY,
                        LeafCodeInfo_t("C:\\buildworker\\dac_rel_win64\\build\\src\\public\\tier1\\utlrbtree.h", 0x322, __FUNCTION__),
                        "CUtlRBTree overflow with %u elements!\n",
                        (unsigned int)Count());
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
    if (pCopyFrom) CopyConstruct(&Element(elem), *pCopyFrom);
    else Construct(&Element(elem));
    m_pElements = m_Elements.Base();
    return elem;
}

template <typename K, typename T, typename I = unsigned short, typename LessFunc_t = bool (*)(const K&, const K&)>
class CUtlMap {
public:
    struct Node_t { K key; T elem; };
    class CKeyLess {
    public:
        CKeyLess(const LessFunc_t& lessFunc) : m_LessFunc(lessFunc) {}
        bool operator()(const Node_t& left, const Node_t& right) const { return m_LessFunc(left.key, right.key); }
        LessFunc_t m_LessFunc;
    };
};

template <typename T>
class CDefLess {
public:
    CDefLess() {}
    bool operator()(const T& lhs, const T& rhs) const { return lhs < rhs; }
};

class EventID_t {
public:
    uint16_t m_Value;
    EventID_t() : m_Value(0) {}
    bool operator<(const EventID_t& o) const { return m_Value < o.m_Value; }
};

struct EventDiffCache_t;
struct AutoClaimState_t { struct EventCache_t {}; };
class CDAC_SeasonController;

typedef CUtlMap<EventID_t, EventDiffCache_t*, int, CDefLess<EventID_t> > EventDiffMap_t;
typedef CUtlMap<EventID_t, AutoClaimState_t::EventCache_t*, int, CDefLess<EventID_t> > AutoClaimMap_t;
typedef CUtlMap<EventID_t, CDAC_SeasonController*, int, CDefLess<EventID_t> > SeasonCtrlMap_t;

class CUtlStringToken {
public:
    uint32_t m_nHashCode;
    CUtlStringToken() : m_nHashCode(0) {}
    bool operator<(const CUtlStringToken& o) const { return m_nHashCode < o.m_nHashCode; }
};

struct SecondarySceneWorld_t {
    uint64_t m_u00;
    uint64_t m_u08;
};
// server.dll:0x417f90 and client.dll:0x2ecec0 match only with the invented function below, until the header round for
// CUtlStringToken and CUtlMap::Node_t has shown otherwise (work/notes/PARKED.md).
typedef CUtlMap<CUtlStringToken, SecondarySceneWorld_t, int, CDefLess<CUtlStringToken> > SecondaryWorldMap_t;

class C_GlobalLight;
typedef CUtlMap<const char*, C_GlobalLight*, int> GlobalLightMap_t;

static CUtlRBTree<EventDiffMap_t::Node_t, int, EventDiffMap_t::CKeyLess> g_EventDiffMap(0, 0, EventDiffMap_t::CKeyLess(CDefLess<EventID_t>()));
static CUtlRBTree<AutoClaimMap_t::Node_t, int, AutoClaimMap_t::CKeyLess> g_AutoClaimMap(0, 0, AutoClaimMap_t::CKeyLess(CDefLess<EventID_t>()));
static CUtlRBTree<SeasonCtrlMap_t::Node_t, int, SeasonCtrlMap_t::CKeyLess> g_SeasonCtrlMap(0, 0, SeasonCtrlMap_t::CKeyLess(CDefLess<EventID_t>()));
static CUtlRBTree<SecondaryWorldMap_t::Node_t, int, SecondaryWorldMap_t::CKeyLess> g_SecondaryWorldMap(0, 0, SecondaryWorldMap_t::CKeyLess(CDefLess<CUtlStringToken>()));
static CUtlRBTree<GlobalLightMap_t::Node_t, int, GlobalLightMap_t::CKeyLess> g_GlobalLightMap(0, 0, GlobalLightMap_t::CKeyLess(nullptr));

extern "C" {
__declspec(dllexport) int NewNode_EventDiff(const EventDiffMap_t::Node_t* p) { return g_EventDiffMap.NewNode(p); }
__declspec(dllexport) int NewNode_AutoClaim(const AutoClaimMap_t::Node_t* p) { return g_AutoClaimMap.NewNode(p); }
__declspec(dllexport) int NewNode_SeasonCtrl(const SeasonCtrlMap_t::Node_t* p) { return g_SeasonCtrlMap.NewNode(p); }
__declspec(dllexport) int NewNode_SecondaryWorld(const SecondaryWorldMap_t::Node_t* p) { return g_SecondaryWorldMap.NewNode(p); }
__declspec(dllexport) int NewNode_GlobalLight(const GlobalLightMap_t::Node_t* p) { return g_GlobalLightMap.NewNode(p); }
}
