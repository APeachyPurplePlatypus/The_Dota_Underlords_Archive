#pragma once
// src: RTTI (.?AVCBaseAnimatingController@@, .?AVCBaseAnimatingOverlayController@@,
//      .?AVCSkeletonAnimationController@@, .?AVIAnimGraphSequenceFinishedListener@@ in server.dll);
//      imp:tier0.dll!g_pMemAlloc;
//      schema (work/schemas/server.dll.json: CSkeletonAnimationController 0x10 [1 field],
//              CBaseAnimatingController 0x338 [17 fields],
//              CBaseAnimatingOverlayController 0x388 [1 field],
//              CNetworkedSequenceOperation 0x40 [8 fields],
//              CSequenceTransitioner2 0x1d8 [5 fields],
//              CAnimationLayer 0xb0 [15 fields]);
//      reads server_entities.h read-only.
// Standalone Source 2 server CBaseAnimatingController / CBaseAnimatingOverlayController header.

#include <stddef.h>
#include <stdint.h>

#include "server_entities.h"
#include "client_wrapped_interpolated_var.h" // CNetworkedQuantizedFloat

// ---- CNetworkedSequenceOperation (schema server.dll.json: sizeof 0x40, 8 fields) ----
struct CNetworkedSequenceOperation {
    CNetworkedSequenceOperation(); // src: server.dll:0x783800
    void OnSpawn(CBaseEntity* pOwner, class CModel* pModel, class CEntityKeyValues* pKV); // src: guess - server.dll:0x7839c0
    virtual void SeqOpSlot0();
    virtual void SeqOpSlot1();
    virtual void NotifyFieldChanged(uint32_t nOffset, int32_t nIdx, uint16_t nChain); // slot 2 (+0x10)

    int32_t m_hSequence;                     // +0x08
    float m_flPrevCycle;                     // +0x0c
    float m_flCycle;                         // +0x10
    uint32_t m_nCycleFlags;                  // +0x14
    float m_flWeightValue;                   // +0x18 (24 B CNetworkedQuantizedFloat)
    uint32_t m_nWeightScale;                 // +0x1c
    uint64_t m_nWeightMeta;                  // +0x20
    uint16_t m_nWeightEncoderIdx;            // +0x28
    uint16_t m_nWeightFlags;                 // +0x2a
    uint32_t m_nWeightExtra;                 // +0x2c
    bool m_bSequenceChangeNetworked;         // +0x30
    bool m_bDiscontinuity;                   // +0x31
    uint16_t m_nDiscontinuityFlags;          // +0x32
    float m_flPrevCycleFromDiscontinuity;    // +0x34
    float m_flPrevCycleForAnimEventDetection;// +0x38
    uint32_t m_nEventDetectFlags;            // +0x3c
};
static_assert(offsetof(CNetworkedSequenceOperation, m_hSequence) == 0x08, "m_hSequence");
static_assert(offsetof(CNetworkedSequenceOperation, m_flCycle) == 0x10, "m_flCycle");
static_assert(offsetof(CNetworkedSequenceOperation, m_flWeightValue) == 0x18, "m_flWeightValue");
static_assert(offsetof(CNetworkedSequenceOperation, m_bSequenceChangeNetworked) == 0x30, "m_bSequenceChangeNetworked");
static_assert(sizeof(CNetworkedSequenceOperation) == 0x40, "CNetworkedSequenceOperation size");

// ---- CAnimationLayer, server form (schema server.dll.json: sizeof 0xb0, 15 fields) ----
// src: RTTI .?AVCAnimationLayer@@; vtable server.dll:0xee1b60, two slots: the binding getter 0x7215c0 and the shared
//      empty stub (the embedded-struct change notification); mac552 "void CAnimationLayer::SetOwner(
//      CBaseAnimatingOverlayController *)".
// Schema class ops server.dll:0x424110: constructor 0x6ecc30 out of line; the destructor only re-stores the vtable (a
// user-written empty destructor); copy assignment is an inline self-assignment test around the out-of-line copy
// 0x6ed720 (every caller carries the pointer compare: 0x424110 op 1, the layer swap 0x434260 three times, 0x4371b3).
// The client class of the same name (predictioncopy.h) has an inline constructor and an out-of-line assignment without
// the test (client.dll:0x2f8700), so the two modules keep separate definitions.
class CBaseAnimatingOverlayController;
// src: guess - construction context read at server.dll:0x6ecc44 and 0x43427b.
extern CBaseEntity* g_pConstructingEntity;

// public Source SDK BaseAnimatingOverlay.h CAnimationLayer
enum { ANIM_LAYER_ACTIVE = 0x0001, ANIM_LAYER_AUTOKILL = 0x0002, ANIM_LAYER_KILLME = 0x0004 };

// src: guess - 16-byte active sequence entry filled by CAnimationLayer::BuildSequenceEntry (server.dll:0x6ede10)
struct AnimSequenceEntry_t {
    int32_t m_hSequence; // +0x00
    float m_flCycle;     // +0x04
    float m_flWeight;    // +0x08
    int32_t m_nFlags;    // +0x0c
};
static_assert(sizeof(AnimSequenceEntry_t) == 0x10, "AnimSequenceEntry_t size");

// src: guess - 12-byte layer timing entry collected alongside AnimSequenceEntry_t (server.dll:0x7012cd)
struct AnimSequenceMeta_t {
    float m_flPlaybackRate; // +0x00
    float m_flAnimTime;     // +0x04
    float m_flPrevCycle;    // +0x08
};
static_assert(sizeof(AnimSequenceMeta_t) == 0x0c, "AnimSequenceMeta_t size");

class CAnimationLayer {
public:
    bool IsActive() const { return (m_nFlags & ANIM_LAYER_ACTIVE) != 0; } // public Source SDK BaseAnimatingOverlay.h
    void SetSequence(HSequence hSequence, int nFlags); // server.dll:0x6ed230 guess: name, as slot 23 of the controller
    void BuildSequenceEntry(AnimSequenceEntry_t* pOut) const; // src: guess - server.dll:0x6ede10
    CAnimationLayer(); // src: server.dll:0x6ecc30
    CAnimationLayer(const CAnimationLayer& src);
    void Reset(); // src: guess - server.dll:0x6ecd70 resets sequence and layer state
    ~CAnimationLayer() {}
    CAnimationLayer& operator=(const CAnimationLayer& src) {
        if (this != &src) {
            CopyFrom(src);
        }
        return *this;
    }
    int GetAnimationEvents(float flAnimTime, float flLastEventAnimTime, int nMaxEvents, struct AnimationEvent_t* pEvents); // server.dll:0x6edbd0 guess: name
    void CopyFrom(const CAnimationLayer& src); // guess: name. src: server.dll:0x6ed720 (671 B, member-wise copy with change reports)
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope); // inlined into op 0 of the class ops

    virtual CSchemaClassBinding* Schema_DynamicBinding(); // slot 0
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 1 (shared empty stub)

    CEntityInstance* m_pChainEntity;           // +0x08 guess: name. The entity told about member changes (0x6ed720: `[p+8]`, its identity flags, slot 20)
    ChangeAccessorFieldPathIndex_t m_PathIndex; // +0x10 guess: name (0x6ed720 passes it as the path index; 0xffff = none)
    // src: guess - the embedded operation overrides the notification slot
    // (server.dll:0x4342c7 installs vtable 0xee1b30 after the base ctor).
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
    CBaseAnimatingOverlayController* m_pOwner; // +0xa8 (mac552 SetOwner)
};
static_assert(offsetof(CAnimationLayer, m_op) == 0x18, "CAnimationLayer::m_op offset");
static_assert(offsetof(CAnimationLayer, m_flPlaybackRate) == 0x60, "CAnimationLayer::m_flPlaybackRate offset");
static_assert(offsetof(CAnimationLayer, m_flLastAccess) == 0xa4, "CAnimationLayer::m_flLastAccess offset");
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
static_assert(offsetof(CTransitioningLayerEntry, m_nOrder) == 0x54, "CTransitioningLayerEntry::m_nOrder");
static_assert(sizeof(CTransitioningLayerEntry) == 0x60, "CTransitioningLayerEntry size");

class CBaseAnimatingController;

// ---- CSequenceTransitioner2 (schema server.dll.json: sizeof 0x1d8, 5 fields) ----
class CSequenceTransitioner2 {
public:
    virtual void StSlot0();

    CNetworkedSequenceOperation m_currentOp;          // +0x08..+0x48
    float m_flCurrentPlaybackRate;                    // +0x48
    float m_flCurrentAnimTime;                        // +0x4c
    CTransitioningLayerEntry m_transitioningLayers[4];// +0x50..+0x1d0
    CBaseAnimatingController* m_pOwner;               // +0x1d0
};
static_assert(offsetof(CSequenceTransitioner2, m_currentOp) == 0x08, "m_currentOp");
static_assert(offsetof(CSequenceTransitioner2, m_flCurrentPlaybackRate) == 0x48, "m_flCurrentPlaybackRate");
static_assert(offsetof(CSequenceTransitioner2, m_transitioningLayers) == 0x50, "m_transitioningLayers");
static_assert(offsetof(CSequenceTransitioner2, m_pOwner) == 0x1d0, "m_pOwner");
static_assert(sizeof(CSequenceTransitioner2) == 0x1d8, "CSequenceTransitioner2 size");

// CSkeletonAnimationController is shared through server_entities.h.
static_assert(sizeof(CSkeletonAnimationController) == 0x10, "CSkeletonAnimationController size");
class IAnimGraphSequenceFinishedListener {
public:
    virtual void OnAnimGraphSequenceFinished();
};

// ---- CBaseAnimatingController (schema server.dll.json: sizeof 0x338, 17 fields) ----
class CBaseAnimatingController
    : public CSkeletonAnimationController
    , public IAnimGraphSequenceFinishedListener {
public:
    typedef CBaseAnimatingController ThisClass;
    // so7 2026-11-29: special members are out of line and the destructor is called directly (schema class ops
    // server.dll:0x426c50: `if (p) { destructor; sized free }`).
    CBaseAnimatingController();                                               // src: server.dll:0x6faac0
    CBaseAnimatingController& operator=(const CBaseAnimatingController& src); // src: server.dll:0x4375b0
    ~CBaseAnimatingController();                                              // src: server.dll:0x6fad70
    static void Schema_RegisterFieldTypes(ISchemaSystemTypeScope* pScope);    // inlined into op 0 of the class ops

    void PostDataUpdate(class C_BaseEntity* pOwner, int32_t nUpdateType) override; // server.dll:0x6fb240
    void OnModelChanged(class C_BaseEntity* pOwner, int32_t nUpdateType) override; // server.dll:0x6fb1c0 (123 B); reads neither parameter
    void UpdateAnimationInterval(CAnimSequenceArg a, CAnimSequenceArg b) override; // src: server.dll:0x6ff0e0
    float SequenceDuration(HSequence hSequence) override;                          // src: str, server.dll:0x722070
    float LastVisibleCycle(class CStudioHdr* pStudioHdr, HSequence hSequence);     // src: str, server.dll:0x6fd570
    // RTTI vtable of CBaseAnimatingController (server.dll:0xee0e58) has 31 slots; slot 26 (+0xd0) is NetworkStateChanged
    virtual void NetworkStateChanged(uint32_t nOffset, int32_t nArrayIdx, ChangeAccessorFieldPathIndex_t nChainIdx); // slot 26 (+0xd0)
    virtual void ControllerSlot27(); // empty (server.dll:0x95180)
    virtual void ControllerSlot28(); // empty (server.dll:0x95180)
    virtual float GetPlaybackRate(); // slot 29 (+0xe8) SDK name; server.dll:0x2ddfb0
    virtual void CollectSequences(CUtlVector<AnimSequenceEntry_t>* pEntries, CUtlVector<AnimSequenceMeta_t>* pMeta); // src: guess - slot 30 (+0xf0), server.dll:0x6ff530

    // public Source SDK CBaseAnimating::ResetClientsideFrame; the convar it reads is "anim_resetclientsideframe_old_behavior"
    void ResetClientsideFrame(); // server.dll:0x6fb300
    void OnSpawn(CBaseEntity* pOwner, class CEntityKeyValues* pKV); // src: guess - slot 5 (+0x28), server.dll:0x6fb060
    void ResetAnimGraph();                                          // src: guess - server.dll:0x6fc3d0

    // Collects the animation events between the last checked cycle and the current one. guess: name
    int GetAnimationEvents(float flAnimTime, float flLastEventAnimTime, int nMaxEvents, struct AnimationEvent_t* pEvents); // server.dll:0x6fd6c0

    CNetworkedSequenceOperation m_baseLayer;       // +0x18..+0x58
    bool m_bSequenceFinished;                      // +0x58
    float m_flGroundSpeed;                         // +0x5c
    float m_flLastEventCycle;                      // +0x60
    float m_flLastEventAnimTime;                   // +0x64
    uint8_t m_flPlaybackRate[24];                  // +0x68..+0x80
    float m_flPrevAnimTime;                        // +0x80
    float m_flPoseParameter[24];                   // +0x84..+0xe4
    CNetworkVar(bool, m_bClientSideAnimation);     // +0xe4
    bool m_bNetworkedAnimationInputsChanged;       // +0xe5
    int32_t m_nNewSequenceParity;                  // +0xe8
    int32_t m_nResetEventsParity;                  // +0xec
    float m_flIKGroundContactTime;                 // +0xf0
    float m_flIKGroundMinHeight;                   // +0xf4
    float m_flIKGroundMaxHeight;                   // +0xf8
    float m_flIkZAdjustAmount[11];                 // +0xfc..+0x128
    CSequenceTransitioner2 m_SequenceTransitioner; // +0x128..+0x300
    class CAnimGraphSaveableInstance* m_pAnimGraphInstance; // +0x300 guess: name; counted reference (server.dll:0x6febc0 replaces it)
    uint8_t m_SequenceTransitionerTail[48];        // +0x308..+0x338 (m_SequenceTransitioner schema span 528 B)
};
static_assert(offsetof(CBaseAnimatingController, m_baseLayer) == 0x18, "m_baseLayer");
static_assert(offsetof(CBaseAnimatingController, m_flPrevAnimTime) == 0x80, "m_flPrevAnimTime");
static_assert(offsetof(CBaseAnimatingController, m_flPoseParameter) == 0x84, "m_flPoseParameter");
static_assert(offsetof(CBaseAnimatingController, m_bClientSideAnimation) == 0xe4, "m_bClientSideAnimation");
static_assert(offsetof(CBaseAnimatingController, m_bNetworkedAnimationInputsChanged) == 0xe5, "m_bNetworkedAnimationInputsChanged");
static_assert(offsetof(CBaseAnimatingController, m_flIkZAdjustAmount) == 0xfc, "m_flIkZAdjustAmount");
static_assert(offsetof(CBaseAnimatingController, m_SequenceTransitioner) == 0x128, "m_SequenceTransitioner");
static_assert(sizeof(CBaseAnimatingController) == 0x338, "CBaseAnimatingController size");

// ---- CBaseAnimatingOverlayController (schema server.dll.json: sizeof 0x388, 1 field) ----
class CBaseAnimatingOverlayController : public CBaseAnimatingController {
public:
    void UpdateAnimationInterval(CAnimSequenceArg a, CAnimSequenceArg b) override;// server.dll:0x700470 (40 B)
    void CollectSequences(CUtlVector<AnimSequenceEntry_t>* pEntries, CUtlVector<AnimSequenceMeta_t>* pMeta) override; // src: guess - slot 30 (+0xf0), server.dll:0x701050 (731 B)

    bool IsValidLayer(int iLayer) { // public Source SDK BaseAnimatingOverlay.cpp
        return iLayer >= 0 && iLayer < m_AnimOverlay.Count() && m_AnimOverlay[iLayer].IsActive();
    }
    void SetLayerAutokill(int iLayer, bool bAutokill) { // public Source SDK BaseAnimatingOverlay.cpp
        if (!IsValidLayer(iLayer))
            return;
        if (bAutokill)
            m_AnimOverlay[iLayer].m_nFlags |= ANIM_LAYER_AUTOKILL;
        else
            m_AnimOverlay[iLayer].m_nFlags &= ~ANIM_LAYER_AUTOKILL;
    }
    CAnimationLayer* GetAnimOverlay(int iIndex) { // public Source SDK BaseAnimatingOverlay.h
        return iIndex >= 0 && iIndex < m_AnimOverlay.Count() ? &m_AnimOverlay[iIndex] : nullptr;
    }
    int AddLayeredSequence(HSequence hSequence, int iPriority); // server.dll:0x701a60; public Source SDK BaseAnimatingOverlay.h
    void SetLayerWeight(int iLayer, float flWeight);            // server.dll:0x702970; public Source SDK BaseAnimatingOverlay.h

    // The schema type is CUtlVectorEmbeddedNetworkVar<CAnimationLayer> (72 B); its front is the vector.
    CUtlVector<CAnimationLayer> m_AnimOverlay; // +0x338
    uint64_t m_AnimOverlayRest[6];             // +0x350..+0x380
    uint64_t m_nOverlayExtra;  // +0x380..+0x388
};
static_assert(offsetof(CBaseAnimatingOverlayController, m_AnimOverlay) == 0x338, "m_AnimOverlay");
static_assert(sizeof(CBaseAnimatingOverlayController) == 0x388, "CBaseAnimatingOverlayController size");

void Skeleton_UpdateAnimGraphState(CSkeletonInstance* pSkeleton); // src: guess - server.dll:0x78f0f0
