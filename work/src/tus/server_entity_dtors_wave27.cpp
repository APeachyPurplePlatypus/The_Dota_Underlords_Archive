// src: server.dll FixedGrowable Destructors Wave 27 (4 canonical 14.29.30148 funcs = 2,860 B):
//      0x316ab0 CDAC_Ability_Compound::~CDAC_Ability_Compound (1,582 B)
//      0xb99c70 CServerFixedVecOwnerB99c70::~CServerFixedVecOwnerB99c70 (492 B)
//      0x8f7070 CServerFixedVecOwner8F7070::~CServerFixedVecOwner8F7070 (417 B)
//      0xa1d720 CA1D720Object::`scalar deleting destructor' (369 B, /GL LTCG)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <functional>
#include <new>
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

// ============================================================================
// Exact Source 2 CUtlMemoryFixedGrowable bitfield representation:
// Setting m_bConstBuffer = 1 then m_bExternalBuffer = 0 lowers in MSVC 14.29
// to exact `mov eax,[mem]; and eax,0x3fffffff; bts eax,0x1f; mov [mem],eax`.
// ============================================================================
template <typename T>
class CUtlMemoryBitfield {
public:
    ~CUtlMemoryBitfield() {
        Purge();
    }

    void Purge() {
        if ((m_nRawGrowSize & 0xC0000000) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
    }

    T* m_pMemory;
    int32_t m_nAllocationCount;
    union {
        int32_t m_nRawGrowSize;
        struct {
            uint32_t m_nGrowSize : 30;
            uint32_t m_bExternalBuffer : 1;
            uint32_t m_bConstBuffer : 1;
        };
    };
};

template <typename T, size_t MAX_SIZE>
class CUtlMemoryFixedGrowableBF : public CUtlMemoryBitfield<T> {
public:
    void Purge() {
        T* pFixed = reinterpret_cast<T*>(m_aFixedMemory);
        if (this->m_nAllocationCount >= 0 && this->m_pMemory != pFixed) {
            if (this->m_pMemory && (this->m_nRawGrowSize & 0xC0000000) == 0) {
                g_pMemAlloc->Free(this->m_pMemory);
            }
            this->m_pMemory = pFixed;
            this->m_nAllocationCount = static_cast<int32_t>(MAX_SIZE);
            this->m_bConstBuffer = 1;
            this->m_bExternalBuffer = 0;
        }
    }

    alignas(T) uint8_t m_aFixedMemory[MAX_SIZE * sizeof(T)];
};

template <typename T, size_t MAX_SIZE>
class CUtlVectorFixedGrowableBF {
public:
    ~CUtlVectorFixedGrowableBF() {
        m_Size = 0;
        m_Memory.Purge();
    }

    int32_t m_Size;
    CUtlMemoryFixedGrowableBF<T, MAX_SIZE> m_Memory;
};

// ============================================================================
// 1. server.dll:0x316ab0 (1,582 B) — CDAC_Ability_Compound::~CDAC_Ability_Compound()
// ============================================================================
class CBaseEntity {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; }
    virtual ~CBaseEntity(); // src: server.dll:0x7d01c0

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

class CAbilityMemberA {
public:
    ~CAbilityMemberA(); // src: server.dll:0x1f3230
    uint64_t m_aMemberAFields[5];
};
static_assert(sizeof(CAbilityMemberA) == 0x28, "CAbilityMemberA size");

class CAbilityMemberB {
public:
    ~CAbilityMemberB(); // src: server.dll:0x1f5220
    uint64_t m_aMemberBFields[7];
};
static_assert(sizeof(CAbilityMemberB) == 0x38, "CAbilityMemberB size");

struct CAbilityLinkList;
struct CAbilityLinkNode {
    CAbilityLinkNode* m_pNext;
    CAbilityLinkNode* m_pPrev;
    CAbilityLinkList* m_pOwner;
    uint64_t m_ullReserved;
    ~CAbilityLinkNode();
};
struct CAbilityLinkList {
    uint64_t m_ullListHeader;
    CAbilityLinkNode* m_pHead;
};
inline CAbilityLinkNode::~CAbilityLinkNode()
{
    if (m_pOwner) {
        if (m_pPrev) {
            m_pPrev->m_pNext = m_pNext;
            if (m_pNext) {
                m_pNext->m_pPrev = m_pPrev;
            }
        } else if (m_pOwner->m_pHead == this) {
            CAbilityLinkNode* pNext = m_pNext;
            m_pOwner->m_pHead = pNext;
            if (pNext) {
                pNext->m_pPrev = nullptr;
            }
        }
        m_pPrev = nullptr;
        m_pNext = nullptr;
        m_pOwner = nullptr;
    }
}
static_assert(sizeof(CAbilityLinkNode) == 0x20, "CAbilityLinkNode size");

class CDAC_Ability : public CBaseEntity {
public:
    uint64_t m_aAbilityPrefix[(0x490 - 0x440) / 8];
    CAbilityMemberA m_MemberA1;
    CAbilityMemberA m_MemberA2;
    CAbilityMemberB m_MemberB;
    CAbilityLinkNode m_LinkNode;

    virtual ~CDAC_Ability() {}
};
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability size");

class CDAC_Ability_Compound : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecField0;
    CUtlVector<int32_t> m_vecField1;
    CUtlVector<int32_t> m_vecField2;
    CUtlVector<int32_t> m_vecField3;
    CUtlVector<int32_t> m_vecField4;
    CUtlVector<int32_t> m_vecField5;
    CUtlVector<int32_t> m_vecField6;
    CUtlVector<int32_t> m_vecField7;
    CUtlVector<int32_t> m_vecField8;
    CUtlVector<int32_t> m_vecField9;
    CUtlVector<int32_t> m_vecField10;
    uint64_t m_aCompoundGap[4];
    CUtlVectorFixedGrowableBF<int32_t, 10> m_vecFixed;

    virtual ~CDAC_Ability_Compound() = default;
};
static_assert(offsetof(CDAC_Ability_Compound, m_vecFixed) == 0x660, "m_vecFixed");

// ============================================================================
// 2. server.dll:0xb99c70 (492 B) — CServerFixedVecOwnerB99c70
// ============================================================================
class CSubOwnerB99c70 {
public:
    static void OnCleanupCallback();        // src: server.dll:0xb9b740
    void UnregisterCallback(void (*pfn)()); // src: server.dll:0xbedc20
    void DestroyInternal();                 // src: server.dll:0xbed120
    ~CSubOwnerB99c70() {
        UnregisterCallback(&CSubOwnerB99c70::OnCleanupCallback);
        DestroyInternal();
    }

    uint64_t m_aSubFields[(0x58 - 0x20) / 8];
};
static_assert(sizeof(CSubOwnerB99c70) == 0x38, "CSubOwnerB99c70 size");

class CServerFixedVecOwnerB99c70 {
public:
    void* m_pOwnerContext;                                   // +0x00
    uint64_t m_nStateFlags;                                  // +0x08
    void* m_pCallbackContext;                                // +0x10
    uint64_t m_nSequenceId;                                  // +0x18
    CSubOwnerB99c70 m_Sub;                                   // +0x20..+0x57
    CUtlVectorFixedGrowableBF<uint64_t, 0x100> m_vecBucket0; // +0x58..+0x86f
    CUtlVectorFixedGrowableBF<uint64_t, 0x100> m_vecBucket1; // +0x870..+0x1087
    CUtlVectorFixedGrowableBF<uint64_t, 0x100> m_vecBucket2; // +0x1088

    ~CServerFixedVecOwnerB99c70();
};
static_assert(offsetof(CServerFixedVecOwnerB99c70, m_Sub) == 0x20, "m_Sub");
static_assert(offsetof(CServerFixedVecOwnerB99c70, m_vecBucket0) == 0x58, "m_vecBucket0");
static_assert(offsetof(CServerFixedVecOwnerB99c70, m_vecBucket1) == 0x870, "m_vecBucket1");
static_assert(offsetof(CServerFixedVecOwnerB99c70, m_vecBucket2) == 0x1088, "m_vecBucket2");

CServerFixedVecOwnerB99c70::~CServerFixedVecOwnerB99c70() {}

// ============================================================================
// 4. server.dll:0x8f7070 (417 B) — CServerFixedVecOwner8F7070
// ============================================================================
struct FreeListNode8F7070 {
    FreeListNode8F7070* m_pNext;
};

class CFreeListSub8F7070 {
public:
    void ClearActive(); // src: server.dll:0x907780
    ~CFreeListSub8F7070() {
        ClearActive();
        FreeListNode8F7070* pNode = m_pHead;
        if (pNode) {
            do {
                FreeListNode8F7070* pCur = pNode;
                pNode = pNode->m_pNext;
                g_pMemAlloc->Free(pCur);
            } while (pNode);
            m_pHead = nullptr;
            m_nCount = 0;
        }
    }

    FreeListNode8F7070* m_pHead;
    int32_t m_nCount;
    uint32_t m_nFlags;
    uint64_t m_aFreeListExtra[(0x190 - 0x08 - 0x10) / 8];
};
static_assert(sizeof(CFreeListSub8F7070) == 0x188, "CFreeListSub8F7070 size");

struct alignas(16) VecElem16_8F7070 {
    uint64_t m_aVals[2];
};

class CServerFixedVecOwner8F7070 {
public:
    uint64_t m_ullHeader;                                       // +0x00
    CFreeListSub8F7070 m_FreeList;                              // +0x08..+0x18f
    CUtlVectorFixedGrowableBF<VecElem16_8F7070, 0x20> m_vecA;   // +0x190..+0x3af
    uint64_t m_aMidFields[(0x8e0 - 0x3b0) / 8];                 // +0x3b0..+0x8df
    CUtlVectorFixedGrowableBF<VecElem16_8F7070, 0x20> m_vecB;   // +0x8e0

    ~CServerFixedVecOwner8F7070();
};
static_assert(offsetof(CServerFixedVecOwner8F7070, m_FreeList) == 0x08, "m_FreeList");
static_assert(offsetof(CServerFixedVecOwner8F7070, m_vecA) == 0x190, "m_vecA");
static_assert(offsetof(CServerFixedVecOwner8F7070, m_vecB) == 0x8e0, "m_vecB");

CServerFixedVecOwner8F7070::~CServerFixedVecOwner8F7070() {}

// ============================================================================
// 5. server.dll:0xa1d720 (369 B) — CA1D720Object
// ============================================================================
class CSubA1D720 {
public:
    ~CSubA1D720() {
        m_nState = 0;
    }

    uint64_t m_aSubFields[14]; // +0x00..+0x6f
    int32_t m_nField70;        // +0x70
    int32_t m_nState;          // +0x74
    uint64_t m_aSubEnd[4];     // +0x78..+0x97
};
static_assert(offsetof(CSubA1D720, m_nState) == 0x74, "m_nState");
static_assert(sizeof(CSubA1D720) == 0x98, "CSubA1D720 size");

class CA1D720Object {
public:
    CSubA1D720 m_BaseSub;                               // +0x00..+0x97
    CUtlVectorFixedGrowableBF<int32_t, 0x18> m_vecA;    // +0x98..+0x10f
    CUtlVectorFixedGrowableBF<uint64_t, 4> m_vecB;      // +0x110..+0x147
};
static_assert(sizeof(CA1D720Object) == 0x148, "CA1D720Object size");

CA1D720Object* DestroyA1D720ObjectA(CA1D720Object* pObj)
{
    delete pObj;
    return pObj;
}

CA1D720Object* DestroyA1D720ObjectB(CA1D720Object* pObj)
{
    delete pObj;
    return pObj;
}

void ConstructWave27Entities(void* pMem)
{
    new (pMem) CDAC_Ability_Compound();
}
