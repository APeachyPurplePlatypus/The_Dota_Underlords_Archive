// src: client.dll SchemaClassOps Batch 5 P1 (4 canonical 14.29.30148 funcs = 2,448 B):
//      0x69ab00 SchemaClassBindingNoCopyOpsWithFieldTypes<CDACGameConstants> (720 B)
//      0x291660 SchemaVirtualClassOpsWithFieldTypes<C_PostProcessingVolume> (584 B)
//      0x87dc80 SchemaVirtualClassOpsWithFieldTypes<C_PointWorldText> (524 B)
//      0x307660 SchemaVirtualClassOpsWithFieldTypes<C_BasePropDoor> (620 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/networkvar.h"
#include "source2/schemasystem/schema_class_binding.h"
#include "source2/tier1/utlvector.h"

template <typename T>
struct CSchemaUtlVectorManipulator5 : public ISchemaCollectionManipulator {
    int GetCount(void*) override;
    void* GetElement(void*, int) override;
    void Swap(void*, int, int) override;
    void InsertBefore(void*, int, int) override;
    void RemoveMultiple(void*, int, int) override;
    void SetCount(void*, int) override;
    static CSchemaUtlVectorManipulator5<T> s_Manipulator;
};

template <typename T>
void* SchemaClassBindingNoCopyOpsWithFieldTypes(int nOp, void* pDst, const void* pSrc)
{
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;
        T::Schema_RegisterFieldTypes(pScope);
        return pDst;
    }
    case 2:
        return SchemaClassNew<T>();
    case 3:
        SchemaClassDelete(static_cast<T*>(pDst));
        return reinterpret_cast<void*>(1);
    case 4:
        return SchemaClassConstruct<T>(pDst);
    case 5:
        SchemaClassDestruct(static_cast<T*>(pDst));
        return reinterpret_cast<void*>(1);
    case 6:
        return SchemaGetClassBinding(&SchemaClassBindingStorage<T>::s_Binding);
    }
    return nullptr;
}

// ============================================================================
// 1. client.dll:0x69ab00 (720 B) — CDACGameConstants
// ============================================================================
namespace google {
namespace protobuf {
class Closure {
public:
    virtual ~Closure(); // src: client.dll:0x996ec0 (base dtor resets vptr)
    virtual void Run() = 0;
};

typedef int64_t ProtobufOnceType;
void GoogleOnceInitImpl(ProtobufOnceType* once, Closure* closure); // src: client.dll:0x9bea60

namespace internal {
class FunctionClosure0 : public Closure {
public:
    typedef void (*FunctionType)();
    FunctionClosure0(FunctionType function, bool self_deleting)
        : function_(function), self_deleting_(self_deleting) {}
    ~FunctionClosure0() override; // src: client.dll:0x996ec0
    void Run() override;
private:
    FunctionType function_;
    bool self_deleting_;
};
} // namespace internal

inline void GoogleOnceInit(ProtobufOnceType* once, void (*init_func)()) {
    // volatile: protobuf GoogleOnceInit performs an atomic/relaxed load of *once
    ProtobufOnceType state = *static_cast<const volatile ProtobufOnceType*>(once);
    if (state != 2) {
        internal::FunctionClosure0 closure(init_func, false);
        GoogleOnceInitImpl(once, &closure);
    }
}
} // namespace protobuf
} // namespace google

struct TierChancePerHeroRank {
    int32_t m_aChances[5];
};
static_assert(sizeof(TierChancePerHeroRank) == 0x14, "TierChancePerHeroRank size");

struct ProtoHasBits5 {
    uint32_t m_aBits[1];
    ProtoHasBits5() { m_aBits[0] = 0; }
};

class CMsgGameModeSettings {
public:
    virtual void* ProtoSlot0() { return nullptr; }

    static CMsgGameModeSettings s_DefaultInstance;               // src: client.dll:0x11388d0
    static google::protobuf::ProtobufOnceType s_InitOnce;        // src: client.dll:0x118ac00
    static void InitDefaultInstance();                           // src: client.dll:0x42fe50

    uint64_t m_pInternalMetadata; // +0x08
    ProtoHasBits5 m_HasBits;      // +0x10
    int32_t m_nCachedSize;        // +0x14
    uint64_t m_ullReserved;       // +0x18
    int32_t m_nExtraState;        // +0x20

    inline CMsgGameModeSettings()
        : m_pInternalMetadata(0)
    {
        if (this != &s_DefaultInstance) {
            // volatile: protobuf GoogleOnceInit performs an atomic/relaxed load of s_InitOnce
            google::protobuf::ProtobufOnceType state =
                *static_cast<const volatile google::protobuf::ProtobufOnceType*>(&s_InitOnce); // volatile: protobuf GoogleOnceInit atomic load
            if (state != 2) {
                google::protobuf::internal::FunctionClosure0 closure(&InitDefaultInstance, false);
                google::protobuf::GoogleOnceInitImpl(&s_InitOnce, &closure);
            }
        }
        m_nCachedSize = 0;
        m_nExtraState = 0;
    }
};
static_assert(sizeof(CMsgGameModeSettings) == 0x28, "CMsgGameModeSettings size");

class CDACGameConstants {
public:
    CMsgGameModeSettings m_msgGameModeSettings;               // +0x00..+0x27
    CUtlVector<int32_t> m_vecPlayerExperienceTable;           // +0x28..+0x3f
    CUtlVector<TierChancePerHeroRank> m_vecUnitTierOddsTable; // +0x40..+0x57
    int32_t m_nExperiencePurchaseGoldCost;                    // +0x58
    int32_t m_nExperiencePurchaseAmount;                      // +0x5c
    int32_t m_nMaxInterestGoldAmount;                         // +0x60
    int32_t m_nInterestGoldDivisor;                           // +0x64
    bool m_bDoesWinMatterForItemRewards;                      // +0x68
    bool m_bHasNeutralRounds;                                 // +0x69
    CUtlVector<int32_t> m_vecLootRoundNumbers;                // +0x70..+0x87
    int32_t m_nUnderlordSelectionRound;                       // +0x88
    float m_flKillMultiplier;                                 // +0x8c
    uint32_t m_unPresitgeLevel;                               // +0x90

    CDACGameConstants()
        : m_nExperiencePurchaseGoldCost(0)
        , m_nExperiencePurchaseAmount(0)
        , m_nMaxInterestGoldAmount(0)
        , m_nInterestGoldDivisor(1)
        , m_bDoesWinMatterForItemRewards(false)
        , m_bHasNeutralRounds(false)
        , m_flKillMultiplier(1.0f)
        , m_unPresitgeLevel(0)
    {}

    ~CDACGameConstants(); // src: client.dll:0x69a450

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct GameModeSettingsFieldTag {};
        struct TierOddsFieldTag {};
        SchemaAtomicTypeStorage<GameModeSettingsFieldTag>::s_pType =
            pScope->FindType_Atomic("CMsgGameModeSettings", 0x28, 8);
        CSchemaType* pTierType = pScope->FindType_DeclaredClass("TierChancePerHeroRank");
        SchemaAtomicTypeStorage<TierOddsFieldTag>::s_pType = pScope->FindType_AtomicCollectionOfT(
            "CUtlVector", 0x18, 8, 0x14, pTierType,
            &CSchemaUtlVectorManipulator5<TierChancePerHeroRank>::s_Manipulator);
    }
};
static_assert(sizeof(CDACGameConstants) == 0x98, "CDACGameConstants size");

// ============================================================================
// Common Entity MI base for client entities (vptrs at +0x00, +0x38, +0x40)
// ============================================================================
struct IClientEntitySub1 {
    virtual void Sub1Slot0();
};
struct IClientEntitySub2 {
    virtual void Sub2Slot0();
};

class C_BaseModelEntity5 {
public:
    C_BaseModelEntity5(); // src: client.dll:0x5fe360
    virtual void* Schema_DynamicBinding(); // slot 0
    virtual ~C_BaseModelEntity5();         // slot 1
    uint64_t m_aModelPrefix[6];            // +0x08..+0x37
};
static_assert(sizeof(C_BaseModelEntity5) == 0x38, "C_BaseModelEntity5 size");

class C_BaseEntityMI5 : public C_BaseModelEntity5, public IClientEntitySub1, public IClientEntitySub2 {
public:
    C_BaseEntityMI5() {}
    uint64_t m_aBodyFields[(0x6e8 - 0x48) / 8]; // +0x48..+0x6e7
};
static_assert(sizeof(C_BaseEntityMI5) == 0x6e8, "C_BaseEntityMI5 size");

// ============================================================================
// 2. client.dll:0x291660 (584 B) — C_PostProcessingVolume
// ============================================================================
struct IPostProcessSub {
    virtual void PostSubSlot0();
    bool m_bActive; // +0x08
    IPostProcessSub() : m_bActive(false) {}
};
static_assert(sizeof(IPostProcessSub) == 0x10, "IPostProcessSub size");

class C_PostProcessingVolume : public C_BaseEntityMI5 {
public:
    bool m_bDisabled;                         // +0x6e8
    bool m_bClientSidePredicted;              // +0x6e9
    IPostProcessSub m_PostSub;                // +0x6f0..+0x6ff
    uint64_t m_hPostSettings;                 // +0x700
    float m_flFadeDuration;                   // +0x708
    float m_flMinLogExposure;                 // +0x70c
    float m_flMaxLogExposure;                 // +0x710
    float m_flMinExposure;                    // +0x714
    float m_flMaxExposure;                    // +0x718
    float m_flExposureCompensation;           // +0x71c
    float m_flExposureFadeSpeedUp;            // +0x720
    float m_flExposureFadeSpeedDown;          // +0x724
    bool m_bMaster;                           // +0x728
    bool m_bExposureControl;                  // +0x729

    C_PostProcessingVolume()
        : m_bDisabled(false)
        , m_bClientSidePredicted(false)
        , m_flFadeDuration(0.0f)
        , m_flMinLogExposure(0.0f)
        , m_flMaxLogExposure(0.0f)
        , m_flMinExposure(0.0f)
        , m_flMaxExposure(0.0f)
        , m_flExposureCompensation(0.0f)
        , m_flExposureFadeSpeedUp(0.0f)
        , m_flExposureFadeSpeedDown(0.0f)
        , m_bMaster(false)
        , m_bExposureControl(false)
    {
        // Note: shipped zeroes +0x708..+0x729 before setting m_hPostSettings (+0x700)
        // and overwriting m_flMinExposure / m_flMaxExposure to -1.0f.
        m_hPostSettings = 0;
        m_flMinExposure = -1.0f;
        m_flMaxExposure = -1.0f;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct PostSettingsFieldTag {};
        CSchemaType* pResType =
            pScope->FindType_DeclaredClass("InfoForResourceTypeCPostProcessingResource");
        SchemaAtomicTypeStorage<PostSettingsFieldTag>::s_pType =
            pScope->FindType_AtomicT("CStrongHandle", 8, 8, pResType);
    }
};
static_assert(sizeof(C_PostProcessingVolume) == 0x730, "C_PostProcessingVolume size");

// ============================================================================
// 3. client.dll:0x87dc80 (524 B) — C_PointWorldText
// ============================================================================
class C_PointWorldText : public C_BaseEntityMI5 {
public:
    uint64_t m_nBaseTail;            // +0x6e8
    bool m_bForceRecreateNextUpdate; // +0x6f0
    int32_t m_nTextFlags;            // +0x6f4
    uint64_t m_pTextHandle;          // +0x6f8
    char m_messageText[512];         // +0x700..+0x8ff
    char m_FontName[64];             // +0x900..+0x93f
    bool m_bEnabled;                 // +0x940
    bool m_bFullbright;              // +0x941
    float m_flWorldUnitsPerPx;       // +0x944
    float m_flFontSize;              // +0x948
    float m_flDepthOffset;           // +0x94c
    uint32_t m_Color;                // +0x950
    int32_t m_nJustifyHorizontal;    // +0x954
    int32_t m_nJustifyVertical;      // +0x958
    int32_t m_nReorientMode;         // +0x95c

    C_PointWorldText()
        : m_pTextHandle(0)
        , m_bEnabled(false)
        , m_bFullbright(false)
        , m_flDepthOffset(0.125f)
        , m_nJustifyHorizontal(0)
        , m_nJustifyVertical(0)
        , m_nReorientMode(0)
    {
        m_bForceRecreateNextUpdate = false;
        m_nTextFlags = 0;
        m_flWorldUnitsPerPx = 0.0f;
        m_flFontSize = 0.0f;
        m_Color = 0;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct JustifyHFieldTag {};
        struct JustifyVFieldTag {};
        struct ReorientFieldTag {};
        SchemaAtomicTypeStorage<JustifyHFieldTag>::s_pType =
            pScope->FindType_DeclaredEnum("PointWorldTextJustifyHorizontal_t");
        SchemaAtomicTypeStorage<JustifyVFieldTag>::s_pType =
            pScope->FindType_DeclaredEnum("PointWorldTextJustifyVertical_t");
        SchemaAtomicTypeStorage<ReorientFieldTag>::s_pType =
            pScope->FindType_DeclaredEnum("PointWorldTextReorientMode_t");
    }
};
static_assert(sizeof(C_PointWorldText) == 0x960, "C_PointWorldText size");

// ============================================================================
// 4. client.dll:0x307660 (620 B) — C_BasePropDoor
// ============================================================================
struct IDoorSub1 { virtual void DoorSub1Slot0(); };
struct IDoorSub2 { virtual void DoorSub2Slot0(); };
struct IDoorSub3 { virtual void DoorSub3Slot0(); };

class C_DynamicProp5 {
public:
    C_DynamicProp5(); // src: client.dll:0x6e3a30
    virtual void* Schema_DynamicBinding();
    virtual ~C_DynamicProp5();
    uint64_t m_aPropPrefix[6]; // +0x08..+0x37
};
static_assert(sizeof(C_DynamicProp5) == 0x38, "C_DynamicProp5 size");

class C_DynamicPropMI5 : public C_DynamicProp5, public IClientEntitySub1, public IClientEntitySub2 {
public:
    uint64_t m_aPropBody1[(0x8d8 - 0x48) / 8];
};
static_assert(sizeof(C_DynamicPropMI5) == 0x8d8, "C_DynamicPropMI5 size");

class C_DynamicPropDoorBase : public C_DynamicPropMI5, public IDoorSub1 {
public:
    uint64_t m_aPropBody2[(0xb18 - 0x8e0) / 8]; // +0x8e0..+0xb17
    IDoorSub2 m_DoorSub2;                       // +0xb18
    IDoorSub3 m_DoorSub3;                       // +0xb20
    bool m_bDoorActive;                         // +0xb28

    C_DynamicPropDoorBase() : m_bDoorActive(false) {}
};

class C_BasePropDoor : public C_DynamicPropDoorBase {
public:
    alignas(8) uint32_t m_eDoorState;           // +0xb30
    bool m_modelChanged;                        // +0xb34
    bool m_bLocked;                             // +0xb35
    float m_closedPosition[3];                  // +0xb38..+0xb43
    float m_closedAngles[3];                    // +0xb44..+0xb4f
    uint32_t m_hMaster;                         // +0xb50
    float m_vWhereToSetLightingOrigin[3];       // +0xb54..+0xb5f

    C_BasePropDoor()
        : m_eDoorState(0)
        , m_modelChanged(false)
        , m_bLocked(false)
        , m_hMaster(0xffffffff)
    {
        m_closedPosition[1] = 0.0f;
        m_closedPosition[2] = 0.0f;
        m_closedPosition[0] = 0.0f;
        m_closedAngles[0] = 0.0f;
        m_closedAngles[1] = 0.0f;
        m_closedAngles[2] = 0.0f;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct DoorStateFieldTag {};
        struct MasterDoorFieldTag {};
        SchemaAtomicTypeStorage<DoorStateFieldTag>::s_pType =
            pScope->FindType_DeclaredEnum("DoorState_t");
        CSchemaType* pDoorType = pScope->FindType_DeclaredClass("C_BasePropDoor");
        SchemaAtomicTypeStorage<MasterDoorFieldTag>::s_pType =
            pScope->FindType_AtomicT("CHandle", 4, 4, pDoorType);
    }
};
static_assert(sizeof(C_BasePropDoor) == 0xb60, "C_BasePropDoor size");

template void* SchemaClassBindingNoCopyOpsWithFieldTypes<CDACGameConstants>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_PostProcessingVolume>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_PointWorldText>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_BasePropDoor>(int, void*, const void*);
