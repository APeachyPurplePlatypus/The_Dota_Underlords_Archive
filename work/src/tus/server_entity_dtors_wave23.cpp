// src: server.dll Entity Destructors Wave 23 (9 canonical 14.29.30148 funcs = 4,576 B):
//      0x3bce50 CEnvTimeOfDay2::~CEnvTimeOfDay2 (893 B)
//      0x442210 CPhysBox::~CPhysBox (639 B)
//      0x9244d0 CPhysicsProp::~CPhysicsProp (631 B)
//      0x3a36f0 CBaseButton::~CBaseButton (604 B)
//      0x70c1b0 CBreakableProp::~CBreakableProp (472 B)
//      0x7194b0 CDynamicProp::~CDynamicProp (368 B)
//      0x9126e0 CPointAngularVelocitySensor::~CPointAngularVelocitySensor (366 B)
//      0x872bf0 CItem::~CItem (353 B)
//      0x8665b0 CGunTarget::`scalar deleting destructor' (250 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <new>
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_io.h"
#include "source2/tier1/utlvector.h"

// ============================================================================
// External systems & base classes
// ============================================================================
class IGlowResourceSystem {
public:
    virtual void GlowSlot0() {}  virtual void GlowSlot1() {}
    virtual void GlowSlot2() {}  virtual void GlowSlot3() {}
    virtual void GlowSlot4() {}  virtual void GlowSlot5() {}
    virtual void GlowSlot6() {}  virtual void GlowSlot7() {}
    virtual void GlowSlot8() {}  virtual void GlowSlot9() {}
    virtual void GlowSlot10() {} virtual void GlowSlot11() {}
    virtual void GlowSlot12() {} virtual void GlowSlot13() {}
    virtual void GlowSlot14() {} virtual void GlowSlot15() {}
    virtual void GlowSlot16() {}
    virtual void ReleaseGlowObject(void* pObj); // slot 17 (+0x88)
};
extern IGlowResourceSystem* g_pGlowResourceSystem; // src: server.dll:0x1254468

class IEnvTimeOfDaySystem {
public:
    virtual void EnvSlot0() {}  virtual void EnvSlot1() {}
    virtual void EnvSlot2() {}  virtual void EnvSlot3() {}
    virtual void EnvSlot4() {}  virtual void EnvSlot5() {}
    virtual void EnvSlot6() {}  virtual void EnvSlot7() {}
    virtual void EnvSlot8() {}  virtual void EnvSlot9() {}
    virtual void EnvSlot10() {} virtual void EnvSlot11() {}
    virtual void EnvSlot12() {} virtual void EnvSlot13() {}
    virtual void ReleaseTimeHandle(void* pHandle); // slot 14 (+0x70)
};
extern IEnvTimeOfDaySystem* g_pEnvTimeOfDaySystem; // src: server.dll:0x125e668

class IItemPhysicsWorld {
public:
    virtual void PhysSlot0() {}   virtual void PhysSlot1() {}   virtual void PhysSlot2() {}   virtual void PhysSlot3() {}
    virtual void PhysSlot4() {}   virtual void PhysSlot5() {}   virtual void PhysSlot6() {}   virtual void PhysSlot7() {}
    virtual void PhysSlot8() {}   virtual void PhysSlot9() {}   virtual void PhysSlot10() {}  virtual void PhysSlot11() {}
    virtual void PhysSlot12() {}  virtual void PhysSlot13() {}  virtual void PhysSlot14() {}  virtual void PhysSlot15() {}
    virtual void PhysSlot16() {}  virtual void PhysSlot17() {}  virtual void PhysSlot18() {}  virtual void PhysSlot19() {}
    virtual void PhysSlot20() {}  virtual void PhysSlot21() {}  virtual void PhysSlot22() {}  virtual void PhysSlot23() {}
    virtual void PhysSlot24() {}  virtual void PhysSlot25() {}  virtual void PhysSlot26() {}  virtual void PhysSlot27() {}
    virtual void PhysSlot28() {}  virtual void PhysSlot29() {}  virtual void PhysSlot30() {}  virtual void PhysSlot31() {}
    virtual void PhysSlot32() {}  virtual void PhysSlot33() {}  virtual void PhysSlot34() {}  virtual void PhysSlot35() {}
    virtual void PhysSlot36() {}  virtual void PhysSlot37() {}  virtual void PhysSlot38() {}  virtual void PhysSlot39() {}
    virtual void PhysSlot40() {}  virtual void PhysSlot41() {}  virtual void PhysSlot42() {}  virtual void PhysSlot43() {}
    virtual void PhysSlot44() {}  virtual void PhysSlot45() {}  virtual void PhysSlot46() {}  virtual void PhysSlot47() {}
    virtual void PhysSlot48() {}  virtual void PhysSlot49() {}  virtual void PhysSlot50() {}  virtual void PhysSlot51() {}
    virtual void PhysSlot52() {}  virtual void PhysSlot53() {}  virtual void PhysSlot54() {}  virtual void PhysSlot55() {}
    virtual void PhysSlot56() {}  virtual void PhysSlot57() {}  virtual void PhysSlot58() {}  virtual void PhysSlot59() {}
    virtual void PhysSlot60() {}  virtual void PhysSlot61() {}  virtual void PhysSlot62() {}  virtual void PhysSlot63() {}
    virtual void PhysSlot64() {}  virtual void PhysSlot65() {}  virtual void PhysSlot66() {}  virtual void PhysSlot67() {}
    virtual void PhysSlot68() {}  virtual void PhysSlot69() {}  virtual void PhysSlot70() {}  virtual void PhysSlot71() {}
    virtual void PhysSlot72() {}  virtual void PhysSlot73() {}  virtual void PhysSlot74() {}  virtual void PhysSlot75() {}
    virtual void PhysSlot76() {}  virtual void PhysSlot77() {}  virtual void PhysSlot78() {}  virtual void PhysSlot79() {}
    virtual void PhysSlot80() {}  virtual void PhysSlot81() {}  virtual void PhysSlot82() {}  virtual void PhysSlot83() {}
    virtual void PhysSlot84() {}  virtual void PhysSlot85() {}  virtual void PhysSlot86() {}  virtual void PhysSlot87() {}
    virtual void PhysSlot88() {}  virtual void PhysSlot89() {}  virtual void PhysSlot90() {}  virtual void PhysSlot91() {}
    virtual void PhysSlot92() {}  virtual void PhysSlot93() {}  virtual void PhysSlot94() {}  virtual void PhysSlot95() {}
    virtual void PhysSlot96() {}  virtual void PhysSlot97() {}  virtual void PhysSlot98() {}  virtual void PhysSlot99() {}
    virtual void PhysSlot100() {} virtual void PhysSlot101() {} virtual void PhysSlot102() {} virtual void PhysSlot103() {}
    virtual void PhysSlot104() {} virtual void PhysSlot105() {} virtual void PhysSlot106() {} virtual void PhysSlot107() {}
    virtual void PhysSlot108() {} virtual void PhysSlot109() {} virtual void PhysSlot110() {} virtual void PhysSlot111() {}
    virtual void PhysSlot112() {} virtual void PhysSlot113() {} virtual void PhysSlot114() {} virtual void PhysSlot115() {}
    virtual void DestroyItemObject(void* pObj); // slot 116 (+0x3a0)
};

struct CItemPhysWorldHolder {
    uint64_t m_ullReserved;
    IItemPhysicsWorld* m_pPhysWorld; // +0x08
};

class CPhysicsWorldManager {
public:
    CItemPhysWorldHolder* GetWorld(uint32_t nWorldIdx, uint32_t nWorldGroup); // src: server.dll:0x3f7e90
};
extern CPhysicsWorldManager* g_pPhysicsWorldManager; // src: server.dll:0x125e688

struct CItemEntityIdentity {
    uint32_t m_aIdentityFields[13]; // +0x00..+0x33
    uint32_t m_nWorldGroupId;       // +0x34
};
static_assert(offsetof(CItemEntityIdentity, m_nWorldGroupId) == 0x34, "m_nWorldGroupId");

class CCollisionProperty {
public:
    virtual void CollisionSlot0() {}
    virtual ~CCollisionProperty() {}
    uint64_t m_aCollisionFields[(0xa8 - 8) / 8];
};
static_assert(sizeof(CCollisionProperty) == 0xa8, "CCollisionProperty size");

class CGlowProperty {
public:
    virtual void GlowPropSlot0() {}
    virtual ~CGlowProperty() {
        if (m_bGlowing) {
            m_bGlowing = false;
        }
        void* pObjB = m_pGlowObjB;
        m_pGlowObjB = nullptr;
        if (pObjB) {
            g_pGlowResourceSystem->ReleaseGlowObject(pObjB);
        }
        void* pObjA = m_pGlowObjA;
        m_pGlowObjA = nullptr;
        if (pObjA) {
            g_pGlowResourceSystem->ReleaseGlowObject(pObjA);
        }
    }

    uint64_t m_aGlowPrefix[3];
    void* m_pGlowObjA;
    void* m_pGlowObjB;
    uint64_t m_aGlowMid[2];
    bool m_bGlowFlag40;
    bool m_bGlowing;
    uint64_t m_aGlowExtra[2];
};

class CBaseEntity {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; }
    virtual ~CBaseEntity(); // src: server.dll:0x7d01c0

    uint64_t m_ullEntityHeader;       // +0x08
    CItemEntityIdentity* m_pEntity;   // +0x10
    uint64_t m_ullEntityLink;         // +0x18
    uint32_t m_nWorldIndex;           // +0x20
    uint32_t m_nEntityFlags;          // +0x24
    uint64_t m_aBaseFields[(0x440 - 0x28) / 8];
};
static_assert(offsetof(CBaseEntity, m_pEntity) == 0x10, "m_pEntity");
static_assert(offsetof(CBaseEntity, m_nWorldIndex) == 0x20, "m_nWorldIndex");
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

class CBaseModelEntity : public CBaseEntity {
public:
    virtual ~CBaseModelEntity() {}

    uint64_t m_aModelPrefix[(0x4a8 - 0x440) / 8];
    CCollisionProperty m_Collision;
    CGlowProperty m_Glow;
    uint64_t m_aModelSuffix[(0x638 - 0x5a8) / 8];
};
static_assert(sizeof(CBaseModelEntity) == 0x638, "CBaseModelEntity size");

class CBaseAnimating {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; }
    virtual ~CBaseAnimating(); // src: server.dll:0x430b80

    uint64_t m_ullEntityHeader;       // +0x08
    CItemEntityIdentity* m_pEntity;   // +0x10
    uint64_t m_ullEntityLink;         // +0x18
    uint32_t m_nWorldIndex;           // +0x20
    uint32_t m_nEntityFlags;          // +0x24
    uint64_t m_aAnimFields[(0x7a0 - 0x28) / 8];
};
static_assert(sizeof(CBaseAnimating) == 0x7a0, "CBaseAnimating size");

class CBaseProp : public CBaseAnimating {
public:
    uint64_t m_aAnimPropExt[(0x7e0 - 0x7a0) / 8];
};
static_assert(sizeof(CBaseProp) == 0x7e0, "CBaseProp size");

class IBreakableWithPropData {
public:
    virtual void PropDataSlot0() {}
};

class CDefaultPlayerPickupVPhysics {
public:
    virtual void PickupSlot0() {}
};

// ============================================================================
// 1. server.dll:0x70c1b0 (472 B) — CBreakableProp::~CBreakableProp()
// ============================================================================
class CBreakableProp : public CBaseProp,
                       public IBreakableWithPropData,
                       public CDefaultPlayerPickupVPhysics {
public:
    CEntityIOOutput m_OnBreak;                // +0x7f0
    CEntityIOOutput m_OnHealthChanged;        // +0x818
    CEntityIOOutput m_OnTakeDamage;           // +0x840
    uint64_t m_aPropMid[(0x8f0 - 0x868) / 8]; // +0x868..+0x8ef
    CEntityIOOutput m_OnStartDeath;           // +0x8f0
    CEntityIOOutput m_OnMotionEnabled;        // +0x918
    CEntityIOOutput m_OnAwakened;             // +0x940
    CEntityIOOutput m_OnAwake;                // +0x968
    CEntityIOOutput m_OnAsleep;               // +0x990
    uint64_t m_aPropEnd[(0x9d8 - 0x9b8) / 8]; // +0x9b8..+0x9d7

    virtual ~CBreakableProp() = default;
};
static_assert(offsetof(CBreakableProp, m_OnBreak) == 0x7f0, "CBreakableProp::m_OnBreak");
static_assert(offsetof(CBreakableProp, m_OnStartDeath) == 0x8f0, "CBreakableProp::m_OnStartDeath");
static_assert(sizeof(CBreakableProp) == 0x9d8, "CBreakableProp size");

class CBreakablePropExt : public CBaseProp,
                          public IBreakableWithPropData,
                          public CDefaultPlayerPickupVPhysics {
public:
    virtual ~CBreakablePropExt(); // src: server.dll:0x70c1b0
    uint64_t m_aBreakableBody[(0x9d8 - 0x7f0) / 8];
};
static_assert(sizeof(CBreakablePropExt) == 0x9d8, "CBreakablePropExt size");

// ============================================================================
// 2. server.dll:0x9244d0 (631 B) — CPhysicsProp::~CPhysicsProp()
// ============================================================================
class CPhysicsProp : public CBreakablePropExt {
public:
    uint64_t m_ullPhysPropHeader;          // +0x9d8
    CEntityIOOutput m_OnMotionEnabled;     // +0x9e0
    CEntityIOOutput m_OnAwakened;          // +0xa08
    CEntityIOOutput m_OnAwake;             // +0xa30
    CEntityIOOutput m_OnAsleep;            // +0xa58
    CEntityIOOutput m_OnPlayerUse;         // +0xa80
    CEntityIOOutput m_OnOutOfWorld;        // +0xaa8
    CEntityIOOutput m_OnPlayerPickup;      // +0xad0
    CEntityIOOutput m_OnPhysGunPickup;     // +0xaf8
    CEntityIOOutput m_OnPhysGunPunt;       // +0xb20
    CEntityIOOutput m_OnPhysGunOnlyPickup; // +0xb48
    CEntityIOOutput m_OnPhysGunDrop;       // +0xb70

    virtual ~CPhysicsProp() = default;
};
static_assert(offsetof(CPhysicsProp, m_OnMotionEnabled) == 0x9e0, "CPhysicsProp::m_OnMotionEnabled");

// ============================================================================
// 3. server.dll:0x7194b0 (368 B) — CDynamicProp::~CDynamicProp()
// ============================================================================
struct CDynamicPropHelper {
    uint64_t m_aHelperFields[4];
};
static_assert(sizeof(CDynamicPropHelper) == 0x20, "CDynamicPropHelper size");

class CDynamicProp : public CBreakablePropExt {
public:
    CEntityIOOutput m_pOutputAnimBegun;      // +0x9d8
    CEntityIOOutput m_pOutputAnimOver;       // +0xa00
    CEntityIOOutput m_pOutputAnimLoopCycle;  // +0xa28
    CEntityIOOutput m_OnAnimReachedStart;    // +0xa50
    CEntityIOOutput m_OnAnimReachedEnd;      // +0xa78
    uint64_t m_aDynMid[(0xad8 - 0xaa0) / 8]; // +0xaa0..+0xad7
    CDynamicPropHelper* m_pHelper;           // +0xad8

    virtual ~CDynamicProp();
};
static_assert(offsetof(CDynamicProp, m_pOutputAnimBegun) == 0x9d8, "CDynamicProp::m_pOutputAnimBegun");
static_assert(offsetof(CDynamicProp, m_pHelper) == 0xad8, "CDynamicProp::m_pHelper");

CDynamicProp::~CDynamicProp()
{
    delete m_pHelper;
}

// ============================================================================
// 4. server.dll:0x9126e0 (366 B) — CPointAngularVelocitySensor::~CPointAngularVelocitySensor()
// ============================================================================
class CPointAngularVelocitySensor : public CBaseEntity {
public:
    uint64_t m_aSensorPrefix[(0x478 - 0x440) / 8];  // +0x440..+0x477
    CEntityOutputTemplate<float> m_AngularVelocity; // +0x478
    CEntityIOOutput m_OnGreaterThan;                // +0x4a0
    CEntityIOOutput m_OnGreaterThanOrEqualTo;       // +0x4c8
    CEntityIOOutput m_OnLessThan;                   // +0x4f0
    CEntityIOOutput m_OnLessThanOrEqualTo;          // +0x518
    CEntityIOOutput m_OnEqualTo;                    // +0x540

    virtual ~CPointAngularVelocitySensor() = default;
};
static_assert(offsetof(CPointAngularVelocitySensor, m_AngularVelocity) == 0x478, "m_AngularVelocity");

// ============================================================================
// 5. server.dll:0x8665b0 (250 B) — CGunTarget::`scalar deleting destructor'
// ============================================================================
class CGunTarget : public CBaseModelEntity {
public:
    uint64_t m_aGunTargetPrefix[(0x6c0 - 0x638) / 8]; // +0x638..+0x6bf
    CEntityIOOutput m_OnDeath;                        // +0x6c0..+0x6e7

    virtual ~CGunTarget() = default;
};
static_assert(offsetof(CGunTarget, m_OnDeath) == 0x6c0, "CGunTarget::m_OnDeath");
static_assert(sizeof(CGunTarget) == 0x6e8, "CGunTarget size");

// ============================================================================
// 6. server.dll:0x442210 (639 B) — CPhysBox::~CPhysBox()
// ============================================================================
class CBreakableBase {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; }
    virtual ~CBreakableBase(); // src: server.dll:0x43c500

    uint64_t m_aBreakableFields[(0x738 - 8) / 8];
};
static_assert(sizeof(CBreakableBase) == 0x738, "CBreakableBase size");

class CPhysBox : public CBreakableBase {
public:
    CEntityIOOutput m_OnDamaged;        // +0x738
    CEntityIOOutput m_OnAwakened;       // +0x760
    CEntityIOOutput m_OnMotionEnabled;  // +0x788
    CEntityIOOutput m_OnPlayerUse;      // +0x7b0
    CEntityIOOutput m_OnStartTouch;     // +0x7d8
    CEntityIOOutput m_OnEndTouch;       // +0x800
    CEntityIOOutput m_OnPhysGunPickup;  // +0x828
    CEntityIOOutput m_OnPhysGunPunt;    // +0x850
    CEntityIOOutput m_OnPhysGunDrop;    // +0x878
    uint64_t m_ullPhysBoxLink;          // +0x8a0
    CUtlVector<int32_t> m_vecTouchList; // +0x8a8

    virtual ~CPhysBox() = default;
};
static_assert(offsetof(CPhysBox, m_OnDamaged) == 0x738, "CPhysBox::m_OnDamaged");
static_assert(offsetof(CPhysBox, m_vecTouchList) == 0x8a8, "CPhysBox::m_vecTouchList");

// ============================================================================
// 7. server.dll:0x3a36f0 (604 B) — CBaseButton::~CBaseButton()
// ============================================================================
class CBaseButton : public CBaseModelEntity {
public:
    uint64_t m_aButtonPrefix[(0x6d0 - 0x638) / 8]; // +0x638..+0x6cf
    CEntityIOOutput m_OnDamaged;                   // +0x6d0
    CEntityIOOutput m_OnPressed;                   // +0x6f8
    CEntityIOOutput m_OnUseLocked;                 // +0x720
    CEntityIOOutput m_OnIn;                        // +0x748
    CEntityIOOutput m_OnOut;                       // +0x770
    CEntityIOOutput m_OnUse;                       // +0x798
    CUtlVector<int32_t> m_vecTouchingEntities;     // +0x7c0

    virtual ~CBaseButton() = default;
};
static_assert(offsetof(CBaseButton, m_OnDamaged) == 0x6d0, "CBaseButton::m_OnDamaged");
static_assert(offsetof(CBaseButton, m_vecTouchingEntities) == 0x7c0, "CBaseButton::m_vecTouchingEntities");

// ============================================================================
// 8. server.dll:0x872bf0 (353 B) — CItem::~CItem()
// ============================================================================
class CItem : public CBaseAnimating, public CDefaultPlayerPickupVPhysics {
public:
    CEntityIOOutput m_OnPlayerTouch;          // +0x7a8
    uint64_t m_ullItemLink;                   // +0x7d0
    CEntityIOOutput m_OnCacheInteraction;     // +0x7d8
    CEntityIOOutput m_OnGlovePulled;          // +0x800
    CEntityIOOutput m_OnPlayerPickup;         // +0x828
    uint64_t m_aItemMid[(0x870 - 0x850) / 8]; // +0x850..+0x86f
    void* m_pItemPhysObj;                     // +0x870

    virtual ~CItem();
};
static_assert(offsetof(CItem, m_OnPlayerTouch) == 0x7a8, "CItem::m_OnPlayerTouch");
static_assert(offsetof(CItem, m_pItemPhysObj) == 0x870, "CItem::m_pItemPhysObj");

CItem::~CItem()
{
    if (m_pItemPhysObj) {
        uint32_t nWorldGroup = m_pEntity ? m_pEntity->m_nWorldGroupId : 0;
        CItemPhysWorldHolder* pHolder = g_pPhysicsWorldManager->GetWorld(m_nWorldIndex, nWorldGroup);
        pHolder->m_pPhysWorld->DestroyItemObject(m_pItemPhysObj);
        m_pItemPhysObj = nullptr;
    }
}

// ============================================================================
// 9. server.dll:0x3bce50 (893 B) — CEnvTimeOfDay2::~CEnvTimeOfDay2()
// ============================================================================
class CTimeOfDayDynamicKeys {
public:
    virtual ~CTimeOfDayDynamicKeys() {}
    uint64_t m_aDynKeyFields[(0x88 - 8) / 8];
};
static_assert(sizeof(CTimeOfDayDynamicKeys) == 0x88, "CTimeOfDayDynamicKeys size");

class CTimeOfDayDynamicValues {
public:
    virtual ~CTimeOfDayDynamicValues() {}
    uint64_t m_aValueFields[(0x118 - 8) / 8];
};
static_assert(sizeof(CTimeOfDayDynamicValues) == 0x118, "CTimeOfDayDynamicValues size");

struct CEnvTimeOfDayTimer {
    uint64_t m_aTimerFields[2];
};
static_assert(sizeof(CEnvTimeOfDayTimer) == 0x10, "CEnvTimeOfDayTimer size");

class CEnvTimeOfDayTimerPtr {
public:
    ~CEnvTimeOfDayTimerPtr() {
        delete m_pTimer;
    }
    CEnvTimeOfDayTimer* m_pTimer;
};

class CEnvTimeOfDayMap {
public:
    void ClearEntries(); // src: server.dll:0x3c0dd0
    ~CEnvTimeOfDayMap() {
        ClearEntries();
        if (m_pBuffer) {
            g_pMemAlloc->Free(m_pBuffer);
            m_pBuffer = nullptr;
        }
        m_ullCountAndCap = 0;
    }

    uint64_t m_ullCountAndCap;
    void* m_pBuffer;
    uint64_t m_aMapExtra[2];
};
static_assert(sizeof(CEnvTimeOfDayMap) == 0x20, "CEnvTimeOfDayMap size");

class CEnvTimeOfDayController {
public:
    ~CEnvTimeOfDayController(); // src: server.dll:0x3ba3a0
    uint64_t m_aCtrlFields[(0x4b0) / 8];
};

class CEnvTimeOfDayHandle {
public:
    ~CEnvTimeOfDayHandle() {
        if (m_pHandle) {
            g_pEnvTimeOfDaySystem->ReleaseTimeHandle(m_pHandle);
            m_pHandle = nullptr;
        }
    }
    void* m_pHandle;
};

class CEnvTimeOfDay2 : public CBaseEntity {
public:
    CEntityIOOutput m_OnDawn;                               // +0x440
    CEntityIOOutput m_OnMorning;                            // +0x468
    CEntityIOOutput m_OnMidday;                             // +0x490
    CEntityIOOutput m_OnAfternoon;                          // +0x4b8
    CEntityIOOutput m_OnDusk;                               // +0x4e0
    CEntityIOOutput m_OnEvening;                            // +0x508
    CEntityIOOutput m_OnMidnight;                           // +0x530
    CEntityIOOutput m_OnNight;                              // +0x558
    CEntityIOOutput m_OnTimeChanged;                        // +0x580
    CEntityIOOutput m_OnPaused;                             // +0x5a8
    CEntityIOOutput m_OnUnpaused;                           // +0x5d0
    CEntityIOOutput m_OnCycleComplete;                      // +0x5f8
    CTimeOfDayDynamicKeys m_DynamicKeys;                    // +0x620..+0x6a7
    CUtlVectorFixed<CTimeOfDayDynamicValues, 9> m_KeyArray; // +0x6a8..+0x1087
    uint64_t m_ullTimerGap;                                 // +0x1088
    CEnvTimeOfDayTimerPtr m_pTimer;                         // +0x1090..+0x1097
    uint64_t m_aPreMapFields[5];                            // +0x1098..+0x10bf
    CEnvTimeOfDayMap m_KeyMap;                              // +0x10c0..+0x10df
    CEnvTimeOfDayController m_Controller;                   // +0x10e0..+0x158f
    CEnvTimeOfDayHandle m_EnvTimeHandle;                    // +0x1590

    virtual ~CEnvTimeOfDay2();

    uint8_t m_aUnnamedTail[0x15b0 - 0x1598]; // +0x1598; src: size passed to operator delete at server.dll:0x3bce10
};
static_assert(offsetof(CEnvTimeOfDay2, m_DynamicKeys) == 0x620, "m_DynamicKeys");
static_assert(offsetof(CEnvTimeOfDay2, m_KeyArray) == 0x6a8, "m_KeyArray");
static_assert(offsetof(CEnvTimeOfDay2, m_pTimer) == 0x1090, "m_pTimer");
static_assert(offsetof(CEnvTimeOfDay2, m_KeyMap) == 0x10c0, "m_KeyMap");
static_assert(offsetof(CEnvTimeOfDay2, m_Controller) == 0x10e0, "m_Controller");
static_assert(offsetof(CEnvTimeOfDay2, m_EnvTimeHandle) == 0x1590, "m_EnvTimeHandle");

CEnvTimeOfDay2::~CEnvTimeOfDay2() {}

void ConstructWave23Entities(void* pMem)
{
    new (pMem) CBreakableProp();
    new (pMem) CPhysicsProp();
    new (pMem) CPointAngularVelocitySensor();
    new (pMem) CGunTarget();
    new (pMem) CPhysBox();
    new (pMem) CBaseButton();
}
