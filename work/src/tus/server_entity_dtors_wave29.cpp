// src: server.dll Entity & GameSystem Wave 29 (5 canonical 14.29.30148 funcs = 3,283 B):
//      0x3623a0 CDAC_Ability::`scalar deleting destructor' (187 B)
//      0x91f980 CPropVRTrackedObject::~CPropVRTrackedObject (416 B)
//      0x3f61e0 CPhysicsGameSystem::~CPhysicsGameSystem (1,416 B, /GL LTCG)
//      0x7d01c0 CBaseEntity::~CBaseEntity (782 B, /GL LTCG)
//      0xa45af0 CNavBucketTable::CNavBucketTable (482 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <new>
#include <stddef.h>
#include <stdint.h>

#include "source2/resource_strong_handle.h"
#include "source2/tier1/utllinkedlist.h"
#include "source2/tier1/utlvector.h"

void operator delete(void* ptr, size_t size) noexcept; // src: server.dll:0xb7f090

// ============================================================================
// 1. server.dll:0x3623a0 (187 B) — CDAC_Ability::`scalar deleting destructor'
// ============================================================================
class CBaseEntityStub {
public:
    virtual ~CBaseEntityStub(); // src: server.dll:0x7d01c0
    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntityStub) == 0x440, "CBaseEntityStub size");

class CAbilityMemberA {
public:
    ~CAbilityMemberA(); // src: server.dll:0x1f3230
    uint64_t m_aMemberFields[0x28 / 8];
};
static_assert(sizeof(CAbilityMemberA) == 0x28, "CAbilityMemberA size");

class CAbilityMemberB {
public:
    ~CAbilityMemberB(); // src: server.dll:0x1f5220
    uint64_t m_aMemberFields[0x38 / 8];
};
static_assert(sizeof(CAbilityMemberB) == 0x38, "CAbilityMemberB size");

struct AbilityListOwner_t {
    uint64_t m_ullHeader;
    struct AbilityListNode_t* m_pHead;
};

struct AbilityListNode_t {
    AbilityListNode_t* m_pNext;
    AbilityListNode_t* m_pPrev;
    AbilityListOwner_t* m_pOwner;

    ~AbilityListNode_t() {
        if (m_pOwner) {
            if (m_pPrev) {
                m_pPrev->m_pNext = m_pNext;
                if (m_pNext) {
                    m_pNext->m_pPrev = m_pPrev;
                }
            } else if (m_pOwner->m_pHead == this) {
                AbilityListNode_t* pNext = m_pNext;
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
};
static_assert(sizeof(AbilityListNode_t) == 0x18, "AbilityListNode_t size");

class CDAC_Ability : public CBaseEntityStub {
public:
    virtual ~CDAC_Ability() {}

    uint64_t m_aAbilityHeader[(0x490 - 0x440) / 8]; // +0x440..+0x48f
    CAbilityMemberA m_MemberA0;                     // +0x490..+0x4b7
    CAbilityMemberA m_MemberA1;                     // +0x4b8..+0x4df
    CAbilityMemberB m_MemberB;                      // +0x4e0..+0x517
    AbilityListNode_t m_ListLink;                   // +0x518..+0x52f
    uint64_t m_aAbilityTail[(0x540 - 0x530) / 8];   // +0x530..+0x53f
};
static_assert(sizeof(CDAC_Ability) == 0x540, "CDAC_Ability size");
static_assert(offsetof(CDAC_Ability, m_ListLink) == 0x518, "m_ListLink");

// ============================================================================
// 2. server.dll:0x91f980 (416 B) — CPropVRTrackedObject::~CPropVRTrackedObject()
// ============================================================================
struct VRTrackedEntityIdentity_t {
    uint32_t m_aIdentityFields[13];
    uint32_t m_nWorldGroupId; // +0x34
};
static_assert(offsetof(VRTrackedEntityIdentity_t, m_nWorldGroupId) == 0x34, "m_nWorldGroupId");

struct VRCallbackDesc_t {
    void* m_pReceiver;
    void (*m_pfnCallback)();
};

class IPhysicsWorldVR {
public:
    virtual void S0();
    virtual void S1();
    virtual void S2();
    virtual void S3();
    virtual void S4();
    virtual void S5();
    virtual void S6();
    virtual void S7();
    virtual void S8();
    virtual void S9();
    virtual void S10();
    virtual void S11();
    virtual void S12();
    virtual void S13();
    virtual void S14();
    virtual void S15();
    virtual void S16();
    virtual void S17();
    virtual void S18();
    virtual void S19();
    virtual void S20();
    virtual void S21();
    virtual void S22();
    virtual void S23();
    virtual void S24();
    virtual void S25();
    virtual void S26();
    virtual void S27();
    virtual void S28();
    virtual void S29();
    virtual void S30();
    virtual void S31();
    virtual void S32();
    virtual void S33();
    virtual void S34();
    virtual void S35();
    virtual void S36();
    virtual void S37();
    virtual void S38();
    virtual void S39();
    virtual void S40();
    virtual void S41();
    virtual void S42();
    virtual void S43();
    virtual void S44();
    virtual void S45();
    virtual void S46();
    virtual void S47();
    virtual void S48();
    virtual void S49();
    virtual void S50();
    virtual void S51();
    virtual void S52();
    virtual void S53();
    virtual void S54();
    virtual void S55();
    virtual void S56();
    virtual void S57();
    virtual void S58();
    virtual void S59();
    virtual void S60();
    virtual void S61();
    virtual void S62();
    virtual void S63();
    virtual void UnregisterCallbackA(VRCallbackDesc_t* pDesc) = 0; // slot 64 = +0x200
    virtual void S65();
    virtual void UnregisterCallbackB(VRCallbackDesc_t* pDesc) = 0; // slot 66 = +0x210
    virtual void S67(); virtual void S68(); virtual void S69(); virtual void S70();
    virtual void S71(); virtual void S72(); virtual void S73(); virtual void S74();
    virtual void S75(); virtual void S76(); virtual void S77(); virtual void S78();
    virtual void S79(); virtual void S80(); virtual void S81(); virtual void S82();
    virtual void S83(); virtual void S84(); virtual void S85(); virtual void S86();
    virtual void S87(); virtual void S88(); virtual void S89(); virtual void S90();
    virtual void S91();
    virtual void DestroyBodyA(void* pBody) = 0; // slot 92 = +0x2e0
    virtual void S93(); virtual void S94(); virtual void S95(); virtual void S96();
    virtual void S97(); virtual void S98(); virtual void S99(); virtual void S100();
    virtual void S101(); virtual void S102(); virtual void S103(); virtual void S104();
    virtual void S105(); virtual void S106(); virtual void S107(); virtual void S108();
    virtual void S109(); virtual void S110(); virtual void S111(); virtual void S112();
    virtual void S113(); virtual void S114(); virtual void S115();
    virtual void DestroyBodyB(void* pBody) = 0; // slot 116 = +0x3a0
};

struct PhysicsWorldWrapper_t {
    uint64_t m_ullHeader;
    IPhysicsWorldVR* m_pWorld;
};

class CPhysicsWorldManagerVR {
public:
    PhysicsWorldWrapper_t* GetWorld(uint32_t nWorldId, uint32_t nGroupId); // src: server.dll:0x3f7e90
};
extern CPhysicsWorldManagerVR* g_pPhysicsWorldManagerVR;

class IVRFlyListener {
public:
    virtual void OnListenerA() {}
};

class IFakeVRMoveListener {
public:
    virtual void OnListenerB() {}
};

class IVRSystemRegistry {
public:
    virtual void S0();  virtual void S1();  virtual void S2();  virtual void S3();
    virtual void S4();  virtual void S5();  virtual void S6();  virtual void S7();
    virtual void S8();  virtual void S9();  virtual void S10(); virtual void S11();
    virtual void S12(); virtual void S13(); virtual void S14(); virtual void S15();
    virtual void S16(); virtual void S17(); virtual void S18(); virtual void S19();
    virtual void S20(); virtual void S21(); virtual void S22(); virtual void S23();
    virtual void S24(); virtual void S25(); virtual void S26(); virtual void S27();
    virtual void S28(); virtual void S29(); virtual void S30(); virtual void S31();
    virtual void S32(); virtual void S33(); virtual void S34(); virtual void S35();
    virtual void S36(); virtual void S37(); virtual void S38(); virtual void S39();
    virtual void S40(); virtual void S41(); virtual void S42(); virtual void S43();
    virtual void S44(); virtual void S45(); virtual void S46(); virtual void S47();
    virtual void S48(); virtual void S49(); virtual void S50(); virtual void S51();
    virtual void S52(); virtual void S53(); virtual void S54(); virtual void S55();
    virtual void S56(); virtual void S57(); virtual void S58(); virtual void S59();
    virtual void S60(); virtual void S61(); virtual void S62(); virtual void S63();
    virtual void S64(); virtual void S65(); virtual void S66(); virtual void S67();
    virtual void S68(); virtual void S69(); virtual void S70(); virtual void S71();
    virtual void S72(); virtual void S73(); virtual void S74(); virtual void S75();
    virtual void S76(); virtual void S77(); virtual void S78(); virtual void S79();
    virtual void S80(); virtual void S81(); virtual void S82(); virtual void S83();
    virtual void S84(); virtual void S85(); virtual void S86(); virtual void S87();
    virtual void S88(); virtual void S89(); virtual void S90(); virtual void S91();
    virtual void S92(); virtual void S93(); virtual void S94();
    virtual void UnregisterTrackedObject(IVRFlyListener* pListener) = 0; // slot 95 = +0x2f8
};
extern IVRSystemRegistry* g_pVRSystemRegistry;

class CBaseAnimating {
public:
    virtual ~CBaseAnimating(); // src: server.dll:0x430b80
    uint64_t m_ullBaseField08;                      // +0x08
    VRTrackedEntityIdentity_t* m_pEntityIdentity;   // +0x10
    uint64_t m_ullBaseField18;                      // +0x18
    uint32_t m_nWorldId;                            // +0x20
    uint32_t m_nFlags24;                            // +0x24
    uint64_t m_aAnimatingFields[(0x7a0 - 0x28) / 8]; // +0x28..+0x79f
};
static_assert(sizeof(CBaseAnimating) == 0x7a0, "CBaseAnimating size");

class CPropVRTrackedObject : public CBaseAnimating, public IVRFlyListener, public IFakeVRMoveListener {
public:
    static void OnPhysicsStepB(); // src: server.dll:0x921aa0
    static void OnPhysicsStepA(); // src: server.dll:0x921a90
    void* GetCallbackReceiver();  // src: server.dll:0xa21b0

    virtual ~CPropVRTrackedObject();

    void* m_pBodyA;                   // +0x7b0
    void* m_pBodyB;                   // +0x7b8
    uint64_t m_ullTrackedMeta;        // +0x7c0
    CUtlVector<uint64_t> m_vecHistory; // +0x7c8

    uint8_t m_aUnnamedTail[0x868 - 0x7e0]; // +0x7e0; src: size passed to operator delete at server.dll:0x91f940
};
static_assert(offsetof(CPropVRTrackedObject, m_pBodyA) == 0x7b0, "m_pBodyA");
static_assert(offsetof(CPropVRTrackedObject, m_vecHistory) == 0x7c8, "m_vecHistory");

CPropVRTrackedObject::~CPropVRTrackedObject()
{
    uint32_t nGroupId = m_pEntityIdentity ? m_pEntityIdentity->m_nWorldGroupId : 0;
    IPhysicsWorldVR* pWorld = g_pPhysicsWorldManagerVR->GetWorld(m_nWorldId, nGroupId)->m_pWorld;
    VRCallbackDesc_t desc;
    desc.m_pfnCallback = &CPropVRTrackedObject::OnPhysicsStepB;
    desc.m_pReceiver = GetCallbackReceiver();
    pWorld->UnregisterCallbackB(&desc);
    desc.m_pfnCallback = &CPropVRTrackedObject::OnPhysicsStepA;
    desc.m_pReceiver = GetCallbackReceiver();
    pWorld->UnregisterCallbackA(&desc);
    if (m_pBodyB) {
        pWorld->DestroyBodyB(m_pBodyB);
        m_pBodyB = nullptr;
    }
    if (m_pBodyA) {
        pWorld->DestroyBodyA(m_pBodyA);
        m_pBodyA = nullptr;
    }
    if (g_pVRSystemRegistry) {
        g_pVRSystemRegistry->UnregisterTrackedObject(static_cast<IVRFlyListener*>(this));
    }
}

// ============================================================================
// 3. server.dll:0x3f61e0 (1,416 B, /GL) — CPhysicsGameSystem::~CPhysicsGameSystem()
// ============================================================================
struct PhysicsHashEntry_t {
    uint32_t m_nFlagsAndHash;
    uint32_t m_aEntryData[4];
};
static_assert(sizeof(PhysicsHashEntry_t) == 0x14, "PhysicsHashEntry_t size");

class CPhysicsHashtable {
public:
    ~CPhysicsHashtable() {
        if (m_nUsed != 0) {
            int nRemain = m_nUsed;
            PhysicsHashEntry_t* pEntries = m_Memory.Base();
            for (int i = m_Memory.NumAllocated() - 1; i >= 0; --i) {
                PhysicsHashEntry_t& e = pEntries[i];
                if (static_cast<int32_t>(e.m_nFlagsAndHash) >= 0) {
                    e.m_nFlagsAndHash = 0x80000000u;
                    if (--nRemain == 0) {
                        break;
                    }
                }
            }
            m_nUsed = 0;
        }
    }

    CUtlMemory<PhysicsHashEntry_t> m_Memory; // +0x00..+0x0f
    int32_t m_nUsed;                         // +0x10
    uint32_t m_aHashConfig[3];               // +0x14..+0x1f
};
static_assert(sizeof(CPhysicsHashtable) == 0x20, "CPhysicsHashtable size");

class CPhysicsSubVec20 {
public:
    void RemoveAllElements(); // src: server.dll:0x4146b0
    ~CPhysicsSubVec20() {
        RemoveAllElements();
    }

    int32_t m_Size;
    CUtlMemory<uint64_t> m_Memory;
};
static_assert(sizeof(CPhysicsSubVec20) == 0x18, "CPhysicsSubVec20 size");

class CPhysicsSubMgr50 {
public:
    ~CPhysicsSubMgr50(); // src: server.dll:0x4116b0
    uint64_t m_aMgrState[0x28 / 8];
};
static_assert(sizeof(CPhysicsSubMgr50) == 0x28, "CPhysicsSubMgr50 size");

class IGameSystem {
public:
    virtual ~IGameSystem() {}
};

class CPhysicsGameSystemDtor {
public:
    IGameSystem m_BaseSystem;                                          // +0x00
    uint64_t m_aSysFields08[3];                                        // +0x08..+0x1f
    CPhysicsSubVec20 m_vecSub20;                                       // +0x20..+0x37
    uint64_t m_aSysFields38[3];                                        // +0x38..+0x4f
    CPhysicsSubMgr50 m_SubMgr50;                                       // +0x50..+0x77
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hMatWireBasic;      // +0x78
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hMatWireHidden;     // +0x80
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hMatFlatBasic;      // +0x88
    CStrongHandle<InfoForResourceTypeIMaterial2> m_hMatNoDepth;        // +0x90
    uint64_t m_ullSysField98;                                          // +0x98
    CUtlVector<uint64_t> m_vecA0;                                      // +0xa0..+0xb7
    uint64_t m_aSysFieldsB8[3];                                        // +0xb8..+0xcf
    CPhysicsHashtable m_HashMapD0;                                     // +0xd0..+0xef
    CUtlVector<uint64_t> m_vecF0;                                      // +0xf0..+0x107
    CUtlVector<uint64_t> m_vec108;                                     // +0x108..+0x11f
    CUtlVector<uint64_t> m_vec120;                                     // +0x120..+0x137
    CUtlVector<uint64_t> m_vec138;                                     // +0x138..+0x14f
    CUtlVector<uint64_t> m_vec150;                                     // +0x150..+0x167
    CUtlVector<uint64_t> m_vec168;                                     // +0x168..+0x17f

    ~CPhysicsGameSystemDtor();
};
static_assert(offsetof(CPhysicsGameSystemDtor, m_vecSub20) == 0x20, "m_vecSub20");
static_assert(offsetof(CPhysicsGameSystemDtor, m_SubMgr50) == 0x50, "m_SubMgr50");
static_assert(offsetof(CPhysicsGameSystemDtor, m_hMatWireBasic) == 0x78, "m_hMatWireBasic");
static_assert(offsetof(CPhysicsGameSystemDtor, m_vecA0) == 0xa0, "m_vecA0");
static_assert(offsetof(CPhysicsGameSystemDtor, m_HashMapD0) == 0xd0, "m_HashMapD0");
static_assert(offsetof(CPhysicsGameSystemDtor, m_vecF0) == 0xf0, "m_vecF0");
static_assert(offsetof(CPhysicsGameSystemDtor, m_vec168) == 0x168, "m_vec168");

CPhysicsGameSystemDtor::~CPhysicsGameSystemDtor() {}

// ============================================================================
// 4. server.dll:0x7d01c0 (782 B, /GL) — CBaseEntity::~CBaseEntity()
// ============================================================================
class CEntityInstance {
public:
    virtual ~CEntityInstance(); // src: server.dll:0xb17910
    uint64_t m_ullInstanceMeta; // +0x08
    void* m_pEntity;            // +0x10
    uint64_t m_aInstFields[4];  // +0x18..+0x37
};
static_assert(sizeof(CEntityInstance) == 0x38, "CEntityInstance size");

class CSceneNodeOwner {
public:
    void UnlinkFromScene(CSceneNodeOwner* pSelf); // src: server.dll:0x787bf0
    uint64_t m_aNodeState[0x170 / 8];
    uint64_t m_ullLinkField; // +0x170
};
static_assert(offsetof(CSceneNodeOwner, m_ullLinkField) == 0x170, "m_ullLinkField");

class IEntityComponentHost {
public:
    virtual void S0(); virtual void S1(); virtual void S2();
    virtual void S3(); virtual void S4(); virtual void S5();
    virtual void S6(); virtual void S7(); virtual void S8();
    virtual CSceneNodeOwner* GetSceneNode() = 0; // slot 9 = +0x48
};

struct EntityComponentSlot_t {
    uint64_t m_ullHeader;
    IEntityComponentHost* m_pHost;
};

class CEntitySub40 {
public:
    ~CEntitySub40(); // src: server.dll:0xab240
    uint64_t m_aSub40Fields[(0x180 - 0x40) / 8];
};
static_assert(sizeof(CEntitySub40) == 0x140, "CEntitySub40 size");

class CEntityOutputSlot {
public:
    ~CEntityOutputSlot() {
        if (m_nFlags & 1) {
            g_pMemAlloc->Free(m_pActions);
            m_nFlags &= static_cast<uint16_t>(~1u);
        }
        m_pActions = nullptr;
        m_nCount = 0;
    }

    void* m_pActions;      // +0x00
    uint16_t m_nCount;     // +0x08
    uint16_t m_nFlags;     // +0x0a
    uint32_t m_nReserved;       // +0x0c
    uint64_t m_ullTargetName;   // +0x10
    uint64_t m_ullInputName;    // +0x18
    uint64_t m_ullParamValue;   // +0x20
};
static_assert(sizeof(CEntityOutputSlot) == 0x28, "CEntityOutputSlot size");

class CEntityOutputSlotShort {
public:
    ~CEntityOutputSlotShort() {
        if (m_nFlags & 1) {
            g_pMemAlloc->Free(m_pActions);
            m_nFlags &= static_cast<uint16_t>(~1u);
        }
        m_pActions = nullptr;
        m_nCount = 0;
    }

    void* m_pActions;      // +0x00
    uint16_t m_nCount;     // +0x08
    uint16_t m_nFlags;     // +0x0a
    uint32_t m_nReserved;  // +0x0c
};
static_assert(sizeof(CEntityOutputSlotShort) == 0x10, "CEntityOutputSlotShort size");

extern bool g_bAllowEntityIdentityDestroy;

class CBaseEntity : public CEntityInstance {
public:
    static void DestroyIdentity(void* pEntity); // src: server.dll:0xb15340
    void NotifyPhysicsDestroyed(CBaseEntity* pSelf); // src: server.dll:0x3fb690

    virtual ~CBaseEntity();

    EntityComponentSlot_t* m_pComponentSlot;           // +0x38
    CEntitySub40 m_Sub40;                              // +0x40..+0x17f
    CUtlVector<uint64_t> m_vecEnt180;                  // +0x180..+0x197
    uint64_t m_aEntGap198[(0x1c0 - 0x198) / 8];        // +0x198..+0x1bf
    CUtlVector<uint64_t> m_vecEnt1C0;                  // +0x1c0..+0x1d7
    uint64_t m_aEntGap1D8[(0x278 - 0x1d8) / 8];        // +0x1d8..+0x277
    CEntityOutputSlotShort m_Output278;                // +0x278..+0x287
    uint64_t m_aEntGap288[(0x340 - 0x288) / 8];        // +0x288..+0x33f
    CUtlLinkedList<uint64_t, int32_t> m_listEnt340;    // +0x340..+0x36f
    uint64_t m_aEntGap370[(0x388 - 0x370) / 8];        // +0x370..+0x387
    CEntityOutputSlot m_Output388;                     // +0x388..+0x3af
    CEntityOutputSlot m_Output3B0;                     // +0x3b0..+0x3d7
    CEntityOutputSlot m_Output3D8;                     // +0x3d8..+0x3ff
    CEntityOutputSlotShort m_Output400;                // +0x400..+0x40f
    uint64_t m_aEntTail[(0x440 - 0x410) / 8];          // +0x410..+0x43f
};
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");
static_assert(offsetof(CBaseEntity, m_pComponentSlot) == 0x38, "m_pComponentSlot");
static_assert(offsetof(CBaseEntity, m_vecEnt180) == 0x180, "m_vecEnt180");
static_assert(offsetof(CBaseEntity, m_vecEnt1C0) == 0x1c0, "m_vecEnt1C0");
static_assert(offsetof(CBaseEntity, m_Output278) == 0x278, "m_Output278");
static_assert(offsetof(CBaseEntity, m_listEnt340) == 0x340, "m_listEnt340");
static_assert(offsetof(CBaseEntity, m_Output388) == 0x388, "m_Output388");
static_assert(offsetof(CBaseEntity, m_Output400) == 0x400, "m_Output400");

CBaseEntity::~CBaseEntity()
{
    NotifyPhysicsDestroyed(this);
    if (m_pComponentSlot) {
        CSceneNodeOwner* pNode = m_pComponentSlot->m_pHost->GetSceneNode();
        if (pNode) {
            reinterpret_cast<CSceneNodeOwner*>(&pNode->m_ullLinkField)->UnlinkFromScene(pNode);
        }
    }
    void* pIdentity = m_pEntity;
    g_bAllowEntityIdentityDestroy = false;
    DestroyIdentity(pIdentity);
    g_bAllowEntityIdentityDestroy = true;
}

// ============================================================================
// 5. server.dll:0xa45af0 (482 B) — CNavBucketTable::CNavBucketTable()
// ============================================================================
class CNavBucketOuterVec {
public:
    CNavBucketOuterVec() : m_Size(0) {}
    int InsertMultipleBefore(int nElem, int nNum); // src: server.dll:0xc5520
    void SetCount(int nCount) {
        int nDelta = nCount - m_Size;
        if (nDelta > 0) {
            InsertMultipleBefore(m_Size, nDelta);
        } else if (nDelta < 0) {
            int nRemove = -nDelta;
            for (int i = m_Size - nRemove; i < m_Size; ++i) {
                m_Memory[i].~CUtlVector<uint64_t>();
            }
            m_Size -= nRemove;
        }
    }

    int32_t m_Size;
    CUtlMemory<CUtlVector<uint64_t> > m_Memory;
};

class CNavBucketTable {
public:
    CNavBucketTable();

    CNavBucketOuterVec m_vecBuckets;                // +0x00..+0x17
    uint16_t m_nTableState;                         // +0x18
    bool m_bInitialized;                            // +0x1a
    uint8_t m_nReserved1B;                          // +0x1b
    uint32_t m_nBucketMask;                         // +0x1c
};
static_assert(offsetof(CNavBucketTable, m_bInitialized) == 0x1a, "m_bInitialized");
static_assert(offsetof(CNavBucketTable, m_nBucketMask) == 0x1c, "m_nBucketMask");

CNavBucketTable::CNavBucketTable()
{
    m_vecBuckets.SetCount(0x4000);
    for (int i = 0; i < 0x4000; ++i) {
        CUtlVector<uint64_t>& v = m_vecBuckets.m_Memory[i];
        int nDelta = -v.m_Size;
        if (nDelta > 0) {
            v.GrowVector(nDelta);
        } else if (nDelta < 0) {
            v.m_Size = 0;
        }
        m_vecBuckets.m_Memory[i].m_Memory.m_nGrowSize &= 0xC0000000;
    }
    m_bInitialized = true;
    m_nBucketMask = 0x3fff;
}

void ConstructWave29Entities(void* pMem)
{
    new (pMem) CDAC_Ability();
}
