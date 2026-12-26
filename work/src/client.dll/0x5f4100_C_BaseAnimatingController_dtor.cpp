// src: RTTI (.?AVC_BaseAnimatingController@@, .?AVCSkeletonAnimationController@@,
//            .?AVIAnimGraphSequenceFinishedListener@@,
//            .?AV?$CAnimTagListenerHelper@VISequenceFinishedAnimTag@@@@,
//            .?AVIAnimTagListener@@ in client.dll);
//      schema (work/schemas/client.dll.json: CSkeletonAnimationController 0x10,
//              C_BaseAnimatingController 0x450, CNetworkedSequenceOperation 0x40,
//              C_CSequenceTransitioner2 0x238).
// Reconstructed Source 2 client C_BaseAnimatingController::~C_BaseAnimatingController (client.dll:0x5f4100, 338 B).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "source2/anim_tag_listener_helper.h"
#include "source2/client_anim_graph_save_restore_ops.h"
#include "source2/networked_quantized_float.h"

class CSkeletonInstance;

class CSkeletonAnimationController {
public:
    virtual void Schema_DynamicBinding();
    ~CSkeletonAnimationController() {}

    CSkeletonInstance* m_pSkeletonInstance; // +0x08
};
static_assert(sizeof(CSkeletonAnimationController) == 0x10, "CSkeletonAnimationController size");

struct CNetworkedSequenceOperation {
    virtual void SeqOpSlot0();
    virtual void SeqOpSlot1();
    virtual void NotifyFieldChanged(uint32_t nOffset, int32_t nIdx, uint16_t nChain);

    int32_t m_hSequence;                     // +0x08
    float m_flPrevCycle;                     // +0x0c
    float m_flCycle;                         // +0x10
    uint32_t m_nCycleFlags;                  // +0x14
    CNetworkedQuantizedFloat m_flWeight;     // +0x18..+0x30
    bool m_bSequenceChangeNetworked;         // +0x30
    bool m_bDiscontinuity;                   // +0x31
    uint16_t m_nDiscontinuityFlags;          // +0x32
    float m_flPrevCycleFromDiscontinuity;    // +0x34
    float m_flPrevCycleForAnimEventDetection;// +0x38
    uint32_t m_nEventDetectFlags;            // +0x3c
};
static_assert(sizeof(CNetworkedSequenceOperation) == 0x40, "CNetworkedSequenceOperation size");

struct CTransitioningLayerEntry {
    CNetworkedSequenceOperation m_op; // +0x00..+0x40
    float m_flStartAnimTime;          // +0x40
    float m_flStartWeight;            // +0x44
    float m_flAnimTime;               // +0x48
    float m_flWeight;                 // +0x4c
    float m_flDuration;               // +0x50
    int32_t m_nOrder;                 // +0x54
    uint64_t m_nTransitionFlags;      // +0x58
};
static_assert(sizeof(CTransitioningLayerEntry) == 0x60, "CTransitioningLayerEntry size");

class CInterpolatedSequenceOp {
public:
    ~CInterpolatedSequenceOp(); // src: client.dll:0x2a2f00

    void* m_pVTableOrHead;
    void* m_pEntries;
    int32_t m_nEntryCount;
    int32_t m_nCapacity;
    float m_flLastTime;
    float m_flInterpAmount;
    double m_aHistory[8];
};
static_assert(sizeof(CInterpolatedSequenceOp) == 96, "CInterpolatedSequenceOp size");

class C_BaseAnimatingController;

class C_CSequenceTransitioner2 {
public:
    virtual void StSlot0();

    CNetworkedSequenceOperation m_currentOp;           // +0x008..+0x048
    float m_flCurrentPlaybackRate;                     // +0x048
    float m_flCurrentAnimTime;                         // +0x04c
    CTransitioningLayerEntry m_transitioningLayers[4]; // +0x050..+0x1d0
    C_BaseAnimatingController* m_pOwner;               // +0x1d0
    CInterpolatedSequenceOp m_iv_currentOp;            // +0x1d8..+0x238
};
static_assert(sizeof(C_CSequenceTransitioner2) == 0x238, "C_CSequenceTransitioner2 size");

class CInterpolatedVarAnimOpHistory {
public:
    ~CInterpolatedVarAnimOpHistory(); // src: client.dll:0x60c700

    void* m_pVTableOrHead;
    void* m_pEntries;
    int32_t m_nEntryCount;
    int32_t m_nCapacity;
    double m_aHistory[7];
};
static_assert(sizeof(CInterpolatedVarAnimOpHistory) == 80, "CInterpolatedVarAnimOpHistory size");

class CInterpolatedVarPoseParameters {
public:
    ~CInterpolatedVarPoseParameters(); // src: client.dll:0x60d1d0

    void* m_pVTableOrHead;
    void* m_pEntries;
    int32_t m_nEntryCount;
    int32_t m_nCapacity;
    double m_aHistory[8];
};
static_assert(sizeof(CInterpolatedVarPoseParameters) == 88, "CInterpolatedVarPoseParameters size");

class IAnimGraphSequenceFinishedListener {
public:
    virtual void OnAnimGraphSequenceFinished();
};

class C_BaseAnimatingController
    : public CSkeletonAnimationController
    , public IAnimGraphSequenceFinishedListener {
public:
    ~C_BaseAnimatingController(); // client.dll:0x5f4100 (338 B)

    CNetworkedSequenceOperation m_baseLayer;                                  // +0x018..+0x058
    bool m_bSequenceFinished;                                                 // +0x058
    float m_flGroundSpeed;                                                    // +0x05c
    float m_flLastEventCycle;                                                 // +0x060
    float m_flLastEventAnimTime;                                              // +0x064
    CNetworkedQuantizedFloat m_flPlaybackRate;                                // +0x068..+0x080
    float m_flPrevAnimTime;                                                   // +0x080
    float m_flPoseParameter[24];                                              // +0x084..+0x0e4
    bool m_bClientSideAnimation;                                              // +0x0e4
    bool m_bNetworkedAnimationInputsChanged;                                  // +0x0e5
    int8_t m_nPrevNewSequenceParity;                                          // +0x0e6
    int8_t m_nPrevResetEventsParity;                                          // +0x0e7
    int32_t m_nNewSequenceParity;                                             // +0x0e8
    int32_t m_nResetEventsParity;                                             // +0x0ec
    float m_flIKGroundContactTime;                                            // +0x0f0
    float m_flIKGroundMinHeight;                                              // +0x0f4
    float m_flIKGroundMaxHeight;                                              // +0x0f8
    float m_flIkZAdjustAmount[11];                                            // +0x0fc..+0x128
    C_CSequenceTransitioner2 m_SequenceTransitioner;                          // +0x128..+0x360
    CAnimGraphInstanceRef m_pAnimGraphInstance;                               // +0x360
    CAnimTagListenerHelper<ISequenceFinishedAnimTag> m_SeqFinishedListener;   // +0x368..+0x388
    AnimTagRefPtr m_pAnimGraphTagRef;                                         // +0x388
    CAnimGraphInstanceRef m_pAnimGraphSecondary;                              // +0x390
    void* m_pAnimGraphReserved;                                               // +0x398
    uint32_t m_hLastAnimEventSequence;                                        // +0x3a0
    uint32_t m_ClientSideAnimationListHandle;                                 // +0x3a4
    CInterpolatedVarAnimOpHistory m_iv_AnimOpHistory;                         // +0x3a8..+0x3f8
    CInterpolatedVarPoseParameters m_iv_flPoseParameter;                      // +0x3f8..+0x450
};
static_assert(offsetof(C_BaseAnimatingController, m_pAnimGraphInstance) == 0x360, "m_pAnimGraphInstance");
static_assert(offsetof(C_BaseAnimatingController, m_SeqFinishedListener) == 0x368, "m_SeqFinishedListener");
static_assert(offsetof(C_BaseAnimatingController, m_pAnimGraphTagRef) == 0x388, "m_pAnimGraphTagRef");
static_assert(offsetof(C_BaseAnimatingController, m_pAnimGraphSecondary) == 0x390, "m_pAnimGraphSecondary");
static_assert(offsetof(C_BaseAnimatingController, m_iv_AnimOpHistory) == 0x3a8, "m_iv_AnimOpHistory");
static_assert(offsetof(C_BaseAnimatingController, m_iv_flPoseParameter) == 0x3f8, "m_iv_flPoseParameter");
static_assert(sizeof(C_BaseAnimatingController) == 0x450, "C_BaseAnimatingController size");

// client.dll:0x5f4100 (338 B)
C_BaseAnimatingController::~C_BaseAnimatingController() {
}
