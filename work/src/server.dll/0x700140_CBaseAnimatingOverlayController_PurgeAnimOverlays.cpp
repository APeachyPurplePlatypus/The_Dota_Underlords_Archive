// src: RTTI (.?AVCBaseAnimatingOverlayController@@, .?AVCAnimationLayer@@ in server.dll:0x700140, 181 B);
//      schema (work/schemas/server.dll.json: CBaseAnimatingController 0x338, CBaseAnimatingOverlayController 0x388,
//              CNetworkedSequenceOperation 0x40, CSequenceTransitioner2 0x1d8, CAnimationLayer 0xb0);
//      imp:tier0.dll!g_pMemAlloc.
// src: guess - CBaseAnimatingOverlayController::PurgeAnimOverlays clears m_AnimOverlay and reports network change.

#include <stddef.h>
#include <stdint.h>

#include "source2/server_entities.h"
#include "source2/client_wrapped_interpolated_var.h"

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

class CBaseAnimatingOverlayController;

class CAnimationLayer {
public:
    ~CAnimationLayer() {}

    virtual CSchemaClassBinding* Schema_DynamicBinding();
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx);

    CEntityInstance* m_pChainEntity;           // +0x08
    ChangeAccessorFieldPathIndex_t m_PathIndex;// +0x10
    struct LayerOperation : CNetworkedSequenceOperation {
        void NotifyFieldChanged(uint32_t, int32_t, uint16_t) override;
    };
    LayerOperation m_op;                       // +0x18..+0x58
    int32_t m_nOrder;                          // +0x58
    CNetworkedQuantizedFloat m_flPlaybackRate; // +0x60..+0x78
    bool m_bLooping;                           // +0x78
    int32_t m_nNewSequenceParity;              // +0x7c
    int32_t m_nFlags;                          // +0x80
    bool m_bSequenceFinished;                  // +0x84
    float m_flKillRate;                        // +0x88
    float m_flKillDelay;                       // +0x8c
    float m_flLayerAnimtime;                   // +0x90
    float m_flLayerFadeOuttime;                // +0x94
    int32_t m_nActivity;                       // +0x98
    int32_t m_nPriority;                       // +0x9c
    float m_flLastEventCycle;                  // +0xa0
    float m_flLastAccess;                      // +0xa4
    CBaseAnimatingOverlayController* m_pOwner; // +0xa8
};
static_assert(sizeof(CAnimationLayer) == 0xb0, "CAnimationLayer size");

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

class CAnimGraphTransitionContext {
public:
    virtual void OnAnimGraphContextDestroy();

    void* m_pGraphResource; // +0x08
    void* m_pGraphBinding;  // +0x10
    void* m_pRefCounted;    // +0x18
};
static_assert(sizeof(CAnimGraphTransitionContext) == 0x20, "CAnimGraphTransitionContext size");

class CBaseAnimatingController
    : public CSkeletonAnimationController
    , public IAnimGraphSequenceFinishedListener {
public:
    CNetworkedSequenceOperation m_baseLayer;               // +0x18..+0x58
    bool m_bSequenceFinished;                              // +0x58
    float m_flGroundSpeed;                                 // +0x5c
    float m_flLastEventCycle;                              // +0x60
    float m_flLastEventAnimTime;                           // +0x64
    CNetworkedQuantizedFloat m_flPlaybackRate;             // +0x68..+0x80
    float m_flPrevAnimTime;                                // +0x80
    float m_flPoseParameter[24];                           // +0x84..+0xe4
    bool m_bClientSideAnimation;                           // +0xe4
    bool m_bNetworkedAnimationInputsChanged;               // +0xe5
    int32_t m_nNewSequenceParity;                          // +0xe8
    int32_t m_nResetEventsParity;                          // +0xec
    float m_flIKGroundContactTime;                         // +0xf0
    float m_flIKGroundMinHeight;                           // +0xf4
    float m_flIKGroundMaxHeight;                           // +0xf8
    float m_flIkZAdjustAmount[11];                         // +0xfc..+0x128
    CSequenceTransitioner2 m_SequenceTransitioner;         // +0x128..+0x300
    class CAnimGraphSaveableInstance* m_pAnimGraphInstance;// +0x300
    CAnimGraphTransitionContext m_AnimGraphContext;        // +0x308..+0x328
    void* m_pAnimGraphModelRef;                            // +0x328
    void* m_pAnimGraphStateRef;                            // +0x330
};
static_assert(sizeof(CBaseAnimatingController) == 0x338, "CBaseAnimatingController size");

struct CNetworkChangeCallback {
    void* m_pContext;
    void (*m_pfnCallback)(void*);
};

extern void NotifyEmbeddedVectorChange(void* pOwnerContext); // src: server.dll:0xb3a5b0; guess: name

template <typename T>
class CUtlVectorEmbeddedNetworkVar {
public:
    enum { EXTERNAL_FLAGS = 0xC0000000u };

    void PrepareNetworkChange(); // src: server.dll:0x71c7d0; guess: name

    void Purge() {
        int nPrevCount = m_Size;
        for (int i = m_Size; --i >= 0;) {
            m_pMemory[i].~T();
        }
        m_Size = 0;
        if ((static_cast<uint32_t>(m_nGrowSize) & EXTERNAL_FLAGS) == 0) {
            if (m_pMemory) {
                g_pMemAlloc->Free(m_pMemory);
                m_pMemory = nullptr;
            }
            m_nAllocationCount = 0;
        }
        if (nPrevCount > 0) {
            PrepareNetworkChange();
            if (!m_bSuppressNotification) {
                NotifyEmbeddedVectorChange(m_pOwnerContext);
            }
            if (m_pChangeCallback) {
                m_pChangeCallback->m_pfnCallback(m_pChangeCallback->m_pContext);
            }
        }
    }

    int32_t m_Size;                           // +0x00
    T* m_pMemory;                             // +0x08
    int32_t m_nAllocationCount;               // +0x10
    int32_t m_nGrowSize;                      // +0x14
    void* m_pOwnerContext;                    // +0x18
    CNetworkChangeCallback* m_pChangeCallback;// +0x20
    void* m_pNetworkChainer;                  // +0x28
    uint64_t m_nFieldPathIndex;               // +0x30
    void* m_pOwnerObject;                     // +0x38
    bool m_bSuppressNotification;             // +0x40
    bool m_bDirty;                            // +0x41
};
static_assert(sizeof(CUtlVectorEmbeddedNetworkVar<CAnimationLayer>) == 0x48, "CUtlVectorEmbeddedNetworkVar size");

class CBaseAnimatingOverlayController : public CBaseAnimatingController {
public:
    // src: guess - server.dll:0x700140 (181 B), purges m_AnimOverlay and fires network change notifications.
    void PurgeAnimOverlays();

    CUtlVectorEmbeddedNetworkVar<CAnimationLayer> m_AnimOverlay; // +0x338..+0x380
    uint64_t m_nOverlayExtra;                                    // +0x380..+0x388
};
static_assert(offsetof(CBaseAnimatingOverlayController, m_AnimOverlay) == 0x338, "m_AnimOverlay");
static_assert(sizeof(CBaseAnimatingOverlayController) == 0x388, "CBaseAnimatingOverlayController size");

void CBaseAnimatingOverlayController::PurgeAnimOverlays() {
    m_AnimOverlay.Purge();
}
