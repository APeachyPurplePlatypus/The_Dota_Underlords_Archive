// src: client.dll SchemaClassOps Batch 5 P3 (exact RTTI MI base names + final close fixes):
//      0x62ee20 SchemaVirtualClassOpsWithFieldTypes<C_DAC_Reward_Preview> (520 B)
//      0x87dc80 SchemaVirtualClassOpsWithFieldTypes<C_PointWorldText> (524 B)
//      0x307660 SchemaVirtualClassOpsWithFieldTypes<C_BasePropDoor> (620 B)
//      0x291660 SchemaVirtualClassOpsWithFieldTypes<C_PostProcessingVolume> (584 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/schemasystem/schema_class_binding.h"

// Exact RTTI MI base interfaces
class IPredictionCopyable { public: virtual void PredictionCopyStub(); };
class IParticlePropertyOuter { public: virtual void ParticlePropertyStub(); };
class IBreakableWithPropData { public: virtual void BreakableStub(); };
class ISceneObjectController { public: virtual void SceneObjStub(); };
class CGameEventListener {
public:
    virtual void FireGameEvent(void* pEvent);
    bool m_bRegisteredForEvents; // +0x08
    CGameEventListener() : m_bRegisteredForEvents(false) {}
};
static_assert(sizeof(CGameEventListener) == 0x10, "CGameEventListener size");

// ============================================================================
// 1. client.dll:0x62ee20 (520 B) — C_DAC_Reward_Preview
// ============================================================================
struct SceneUtlString {
    char* m_pString;
    SceneUtlString() : m_pString(nullptr) {}
    void Set(const char* pValue); // src: client.dll:0xbf6550
};
struct SceneHandle {
    uint32_t m_Index;
    SceneHandle() : m_Index(0xffffffff) {}
};
struct SceneListHeader {
    void* m_pHead;
    void* m_pTail;
    void* m_pAux;
    SceneListHeader* m_pSelf;
    SceneListHeader() : m_pHead(nullptr), m_pTail(nullptr), m_pAux(nullptr), m_pSelf(this) {}
};

class C_BaseAnimating {
public:
    C_BaseAnimating(); // src: client.dll:0x5e5320
    virtual void* Schema_DynamicBinding();
    virtual ~C_BaseAnimating();
    uint64_t m_aPrefix[6];
};
static_assert(sizeof(C_BaseAnimating) == 0x38, "C_BaseAnimating size");

class C_BaseAnimatingMI : public C_BaseAnimating, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    uint64_t m_aBody[(0x898 - 0x48) / 8];
};
static_assert(sizeof(C_BaseAnimatingMI) == 0x898, "C_BaseAnimatingMI size");

class C_DAC_Reward_Preview : public C_BaseAnimatingMI {
public:
    SceneHandle m_hSceneRef;       // +0x898
    int32_t m_nSceneState;         // +0x89c
    uint64_t m_aSceneMid[3];       // +0x8a0..+0x8b7
    SceneUtlString m_sSceneName;   // +0x8b8
    SceneListHeader m_EventList;   // +0x8c0..+0x8df
    uint64_t m_aScenePost[3];      // +0x8e0..+0x8f7
    uint32_t m_nSceneFlags;        // +0x8f8
    bool m_bSceneActive;           // +0x8fc

    C_DAC_Reward_Preview()
        : m_nSceneState(0)
    {
        m_sSceneName.Set(nullptr);
        m_bSceneActive = false;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct SceneHandleTag {};
        CSchemaType* pSceneCls = pScope->FindType_DeclaredClass("C_SceneEntity");
        SchemaAtomicTypeStorage<SceneHandleTag>::s_pType =
            pScope->FindType_AtomicT("CHandle", 4, 4, pSceneCls);
    }
};
static_assert(sizeof(C_DAC_Reward_Preview) == 0x900, "C_DAC_Reward_Preview size");

// ============================================================================
// 2. client.dll:0x87dc80 (524 B) — C_PointWorldText
// ============================================================================
class C_BaseModelEntity {
public:
    C_BaseModelEntity(); // src: client.dll:0x5fe360
    virtual void* Schema_DynamicBinding();
    virtual ~C_BaseModelEntity();
    uint64_t m_aPrefix[6];
};
static_assert(sizeof(C_BaseModelEntity) == 0x38, "C_BaseModelEntity size");

class C_BaseModelEntityMI : public C_BaseModelEntity, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    uint64_t m_aBody[(0x6e8 - 0x48) / 8];
};
static_assert(sizeof(C_BaseModelEntityMI) == 0x6e8, "C_BaseModelEntityMI size");

struct WorldTextColor {
    uint32_t m_rgba;
    WorldTextColor() : m_rgba(0) {}
};

class C_PointWorldText : public C_BaseModelEntityMI {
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
    WorldTextColor m_Color;          // +0x950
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
// 3. client.dll:0x307660 (620 B) — C_BasePropDoor
// ============================================================================
class C_DynamicProp {
public:
    C_DynamicProp(); // src: client.dll:0x6e3a30
    virtual void* Schema_DynamicBinding();
    virtual ~C_DynamicProp();
    uint64_t m_aPrefix[6];
};
static_assert(sizeof(C_DynamicProp) == 0x38, "C_DynamicProp size");

class C_DynamicPropMI : public C_DynamicProp, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    uint64_t m_aBody1[(0x8d8 - 0x48) / 8];
};
static_assert(sizeof(C_DynamicPropMI) == 0x8d8, "C_DynamicPropMI size");

class C_BasePropDoor : public C_DynamicPropMI, public IBreakableWithPropData {
public:
    uint64_t m_aBody2[(0xb18 - 0x8e0) / 8]; // +0x8e0..+0xb17
    ISceneObjectController m_SceneCtrl;     // +0xb18
    CGameEventListener m_EventListener;     // +0xb20..+0xb2f
    uint32_t m_eDoorState;                  // +0xb30
    bool m_modelChanged;                    // +0xb34
    bool m_bLocked;                         // +0xb35
    float m_closedPosition[3];              // +0xb38..+0xb43
    float m_closedAngles[3];                // +0xb44..+0xb4f
    uint32_t m_hMaster;                     // +0xb50
    float m_vWhereToSetLightingOrigin[3];   // +0xb54..+0xb5f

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

// ============================================================================
// 4. client.dll:0x291660 (584 B) — C_PostProcessingVolume
// ============================================================================
struct PostExposureFloat {
    float m_flVal;
    PostExposureFloat() : m_flVal(0.0f) {}
    PostExposureFloat& operator=(float v) { m_flVal = v; return *this; }
};

class C_PostProcessingVolume : public C_BaseModelEntityMI {
public:
    bool m_bDisabled;                         // +0x6e8
    bool m_bClientSidePredicted;              // +0x6e9
    CGameEventListener m_EventListener;       // +0x6f0..+0x6ff
    uint64_t m_hPostSettings;                 // +0x700
    float m_flFadeDuration;                   // +0x708
    float m_flMinLogExposure;                 // +0x70c
    float m_flMaxLogExposure;                 // +0x710
    PostExposureFloat m_flMinExposure;        // +0x714
    PostExposureFloat m_flMaxExposure;        // +0x718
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
        , m_flExposureCompensation(0.0f)
        , m_flExposureFadeSpeedUp(0.0f)
        , m_flExposureFadeSpeedDown(0.0f)
        , m_bMaster(false)
        , m_bExposureControl(false)
    {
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

template void* SchemaVirtualClassOpsWithFieldTypes<C_DAC_Reward_Preview>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_PointWorldText>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_BasePropDoor>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_PostProcessingVolume>(int, void*, const void*);
