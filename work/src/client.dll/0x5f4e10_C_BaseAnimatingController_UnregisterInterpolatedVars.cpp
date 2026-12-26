// src: RTTI (.?AVC_BaseAnimatingController@@ in client.dll)
//      schema (work/schemas/client.dll.json C_BaseAnimatingController 0x450, CNetworkTransmitComponent 0x140)
//      disasm client.dll:0x5f4e10 (300 B)
//      guess: UnregisterInterpolatedVars - removes m_iv_flPoseParameter and m_iv_AnimOpHistory from owner's VarMap

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>
#include <string.h>

#include "../../include/source2/mathlib_types.h"
#include "../../include/source2/tier1/utlvector.h"

struct VarMapEntry_t {
    void* m_pWatcher; // +0x00
    void* m_pData;    // +0x08
};
static_assert(sizeof(VarMapEntry_t) == 0x10, "VarMapEntry_t size");

struct VarMapBucket_t {
    CUtlVector<VarMapEntry_t> m_Entries;      // +0x00
    CUtlVector<VarMapEntry_t> m_ExtraEntries; // +0x18
    bool m_bNeedsToInterpolate;               // +0x30
    bool m_bActive;                           // +0x31
    bool m_bEnabled;                          // +0x32
    uint8_t m_nAlign33;                       // +0x33
    uint32_t m_nAlign34;                      // +0x34
    uint64_t m_nExtra38;                      // +0x38
};
static_assert(sizeof(VarMapBucket_t) == 0x40, "VarMapBucket_t size");

struct VarMapping_t {
    void RemoveVar(void* pWatcher) {
        VarMapBucket_t* pBucket = m_Buckets;
        for (uint32_t iBucket = 0; iBucket < 3; ++iBucket) {
            CUtlVector<VarMapEntry_t>& vec = pBucket[iBucket].m_Entries;
            for (int i = 0; i < vec.Count(); ++i) {
                if (vec[i].m_pWatcher == pWatcher) {
                    vec.Remove(i);
                    return;
                }
            }
        }
    }

    void* m_pOwner;                  // +0x00
    VarMapBucket_t m_Buckets[3];     // +0x08
    void* m_pExtra;                  // +0xc8
};
static_assert(offsetof(VarMapping_t, m_Buckets) == 0x08, "VarMapping_t::m_Buckets");

struct CTransmitProxy;
class C_BaseEntity;

// Schema: CNetworkTransmitComponent (sizeof 0x140)
struct CNetworkTransmitComponent {
    void* m_pVTable;                       // +0x000
    uint64_t m_nField08;                   // +0x008
    CTransmitProxy* m_pTransmitProxy;      // +0x010
    Vector m_vecTransmitCenter;            // +0x018
    uint32_t m_aTransmitAreas[64];         // +0x024
    int32_t m_nTransmitAreaCount;          // +0x124
    uint32_t m_nTransmitFlags;             // +0x128
    bool m_bTransmitStateCached;           // +0x12c
    bool m_bTransmitStateDirty;            // +0x12d
    uint16_t m_nTransmitStateAlign;        // +0x12e
    C_BaseEntity* m_pOuter;                // +0x130
    uint16_t m_nField138;                  // +0x138
    uint16_t m_nTransmitStateOwnedCounter; // +0x13a
    uint32_t m_nField13c;                  // +0x13c
};
static_assert(sizeof(CNetworkTransmitComponent) == 0x140, "CNetworkTransmitComponent size");

class CEntityInstance {
public:
    virtual ~CEntityInstance();
    int64_t m_iszPrivateVScripts; // +0x08
    void* m_pEntity;              // +0x10
    void* m_pEntityIdentityExt;   // +0x18
    uint64_t m_worldGroupId;      // +0x20
    uint64_t m_worldGroupIdExt;   // +0x28
    void* m_CScriptComponent;     // +0x30
};
static_assert(sizeof(CEntityInstance) == 0x38, "CEntityInstance size");

class IPredictionCopyable {
public:
    virtual ~IPredictionCopyable();
};

class IParticlePropertyOuter {
public:
    virtual ~IParticlePropertyOuter();
};

class CBodyComponent;

class C_BaseEntity : public CEntityInstance, public IPredictionCopyable, public IParticlePropertyOuter {
public:
    void RemoveFromVarMap(void* pWatcher) {
        m_VarMap.RemoveVar(pWatcher);
    }

    CBodyComponent* m_CBodyComponent;                  // +0x0048
    CNetworkTransmitComponent m_NetworkTransmitComponent; // +0x0050
    VarMapping_t m_VarMap;                             // +0x0190
};
static_assert(offsetof(C_BaseEntity, m_VarMap) == 0x190, "C_BaseEntity::m_VarMap");

class CGameSceneNode {
public:
    virtual void v0();
    uint64_t m_nHierarchyFlags;    // +0x08
    float m_mNodeToWorld[12];      // +0x10
    C_BaseEntity* m_pOwner;        // +0x40
};
static_assert(offsetof(CGameSceneNode, m_pOwner) == 0x40, "CGameSceneNode::m_pOwner");

class CSkeletonInstance : public CGameSceneNode {};

class CSkeletonAnimationController {
public:
    virtual void v0();
    CSkeletonInstance* m_pSkeletonInstance; // +0x08
};
static_assert(sizeof(CSkeletonAnimationController) == 0x10, "CSkeletonAnimationController size");

class IAnimGraphSequenceFinishedListener {
public:
    virtual void OnSequenceFinished();
};

// Schema: work/schemas/client.dll.json C_BaseAnimatingController (sizeof 0x450 = 1104 B)
class C_BaseAnimatingController : public CSkeletonAnimationController, public IAnimGraphSequenceFinishedListener {
public:
    C_BaseEntity* GetOwner() const {
        return m_pSkeletonInstance ? m_pSkeletonInstance->m_pOwner : nullptr;
    }

    // src: guess - removes animation interpolated vars from owner entity's VarMap
    void UnregisterInterpolatedVars();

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
    uint32_t m_hLastAnimEventSequence;                 // +0x03a0
    uint32_t m_ClientSideAnimationListHandle;          // +0x03a4
    uint8_t m_iv_AnimOpHistory[80];                    // +0x03a8
    uint8_t m_iv_flPoseParameter[88];                  // +0x03f8
};
static_assert(offsetof(C_BaseAnimatingController, m_iv_AnimOpHistory) == 0x3a8, "m_iv_AnimOpHistory");
static_assert(offsetof(C_BaseAnimatingController, m_iv_flPoseParameter) == 0x3f8, "m_iv_flPoseParameter");
static_assert(sizeof(C_BaseAnimatingController) == 0x450, "C_BaseAnimatingController size");

// client.dll:0x5f4e10 (300 B)
void C_BaseAnimatingController::UnregisterInterpolatedVars() {
    GetOwner()->RemoveFromVarMap(m_iv_flPoseParameter);
    GetOwner()->RemoveFromVarMap(m_iv_AnimOpHistory);
}
