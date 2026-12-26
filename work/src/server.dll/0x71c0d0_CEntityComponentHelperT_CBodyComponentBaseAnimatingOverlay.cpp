// src: RTTI - server.dll CEntityComponentHelperT<CBodyComponentBaseAnimatingOverlay, CEntityComponentHelperReferenced<CBodyComponentBaseAnimatingOverlay>>, slot 4.
// src: schema - work/schemas/server.dll.json: CBodyComponentBaseAnimatingOverlay (0x8c0),
//      CBodyComponentSkeletonInstance (0x520), CBaseAnimatingController (0x338), CBaseAnimatingOverlayController (0x388).
#define SOURCE2_NO_GLOBAL_NEW
#include <intrin.h>
#include <new>
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "source2/server_entities.h"
#include "source2/client_wrapped_interpolated_var.h"
#include "source2/predictioncopy.h"
#include "source2/tier0/dbg.h"

// src: guess - global entity construction context read at server.dll:0x71c130 and 0x0afba4.
extern CEntityInstance* g_pConstructingEntity;

struct CNetworkEntityRef {
    CEntityInstance* m_pEntity;

    CNetworkEntityRef() : m_pEntity(nullptr) {
        if (g_pConstructingEntity) {
            m_pEntity = g_pConstructingEntity;
        }
    }
};

struct CServerNetworkVarChainer {
    CEntityInstance* m_pEntity; // +0x00
    int16_t m_PathIndex;        // +0x08
    uint16_t m_nPathAlign;      // +0x0a
    uint32_t m_nPathReserved;   // +0x0c
    void* m_pOuterOwner;        // +0x10

    CServerNetworkVarChainer()
        : m_pEntity(nullptr) {
        if (g_pConstructingEntity) {
            m_pEntity = g_pConstructingEntity;
        }
        m_PathIndex = -1;
        m_pOuterOwner = nullptr;
    }
};
static_assert(sizeof(CServerNetworkVarChainer) == 0x18, "CServerNetworkVarChainer size");

struct SceneNodeEntryStorage {
    void** m_pElements;
};

struct SceneNodeEntries {
    int32_t m_nCount;
    SceneNodeEntryStorage m_Storage;
};
static_assert(sizeof(SceneNodeEntries) == 0x10, "SceneNodeEntries size");

class CBodyComponent : public CEntityComponent {
public:
    virtual ISkeletonAnimationController* GetAnimationController(); // slot 3 (+0x18)
    virtual void v04();
    virtual void SetSequence(int32_t nSequence);                    // slot 5 (+0x28)

    CGameSceneNode* m_pSceneNode;        // +0x0008
    SceneNodeEntries m_SceneNodeEntries; // +0x0010
    CNetworkVarChainer __m_pChainEntity; // +0x0020..+0x0038
    uint64_t m_nBodyChainTail38;         // +0x0038
};
static_assert(sizeof(CBodyComponent) == 0x0040, "CBodyComponent size");

class CBodyComponentSkeletonInstance : public CBodyComponent {
public:
    CBodyComponentSkeletonInstance(); // src: server.dll:0x0afb90

    CSkeletonInstance m_skeletonInstance; // +0x0040..+0x0500
    CNetworkVarChainer __m_pChainEntity;  // +0x0500..+0x0518
    uint64_t m_nSkeletonChainTail518;     // +0x0518
};
static_assert(sizeof(CBodyComponentSkeletonInstance) == 0x0520, "CBodyComponentSkeletonInstance size");
static_assert(sizeof(CNetworkedSequenceOperation) == 0x40, "CNetworkedSequenceOperation size");

struct CTransitioningLayerEntry {
    CNetworkedSequenceOperation m_op;
    float m_flStartAnimTime;
    float m_flStartWeight;
    float m_flAnimTime;
    float m_flWeight;
    float m_flDuration;
    int32_t m_nOrder;
    uint64_t m_nTransitionFlags;
};
static_assert(sizeof(CTransitioningLayerEntry) == 0x60, "CTransitioningLayerEntry size");

class CBaseAnimatingController;

class CSequenceTransitioner2 {
public:
    virtual void StSlot0();

    CNetworkedSequenceOperation m_currentOp;
    float m_flCurrentPlaybackRate;
    float m_flCurrentAnimTime;
    CTransitioningLayerEntry m_transitioningLayers[4];
    CBaseAnimatingController* m_pOwner;
};
static_assert(sizeof(CSequenceTransitioner2) == 0x1d8, "CSequenceTransitioner2 size");

class IAnimGraphSequenceFinishedListener {
public:
    virtual void OnAnimGraphSequenceFinished();
};

class CBaseAnimatingController
    : public CSkeletonAnimationController
    , public IAnimGraphSequenceFinishedListener {
public:
    CBaseAnimatingController(); // src: server.dll:0x6faac0

    CNetworkedSequenceOperation m_baseLayer;       // +0x18..+0x58
    bool m_bSequenceFinished;                      // +0x58
    float m_flGroundSpeed;                         // +0x5c
    float m_flLastEventCycle;                      // +0x60
    float m_flLastEventAnimTime;                   // +0x64
    CNetworkedQuantizedFloat m_flPlaybackRate;     // +0x68..+0x80
    float m_flPrevAnimTime;                        // +0x80
    float m_flPoseParameter[24];                   // +0x84..+0xe4
    bool m_bClientSideAnimation;                   // +0xe4
    bool m_bNetworkedAnimationInputsChanged;       // +0xe5
    int32_t m_nNewSequenceParity;                  // +0xe8
    int32_t m_nResetEventsParity;                  // +0xec
    float m_flIKGroundContactTime;                 // +0xf0
    float m_flIKGroundMinHeight;                   // +0xf4
    float m_flIKGroundMaxHeight;                   // +0xf8
    float m_flIkZAdjustAmount[11];                 // +0xfc..+0x128
    CSequenceTransitioner2 m_SequenceTransitioner; // +0x128..+0x300
    class CAnimGraphSaveableInstance* m_pAnimGraphInstance; // +0x300
    uint64_t m_nSequenceTransitionerExtra[6];      // +0x308..+0x338
};
static_assert(sizeof(CBaseAnimatingController) == 0x338, "CBaseAnimatingController size");

struct CAnimOverlayNetworkVector {
    int32_t m_Size;                  // +0x00 (+0x338)
    CAnimationLayer* m_pElements;    // +0x08 (+0x340)
    int32_t m_nAllocationCount;      // +0x10 (+0x348)
    int32_t m_nGrowSize;             // +0x14 (+0x34c)
    CNetworkEntityRef m_OwnerRef;    // +0x18 (+0x350)
    void* m_pOuterOwner;             // +0x20 (+0x358)
    CFieldPath m_FieldPath;          // +0x28 (+0x360..+0x378)
    uint16_t m_PathIndex;            // +0x40 (+0x378)

    CAnimOverlayNetworkVector()
        : m_Size(0)
        , m_pElements(nullptr)
        , m_nAllocationCount(0)
        , m_nGrowSize(0)
        , m_OwnerRef()
        , m_pOuterOwner(nullptr)
        , m_FieldPath()
        , m_PathIndex(0) {}
};
static_assert(sizeof(CAnimOverlayNetworkVector) == 0x48, "CAnimOverlayNetworkVector size");

class CBaseAnimatingOverlayController : public CBaseAnimatingController {
public:
    CBaseAnimatingOverlayController()
        : m_AnimOverlay()
        , m_nActiveOverlayCount(0) {}

    CAnimOverlayNetworkVector m_AnimOverlay; // +0x338..+0x380
    uint16_t m_nActiveOverlayCount;          // +0x380
};
static_assert(sizeof(CBaseAnimatingOverlayController) == 0x388, "CBaseAnimatingOverlayController size");

class CBodyComponentBaseAnimatingOverlay : public CBodyComponentSkeletonInstance {
public:
    static datamap_t m_DataMap; // src: server.dll:0x117c8c8

    // src: RTTI .?AVNetworkVar_m_animationController@CBodyComponentBaseAnimatingOverlay@@
    class NetworkVar_m_animationController : public CBaseAnimatingOverlayController {
    public:
        NetworkVar_m_animationController()
            : CBaseAnimatingOverlayController() {}
        CSchemaClassBinding* Schema_DynamicBinding() override;
        void OnAnimGraphSequenceFinished() override;
    };

    CBodyComponentBaseAnimatingOverlay()
        : CBodyComponentSkeletonInstance()
        , m_animationController()
        , __m_pChainEntity() {
        void* pSkeleton = m_pSceneNode->GetSkeletonForAnim();
        m_animationController.SetSkeleton(pSkeleton);
    }

    NetworkVar_m_animationController m_animationController; // +0x520..+0x8a8
    CServerNetworkVarChainer __m_pChainEntity;              // +0x8a8..+0x8c0
};
static_assert(offsetof(CBodyComponentBaseAnimatingOverlay, m_animationController) == 0x520, "m_animationController");
static_assert(offsetof(CBodyComponentBaseAnimatingOverlay, __m_pChainEntity) == 0x8a8, "__m_pChainEntity");
static_assert(sizeof(CBodyComponentBaseAnimatingOverlay) == 0x8c0, "CBodyComponentBaseAnimatingOverlay size");

template<class T>
class CEntityComponentHelperReferenced {
public:
    virtual ~CEntityComponentHelperReferenced() = default;
};

template<class T, class Base>
class CEntityComponentHelperT : public Base {
public:
    virtual bool CreateComponent(void* pEntity, T** ppComponent);
};

// src: guess - CreateComponent allocates, constructs and checks the component's datamap.
template<>
bool CEntityComponentHelperT<CBodyComponentBaseAnimatingOverlay, CEntityComponentHelperReferenced<CBodyComponentBaseAnimatingOverlay>>::CreateComponent(
    void*, CBodyComponentBaseAnimatingOverlay** ppComponent) {
    auto* pData = static_cast<CBodyComponentBaseAnimatingOverlay*>(g_pMemAlloc->Alloc(sizeof(CBodyComponentBaseAnimatingOverlay)));
    if (pData)
        memset(pData, 0, sizeof(CBodyComponentBaseAnimatingOverlay));
    ::new (pData) CBodyComponentBaseAnimatingOverlay;

    auto* pTemplateDataMap = &CBodyComponentBaseAnimatingOverlay::m_DataMap;
    if (pData->GetDataDescMap() != pTemplateDataMap) {
        // src: str - inlined allocator assertion site at server.dll:0xede4b8.
        static AssertSiteState_t state;
        static const AssertSiteInfo_t site = {
            &state, nullptr, "C:\\buildworker\\dac_rel_win64\\build\\src\\public\\entity2\\entitycomponent.h",
            "CEntityComponent::CAllocator<class CBodyComponentBaseAnimatingOverlay>::Allocate",
            "pData->GetDataDescMap() == pTemplateDataMap", "300", 0x14
        };
        if (AssertMsg_ConditionFailed(&site,
                "Entity component datadesc mismatch, template %s vs. virtual %s\n",
                pTemplateDataMap->dataClassName, pData->GetDataDescMap()->dataClassName))
            __debugbreak();
    }
    *ppComponent = pData;
    return true;
}
