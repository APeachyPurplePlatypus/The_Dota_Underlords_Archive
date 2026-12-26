// src: RTTI (.?AVCPickledRadixTrie@@, .?AV?$CRadixTrieBase@UCPickledRadixTrieNode@@VCPickledRadixTrieNodeRef@@@@,
//            .?AVC_EconItemView@@, .?AVIEconItemInterface@@,
//            .?AV?$CAsyncDataCache@UEventDataCacheKey_t@@VCMsgGCToClientEventInfo@@@@,
//            .?AV?$CAsyncDataCache@HVCMsgPuzzleLeaderboardHistogramList@@@@,
//            .?AVC_BaseViewModel@@, .?AVC_BaseAnimatingOverlay@@, .?AVC_PropVRTrackedObject@@)
//      in client.dll (build 552)
// Wave 3: clean single-chunk client.dll destructors & scalar deleting destructors.

#include <stddef.h>
#include <stdint.h>
#include <intrin.h>

#include "source2/tier1/utlvector.h"

void operator delete(void* pMem, size_t nSize) noexcept;

// --- client.dll:0xbc08d0 (264 B) ---
// src: RTTI (.?AV?$CRadixTrieBase@UCPickledRadixTrieNode@@VCPickledRadixTrieNodeRef@@@@, .?AVCPickledRadixTrie@@)
struct CPickledRadixTrieNode {};
class CPickledRadixTrieNodeRef {};

template <class TNode, class TRef>
class CRadixTrieBase {
public:
    virtual ~CRadixTrieBase() {}
};

class CPickledRadixTrie : public CRadixTrieBase<CPickledRadixTrieNode, CPickledRadixTrieNodeRef> {
public:
    uint64_t m_nNode08;       // +0x08
    uint64_t m_nNode10;       // +0x10
    CUtlVector<void*> m_vecA; // +0x18..+0x2f
    CUtlVector<void*> m_vecB; // +0x30..+0x47

    virtual ~CPickledRadixTrie(); // src: client.dll:0xbc08d0
};
static_assert(offsetof(CPickledRadixTrie, m_vecA) == 0x18, "m_vecA offset");
static_assert(offsetof(CPickledRadixTrie, m_vecB) == 0x30, "m_vecB offset");

CPickledRadixTrie::~CPickledRadixTrie() {
    uint64_t* pA = reinterpret_cast<uint64_t*>(m_nNode08);
    if (pA) {
        delete pA;
        m_nNode08 = 0;
    }
    uint8_t* pB = reinterpret_cast<uint8_t*>(m_nNode10);
    if (pB) {
        delete pB;
        m_nNode10 = 0;
    }
}

// --- client.dll:0x9311b0 (284 B) ---
// src: RTTI (.?AVIEconItemInterface@@, .?AVC_EconItemView@@)
class IEconItemInterface {
public:
    virtual ~IEconItemInterface() {}
};

class IVirtualDeleteObj {
public:
    virtual ~IVirtualDeleteObj() {}
};

struct EconAttrTreeNodeR19c {
    int32_t m_nLeft;
    int32_t m_nRight;
    int32_t m_nParent;
    int32_t m_nTag;
    uint64_t m_nWord0;
    uint64_t m_nWord1;
};
static_assert(sizeof(EconAttrTreeNodeR19c) == 0x20, "EconAttrTreeNodeR19c size");

struct EconAttrRBTreeR19c {
    void* m_pLessFunc;                                       // +0x00
    CUtlMemory<EconAttrTreeNodeR19c, int32_t> m_Elements;    // +0x08..+0x17
    int32_t m_nRoot;                                         // +0x18
    int32_t m_nNumElements;                                  // +0x1c
    int32_t m_nFirstFree;                                    // +0x20
    int32_t m_nLastAlloc;                                    // +0x24

    void DestroyTree(); // src: client.dll:0x8e5aa0
    void RemoveAll();   // src: client.dll:0x2d2850

    ~EconAttrRBTreeR19c() {
        DestroyTree();
        RemoveAll();
    }
};

struct EconPair16R19c {
    uint64_t m_nA;
    uint64_t m_nB;
};

struct EconPairOwnerR19c {
    EconPair16R19c* m_pPair;
    ~EconPairOwnerR19c() {
        delete m_pPair;
    }
};

class C_EconItemView : public IEconItemInterface {
public:
    uint8_t m_State08[0x20];         // +0x08..+0x27 // RULE-EXCEPTION: filler-member, opaque C_EconItemView state
    IVirtualDeleteObj* m_pObj28;     // +0x28
    uint8_t m_State30[0x18];         // +0x30..+0x47 // RULE-EXCEPTION: filler-member, opaque C_EconItemView state
    IVirtualDeleteObj* m_pObj48;     // +0x48
    void* m_pAlloc50;                // +0x50
    uint64_t m_nReserved58;          // +0x58
    CUtlVector<void*> m_vecEntries;  // +0x60..+0x77
    uint64_t m_nReserved78;          // +0x78
    EconPairOwnerR19c m_Pair80;      // +0x80
    uint8_t m_State88[0x28];         // +0x88..+0xaf // RULE-EXCEPTION: filler-member, opaque C_EconItemView state
    EconAttrRBTreeR19c m_AttrTree;   // +0xb0

    virtual ~C_EconItemView(); // src: client.dll:0x9311b0
};
static_assert(offsetof(C_EconItemView, m_pObj28) == 0x28, "m_pObj28 offset");
static_assert(offsetof(C_EconItemView, m_pObj48) == 0x48, "m_pObj48 offset");
static_assert(offsetof(C_EconItemView, m_pAlloc50) == 0x50, "m_pAlloc50 offset");
static_assert(offsetof(C_EconItemView, m_vecEntries) == 0x60, "m_vecEntries offset");
static_assert(offsetof(C_EconItemView, m_Pair80) == 0x80, "m_Pair80 offset");
static_assert(offsetof(C_EconItemView, m_AttrTree) == 0xb0, "m_AttrTree offset");

C_EconItemView::~C_EconItemView() {
    delete m_pObj48;
    g_pMemAlloc->Free(m_pAlloc50);
    if (m_pObj28) {
        delete m_pObj28;
        m_pObj28 = nullptr;
    }
}

// --- client.dll:0x11f2b0 & 0x1fe330 (261 B x2 = 522 B) ---
// src: RTTI (.?AV?$CAsyncDataCache@UEventDataCacheKey_t@@VCMsgGCToClientEventInfo@@@@,
//            .?AV?$CAsyncDataCache@HVCMsgPuzzleLeaderboardHistogramList@@@@)
struct EventDataCacheKey_t {};
class CMsgGCToClientEventInfo {};
class CMsgPuzzleLeaderboardHistogramList {};

struct AsyncRefCountBaseR19c {
    virtual void _Destroy() = 0;
    virtual void _Delete_this() = 0;
    // volatile: MSVC std::_Ref_count_base atomic reference count accessed via _InterlockedExchangeAdd
    volatile long m_Uses;  // +0x08
    // volatile: MSVC std::_Ref_count_base atomic weak count accessed via _InterlockedExchangeAdd
    volatile long m_Weaks; // +0x0c
};

struct AsyncSharedFlagR19c {
    bool* m_pFlag;                // +0x00
    AsyncRefCountBaseR19c* m_pRep; // +0x08

    ~AsyncSharedFlagR19c() {
        AsyncRefCountBaseR19c* pRep = m_pRep;
        if (pRep) {
            if (_InterlockedExchangeAdd(&pRep->m_Uses, -1) == 1) {
                pRep->_Destroy();
                if (_InterlockedExchangeAdd(&pRep->m_Weaks, -1) == 1) {
                    pRep->_Delete_this();
                }
            }
        }
    }
};

struct AsyncCacheEntryBaseR19c {
    IVirtualDeleteObj* m_pValue;
};

struct AsyncCacheTreeNodeR19c {
    int32_t m_nLeft;
    int32_t m_nRight;
    int32_t m_nParent;
    int32_t m_nTag;
    uint64_t m_nKey;
    AsyncCacheEntryBaseR19c* m_pEntry;
};
static_assert(sizeof(AsyncCacheTreeNodeR19c) == 0x20, "AsyncCacheTreeNodeR19c size");

struct AsyncCacheMapR19c {
    void* m_pLessFunc;                                       // +0x00
    CUtlMemory<AsyncCacheTreeNodeR19c, int32_t> m_Elements;  // +0x08..+0x17
    int32_t m_nRoot;                                         // +0x18
    int32_t m_nNumElements;                                  // +0x1c
    int32_t m_nFirstFree;                                    // +0x20
    int32_t m_nLastAlloc;                                    // +0x24

    void DestroyAll(); // src: client.dll:0x123d80
    void RemoveAll();  // src: client.dll:0x126d30

    ~AsyncCacheMapR19c() {
        RemoveAll();
    }
};

template <class TKey, class TVal>
class CAsyncDataCache {
public:
    AsyncCacheMapR19c m_Map;      // +0x08..+0x2f
    uint64_t m_nReserved30;       // +0x30
    AsyncSharedFlagR19c m_Alive;  // +0x38..+0x47

    virtual ~CAsyncDataCache(); // src: client.dll:0x11f2b0 / 0x1fe330
};
typedef CAsyncDataCache<EventDataCacheKey_t, CMsgGCToClientEventInfo> EventDataCacheR19c;
static_assert(offsetof(EventDataCacheR19c, m_Map) == 0x08, "m_Map offset");
static_assert(offsetof(EventDataCacheR19c, m_Alive) == 0x38, "m_Alive offset");

template <class TKey, class TVal>
CAsyncDataCache<TKey, TVal>::~CAsyncDataCache() {
    *m_Alive.m_pFlag = false;
    for (int32_t i = 0; i < m_Map.m_Elements.m_nAllocationCount; ++i) {
        if (i >= 0 && i <= m_Map.m_nLastAlloc) {
            AsyncCacheTreeNodeR19c* pBase = m_Map.m_Elements.m_pMemory;
            if (pBase[i].m_nLeft != i) {
                delete pBase[i].m_pEntry->m_pValue;
                m_Map.m_Elements.m_pMemory[i].m_pEntry->m_pValue = nullptr;
            }
        }
    }
    m_Map.DestroyAll();
}

template class CAsyncDataCache<EventDataCacheKey_t, CMsgGCToClientEventInfo>;
template class CAsyncDataCache<int, CMsgPuzzleLeaderboardHistogramList>;

// --- client.dll:0x7b6eb0 (260 B) & 0x88c000 (221 B) ---
// src: RTTI (.?AVC_BaseAnimatingOverlay@@, .?AVC_BaseViewModel@@, .?AVC_PropVRTrackedObject@@)
class IEntitySub38 {
public:
    virtual ~IEntitySub38() {}
};

class IEntitySub40 {
public:
    virtual ~IEntitySub40() {}
};

class C_BaseAnimatingOverlayPrimary {
public:
    virtual ~C_BaseAnimatingOverlayPrimary(); // src: client.dll:0x081f60
    uint8_t m_State08[0x30]; // +0x08..+0x37 // RULE-EXCEPTION: filler-member, opaque base prefix before +0x38
};

class C_BaseAnimatingOverlay : public C_BaseAnimatingOverlayPrimary, public IEntitySub38, public IEntitySub40 {
public:
    uint8_t m_State48[0x850]; // +0x48..+0x897 // RULE-EXCEPTION: filler-member, opaque C_BaseAnimatingOverlay body
};
static_assert(sizeof(C_BaseAnimatingOverlay) == 0x898, "C_BaseAnimatingOverlay size");

class IViewModelSub898 {
public:
    virtual ~IViewModelSub898() {}
};

class C_BaseViewModel : public C_BaseAnimatingOverlay, public IViewModelSub898 {
public:
    uint8_t m_State8A0[0x70];         // +0x8a0..+0x90f // RULE-EXCEPTION: filler-member, opaque C_BaseViewModel state
    CUtlVector<void*> m_vecEntries;   // +0x910..+0x927

    virtual ~C_BaseViewModel(); // scalar deleting dtor @ client.dll:0x7b6eb0
};
static_assert(offsetof(C_BaseViewModel, m_vecEntries) == 0x910, "m_vecEntries offset");
static_assert(sizeof(C_BaseViewModel) == 0x928, "C_BaseViewModel size");

C_BaseViewModel::~C_BaseViewModel() {}

void ForceEmitWave3R19c(
    CPickledRadixTrie* pTrie,
    C_EconItemView* pItem,
    CAsyncDataCache<EventDataCacheKey_t, CMsgGCToClientEventInfo>* pC1,
    CAsyncDataCache<int, CMsgPuzzleLeaderboardHistogramList>* pC2,
    C_BaseViewModel* pVM) {
    pTrie->~CPickledRadixTrie();
    pItem->~C_EconItemView();
    pC1->~CAsyncDataCache();
    pC2->~CAsyncDataCache();
    delete pVM;
}
