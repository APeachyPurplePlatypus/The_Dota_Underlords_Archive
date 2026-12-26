// src: RTTI (.?AVCBaseAnimatingController@@, .?AVCSkeletonAnimationController@@,
//            .?AVIAnimGraphSequenceFinishedListener@@,
//            .?AV?$CAnimTagListenerHelper@VISequenceFinishedAnimTag@@@@,
//            .?AVIAnimTagListener@@ in server.dll);
//      schema (work/schemas/server.dll.json: CSkeletonAnimationController 0x10,
//              CBaseAnimatingController 0x338, CNetworkedSequenceOperation 0x40,
//              CSequenceTransitioner2 0x1d8).
// Reconstructed Source 2 server CBaseAnimatingController::~CBaseAnimatingController (0x6fad70, 302 B).

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/anim_tag_listener_helper.h"
#include "../../include/source2/client_anim_graph_save_restore_ops.h"
#include "../../include/source2/networked_quantized_float.h"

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

class CBaseAnimatingController;

class CSequenceTransitioner2 {
public:
    virtual void StSlot0();

    CNetworkedSequenceOperation m_currentOp;           // +0x08..+0x48
    float m_flCurrentPlaybackRate;                     // +0x48
    float m_flCurrentAnimTime;                         // +0x4c
    CTransitioningLayerEntry m_transitioningLayers[4]; // +0x50..+0x1d0
    CBaseAnimatingController* m_pOwner;                // +0x1d0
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
    ~CBaseAnimatingController(); // server.dll:0x6fad70 (302 B)

    CNetworkedSequenceOperation m_baseLayer;                                  // +0x18..+0x58
    bool m_bSequenceFinished;                                                 // +0x58
    float m_flGroundSpeed;                                                    // +0x5c
    float m_flLastEventCycle;                                                 // +0x60
    float m_flLastEventAnimTime;                                              // +0x64
    CNetworkedQuantizedFloat m_flPlaybackRate;                                // +0x68..+0x80
    float m_flPrevAnimTime;                                                   // +0x80
    float m_flPoseParameter[24];                                              // +0x84..+0xe4
    bool m_bClientSideAnimation;                                              // +0xe4
    bool m_bNetworkedAnimationInputsChanged;                                  // +0xe5
    int32_t m_nNewSequenceParity;                                             // +0xe8
    int32_t m_nResetEventsParity;                                             // +0xec
    float m_flIKGroundContactTime;                                            // +0xf0
    float m_flIKGroundMinHeight;                                              // +0xf4
    float m_flIKGroundMaxHeight;                                              // +0xf8
    float m_flIkZAdjustAmount[11];                                            // +0xfc..+0x128
    CSequenceTransitioner2 m_SequenceTransitioner;                            // +0x128..+0x300
    CAnimGraphInstanceRef m_pAnimGraphInstance;                               // +0x300
    CAnimTagListenerHelper<ISequenceFinishedAnimTag> m_SeqFinishedListener;   // +0x308..+0x328
    AnimTagRefPtr m_pAnimGraphTagRef;                                         // +0x328
    CAnimGraphInstanceRef m_pAnimGraphSecondary;                              // +0x330
};
static_assert(offsetof(CBaseAnimatingController, m_pAnimGraphInstance) == 0x300, "m_pAnimGraphInstance");
static_assert(offsetof(CBaseAnimatingController, m_SeqFinishedListener) == 0x308, "m_SeqFinishedListener");
static_assert(offsetof(CBaseAnimatingController, m_pAnimGraphTagRef) == 0x328, "m_pAnimGraphTagRef");
static_assert(offsetof(CBaseAnimatingController, m_pAnimGraphSecondary) == 0x330, "m_pAnimGraphSecondary");
static_assert(sizeof(CBaseAnimatingController) == 0x338, "CBaseAnimatingController size");

// server.dll:0x6fad70 (302 B)
CBaseAnimatingController::~CBaseAnimatingController() {
}
