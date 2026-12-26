// src: server.dll Entity Destructors Wave 22 (7 canonical 14.29.30148 funcs = 4,375 B):
//      0x848d60 CGameUI::~CGameUI (1,002 B)
//      0x87b8a0 CLogicNPCCounter::~CLogicNPCCounter (906 B)
//      0x09cbe0 CBaseClientUIEntity::~CBaseClientUIEntity (712 B)
//      0x87dff0 CLogicAuto::~CLogicAuto (578 B)
//      0x90ce10 CPointValueRemapper::~CPointValueRemapper (533 B)
//      0x88a290 CMathCounter::~CMathCounter (366 B)
//      0x43c500 CBreakable::~CBreakable (278 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define SOURCE2_NO_GLOBAL_DELETE
#include <new>
#include <stddef.h>
#include <stdint.h>

#include "source2/entity_io.h"
#include "source2/tier1/utlvector.h"

// ============================================================================
// Base classes with exact destructor semantics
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

class CCollisionProperty {
public:
    virtual void CollisionSlot0() {}
    virtual ~CCollisionProperty() {} // resets vtable to ??_7CCollisionProperty@@6B@ (0xf084a0)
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

    uint64_t m_aGlowPrefix[3]; // +0x08..+0x1f
    void* m_pGlowObjA;         // +0x20 (+0x570 in CBaseModelEntity)
    void* m_pGlowObjB;         // +0x28 (+0x578 in CBaseModelEntity)
    uint64_t m_aGlowMid[2];    // +0x30..+0x3f
    bool m_bGlowFlag40;        // +0x40
    bool m_bGlowing;           // +0x41 (+0x591 in CBaseModelEntity)
    uint64_t m_aGlowExtra[2];  // +0x48..+0x57
};
static_assert(offsetof(CGlowProperty, m_pGlowObjA) == 0x20, "CGlowProperty::m_pGlowObjA");
static_assert(offsetof(CGlowProperty, m_bGlowing) == 0x41, "CGlowProperty::m_bGlowing");

class CBaseEntity {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseEntity();                                   // slot 1: server.dll:0x7d01c0

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntity) == 0x440, "CBaseEntity size");

class CBaseModelEntity : public CBaseEntity {
public:
    virtual ~CBaseModelEntity() {} // inlines ~CGlowProperty + ~CCollisionProperty + tail-jmp ~CBaseEntity

    uint64_t m_aModelPrefix[(0x4a8 - 0x440) / 8]; // +0x440..+0x4a7
    CCollisionProperty m_Collision;               // +0x4a8..+0x54f
    CGlowProperty m_Glow;                         // +0x550..+0x5a7
    uint64_t m_aModelSuffix[(0x638 - 0x5a8) / 8]; // +0x5a8..+0x637
};
static_assert(offsetof(CBaseModelEntity, m_Collision) == 0x4a8, "m_Collision");
static_assert(offsetof(CBaseModelEntity, m_Glow) == 0x550, "m_Glow");
static_assert(sizeof(CBaseModelEntity) == 0x638, "CBaseModelEntity size");

// ============================================================================
// 1. server.dll:0x848d60 (1,002 B) — CGameUI::~CGameUI()
// ============================================================================
class CGameUI : public CBaseEntity {
public:
    uint64_t m_ullHeader;                         // +0x440
    CEntityIOOutput m_OnPlayerOn;                 // +0x448
    CEntityIOOutput m_OnPlayerOff;                // +0x470
    CEntityIOOutput m_OnPressedMoveLeft;          // +0x498
    CEntityIOOutput m_OnPressedMoveRight;         // +0x4c0
    CEntityIOOutput m_OnPressedForward;           // +0x4e8
    CEntityIOOutput m_OnPressedBack;              // +0x510
    CEntityIOOutput m_OnPressedAttack;            // +0x538
    CEntityIOOutput m_OnPressedAttack2;           // +0x560
    CEntityIOOutput m_OnUnpressedMoveLeft;        // +0x588
    CEntityIOOutput m_OnUnpressedMoveRight;       // +0x5b0
    CEntityIOOutput m_OnUnpressedForward;         // +0x5d8
    CEntityIOOutput m_OnUnpressedBack;            // +0x600
    CEntityIOOutput m_OnUnpressedAttack;          // +0x628
    CEntityIOOutput m_OnUnpressedAttack2;         // +0x650
    CEntityOutputTemplate<float> m_XAxis;         // +0x678
    CEntityOutputTemplate<float> m_YAxis;         // +0x6a0
    CEntityOutputTemplate<float> m_AttackAxis;    // +0x6c8
    CEntityOutputTemplate<float> m_AttackAxis2;   // +0x6f0

    virtual ~CGameUI() = default;

    uint8_t m_aUnnamedTail[0x728 - 0x718]; // +0x718; src: size passed to operator delete at server.dll:0x848d20
};

// ============================================================================
// 2. server.dll:0x87b8a0 (906 B) — CLogicNPCCounter::~CLogicNPCCounter()
// ============================================================================
class CLogicNPCCounter : public CBaseEntity {
public:
    CEntityIOOutput m_OnMinCountAll;                  // +0x440
    CEntityIOOutput m_OnMaxCountAll;                  // +0x468
    CEntityOutputTemplate<float> m_OnFactorAll;       // +0x490
    CEntityOutputTemplate<float> m_OnMinPlayerDistAll;// +0x4b8
    CEntityIOOutput m_OnMinCount_1;                   // +0x4e0
    CEntityIOOutput m_OnMaxCount_1;                   // +0x508
    CEntityOutputTemplate<float> m_OnFactor_1;        // +0x530
    CEntityOutputTemplate<float> m_OnMinPlayerDist_1; // +0x558
    CEntityIOOutput m_OnMinCount_2;                   // +0x580
    CEntityIOOutput m_OnMaxCount_2;                   // +0x5a8
    CEntityOutputTemplate<float> m_OnFactor_2;        // +0x5d0
    CEntityOutputTemplate<float> m_OnMinPlayerDist_2; // +0x5f8
    CEntityIOOutput m_OnMinCount_3;                   // +0x620
    CEntityIOOutput m_OnMaxCount_3;                   // +0x648
    CEntityOutputTemplate<float> m_OnFactor_3;        // +0x670
    CEntityOutputTemplate<float> m_OnMinPlayerDist_3; // +0x698

    virtual ~CLogicNPCCounter();

    uint8_t m_aUnnamedTail[0x780 - 0x6c0]; // +0x6c0; src: size passed to operator delete at server.dll:0x87b860
};

CLogicNPCCounter::~CLogicNPCCounter() {}

// ============================================================================
// 3. server.dll:0x09cbe0 (712 B) — CBaseClientUIEntity::~CBaseClientUIEntity()
// ============================================================================
class CBaseClientUIEntity : public CBaseModelEntity {
public:
    uint64_t m_aClientUIFields[4];       // +0x638..+0x657
    CEntityIOOutput m_CustomOutput0;     // +0x658
    CEntityIOOutput m_CustomOutput1;     // +0x680
    CEntityIOOutput m_CustomOutput2;     // +0x6a8
    CEntityIOOutput m_CustomOutput3;     // +0x6d0
    CEntityIOOutput m_CustomOutput4;     // +0x6f8
    CEntityIOOutput m_CustomOutput5;     // +0x720
    CEntityIOOutput m_CustomOutput6;     // +0x748
    CEntityIOOutput m_CustomOutput7;     // +0x770
    CEntityIOOutput m_CustomOutput8;     // +0x798
    CEntityIOOutput m_CustomOutput9;     // +0x7c0

    virtual ~CBaseClientUIEntity();
};

CBaseClientUIEntity::~CBaseClientUIEntity() {}

// ============================================================================
// 4. server.dll:0x87dff0 (578 B) — CLogicAuto::~CLogicAuto()
// ============================================================================
class CLogicAuto : public CBaseEntity {
public:
    CEntityIOOutput m_OnMapSpawn;           // +0x440
    CEntityIOOutput m_OnNewGame;            // +0x468
    CEntityIOOutput m_OnLoadGame;           // +0x490
    CEntityIOOutput m_OnMapTransition;      // +0x4b8
    CEntityIOOutput m_OnBackgroundMap;      // +0x4e0
    CEntityIOOutput m_OnMultiNewMap;        // +0x508
    CEntityIOOutput m_OnMultiNewRound;      // +0x530
    CEntityIOOutput m_OnDemoMapSpawn;       // +0x558
    CEntityIOOutput m_OnVREnabled;          // +0x580
    CEntityIOOutput m_OnVRNotEnabled;       // +0x5a8

    virtual ~CLogicAuto() = default;

    uint8_t m_aUnnamedTail[0x5d8 - 0x5d0]; // +0x5d0; src: size passed to operator delete at server.dll:0x87dfb0
};

// ============================================================================
// 5. server.dll:0x90ce10 (533 B) — CPointValueRemapper::~CPointValueRemapper()
// ============================================================================
class CPointValueRemapper : public CBaseEntity {
public:
    uint64_t m_aRemapperPrefix[(0x498 - 0x440) / 8]; // +0x440..+0x497
    CUtlVector<int32_t> m_vecTargets;                // +0x498..+0x4af
    uint64_t m_aRemapperMid[(0x528 - 0x4b0) / 8];    // +0x4b0..+0x527
    CEntityIOOutput m_OutValue;                      // +0x528
    CEntityIOOutput m_OnReachedValueZero;            // +0x550
    CEntityIOOutput m_OnReachedValueOne;             // +0x578
    CEntityIOOutput m_OnReachedValueCustom;          // +0x5a0
    CEntityIOOutput m_OnEngage;                      // +0x5c8
    CEntityIOOutput m_OnDisengage;                   // +0x5f0
    CEntityIOOutput m_OnChanged;                     // +0x618

    virtual ~CPointValueRemapper() = default;
};
static_assert(offsetof(CPointValueRemapper, m_vecTargets) == 0x498, "m_vecTargets");
static_assert(offsetof(CPointValueRemapper, m_OutValue) == 0x528, "m_OutValue");

// ============================================================================
// 6. server.dll:0x88a290 (366 B) — CMathCounter::~CMathCounter()
// ============================================================================
class CMathCounter : public CBaseEntity {
public:
    uint64_t m_aCounterPrefix[2];                // +0x440..+0x44f
    CEntityOutputTemplate<float> m_OutValue;     // +0x450
    CEntityOutputTemplate<float> m_OnGetValue;   // +0x478
    CEntityIOOutput m_OnHitMin;                  // +0x4a0
    CEntityIOOutput m_OnHitMax;                  // +0x4c8
    CEntityIOOutput m_OnChangedFromMin;          // +0x4f0
    CEntityIOOutput m_OnChangedFromMax;          // +0x518

    virtual ~CMathCounter() = default;
};
static_assert(offsetof(CMathCounter, m_OutValue) == 0x450, "m_OutValue");

// ============================================================================
// 7. server.dll:0x43c500 (278 B) — CBreakable::~CBreakable()
// ============================================================================
class CBreakable : public CBaseModelEntity {
public:
    uint64_t m_aBreakablePrefix[(0x690 - 0x638) / 8]; // +0x638..+0x68f
    CEntityIOOutput m_OnBreak;                        // +0x690..+0x6b7
    CEntityOutputTemplate<float> m_OnHealthChanged;   // +0x6b8..+0x6df

    virtual ~CBreakable() = default;
};
static_assert(offsetof(CBreakable, m_OnBreak) == 0x690, "m_OnBreak");

// Placement-construct classes with defaulted virtual destructors so MSVC emits their
// vtables, scalar deleting destructors, and compiler-generated ??1T@@UEAA@XZ bodies.
void ConstructWave22Entities(void* pMem)
{
    new (pMem) CGameUI();
    new (pMem) CLogicAuto();
    new (pMem) CPointValueRemapper();
    new (pMem) CMathCounter();
    new (pMem) CBreakable();
}
