// src: server.dll SchemaVirtualClassOpsWithFieldTypes Wave 12 (10 canonical 14.29.30148 funcs = 5,372 B):
//      0x39d650 SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Jull_BarrelsOfFun> (656 B)
//      0x4472d0 SchemaVirtualClassOpsWithFieldTypes<CEnvSoundscape> (652 B)
//      0x44a0c0 SchemaVirtualClassOpsWithFieldTypes<CTriggerLerpObject> (636 B)
//      0x444690 SchemaVirtualClassOpsWithFieldTypes<CPointTemplate> (592 B)
//      0x0bb560 SchemaVirtualClassOpsWithFieldTypes<CDACPlayerItemSlots> (548 B)
//      0x4427b0 SchemaVirtualClassOpsWithFieldTypes<CPhysMagnet> (524 B)
//      0x899220 SchemaVirtualClassOpsWithFieldTypes<CBaseMoveBehavior> (460 B)
//      0x44bde0 SchemaVirtualClassOpsWithFieldTypes<CInfoDynamicShadowHint> (444 B)
//      0x889bf0 SchemaVirtualClassOpsWithFieldTypes<CMathColorBlend> (432 B)
//      0x3de090 SchemaVirtualClassOpsWithFieldTypes<CPoseController> (428 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include <stddef.h>
#include <stdint.h>

#include "source2/entity_io.h"
#include "source2/schemasystem/schema_class_binding.h"
#include "source2/tier1/utlhashmaplarge.h"
#include "source2/tier1/utlvector.h"
#include "source2/server_phys_magnet_objects.h"

class Color {
public:
    uint32_t m_rgba;
    Color() : m_rgba(0) {}
};
static_assert(sizeof(Color) == 4, "Color size");

struct Int8ZeroInit {
    int8_t m_Val;
    Int8ZeroInit() : m_Val(0) {}
};

struct FloatOneInit {
    float m_Val;
    FloatOneInit() : m_Val(1.0f) {}
};

struct BoolFalseInit {
    bool m_Val;
    BoolFalseInit() : m_Val(false) {}
};

struct QwordZeroInit {
    uint32_t m_a;
    uint32_t m_b;
    QwordZeroInit() : m_a(0), m_b(0) {}
};

struct CUtlSymbolLargeInit {
    const char* m_pString;
    CUtlSymbolLargeInit() : m_pString(nullptr) {}
};

struct CHandleInit {
    int32_t m_Index;
    CHandleInit() : m_Index(-1) {}
};

// ============================================================================
// Base entity hierarchies
// ============================================================================
class CBaseEntityW12 {
public:
    CBaseEntityW12(); // src: server.dll:0x7cfa00
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseEntityW12() {}                              // slot 1 (+0x08)

    uint64_t m_aBaseFields[(0x440 - 8) / 8];
};
static_assert(sizeof(CBaseEntityW12) == 0x440, "CBaseEntityW12 size");

class CBaseAnimatingW12 {
public:
    CBaseAnimatingW12(); // src: server.dll:0x6f1f50
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseAnimatingW12() {}                           // slot 1 (+0x08)

    uint64_t m_aAnimFields[(0x7a0 - 8) / 8];
};
static_assert(sizeof(CBaseAnimatingW12) == 0x7a0, "CBaseAnimatingW12 size");

class CBaseTriggerW12 {
public:
    CBaseTriggerW12(); // src: server.dll:0x96f050
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CBaseTriggerW12() {}                             // slot 1 (+0x08)

    uint64_t m_aTriggerFields[(0x7e0 - 8) / 8];
};
static_assert(sizeof(CBaseTriggerW12) == 0x7e0, "CBaseTriggerW12 size");

class CDAC_Ability {
public:
    CDAC_Ability(); // src: server.dll:0x0c9360
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual ~CDAC_Ability() {}                                // slot 1 (+0x08)

    uint64_t m_aAbilityBase[(0x538 - 8) / 8];
};
static_assert(sizeof(CDAC_Ability) == 0x538, "CDAC_Ability size");

// ============================================================================
// 1. server.dll:0x39d650 (656 B) — CDAC_Ability_Jull_BarrelsOfFun
// ============================================================================
class CDAC_Ability_Jull_BarrelsOfFun : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecA; // +0x538
    CUtlVector<int32_t> m_vecB; // +0x550
    CUtlVector<int32_t> m_vecC; // +0x568
    CUtlVector<int32_t> m_vecD; // +0x580
    CUtlVector<int32_t> m_vecE; // +0x598
    CUtlVector<int32_t> m_vecF; // +0x5b0
    CUtlVector<int32_t> m_vecG; // +0x5c8

    CDAC_Ability_Jull_BarrelsOfFun() = default;

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pIntType = pScope->FindType_DeclaredBuiltin(SCHEMA_BUILTIN_TYPE_INT32);
        SchemaClassFieldStorage<CDAC_Ability_Jull_BarrelsOfFun>::s_Fields[0].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<int32_t>), alignof(CUtlVector<int32_t>),
                sizeof(int32_t), pIntType,
                &CSchemaUtlVectorManipulator<CUtlVector<int32_t>, int32_t>::s_Manipulator);
    }
};
static_assert(sizeof(CDAC_Ability_Jull_BarrelsOfFun) == 0x5e0, "CDAC_Ability_Jull_BarrelsOfFun size");

// ============================================================================
// 2. server.dll:0x4472d0 (652 B) — CEnvSoundscape
// ============================================================================
class CEnvSoundscape : public CBaseEntityW12 {
public:
    CEntityIOOutput m_OnPlay;               // +0x440..+0x467
    float m_flRadius;                       // +0x468
    int32_t m_nSoundscapeIndex;             // +0x46c
    CUtlSymbolLargeInit m_soundscapeName;   // +0x470 (re-zeroed in ctor body)
    int32_t m_nSoundscapeEntityListId;      // +0x478
    int32_t m_nSoundEventHash;              // +0x47c
    CUtlSymbolLargeInit m_positionNames[8]; // +0x480..+0x4bf
    CHandleInit m_hProxySoundscape;         // +0x4c0
    bool m_bDisabled;                       // +0x4c4

    CEnvSoundscape()
    {
        m_soundscapeName.m_pString = nullptr;
        m_nSoundscapeEntityListId = -1;
        m_nSoundEventHash = -1;
        m_bDisabled = false;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pSymType = pScope->FindType_Atomic("CUtlSymbolLarge", 8, 8);
        SchemaClassFieldStorage<CEnvSoundscape>::s_Fields[0].m_pSchemaType =
            pScope->FindType_FixedArray(pSymType, 8, 8, 8);
        CSchemaType* pClsType = pScope->FindType_DeclaredClass("CEnvSoundscape");
        SchemaClassFieldStorage<CEnvSoundscape>::s_Fields[1].m_pSchemaType =
            pScope->FindType_AtomicT("CHandle", 4, 4, pClsType);
    }
};
static_assert(sizeof(CEnvSoundscape) == 0x4c8, "CEnvSoundscape size");

// ============================================================================
// 3. server.dll:0x44a0c0 (636 B) — CTriggerLerpObject
// ============================================================================
struct lerpdata_t {
    uint32_t m_aFields[0x34 / 4];
};
static_assert(sizeof(lerpdata_t) == 0x34, "lerpdata_t size");

class CTriggerLerpObject : public CBaseTriggerW12 {
public:
    const char* m_iszLerpTarget = nullptr;       // +0x7e0
    int32_t m_hLerpTarget = -1;                  // +0x7e8
    int32_t m_nUninitTarget;                     // +0x7ec
    const char* m_iszLerpTargetAttach = nullptr; // +0x7f0
    int8_t m_hLerpTargetAttachment = 0;          // +0x7f8
    float m_flLerpDuration = 1.0f;               // +0x7fc
    bool m_bLerpRestoreMoveType = false;         // +0x800
    bool m_bSingleLerpObject = false;            // +0x801
    CUtlVector<lerpdata_t> m_vecLerpingObjects;  // +0x808..+0x81f
    CUtlSymbolLargeInit m_iszLerpEffect;         // +0x820
    CUtlSymbolLargeInit m_iszLerpSound;          // +0x828
    CEntityIOOutput m_OnLerpStarted;             // +0x830..+0x857
    CEntityIOOutput m_OnLerpFinished;            // +0x858..+0x87f

    CTriggerLerpObject() = default;

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pLerpType = pScope->FindType_DeclaredClass("lerpdata_t");
        SchemaClassFieldStorage<CTriggerLerpObject>::s_Fields[0].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<lerpdata_t>), alignof(CUtlVector<lerpdata_t>),
                sizeof(lerpdata_t), pLerpType,
                &CSchemaUtlVectorManipulator<CUtlVector<lerpdata_t>, lerpdata_t>::s_Manipulator);
    }
};
static_assert(sizeof(CTriggerLerpObject) == 0x880, "CTriggerLerpObject size");

// ============================================================================
// 4. server.dll:0x444690 (592 B) — CPointTemplate
// ============================================================================
class CPointTemplate : public CBaseEntityW12 {
public:
    CUtlSymbolLargeInit m_iszWorldName;       // +0x440
    CUtlSymbolLargeInit m_iszSource2Name;     // +0x448
    CUtlSymbolLargeInit m_iszEntityFilter;    // +0x450
    int32_t m_nClientOnlyEntityBehavior;      // +0x458
    bool m_bTimeoutEnabled;                   // +0x45c
    CEntityIOOutput m_OnEntitySpawned;        // +0x460..+0x487
    int32_t m_nOwnerSpawnGroupType;           // +0x488
    QwordZeroInit m_timeoutAndFlags;          // +0x48c..+0x493
    int32_t m_nReserved;                      // +0x494
    CUtlSymbolLargeInit m_pTemplateCallbackA; // +0x498
    CUtlSymbolLargeInit m_pTemplateCallbackB; // +0x4a0
    CUtlVector<uint32_t> m_vecCreatedIds;     // +0x4a8..+0x4bf
    uint64_t m_pSpawnCallbackA;               // +0x4c0
    uint64_t m_pSpawnCallbackB;               // +0x4c8

    CPointTemplate()
        : m_bTimeoutEnabled(false)
    {
        m_nClientOnlyEntityBehavior = 0;
        m_nOwnerSpawnGroupType = 0;
        m_pSpawnCallbackA = 0;
        m_pSpawnCallbackB = 0;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CPointTemplate>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredEnum("PointTemplateClientOnlyEntityBehavior_t");
        SchemaClassFieldStorage<CPointTemplate>::s_Fields[1].m_pSchemaType =
            pScope->FindType_DeclaredEnum("PointTemplateOwnerSpawnGroupType_t");
    }
};
static_assert(sizeof(CPointTemplate) == 0x4d0, "CPointTemplate size");

// ============================================================================
// 5. server.dll:0x0bb560 (548 B) — CDACPlayerItemSlots
// ============================================================================
struct DACItemSlot {
    uint64_t m_aSlotData[2];
};
static_assert(sizeof(DACItemSlot) == 0x10, "DACItemSlot size");

class CDACPlayerItemSlotsBase {
public:
    virtual void* Schema_DynamicBinding() { return nullptr; } // slot 0
    virtual void SaveToKV3(void*) {}                          // slot 1
    virtual void LoadFromKV3(void*) {}                        // slot 2
    virtual ~CDACPlayerItemSlotsBase() {}                     // slot 3 (+0x18)

    CUtlVector<DACItemSlot> m_vecItemSlots;       // +0x08..+0x1f
};
static_assert(sizeof(CDACPlayerItemSlotsBase) == 0x20, "CDACPlayerItemSlotsBase size");

class CDACPlayerItemSlots : public CDACPlayerItemSlotsBase {
public:
    CUtlVector<uint32_t> m_vecAssignedUnits;      // +0x20..+0x37
    CUtlHashMapLarge<uint32_t, int32_t> m_mapIds; // +0x38..+0x8f

    CDACPlayerItemSlots() = default;

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pSlotType = pScope->FindType_DeclaredClass("DACItemSlot");
        SchemaClassFieldStorage<CDACPlayerItemSlots>::s_Fields[0].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<DACItemSlot>), alignof(CUtlVector<DACItemSlot>),
                sizeof(DACItemSlot), pSlotType,
                &CSchemaUtlVectorManipulator<CUtlVector<DACItemSlot>, DACItemSlot>::s_Manipulator);
    }
};
static_assert(sizeof(CDACPlayerItemSlots) == 0x90, "CDACPlayerItemSlots size");

// ============================================================================
// 6. server.dll:0x4427b0 (524 B) — CPhysMagnet
// ============================================================================
class CPhysMagnet : public CBaseAnimatingW12 {
public:
    CEntityIOOutput m_OnMagnetAttach;                // +0x7a0..+0x7c7
    CEntityIOOutput m_OnMagnetDetach;                // +0x7c8..+0x7ef
    float m_massScale;                               // +0x7f0
    float m_radius;                                  // +0x7f4
    float m_NextSuckTime;                            // +0x7f8
    int32_t m_iMaxObjectsAttached;                   // +0x7fc
    CUtlVector<magnetted_objects_t> m_MagnettedEntities; // +0x800..+0x817
    uint64_t m_pConstraintGroup;                     // +0x818
    float m_flSuckRadius;                            // +0x820
    float m_flOverrideMass;                          // +0x824
    int32_t m_nAttachedCount;                        // +0x828
    bool m_bActive;                                  // +0x82c

    CPhysMagnet()
    {
        m_radius = 0.0f;
        m_NextSuckTime = 0.0f;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pObjType = pScope->FindType_DeclaredClass("magnetted_objects_t");
        SchemaClassFieldStorage<CPhysMagnet>::s_Fields[0].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<magnetted_objects_t>),
                alignof(CUtlVector<magnetted_objects_t>), sizeof(magnetted_objects_t), pObjType,
                &CSchemaUtlVectorManipulator<CUtlVector<magnetted_objects_t>, magnetted_objects_t>::s_Manipulator);
    }
};
static_assert(sizeof(CPhysMagnet) == 0x830, "CPhysMagnet size");

// ============================================================================
// 7. server.dll:0x899220 (460 B) — CBaseMoveBehavior
// ============================================================================
class CPathKeyFrame;
class CBaseMoveBehavior : public CBaseEntityW12 {
public:
    uint64_t m_aMovePre[5];     // +0x440..+0x467
    CPathKeyFrame* m_pNextKey;  // +0x468
    uint64_t m_aMovePost[12];   // +0x470..+0x4cf

    CBaseMoveBehavior()
        : m_pNextKey(nullptr)
    {}

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pT0 = pScope->FindType_DeclaredClass("CPathKeyFrame");
        SchemaClassFieldStorage<CBaseMoveBehavior>::s_Fields[0].m_pSchemaType = pScope->FindType_Ptr(pT0);
        CSchemaType* pT1 = pScope->FindType_DeclaredClass("CPathKeyFrame");
        SchemaClassFieldStorage<CBaseMoveBehavior>::s_Fields[1].m_pSchemaType = pScope->FindType_Ptr(pT1);
        CSchemaType* pT2 = pScope->FindType_DeclaredClass("CPathKeyFrame");
        SchemaClassFieldStorage<CBaseMoveBehavior>::s_Fields[2].m_pSchemaType = pScope->FindType_Ptr(pT2);
        CSchemaType* pT3 = pScope->FindType_DeclaredClass("CPathKeyFrame");
        SchemaClassFieldStorage<CBaseMoveBehavior>::s_Fields[3].m_pSchemaType = pScope->FindType_Ptr(pT3);
    }
};
static_assert(sizeof(CBaseMoveBehavior) == 0x4d0, "CBaseMoveBehavior size");

// ============================================================================
// 8. server.dll:0x44bde0 (444 B) — CInfoDynamicShadowHint
// ============================================================================
class CInfoDynamicShadowHint : public CBaseEntityW12 {
public:
    bool m_bDisabled;         // +0x440
    float m_flRange;          // +0x444
    int32_t m_nImportance;    // +0x448
    int32_t m_nLightChoice;   // +0x44c
    int32_t m_hLight;         // +0x450

    CInfoDynamicShadowHint()
        : m_bDisabled(false)
        , m_flRange(0.0f)
        , m_nImportance(0)
        , m_nLightChoice(0)
    {
        m_hLight = -1;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pHintType = pScope->FindType_DeclaredClass("CInfoDynamicShadowHint");
        CSchemaType* pHintPtrType = pScope->FindType_Ptr(pHintType);
        SchemaClassFieldStorage<CInfoDynamicShadowHint>::s_Fields[0].m_pSchemaType =
            pScope->FindType_AtomicCollectionOfT(
                "CUtlVector", sizeof(CUtlVector<CInfoDynamicShadowHint*>),
                alignof(CUtlVector<CInfoDynamicShadowHint*>), sizeof(CInfoDynamicShadowHint*), pHintPtrType,
                &CSchemaUtlVectorManipulator<CUtlVector<CInfoDynamicShadowHint*>, CInfoDynamicShadowHint*>::s_Manipulator);
    }
};
static_assert(sizeof(CInfoDynamicShadowHint) == 0x458, "CInfoDynamicShadowHint size");

// ============================================================================
// 9. server.dll:0x889bf0 (432 B) — CMathColorBlend
// ============================================================================
class CMathColorBlend : public CBaseEntityW12 {
public:
    float m_flInMin;                         // +0x440
    float m_flInMax;                         // +0x444
    Color m_OutColor1;                       // +0x448
    Color m_OutColor2;                       // +0x44c
    CEntityOutputTemplate<Color> m_OutValue; // +0x450..+0x477

    CMathColorBlend() = default;

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        CSchemaType* pColorType = pScope->FindType_Atomic("Color", 4, 1);
        SchemaClassFieldStorage<CMathColorBlend>::s_Fields[0].m_pSchemaType =
            pScope->FindType_AtomicT("CEntityOutputTemplate", 0x28, 8, pColorType);
    }
};
static_assert(sizeof(CMathColorBlend) == 0x478, "CMathColorBlend size");

// ============================================================================
// 10. server.dll:0x3de090 (428 B) — CPoseController
// ============================================================================
class CPoseController : public CBaseEntityW12 {
public:
    BoolFalseInit m_bPoseValueParity;     // +0x440
    QwordZeroInit m_fPoseValueAndInterp;  // +0x444..+0x44b
    BoolFalseInit m_bInterpolationWrap;   // +0x44c
    QwordZeroInit m_fCycleAndFMod;        // +0x450..+0x457
    QwordZeroInit m_fFModTimeAndRate;     // +0x458..+0x45f
    int32_t m_fFModAmplitude = 0;         // +0x460
    CHandleInit m_hProps[4];              // +0x464..+0x473
    int32_t m_chPoseIndex[3];             // +0x474..+0x47f (uninit)
    CUtlSymbolLargeInit m_iszPropName;    // +0x480
    CUtlSymbolLargeInit m_iszPoseName;    // +0x488

    CPoseController() = default;

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope) {
        SchemaClassFieldStorage<CPoseController>::s_Fields[0].m_pSchemaType =
            pScope->FindType_DeclaredEnum("PoseController_FModType_t");
    }
};
static_assert(sizeof(CPoseController) == 0x490, "CPoseController size");

template void* SchemaVirtualClassOpsWithFieldTypes<CDAC_Ability_Jull_BarrelsOfFun>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CEnvSoundscape>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CTriggerLerpObject>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CPointTemplate>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CDACPlayerItemSlots>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CPhysMagnet>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CBaseMoveBehavior>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CInfoDynamicShadowHint>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CMathColorBlend>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<CPoseController>(int, void*, const void*);
