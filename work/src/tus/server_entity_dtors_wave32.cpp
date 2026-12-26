// src: server.dll Multi-Container Destructors Wave 32 (canonical 14.29.30148):
//      0x9edb00 CNavMeshVectorQuad::~CNavMeshVectorQuad (624 B)
//      0xa1ceb0 CNavMeshRegionIndex::~CNavMeshRegionIndex (519 B)
//      0x9614f0 CNavGameSystemImpl::~CNavGameSystemImpl (554 B)
//      0x7ba4f0 CBaseCombatCharacter::~CBaseCombatCharacter (711 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/tier1/utlvector.h"

void operator delete(void* ptr, size_t size) noexcept; // src: server.dll:0xb7f090

// ============================================================================
// Exact Source 2 CUtlMemoryFixedGrowable bitfield representation (Wave 27 unlock)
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
// 1. server.dll:0x9edb00 (624 B) — CNavMeshVectorQuad::~CNavMeshVectorQuad
// ============================================================================
class CNavMeshVectorQuad {
public:
    CUtlVectorFixedGrowableBF<uint32_t, 0x30> m_vecLayer0; // +0x000..+0x0d7
    uint64_t m_aLayer0Gap[(0x198 - 0x0d8) / 8];            // +0x0d8..+0x197
    CUtlVectorFixedGrowableBF<uint32_t, 0x30> m_vecLayer1; // +0x198..+0x26f
    uint64_t m_aLayer1Gap[(0x330 - 0x270) / 8];            // +0x270..+0x32f
    CUtlVectorFixedGrowableBF<uint32_t, 0x30> m_vecLayer2; // +0x330..+0x407
    CUtlVectorFixedGrowableBF<uint32_t, 0x30> m_vecLayer3; // +0x408..+0x4df

    ~CNavMeshVectorQuad();
};
static_assert(offsetof(CNavMeshVectorQuad, m_vecLayer1) == 0x198, "m_vecLayer1");
static_assert(offsetof(CNavMeshVectorQuad, m_vecLayer2) == 0x330, "m_vecLayer2");
static_assert(offsetof(CNavMeshVectorQuad, m_vecLayer3) == 0x408, "m_vecLayer3");

CNavMeshVectorQuad::~CNavMeshVectorQuad() {}

// ============================================================================
// 2. server.dll:0xa1ceb0 (519 B) — CNavMeshRegionIndex::~CNavMeshRegionIndex
// ============================================================================
struct NavRegionEntry20_t {
    int32_t m_nHash;
    uint32_t m_aPayload[4];
};
static_assert(sizeof(NavRegionEntry20_t) == 0x14, "NavRegionEntry20_t");

class CNavRegionHashtable20 {
public:
    void RemoveAll() {
        if (m_nElements != 0) {
            int32_t nRemaining = m_nElements;
            NavRegionEntry20_t* pEntries = m_Memory.Base();
            for (int32_t i = m_Memory.NumAllocated() - 1; i >= 0; --i) {
                if (pEntries[i].m_nHash >= 0) {
                    pEntries[i].m_nHash = static_cast<int32_t>(0x80000000);
                    if (--nRemaining == 0) {
                        break;
                    }
                }
            }
            m_nElements = 0;
        }
    }

    ~CNavRegionHashtable20() {
        RemoveAll();
    }

    CUtlMemory<NavRegionEntry20_t> m_Memory;
    int32_t m_nElements;
    uint32_t m_nMinSize;
    uint64_t m_bSizeLocked;
};
static_assert(sizeof(CNavRegionHashtable20) == 0x20, "CNavRegionHashtable20");

class CNavSpatialTree3DE7F0 {
public:
    ~CNavSpatialTree3DE7F0(); // src: server.dll:0x3de7f0
    uint64_t m_aTreeFields[11];
};
static_assert(sizeof(CNavSpatialTree3DE7F0) == 0x58, "CNavSpatialTree3DE7F0");

class CNavMeshRegionIndex {
public:
    CUtlVector<uint64_t> m_vecRegionIds;      // +0x00
    CNavRegionHashtable20 m_htRegionLookup;   // +0x18
    CNavRegionHashtable20 m_htPortalLookup;   // +0x38
    CUtlVector<uint64_t> m_vecPortalIds;      // +0x58
    CUtlVector<uint64_t> m_vecClusterIds;     // +0x70
    CNavSpatialTree3DE7F0 m_SpatialTree;      // +0x88

    ~CNavMeshRegionIndex();
};
static_assert(offsetof(CNavMeshRegionIndex, m_htRegionLookup) == 0x18, "m_htRegionLookup");
static_assert(offsetof(CNavMeshRegionIndex, m_htPortalLookup) == 0x38, "m_htPortalLookup");
static_assert(offsetof(CNavMeshRegionIndex, m_vecPortalIds) == 0x58, "m_vecPortalIds");
static_assert(offsetof(CNavMeshRegionIndex, m_vecClusterIds) == 0x70, "m_vecClusterIds");
static_assert(offsetof(CNavMeshRegionIndex, m_SpatialTree) == 0x88, "m_SpatialTree");

CNavMeshRegionIndex::~CNavMeshRegionIndex() {}

// ============================================================================
// 3. server.dll:0x9614f0 (554 B) — CNavGameSystemImpl::~CNavGameSystemImpl
// ============================================================================
class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CNavSystemHeapMap {
public:
    void PurgeItems(); // src: server.dll:0xa583b0
    void RemoveAll();  // src: server.dll:0x09a860
    ~CNavSystemHeapMap() {
        PurgeItems();
        RemoveAll();
    }

    uint64_t m_LessFunc;
    CUtlMemory<uint8_t> m_Elements;
    int32_t m_Root;
    int32_t m_NumElements;
    int32_t m_FirstFree;
    int32_t m_LastAlloc;
};
static_assert(sizeof(CNavSystemHeapMap) == 0x28, "CNavSystemHeapMap");

template <typename T>
class CAutoDeleteHolder {
public:
    ~CAutoDeleteHolder() {
        if (m_pObj) {
            delete m_pObj;
        }
    }
    T* m_pObj;
};

class CNavSystemVector20 {
public:
    void RemoveAll(); // src: server.dll:0x963450
    ~CNavSystemVector20() {
        RemoveAll();
        m_Memory.Purge();
    }

    int32_t m_Size;
    CUtlMemory<uint64_t> m_Memory;
};
static_assert(sizeof(CNavSystemVector20) == 0x18, "CNavSystemVector20");

class CNavSystemSub38 {
public:
    ~CNavSystemSub38(); // src: server.dll:0x09a1e0
    uint64_t m_aSubFields[7];
};
static_assert(sizeof(CNavSystemSub38) == 0x38, "CNavSystemSub38");

class CNavGameSystemImpl {
public:
    IGameSystem m_BaseSystem;               // +0x00
    uint64_t m_aSystemContext[2];           // +0x08..+0x17
    CAutoDeleteHolder<CNavSystemHeapMap> m_pHeapMap; // +0x18
    CNavSystemVector20 m_vecTracked;        // +0x20..+0x37
    CNavSystemSub38 m_SubTree;              // +0x38..+0x6f
    CUtlVector<uint64_t> m_vecQueued;       // +0x70..+0x87
    CUtlVector<uint64_t> m_vecPending;      // +0x88..+0x9f
    CUtlVector<uint64_t> m_vecActive;       // +0xa0..+0xb7

    ~CNavGameSystemImpl();
};
static_assert(offsetof(CNavGameSystemImpl, m_pHeapMap) == 0x18, "m_pHeapMap");
static_assert(offsetof(CNavGameSystemImpl, m_vecTracked) == 0x20, "m_vecTracked");
static_assert(offsetof(CNavGameSystemImpl, m_SubTree) == 0x38, "m_SubTree");
static_assert(offsetof(CNavGameSystemImpl, m_vecQueued) == 0x70, "m_vecQueued");
static_assert(offsetof(CNavGameSystemImpl, m_vecActive) == 0xa0, "m_vecActive");

CNavGameSystemImpl::~CNavGameSystemImpl() {}

// ============================================================================
// 4. server.dll:0x7ba4f0 (711 B) — CBaseCombatCharacter::~CBaseCombatCharacter
// ============================================================================
struct CombatEntityIdentity_t {
    uint64_t m_aIdentityHead[2];
    uint32_t m_nHandle;          // +0x10
    uint32_t m_aIdentityMid[7];
    uint32_t m_nFlags;           // +0x30
};
static_assert(offsetof(CombatEntityIdentity_t, m_nHandle) == 0x10, "m_nHandle");
static_assert(offsetof(CombatEntityIdentity_t, m_nFlags) == 0x30, "m_nFlags");

struct CBaseHandleStub {
    uint32_t m_Index;
};

struct CombatGroupList_t {
    bool FindAndRemove(const CBaseHandleStub& hEntity); // src: server.dll:0x7e2220
    uint64_t m_aListFields[3];
};
static_assert(sizeof(CombatGroupList_t) == 0x18, "CombatGroupList_t");

extern CUtlVector<CombatGroupList_t> g_vecCombatGroups; // src: server.dll:0x127bef8
extern uint64_t g_nActiveFollowEpoch;                   // src: server.dll:0x1259f68

class CBaseCombatCharacter;

class IFollowOwner {
public:
    virtual void Slot00();
    virtual void Slot01();
    virtual void Slot02();
    virtual void Slot03();
    virtual void Slot04();
    virtual void Slot05();
    virtual void Slot06();
    virtual void Slot07();
    virtual void Slot08();
    virtual void Slot09();
    virtual void Slot10();
    virtual void Slot11();
    virtual void Slot12();
    virtual void Slot13();
    virtual void Slot14();
    virtual void Slot15();
    virtual void Slot16();
    virtual void OnFollowerRemoved(CBaseCombatCharacter* pFollower, int32_t nReason); // +0x88 (slot 17)
};

class CBaseFlexStub {
public:
    virtual void FlexSlot000();
    virtual ~CBaseFlexStub(); // src: server.dll:0x7e6f40
    uint64_t m_ullFlexField08;
    CombatEntityIdentity_t* m_pEntity; // +0x10
    uint64_t m_aFlexFields[(0x880 - 0x18) / 8];
};
static_assert(sizeof(CBaseFlexStub) == 0x880, "CBaseFlexStub");
static_assert(offsetof(CBaseFlexStub, m_pEntity) == 0x10, "m_pEntity");

class CBaseCombatCharacter : public CBaseFlexStub {
public:
    virtual ~CBaseCombatCharacter();
    void ClearCombatState(); // src: server.dll:0x7b9c40

    // Reserve vtable slots up to +0xbe8 (slot 381) and +0xc00 (slot 384)
#define BCC_SLOTS_10(n) \
    virtual void BccSlot_##n##_0(); virtual void BccSlot_##n##_1(); virtual void BccSlot_##n##_2(); \
    virtual void BccSlot_##n##_3(); virtual void BccSlot_##n##_4(); virtual void BccSlot_##n##_5(); \
    virtual void BccSlot_##n##_6(); virtual void BccSlot_##n##_7(); virtual void BccSlot_##n##_8(); \
    virtual void BccSlot_##n##_9();
#define BCC_SLOTS_50(n) BCC_SLOTS_10(n##0) BCC_SLOTS_10(n##1) BCC_SLOTS_10(n##2) BCC_SLOTS_10(n##3) BCC_SLOTS_10(n##4)
    BCC_SLOTS_50(a) BCC_SLOTS_50(b) BCC_SLOTS_50(c) BCC_SLOTS_50(d)
    BCC_SLOTS_50(e) BCC_SLOTS_50(f) BCC_SLOTS_50(g)
    BCC_SLOTS_10(h0) BCC_SLOTS_10(h1)
    virtual void BccSlot_372(); virtual void BccSlot_373(); virtual void BccSlot_374();
    virtual void BccSlot_375(); virtual void BccSlot_376(); virtual void BccSlot_377();
    virtual void BccSlot_378(); virtual void BccSlot_379(); virtual void BccSlot_380();
    virtual void OnCombatCleanup(); // slot 381 (+0xbe8)
    virtual void BccSlot_382();
    virtual void BccSlot_383();
    virtual void OnFollowOwnerChanged(void* pNewOwner, IFollowOwner* pOldOwner); // slot 384 (+0xc00)
#undef BCC_SLOTS_50
#undef BCC_SLOTS_10

    void SetFollowOwnerInternal(void* pNewOwner) {
        IFollowOwner* pOldOwner = nullptr;
        if (m_nFollowOwnerEpoch == g_nActiveFollowEpoch) {
            pOldOwner = m_pFollowOwner;
        }
        OnFollowOwnerChanged(pNewOwner, pOldOwner);
        if (m_nFollowOwnerEpoch == g_nActiveFollowEpoch) {
            IFollowOwner* pOwner = m_pFollowOwner;
            if (pOwner) {
                pOwner->OnFollowerRemoved(this, 0);
            }
        }
        OnCombatCleanup();
    }

    CUtlVector<uint64_t> m_vecWeapons;                 // +0x880..+0x897
    int32_t m_nCombatGroupIndex;                       // +0x898
    uint32_t m_nCombatGroupFlags;                      // +0x89c
    CUtlVector<uint64_t> m_vecFollowers;               // +0x8a0..+0x8b7
    uint64_t m_aCombatState1[(0x940 - 0x8b8) / 8];     // +0x8b8..+0x93f
    CUtlVector<uint64_t> m_vecRelationships;           // +0x940..+0x957
    uint64_t m_aCombatState2[(0x9e8 - 0x958) / 8];     // +0x958..+0x9e7
    IFollowOwner* m_pFollowOwner;                      // +0x9e8
    uint64_t m_nFollowOwnerEpoch;                      // +0x9f0
    uint64_t m_aCombatState3[(0xa20 - 0x9f8) / 8];     // +0x9f8..+0xa1f
    CUtlVector<uint64_t> m_vecPendingEvents;           // +0xa20..+0xa37
};
static_assert(offsetof(CBaseCombatCharacter, m_vecWeapons) == 0x880, "m_vecWeapons");
static_assert(offsetof(CBaseCombatCharacter, m_nCombatGroupIndex) == 0x898, "m_nCombatGroupIndex");
static_assert(offsetof(CBaseCombatCharacter, m_vecFollowers) == 0x8a0, "m_vecFollowers");
static_assert(offsetof(CBaseCombatCharacter, m_vecRelationships) == 0x940, "m_vecRelationships");
static_assert(offsetof(CBaseCombatCharacter, m_pFollowOwner) == 0x9e8, "m_pFollowOwner");
static_assert(offsetof(CBaseCombatCharacter, m_vecPendingEvents) == 0xa20, "m_vecPendingEvents");

CBaseCombatCharacter::~CBaseCombatCharacter() {
    if (m_nCombatGroupIndex != 0 && g_vecCombatGroups.Count() != 0) {
        CBaseHandleStub hSelf;
        if (m_pEntity) {
            uint32_t raw = m_pEntity->m_nHandle;
            uint32_t idx = (raw == 0xFFFFFFFFu) ? 0x7FFFu : (raw & 0x7FFFu);
            int32_t serial = static_cast<int32_t>(raw >> 15) - static_cast<int32_t>(m_pEntity->m_nFlags & 1);
            hSelf.m_Index = idx | (static_cast<uint32_t>(serial) << 15);
        } else {
            hSelf.m_Index = 0xFFFFFFFFu;
        }
        g_vecCombatGroups[m_nCombatGroupIndex].FindAndRemove(hSelf);
    }
    ClearCombatState();
    SetFollowOwnerInternal(nullptr);
}

// ============================================================================
// 5. server.dll:0x404140 (621 B) — CSoundOpGameSystem::~CSoundOpGameSystem
// ============================================================================
class ConCommand {
public:
    virtual ~ConCommand(); // src: server.dll:0xbdb070
    uint64_t m_aConCmdFields[(0x60 - 8) / 8];
};
static_assert(sizeof(ConCommand) == 0x60, "ConCommand");

class ICommandCallback {
public:
    virtual void CommandCallback() = 0;
};

class ICommandCompletionCallback {
public:
    virtual int CommandCompletionCallback() = 0;
};

class CSoundOpGameSystem;

template <class T>
class CConCommandMemberAccessor : public ConCommand, public ICommandCallback, public ICommandCompletionCallback {
public:
    void Unregister(); // src: server.dll:0xbdc410
    virtual ~CConCommandMemberAccessor() {
        Unregister();
    }
    virtual void CommandCallback() override {}
    virtual int CommandCompletionCallback() override { return 0; }

    T* m_pOwner;
    uint64_t m_aCallbackPtrs[4];
};
static_assert(sizeof(CConCommandMemberAccessor<CSoundOpGameSystem>) == 0x98, "CConCommandMemberAccessor");

class CSoundOpSub10 {
public:
    ~CSoundOpSub10(); // src: server.dll:0x0b46f0
    uint64_t m_aSubFields[8];
};
static_assert(sizeof(CSoundOpSub10) == 0x40, "CSoundOpSub10");

class CSoundOpGameSystem : public IGameSystem {
public:
    virtual ~CSoundOpGameSystem();

    uint64_t m_nSystemState;                                         // +0x008
    CSoundOpSub10 m_Sub10;                                           // +0x010..+0x04f
    CUtlVector<uint64_t> m_vecOps0;                                  // +0x050..+0x067
    CUtlVector<uint64_t> m_vecOps1;                                  // +0x068..+0x07f
    CUtlVector<uint64_t> m_vecOps2;                                  // +0x080..+0x097
    uint64_t m_nSoundFlags;                                          // +0x098..+0x09f
    CConCommandMemberAccessor<CSoundOpGameSystem> m_cmd0;            // +0x0a0..+0x137
    CConCommandMemberAccessor<CSoundOpGameSystem> m_cmd1;            // +0x138..+0x1cf
    CConCommandMemberAccessor<CSoundOpGameSystem> m_cmd2;            // +0x1d0..+0x267
    CConCommandMemberAccessor<CSoundOpGameSystem> m_cmd3;            // +0x268..+0x2ff
    CConCommandMemberAccessor<CSoundOpGameSystem> m_cmd4;            // +0x300..+0x397
};
static_assert(offsetof(CSoundOpGameSystem, m_Sub10) == 0x010, "m_Sub10");
static_assert(offsetof(CSoundOpGameSystem, m_vecOps0) == 0x050, "m_vecOps0");
static_assert(offsetof(CSoundOpGameSystem, m_cmd0) == 0x0a0, "m_cmd0");
static_assert(offsetof(CSoundOpGameSystem, m_cmd4) == 0x300, "m_cmd4");

CSoundOpGameSystem::~CSoundOpGameSystem() {}

// ============================================================================
// 6. server.dll:0xa32170 (604 B) — CNavMeshBuilderData::~CNavMeshBuilderData
// ============================================================================
class CNavBucketSetSub {
public:
    void Reset(); // src: server.dll:0x9ecf70
    ~CNavBucketSetSub(); // src: server.dll:0x9ed750
    uint64_t m_aBucketData[0x750 / 8];
};
static_assert(sizeof(CNavBucketSetSub) == 0x750, "CNavBucketSetSub");

class CNavQuadSub {
public:
    void Reset(); // src: server.dll:0x9ed290
    ~CNavQuadSub(); // src: server.dll:0x9edb00
    uint64_t m_aQuadData[0x4f0 / 8];
};
static_assert(sizeof(CNavQuadSub) == 0x4f0, "CNavQuadSub");

class CNavExtraState {
public:
    ~CNavExtraState(); // src: server.dll:0x9f3930
    uint64_t m_aExtraFields[8];
};
static_assert(sizeof(CNavExtraState) == 0x40, "CNavExtraState");

class CNavMeshBuilderData {
public:
    uint64_t m_aBuilderPrefix[8];                           // +0x000..+0x03f
    CUtlVector<uint64_t> m_vecSeeds;                        // +0x040..+0x057
    CUtlVector<uint64_t> m_vecLinks;                        // +0x058..+0x06f
    uint64_t m_aBuilderMid[2];                              // +0x070..+0x07f
    CUtlVector<uint64_t> m_vecSpans;                        // +0x080..+0x097
    uint64_t m_nBuilderFlags;                               // +0x098..+0x09f
    CNavBucketSetSub m_BucketSet;                           // +0x0a0..+0x7ef
    CNavQuadSub m_LayerQuad;                                // +0x7f0..+0xcdf
    CUtlVectorFixedGrowableBF<uint64_t, 0x10> m_vecFixed10; // +0xce0..+0xd77
    uint64_t m_aBuilderPost[(0xdb8 - 0xd78) / 8];           // +0xd78..+0xdb7
    CNavExtraState* m_pExtraState;                          // +0xdb8

    ~CNavMeshBuilderData();
};
static_assert(offsetof(CNavMeshBuilderData, m_vecSeeds) == 0x040, "m_vecSeeds");
static_assert(offsetof(CNavMeshBuilderData, m_vecSpans) == 0x080, "m_vecSpans");
static_assert(offsetof(CNavMeshBuilderData, m_BucketSet) == 0x0a0, "m_BucketSet");
static_assert(offsetof(CNavMeshBuilderData, m_LayerQuad) == 0x7f0, "m_LayerQuad");
static_assert(offsetof(CNavMeshBuilderData, m_vecFixed10) == 0xce0, "m_vecFixed10");
static_assert(offsetof(CNavMeshBuilderData, m_pExtraState) == 0xdb8, "m_pExtraState");

CNavMeshBuilderData::~CNavMeshBuilderData() {
    m_LayerQuad.Reset();
    m_BucketSet.Reset();
    if (m_pExtraState) {
        delete m_pExtraState;
    }
    m_pExtraState = nullptr;
}
