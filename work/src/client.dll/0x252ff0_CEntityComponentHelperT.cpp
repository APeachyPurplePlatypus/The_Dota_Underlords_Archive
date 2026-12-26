// src: RTTI (.?AV?$CEntityComponentHelperT@...@client.dll & server.dll) + str "C:\buildworker\dac_rel_win64\build\src\public\entity2\entitycomponent.h"
// Schema provenance: work/schemas/client.dll.json & work/schemas/server.dll.json
// Reconstructed Source 2 CEntityComponentHelperT<T, Base>::CreateComponent & DestroyComponent
// template family across client.dll & server.dll (12 RVAs):
//   CreateComponent (148 B): CRenderComponent, CLightComponent, CBodyComponentSkeletonInstance
//   CreateComponent (inline ctors): CBodyComponentBaseModelEntity (205 B),
//     C_BodyComponentBaseAnimating (286 B), C_BodyComponentBaseAnimatingOverlay (286 B),
//     CBodyComponentBaseAnimating (286 B)
//   DestroyComponent: CLightComponent (128 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29`)

#define SOURCE2_NO_GLOBAL_NEW
#include <intrin.h>
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "../../include/source2/client_entities.h"
#include "../../include/source2/client_light_entity.h"
#include "../../include/source2/interfaces/iscenesystem.h"

struct AssertInfo_t {
    uint32_t* m_pIgnoreFlag;
    uint32_t m_nLine;
    uint32_t m_nReserved;
    const char* m_pszFile;
    const char* m_pszFunction;
};
static_assert(sizeof(AssertInfo_t) == 0x20, "AssertInfo_t size");

extern "C" __declspec(dllimport) bool AssertMsg_ConditionFailed(
    const AssertInfo_t* pInfo,
    const char* pszFormat,
    ...);

extern void* g_pNetworkVarChainerDefault; // src: client.dll:0x111afb8 / server.dll:0x1253818

struct CNetworkVarChainerInit {
    void* m_pEntity;           // +0x00
    int16_t m_PathIndex;       // +0x08
    uint16_t m_nPathAlign;     // +0x0a
    uint32_t m_nPathReserved;  // +0x0c
    void* m_pOuterOwner;       // +0x10

    CNetworkVarChainerInit() {
        void* pDefault = g_pNetworkVarChainerDefault;
        m_pEntity = nullptr;
        if (pDefault) {
            m_pEntity = pDefault;
        }
        m_pOuterOwner = nullptr;
        m_PathIndex = -1;
    }
};
static_assert(sizeof(CNetworkVarChainerInit) == 0x18, "CNetworkVarChainerInit size");

inline CLightComponent::~CLightComponent() {
    if (m_pSceneLight) {
        g_pSceneSystem->DeleteSceneObject(m_pSceneLight);
        m_pSceneLight = nullptr;
    }
}

class CBodySceneNodeBase : public CGameSceneNode {
public:
    virtual void* GetSkeletonForAnim(); // slot 9 (+0x48)
};

struct CBodyHitboxVector {
    int32_t m_nCount;   // +0x00
    int32_t m_nAlign;   // +0x04
    void* m_pMemory;    // +0x08

    CBodyHitboxVector() : m_nCount(0), m_pMemory(nullptr) {}
    ~CBodyHitboxVector() {
        m_nCount = 0;
        g_pMemAlloc->Free(m_pMemory);
        m_pMemory = nullptr;
    }
};
static_assert(sizeof(CBodyHitboxVector) == 0x10, "CBodyHitboxVector size");

// Schema: work/schemas/client.dll.json CBodyComponent (sizeof 0x40 = 64 B)
class CBodyComponent : public CEntityComponent {
public:
    ~CBodyComponent() {}

    CBodySceneNodeBase* m_pSceneNode;     // +0x08
    CBodyHitboxVector m_vecHitboxRefs;    // +0x10..+0x20 (schema m_pSceneNode span 24 B)
    CNetworkVarChainer __m_pChainEntity;  // +0x20..+0x38
    void* m_pChainOwner;                  // +0x38..+0x40 (schema __m_pChainEntity span 32 B)
};
static_assert(offsetof(CBodyComponent, m_vecHitboxRefs) == 0x10, "CBodyComponent::m_vecHitboxRefs offset");
static_assert(sizeof(CBodyComponent) == 0x40, "CBodyComponent size");

class CSkeletonInstanceOwned : public CSkeletonInstance {
public:
    ~CSkeletonInstanceOwned(); // src: client.dll:0x767c60 / server.dll:0x7856f0
};
static_assert(sizeof(CSkeletonInstanceOwned) == 0x4c0, "CSkeletonInstanceOwned size");

// Schema: work/schemas/client.dll.json CBodyComponentSkeletonInstance (sizeof 0x520 = 1312 B)
class CBodyComponentSkeletonInstance : public CBodyComponent {
public:
    CBodyComponentSkeletonInstance(); // src: client.dll:0x255640 / server.dll:0x0afb90

    static datamap_t m_DataMap;

    CSkeletonInstanceOwned m_skeletonInstance; // +0x040..+0x500
    CNetworkVarChainer __m_pChainEntity;       // +0x500..+0x518
    uint64_t m_nSkeletonChainTail;             // +0x518 (schema span 32 B)
};
static_assert(offsetof(CBodyComponentSkeletonInstance, m_skeletonInstance) == 0x40, "m_skeletonInstance offset");
static_assert(sizeof(CBodyComponentSkeletonInstance) == 0x520, "CBodyComponentSkeletonInstance size");

// Schema: work/schemas/client.dll.json CBodyComponentBaseModelEntity (sizeof 0x540 = 1344 B)
class CBodyComponentBaseModelEntity : public CBodyComponentSkeletonInstance {
public:
    CBodyComponentBaseModelEntity() : CBodyComponentSkeletonInstance(), __m_pChainEntity() {}

    static datamap_t m_DataMap;

    CNetworkVarChainerInit __m_pChainEntity; // +0x520..+0x538
    uint64_t m_nBaseModelChainTail;          // +0x538 (schema span 32 B)
};
static_assert(offsetof(CBodyComponentBaseModelEntity, __m_pChainEntity) == 0x520, "CBodyComponentBaseModelEntity::__m_pChainEntity offset");
static_assert(sizeof(CBodyComponentBaseModelEntity) == 0x540, "CBodyComponentBaseModelEntity size");

class IAnimGraphSequenceFinishedListener {
public:
    virtual void OnSequenceFinished();
};
static_assert(sizeof(IAnimGraphSequenceFinishedListener) == 0x08, "IAnimGraphSequenceFinishedListener size");

// Schema: work/schemas/client.dll.json C_BaseAnimatingController (sizeof 0x450 = 1104 B)
class C_BaseAnimatingController : public CSkeletonAnimationController, public IAnimGraphSequenceFinishedListener {
public:
    C_BaseAnimatingController();  // src: client.dll:0x5f3d20
    ~C_BaseAnimatingController(); // src: client.dll:0x2fa440

    uint8_t m_baseLayer[64];                           // +0x0018
    uint32_t m_bSequenceFinished;                      // +0x0058
    float m_flGroundSpeed;                             // +0x005c
    float m_flLastEventCycle;                          // +0x0060
    float m_flLastEventAnimTime;                       // +0x0064
    uint8_t m_flPlaybackRate[24];                      // +0x0068
    float m_flPrevAnimTime;                            // +0x0080
    uint8_t m_flPoseParameter[96];                     // +0x0084
    bool m_bClientSideAnimation;                       // +0x00e4
    bool m_bNetworkedAnimationInputsChanged;           // +0x00e5
    int8_t m_nPrevNewSequenceParity;                   // +0x00e6
    int8_t m_nPrevResetEventsParity;                   // +0x00e7
    int32_t m_nNewSequenceParity;                      // +0x00e8
    int32_t m_nResetEventsParity;                      // +0x00ec
    float m_flIKGroundContactTime;                     // +0x00f0
    float m_flIKGroundMinHeight;                       // +0x00f4
    float m_flIKGroundMaxHeight;                       // +0x00f8
    uint8_t m_flIkZAdjustAmount[44];                   // +0x00fc
    uint8_t m_SequenceTransitioner[632];               // +0x0128
    CBaseHandle m_hLastAnimEventSequence;              // +0x03a0
    uint32_t m_ClientSideAnimationListHandle;          // +0x03a4
    uint8_t m_iv_AnimOpHistory[80];                    // +0x03a8
    uint8_t m_iv_flPoseParameter[88];                  // +0x03f8
};
static_assert(sizeof(C_BaseAnimatingController) == 0x450, "C_BaseAnimatingController size");

// Schema: work/schemas/client.dll.json C_BaseAnimatingOverlayController (sizeof 0x4b8 = 1208 B)
class C_BaseAnimatingOverlayController : public C_BaseAnimatingController {
public:
    C_BaseAnimatingOverlayController();  // src: client.dll:0x5fb360
    ~C_BaseAnimatingOverlayController(); // src: client.dll:0x2fa440

    uint8_t m_AnimOverlay[72];           // +0x0450
    uint8_t m_iv_AnimOverlay[32];        // +0x0498
};
static_assert(sizeof(C_BaseAnimatingOverlayController) == 0x4b8, "C_BaseAnimatingOverlayController size");

// Schema: work/schemas/server.dll.json CBaseAnimatingController (sizeof 0x338 = 824 B)
class CBaseAnimatingController : public CSkeletonAnimationController, public IAnimGraphSequenceFinishedListener {
public:
    CBaseAnimatingController();  // src: server.dll:0x6faac0
    ~CBaseAnimatingController(); // src: server.dll:0x6fad70

    uint8_t m_baseLayer[64];                           // +0x0018
    uint32_t m_bSequenceFinished;                      // +0x0058
    float m_flGroundSpeed;                             // +0x005c
    float m_flLastEventCycle;                          // +0x0060
    float m_flLastEventAnimTime;                       // +0x0064
    uint8_t m_flPlaybackRate[24];                      // +0x0068
    float m_flPrevAnimTime;                            // +0x0080
    uint8_t m_flPoseParameter[96];                     // +0x0084
    bool m_bClientSideAnimation;                       // +0x00e4
    uint8_t m_bNetworkedAnimationInputsChanged[3];     // +0x00e5
    int32_t m_nNewSequenceParity;                      // +0x00e8
    int32_t m_nResetEventsParity;                      // +0x00ec
    float m_flIKGroundContactTime;                     // +0x00f0
    float m_flIKGroundMinHeight;                       // +0x00f4
    float m_flIKGroundMaxHeight;                       // +0x00f8
    uint8_t m_flIkZAdjustAmount[44];                   // +0x00fc
    uint8_t m_SequenceTransitioner[528];               // +0x0128
};
static_assert(sizeof(CBaseAnimatingController) == 0x338, "CBaseAnimatingController size");

// Schema: work/schemas/client.dll.json C_BodyComponentBaseAnimating (sizeof 0x990 = 2448 B)
class C_BodyComponentBaseAnimating : public CBodyComponentSkeletonInstance {
public:
    class NetworkVar_m_animationController : public C_BaseAnimatingController {
    public:
        NetworkVar_m_animationController() : C_BaseAnimatingController() {}
    };

    C_BodyComponentBaseAnimating() : CBodyComponentSkeletonInstance(), m_animationController(), __m_pChainEntity() {
        void* pSkel = m_pSceneNode->GetSkeletonForAnim();
        m_animationController.SetSkeleton(pSkel);
    }

    static datamap_t m_DataMap;

    NetworkVar_m_animationController m_animationController; // +0x520..+0x970
    CNetworkVarChainerInit __m_pChainEntity;                // +0x970..+0x988
    uint64_t m_nAnimChainTail;                              // +0x988 (schema span 32 B)
};
static_assert(offsetof(C_BodyComponentBaseAnimating, m_animationController) == 0x520, "m_animationController offset");
static_assert(offsetof(C_BodyComponentBaseAnimating, __m_pChainEntity) == 0x970, "__m_pChainEntity offset");
static_assert(sizeof(C_BodyComponentBaseAnimating) == 0x990, "C_BodyComponentBaseAnimating size");

// Schema: work/schemas/client.dll.json C_BodyComponentBaseAnimatingOverlay (sizeof 0x9f0 = 2544 B)
class C_BodyComponentBaseAnimatingOverlay : public CBodyComponentSkeletonInstance {
public:
    class NetworkVar_m_animationController : public C_BaseAnimatingOverlayController {
    public:
        NetworkVar_m_animationController() : C_BaseAnimatingOverlayController() {}
    };

    C_BodyComponentBaseAnimatingOverlay() : CBodyComponentSkeletonInstance(), m_animationController(), __m_pChainEntity() {
        void* pSkel = m_pSceneNode->GetSkeletonForAnim();
        m_animationController.SetSkeleton(pSkel);
    }

    static datamap_t m_DataMap;

    NetworkVar_m_animationController m_animationController; // +0x520..+0x9d8
    CNetworkVarChainerInit __m_pChainEntity;                // +0x9d8..+0x9f0
};
static_assert(offsetof(C_BodyComponentBaseAnimatingOverlay, m_animationController) == 0x520, "m_animationController offset");
static_assert(offsetof(C_BodyComponentBaseAnimatingOverlay, __m_pChainEntity) == 0x9d8, "__m_pChainEntity offset");
static_assert(sizeof(C_BodyComponentBaseAnimatingOverlay) == 0x9f0, "C_BodyComponentBaseAnimatingOverlay size");

// Schema: work/schemas/server.dll.json CBodyComponentBaseAnimating (sizeof 0x870 = 2160 B)
class CBodyComponentBaseAnimating : public CBodyComponentSkeletonInstance {
public:
    class NetworkVar_m_animationController : public CBaseAnimatingController {
    public:
        NetworkVar_m_animationController() : CBaseAnimatingController() {}
    };

    CBodyComponentBaseAnimating() : CBodyComponentSkeletonInstance(), m_animationController(), __m_pChainEntity() {
        void* pSkel = m_pSceneNode->GetSkeletonForAnim();
        m_animationController.SetSkeleton(pSkel);
    }

    static datamap_t m_DataMap;

    NetworkVar_m_animationController m_animationController; // +0x520..+0x858
    CNetworkVarChainerInit __m_pChainEntity;                // +0x858..+0x870
};
static_assert(offsetof(CBodyComponentBaseAnimating, m_animationController) == 0x520, "m_animationController offset");
static_assert(offsetof(CBodyComponentBaseAnimating, __m_pChainEntity) == 0x858, "__m_pChainEntity offset");
static_assert(sizeof(CBodyComponentBaseAnimating) == 0x870, "CBodyComponentBaseAnimating size");

// Nested allocator matching shipped assert string:
//   "CEntityComponent::CAllocator<class ...>::Allocate"
struct CEntityComponentAllocatorScope {
    template <typename T>
    struct CAllocator {
        static T* Allocate() {
            T* pComp = static_cast<T*>(g_pMemAlloc->Alloc(sizeof(T)));
            if (pComp) {
                memset(pComp, 0, sizeof(T));
            }
            ::new (pComp) T;
            if (pComp->GetDataDescMap() != &T::m_DataMap) {
                static uint32_t s_nAssertIgnore = 0;
                static const AssertInfo_t s_AssertInfo = {
                    &s_nAssertIgnore,
                    0,
                    0,
                    "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\entity2\\entitycomponent.h",
                    __FUNCTION__
                };
                if (AssertMsg_ConditionFailed(
                        &s_AssertInfo,
                        "Entity component datadesc mismatch, template %s vs. virtual %s\n",
                        T::m_DataMap.dataClassName,
                        pComp->GetDataDescMap()->dataClassName)) {
                    __debugbreak();
                }
            }
            return pComp;
        }
    };
};

template <typename T>
class CEntityComponentHelperReferenced {
public:
    virtual ~CEntityComponentHelperReferenced() = default;
};

template <typename T, typename TBase>
class CEntityComponentHelperT : public TBase {
public:
    virtual bool CreateComponent(void* pEntity, T** ppComp) {
        (void)pEntity;
        *ppComp = CEntityComponentAllocatorScope::CAllocator<T>::Allocate();
        return true;
    }

    virtual void DestroyComponent(void* pEntity, T** ppComp) {
        (void)pEntity;
        T* pComp = *ppComp;
        if (pComp) {
            pComp->T::~T();
            g_pMemAlloc->Free(*ppComp);
            *ppComp = nullptr;
        }
    }
};

template class CEntityComponentHelperT<CRenderComponent, CEntityComponentHelperReferenced<CRenderComponent>>;
template class CEntityComponentHelperT<CLightComponent, CEntityComponentHelperReferenced<CLightComponent>>;
template class CEntityComponentHelperT<CBodyComponentSkeletonInstance, CEntityComponentHelperReferenced<CBodyComponentSkeletonInstance>>;
template class CEntityComponentHelperT<CBodyComponentBaseModelEntity, CEntityComponentHelperReferenced<CBodyComponentBaseModelEntity>>;
template class CEntityComponentHelperT<C_BodyComponentBaseAnimating, CEntityComponentHelperReferenced<C_BodyComponentBaseAnimating>>;
template class CEntityComponentHelperT<C_BodyComponentBaseAnimatingOverlay, CEntityComponentHelperReferenced<C_BodyComponentBaseAnimatingOverlay>>;
template class CEntityComponentHelperT<CBodyComponentBaseAnimating, CEntityComponentHelperReferenced<CBodyComponentBaseAnimating>>;
