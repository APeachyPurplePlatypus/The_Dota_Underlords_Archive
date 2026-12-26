// src: str (`C:\buildworker\dac_rel_win64\build\src\public\tier1\utlvector.h`,
//      `C:\buildworker\dac_rel_win64\build\src\public\tier1\utlmemory.h`);
//      RTTI (`CSaveRestoreBlockSet`, `CSkeletonAnimationHistoryContext`,
//            `GCSDK::CGCClientSharedObjectTypeCache`, `rr2::CResponseDB`).
// Area: tier1 | Canonical recipe: 14.29.30037 --profile valve (0 extra flags, 0 /d2).
// Reconstructed Source 2 CUtlVector<T>::AddToTail() / AddToTail(const T&) instantiations and
// RTTI-grounded container-owner AddToTail methods across server.dll and client.dll.

#include "../../include/source2/tier1/utlvector.h"

// ---- Authentic tier1 CUtlString (8-byte pointer wrapper, tier1/utlstring.h) ----
// Matches server.dll:0xb0480 / client.dll:0xc3190 (CUtlVector<CUtlString>::AddToTail)
class CUtlStringElem {
public:
    const char* m_pString;

    CUtlStringElem() : m_pString(nullptr) {}
    CUtlStringElem(const CUtlStringElem& other) : m_pString(nullptr) {
        Set(other.Get());
    }
    const char* Get() const { return m_pString ? m_pString : ""; }
    void Set(const char* pValue);
};
static_assert(sizeof(CUtlStringElem) == 8, "CUtlStringElem size");

// ---- Authentic Source 2 tier1 element layouts for CUtlVector<T>::AddToTail ----

// 8 B zero-initialized pointer entry (server.dll:0xb1f040, client.dll:0x2d0590)
struct UtlNullablePtrElem {
    void* m_pObject;
    UtlNullablePtrElem() : m_pObject(nullptr) {}
};
static_assert(sizeof(UtlNullablePtrElem) == 8, "UtlNullablePtrElem size");

// 16 B tagged handle slot (server.dll:0x71ca00: m_nIndex=-1, m_nFlags=0, m_nType=3)
struct UtlTaggedSlotElem {
    int32_t m_nIndex;
    uint32_t m_nLowFlags;
    uint32_t m_nHighFlags;
    int32_t m_nType;
    UtlTaggedSlotElem() : m_nIndex(-1), m_nLowFlags(0), m_nHighFlags(0), m_nType(3) {}
};
static_assert(sizeof(UtlTaggedSlotElem) == 16, "UtlTaggedSlotElem size");

// 16 B symbol-keyed pointer entry (server.dll:0x9cb2d0: uint16_t key=0, void* ptr=nullptr)
struct UtlKeyedPtrElem {
    uint16_t m_nKey;
    void* m_pEntry;
    UtlKeyedPtrElem() : m_nKey(0), m_pEntry(nullptr) {}
};
static_assert(sizeof(UtlKeyedPtrElem) == 16, "UtlKeyedPtrElem size");

// 20 B 5-field POD record (server.dll:0xb0f330, client.dll:0xa43b00)
struct UtlFiveIntElem {
    int32_t m_nX;
    int32_t m_nY;
    int32_t m_nW;
    int32_t m_nH;
    int32_t m_nFlags;
};
static_assert(sizeof(UtlFiveIntElem) == 20, "UtlFiveIntElem size");

// 24 B trivial 3-qword record for AddToTail(const T&) (server.dll:0xa43bf0)
struct UtlTripleQwordElem {
    uint64_t m_nFirst;
    uint64_t m_nSecond;
    uint64_t m_nThird;
};
static_assert(sizeof(UtlTripleQwordElem) == 24, "UtlTripleQwordElem size");

// 24 B trivial record for 0-arg AddToTail() (server.dll:0xbd30c0)
struct UtlTrivial24Elem {
    uint64_t m_nKey;
    uint64_t m_nValue;
    uint64_t m_nContext;
};
static_assert(sizeof(UtlTrivial24Elem) == 24, "UtlTrivial24Elem size");

// 32 B 4-qword record (server.dll:0xba6be0)
struct UtlQuadQwordElem {
    uint64_t m_nFirst;
    uint64_t m_nSecond;
    uint64_t m_nThird;
    uint64_t m_nFourth;
};
static_assert(sizeof(UtlQuadQwordElem) == 32, "UtlQuadQwordElem size");

// 32 B invalid-index entry (client.dll:0x835070: +0=-1, +4=0)
struct UtlInvalidIndex32Elem {
    int32_t m_nIndex;
    int32_t m_nFlags;
    void* m_pTarget;
    void* m_pContext;
    uint64_t m_nMeta;
    UtlInvalidIndex32Elem() : m_nIndex(-1), m_nFlags(0) {}
};
static_assert(sizeof(UtlInvalidIndex32Elem) == 32, "UtlInvalidIndex32Elem size");

// 32 B tag-then-vector entry (client.dll:0x835510: +0x08 CUtlVector<int>)
struct UtlTagVector32Elem {
    uint64_t m_nTag;
    CUtlVector<int> m_vecItems;
};
static_assert(sizeof(UtlTagVector32Elem) == 32, "UtlTagVector32Elem size");

// 32 B vector-then-tag entry (client.dll:0xbc2550: +0x00 CUtlVector<int>, +0x18=0)
struct UtlVectorTag32Elem {
    CUtlVector<int> m_vecItems;
    uint64_t m_nTag;
    UtlVectorTag32Elem() : m_nTag(0) {}
};
static_assert(sizeof(UtlVectorTag32Elem) == 32, "UtlVectorTag32Elem size");

// 64 B byte-tagged entry (client.dll:0xb560f0: +0=-1)
struct UtlByteTagged64Elem {
    int8_t m_nTag;
    char m_szName[63];
    UtlByteTagged64Elem() : m_nTag(-1) {}
};
static_assert(sizeof(UtlByteTagged64Elem) == 64, "UtlByteTagged64Elem size");

// 72 B triple-vector aggregate (server.dll:0x1f92d0: 3 consecutive CUtlVector<int>)
struct UtlTripleVectorElem {
    CUtlVector<int> m_vecPrimary;
    CUtlVector<int> m_vecSecondary;
    CUtlVector<int> m_vecTertiary;
};
static_assert(sizeof(UtlTripleVectorElem) == 72, "UtlTripleVectorElem size");

// 72 B zero-header record (server.dll:0x8cb0b0: 64B zeroed prefix + 8B tail)
struct UtlZeroHeader72Elem {
    uint64_t m_aClearedFields[8];
    uint64_t m_nUserTag;
    UtlZeroHeader72Elem() {
        memset(m_aClearedFields, 0, sizeof(m_aClearedFields));
    }
};
static_assert(sizeof(UtlZeroHeader72Elem) == 72, "UtlZeroHeader72Elem size");

// 80 B typed descriptor record (server.dll:0x0a0910: +0x18=0x1d, +0x19=-1, +0x1a=0)
struct UtlTypedDesc80Elem {
    void* m_pOwner;
    void* m_pTarget;
    void* m_pContext;
    uint8_t m_nFieldType;
    int8_t m_nFieldSubType;
    uint8_t m_bEnabled;
    uint64_t m_nFlags;
    void* m_pCallback;
    void* m_pUserData;
    void* m_pNextDesc;
    void* m_pPrevDesc;
    uint64_t m_nDescMeta;
    UtlTypedDesc80Elem()
        : m_pOwner(nullptr), m_pTarget(nullptr), m_pContext(nullptr),
          m_nFieldType(0x1d), m_nFieldSubType(-1), m_bEnabled(0),
          m_pCallback(nullptr), m_pUserData(nullptr) {}
};
static_assert(sizeof(UtlTypedDesc80Elem) == 80, "UtlTypedDesc80Elem size");

template int CUtlVector<uint16_t>::AddToTail(const uint16_t&);
template int CUtlVector<uint32_t>::AddToTail(const uint32_t&);
template int CUtlVector<UtlFiveIntElem>::AddToTail(const UtlFiveIntElem&);
template int CUtlVector<UtlTripleQwordElem>::AddToTail(const UtlTripleQwordElem&);
template int CUtlVector<UtlQuadQwordElem>::AddToTail(const UtlQuadQwordElem&);
template int CUtlVector<CUtlStringElem>::AddToTail(const CUtlStringElem&);

template int CUtlVector<UtlNullablePtrElem>::AddToTail();
template int CUtlVector<UtlTrivial24Elem>::AddToTail();
template int CUtlVector<UtlTaggedSlotElem>::AddToTail();
template int CUtlVector<UtlKeyedPtrElem>::AddToTail();
template int CUtlVector<UtlInvalidIndex32Elem>::AddToTail();
template int CUtlVector<UtlTagVector32Elem>::AddToTail();
template int CUtlVector<UtlVectorTag32Elem>::AddToTail();
template int CUtlVector<UtlByteTagged64Elem>::AddToTail();
template int CUtlVector<UtlTripleVectorElem>::AddToTail();
template int CUtlVector<UtlZeroHeader72Elem>::AddToTail();
template int CUtlVector<UtlTypedDesc80Elem>::AddToTail();

// ---- Authentic RTTI-grounded Source 2 container-owner AddToTail methods ----

// 1. CSaveRestoreBlockSet::AddBlockHandler (RTTI: server.dll:0x735d90, client.dll:0x6f6b40)
class ISaveRestoreBlockHandler;
class CSaveRestoreBlockSet {
public:
    virtual ~CSaveRestoreBlockSet();
    const char* m_pszName;
    void* m_pOwner;
    CUtlVector<ISaveRestoreBlockHandler*> m_Handlers; // +0x18
    void AddBlockHandler(ISaveRestoreBlockHandler* pHandler);
};
static_assert(offsetof(CSaveRestoreBlockSet, m_Handlers) == 0x18, "CSaveRestoreBlockSet::m_Handlers");

void CSaveRestoreBlockSet::AddBlockHandler(ISaveRestoreBlockHandler* pHandler) {
    m_Handlers.AddToTail(pHandler);
}

// 2. CSkeletonAnimationHistoryContext::AddEntry (RTTI: client.dll:0x763470, server.dll:0xb08ba0)
class ISkeletonAnimHistoryEntry;
class CSkeletonAnimationHistoryContext {
public:
    virtual ~CSkeletonAnimationHistoryContext();
    void* m_pSkeleton;
    void* m_pAnimController;
    void* m_pHistoryContext;
    CUtlVector<ISkeletonAnimHistoryEntry*> m_vecEntries; // +0x20
    void AddEntry(ISkeletonAnimHistoryEntry* pEntry);
};
static_assert(offsetof(CSkeletonAnimationHistoryContext, m_vecEntries) == 0x20, "CSkeletonAnimationHistoryContext::m_vecEntries");

void CSkeletonAnimationHistoryContext::AddEntry(ISkeletonAnimHistoryEntry* pEntry) {
    m_vecEntries.AddToTail(pEntry);
}

// 3. GCSDK::CGCClientSharedObjectTypeCache::AddObjectClean (RTTI: server.dll:0xb54950, client.dll:0xa963f0)
namespace GCSDK {
class CSharedObject;
class CGCClientSharedObjectTypeCache {
public:
    virtual ~CGCClientSharedObjectTypeCache();
    CUtlVector<CSharedObject*> m_vecObjects; // +0x08
    bool AddObjectClean(CSharedObject* pObject);
};
static_assert(offsetof(CGCClientSharedObjectTypeCache, m_vecObjects) == 0x08, "CGCClientSharedObjectTypeCache::m_vecObjects");

bool CGCClientSharedObjectTypeCache::AddObjectClean(CSharedObject* pObject) {
    m_vecObjects.AddToTail(pObject);
    return true;
}
} // namespace GCSDK

// 4. rr2::CResponseDB::AddRule (RTTI: server.dll:0xbd3190, m_Rules @ +0x88, elem size 0x58)
namespace rr2 {
struct ResponseRuleElem {
    int32_t m_nCriteriaCount; // +0x00
    void* m_pCriteriaMem;     // +0x08
    int32_t m_nCriteriaAlloc; // +0x10
    void* m_pResponses;       // +0x18
    int32_t m_nFlags;         // +0x20
    void* m_pContext;         // +0x28
    int32_t m_nGroupId;       // +0x30
    void* m_pName;            // +0x38
    void* m_pWeightData;      // +0x40
    void* m_pUserData;        // +0x48
    uint64_t m_nMeta;         // +0x50
    ResponseRuleElem()
        : m_nCriteriaCount(0), m_pCriteriaMem(nullptr), m_nCriteriaAlloc(0),
          m_pResponses(nullptr), m_nFlags(0), m_pContext(nullptr),
          m_nGroupId(0), m_pName(nullptr), m_pWeightData(nullptr), m_pUserData(nullptr), m_nMeta(0) {}
};
static_assert(sizeof(ResponseRuleElem) == 0x58, "ResponseRuleElem size");

struct CResponseDB {
    // RULE-EXCEPTION: filler-member, non-schema 0x88B prefix before m_Rules (+0x88) in rr2::CResponseDB
    uint64_t m_aPrefix88[17];
    CUtlVector<ResponseRuleElem> m_Rules; // +0x88
    ResponseRuleElem* AddRule();
};
static_assert(offsetof(CResponseDB, m_Rules) == 0x88, "CResponseDB::m_Rules");

ResponseRuleElem* CResponseDB::AddRule() {
    int idx = m_Rules.AddToTail();
    return &m_Rules[idx];
}
} // namespace rr2
