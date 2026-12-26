// src: client.dll SchemaClassOps Batch 5 P2 (4 canonical 14.29.30148 funcs = 2,156 B):
//      0x888230 SchemaVirtualClassOpsWithFieldTypes<C_PropVRHand> (740 B)
//      0x62ee20 SchemaVirtualClassOpsWithFieldTypes<C_SceneEntity> (520 B)
//      0x934610 SchemaVirtualClassCopyOpsWithFieldTypes<C_EconItemView> (404 B)
//      0x2fa9e0 SchemaVirtualClassCopyOpsWithFieldTypes<C_BaseAnimatingOverlayController> (492 B)
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#define GAME_DLL
#define CLIENT_DLL
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/schemasystem/schema_class_binding.h"

template <typename T>
struct CSchemaUtlVectorManipulator5b : public ISchemaCollectionManipulator {
    int GetCount(void*) override;
    void* GetElement(void*, int) override;
    void Swap(void*, int, int) override;
    void InsertBefore(void*, int, int) override;
    void RemoveMultiple(void*, int, int) override;
    void SetCount(void*, int) override;
    static CSchemaUtlVectorManipulator5b<T> s_Manipulator;
};

template <typename T>
void* SchemaVirtualClassCopyOpsWithFieldTypes(int nOp, void* pDst, const void* pSrc)
{
    switch (nOp) {
    case 0: {
        ISchemaSystemTypeScope* pScope = static_cast<SchemaAtomicBindCtx_t*>(pDst)->m_pTypeScope;
        T::Schema_RegisterFieldTypes(pScope);
        return pDst;
    }
    case 1:
        *static_cast<T*>(pDst) = *static_cast<const T*>(pSrc);
        return pDst;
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
        return static_cast<T*>(pDst)->Schema_DynamicBinding();
    }
    return nullptr;
}

// Exact RTTI MI base interfaces for C_PropHMDAvatar
class IPredictionCopyable { public: virtual void PredictionCopyStub(); };
class IParticlePropertyOuter { public: virtual void ParticlePropertyStub(); };
class IVRFlyListener { public: virtual void VRFlyStub(); };
class IFakeVRMoveListener { public: virtual void FakeVRMoveStub(); };
class IBoneTransformOverride { public: virtual void BoneTransformStub(); };

// ============================================================================
// 1. client.dll:0x888230 (740 B) — C_PropHMDAvatar
// ============================================================================
class C_PropVRTrackedObject {
public:
    C_PropVRTrackedObject(); // src: client.dll:0x88be80
    virtual void* Schema_DynamicBinding();
    virtual ~C_PropVRTrackedObject();
    uint64_t m_aPrefix[6];
};
static_assert(sizeof(C_PropVRTrackedObject) == 0x38, "C_PropVRTrackedObject size");

class C_PropVRTrackedObjectMI5 : public C_PropVRTrackedObject, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    uint64_t m_aBody1[(0x898 - 0x48) / 8];
};
static_assert(sizeof(C_PropVRTrackedObjectMI5) == 0x898, "C_PropVRTrackedObjectMI5 size");

class C_PropHMDAvatar : public C_PropVRTrackedObjectMI5, public IVRFlyListener, public IFakeVRMoveListener, public IBoneTransformOverride {
public:
    uint64_t m_aHandBody[(0x9a0 - 0x8b0) / 8]; // +0x8b0..+0x99f
    uint32_t m_aHandHandles[5];                // +0x9a0..+0x9b3
    bool m_bHandReady;                         // +0x9b4
    uint8_t m_aHandTail[0x9c0 - 0x9b5];        // +0x9b5..+0x9bf

    C_PropHMDAvatar()
    {
        for (int i = 0; i < 5; ++i) {
            m_aHandHandles[i] = 0xffffffff;
        }
        m_bHandReady = false;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct HandBoolArrTag {};
        struct HandFloatArrTag {};
        struct HandHandleArrTag {};
        struct WorldTextHandleTag {};

        CSchemaType* pBool1 = pScope->FindType_DeclaredBuiltin(7);
        SchemaAtomicTypeStorage<HandBoolArrTag>::s_pType =
            pScope->FindType_FixedArray(pBool1, 2, 4, 4);

        CSchemaType* pBool2 = pScope->FindType_DeclaredBuiltin(7);
        SchemaAtomicTypeStorage<HandFloatArrTag>::s_pType =
            pScope->FindType_FixedArray(pBool2, 2, 4, 4);

        CSchemaType* pHandCls = pScope->FindType_DeclaredClass("C_PropVRHand");
        CSchemaType* pHandHandle = pScope->FindType_AtomicT("CHandle", 4, 4, pHandCls);
        SchemaAtomicTypeStorage<HandHandleArrTag>::s_pType =
            pScope->FindType_FixedArray(pHandHandle, 4, 4, 4);

        CSchemaType* pWorldTextCls = pScope->FindType_DeclaredClass("C_PointWorldText");
        SchemaAtomicTypeStorage<WorldTextHandleTag>::s_pType =
            pScope->FindType_AtomicT("CHandle", 4, 4, pWorldTextCls);
    }
};
static_assert(sizeof(C_PropHMDAvatar) == 0x9c0, "C_PropHMDAvatar size");

// ============================================================================
// 2. client.dll:0x62ee20 (520 B) — C_DAC_Reward_Preview (sizeof 0x900)
// ============================================================================
struct SceneUtlString {
    char* m_pString;
    SceneUtlString() : m_pString(nullptr) {}
    void Set(const char* pValue); // src: client.dll:0xbf6550
};
static_assert(sizeof(SceneUtlString) == 8, "SceneUtlString size");

struct SceneListHeader {
    void* m_pHead;
    void* m_pTail;
    void* m_pAux;
    SceneListHeader* m_pSelf;
    SceneListHeader() : m_pHead(nullptr), m_pTail(nullptr), m_pAux(nullptr), m_pSelf(this) {}
};
static_assert(sizeof(SceneListHeader) == 0x20, "SceneListHeader size");

class C_SceneBase5 {
public:
    C_SceneBase5(); // src: client.dll:0x5e5320
    virtual void* Schema_DynamicBinding();
    virtual ~C_SceneBase5();
    uint64_t m_aPrefix[6];
};
static_assert(sizeof(C_SceneBase5) == 0x38, "C_SceneBase5 size");

class C_SceneBaseMI5 : public C_SceneBase5, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    uint64_t m_aBody[(0x898 - 0x48) / 8];
};
static_assert(sizeof(C_SceneBaseMI5) == 0x898, "C_SceneBaseMI5 size");

class C_DAC_Reward_Preview : public C_SceneBaseMI5 {
public:
    uint32_t m_hSceneRef;          // +0x898
    int32_t m_nSceneState;         // +0x89c
    uint64_t m_aSceneMid[3];       // +0x8a0..+0x8b7
    SceneUtlString m_sSceneName;   // +0x8b8
    SceneListHeader m_EventList;   // +0x8c0..+0x8df
    uint64_t m_aScenePost[3];      // +0x8e0..+0x8f7
    uint32_t m_nSceneFlags;        // +0x8f8
    bool m_bSceneActive;           // +0x8fc

    C_DAC_Reward_Preview()
        : m_hSceneRef(0xffffffff)
        , m_sSceneName()
        , m_EventList()
    {
        m_nSceneState = 0;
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
// 3. client.dll:0x934610 (404 B) — C_EconItemView
// ============================================================================
struct CAttributeList5 {
    uint64_t m_aAttrData[4]; // size unknown beyond copy/clear
    void Clear();                                             // src: client.dll:0x8e5aa0
    void CopyFrom(const CAttributeList5& src, bool bNetwork); // src: client.dll:0x8e5fe0
};

struct IEconCachedDesc {
    virtual ~IEconCachedDesc(); // deleting dtor at slot 0
};

class IEconItemInterface5 {
public:
    virtual void* Schema_DynamicBinding(); // slot 0
    virtual ~IEconItemInterface5();        // slot 1
    IEconItemInterface5& operator=(const IEconItemInterface5& src); // src: client.dll:0x931490
    uint64_t m_aIfaceData[8]; // +0x08..+0x47
};
static_assert(sizeof(IEconItemInterface5) == 0x48, "IEconItemInterface5 size");

class C_EconItemView : public IEconItemInterface5 {
public:
    C_EconItemView(); // src: client.dll:0x931040
    IEconCachedDesc* m_pCachedDesc; // +0x48
    uint64_t m_aViewMid[12];        // +0x50..+0xaf
    CAttributeList5 m_AttributeList; // +0xb0..+0xcf
    uint64_t m_ullViewTail;         // +0xd0

    C_EconItemView& operator=(const C_EconItemView& src)
    {
        if (&src != this) {
            IEconItemInterface5::operator=(src);
            m_AttributeList.Clear();
            m_AttributeList.CopyFrom(src.m_AttributeList, false);
            if (m_pCachedDesc) {
                delete m_pCachedDesc;
                m_pCachedDesc = nullptr;
            }
        }
        return *this;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct EconOriginTag {};
        struct AttrListTag {};
        SchemaAtomicTypeStorage<EconOriginTag>::s_pType =
            pScope->FindType_DeclaredEnum("eEconItemOrigin");
        SchemaAtomicTypeStorage<AttrListTag>::s_pType =
            pScope->FindType_DeclaredClass("CAttributeList");
    }
};
static_assert(sizeof(C_EconItemView) == 0xd8, "C_EconItemView size");

// ============================================================================
// 4. client.dll:0x2fa9e0 (492 B) — C_BaseAnimatingOverlayController
// ============================================================================
struct CAnimationLayerStub {
    uint8_t m_aData[0xb0];
};
struct OverlayLayerEntry {
    uint8_t m_aData[0x50];
};

struct AnimOverlayVec {
    uint64_t m_aData[9]; // 0x48 B
    AnimOverlayVec& operator=(const AnimOverlayVec& src); // src: client.dll:0x2fa250
};
struct AnimOverlayInterp {
    uint64_t m_aData[3]; // 0x18 B
    AnimOverlayInterp& operator=(const AnimOverlayInterp& src); // src: client.dll:0x2ffc40
};

class C_BaseAnimatingController5 {
public:
    virtual void* Schema_DynamicBinding(); // slot 0
    C_BaseAnimatingController5& operator=(const C_BaseAnimatingController5& src); // src: client.dll:0x2f8b80
    uint64_t m_aCtrlData[(0x450 - 8) / 8];
};
static_assert(sizeof(C_BaseAnimatingController5) == 0x450, "C_BaseAnimatingController5 size");

class C_BaseAnimatingOverlayController : public C_BaseAnimatingController5 {
public:
    C_BaseAnimatingOverlayController();  // src: client.dll:0x5fb360
    ~C_BaseAnimatingOverlayController(); // src: client.dll:0x2fa440

    AnimOverlayVec m_AnimOverlay;       // +0x450..+0x497
    AnimOverlayInterp m_iv_AnimOverlay; // +0x498..+0x4af
    bool m_bOverlayDirty0;              // +0x4b0
    bool m_bOverlayDirty1;              // +0x4b1

    C_BaseAnimatingOverlayController& operator=(const C_BaseAnimatingOverlayController& src)
    {
        C_BaseAnimatingController5::operator=(src);
        m_AnimOverlay = src.m_AnimOverlay;
        m_iv_AnimOverlay = src.m_iv_AnimOverlay;
        m_bOverlayDirty0 = src.m_bOverlayDirty0;
        m_bOverlayDirty1 = src.m_bOverlayDirty1;
        return *this;
    }

    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope)
    {
        struct AnimLayerVecTag {};
        struct OverlayEntryVecTag {};
        CSchemaType* pLayerType = pScope->FindType_DeclaredClass("CAnimationLayer");
        SchemaAtomicTypeStorage<AnimLayerVecTag>::s_pType = pScope->FindType_AtomicCollectionOfT(
            "CUtlVector", 0x18, 8, 0xb0, pLayerType,
            &CSchemaUtlVectorManipulator5b<CAnimationLayerStub>::s_Manipulator);

        CSchemaType* pEntryType = pScope->FindType_Bitfield();
        SchemaAtomicTypeStorage<OverlayEntryVecTag>::s_pType = pScope->FindType_AtomicCollectionOfT(
            "CUtlVector", 0x18, 8, 0x50, pEntryType,
            &CSchemaUtlVectorManipulator5b<OverlayLayerEntry>::s_Manipulator);
    }
};
static_assert(sizeof(C_BaseAnimatingOverlayController) == 0x4b8, "C_BaseAnimatingOverlayController size");

template void* SchemaVirtualClassOpsWithFieldTypes<C_PropHMDAvatar>(int, void*, const void*);
template void* SchemaVirtualClassOpsWithFieldTypes<C_DAC_Reward_Preview>(int, void*, const void*);
template void* SchemaVirtualClassCopyOpsWithFieldTypes<C_EconItemView>(int, void*, const void*);
template void* SchemaVirtualClassCopyOpsWithFieldTypes<C_BaseAnimatingOverlayController>(int, void*, const void*);
