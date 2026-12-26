#pragma once
// src: RTTI (.?AVNetworkVar_m_animationController@C_BodyComponentBaseAnimatingOverlay@@ in client.dll)
//      schema (work/schemas/client.dll.json: C_BaseAnimatingController 0x450, C_BaseAnimatingOverlayController 0x4b8)
//      disasm client.dll:0x5fd1d0, 0x5fbc60
// Canonical Source 2 C_BaseAnimatingOverlayController method declarations
// (reads client_base_animating_controller.h, client_entities.h, predictioncopy.h 100% read-only; 0 ODR collisions).

#include <stddef.h>
#include <stdint.h>

#include "source2/client_base_animating_controller.h"
#include "source2/predictioncopy.h"

// Overlay interpolated var entry (0x50 B stride in C_BaseAnimatingOverlayController::m_iv_AnimOverlay)
class CAnimOverlayInterpVar {
public:
    virtual ~CAnimOverlayInterpVar(); // vtable at +0x00
    void* m_pValue;                   // +0x08
    void* m_pHistory;                 // +0x10
    int32_t m_nHistoryCount;          // +0x18
    int32_t m_nLastTick;              // +0x1c
    uint32_t m_nFlagsAndCount;        // +0x20
    uint32_t m_nAlign24;              // +0x24
    void* m_pLastNetworked;           // +0x28
    void* m_pLoopHistory;             // +0x30
    const char* m_pszDebugName;       // +0x38
    void* m_pOwnerController;         // +0x40
    void* m_pLerpFuncs;               // +0x48
};
static_assert(sizeof(CAnimOverlayInterpVar) == 0x50, "CAnimOverlayInterpVar size");

struct CAnimUpdateContextArg {
    uint64_t m_nValue;
    CAnimUpdateContextArg(const CAnimUpdateContextArg& other) : m_nValue(other.m_nValue) {}
};

// C_BaseAnimatingController extended base (inherits frozen C_BaseAnimatingController read-only)
class C_BaseAnimatingControllerOps : public C_BaseAnimatingController {
public:
    class CUtlString GetPoseParameterDebugName(int nIndex); // client.dll:0x5f4c10 guess: name
    void BaseUpdateInterpolation(CAnimUpdateContextArg a, CAnimUpdateContextArg b); // src: client.dll:0x5f9d10
};

extern void ResetClientAnimationLayer(CAnimationLayer* pLayer); // src: client.dll:0x5e0030

// Schema: C_BaseAnimatingOverlayController (0x4b8 B, inherits C_BaseAnimatingController 0x450 B)
class C_BaseAnimatingOverlayControllerOps : public C_BaseAnimatingControllerOps {
public:
    // m_AnimOverlay (+0x450..+0x498, 72 B schema C_UtlVectorEmbeddedNetworkVar<CAnimationLayer>)
    int32_t m_nAnimOverlayCount;               // +0x450
    int32_t m_nAnimOverlayAlign454;            // +0x454
    CAnimationLayer* m_pAnimOverlays;          // +0x458
    int32_t m_nAnimOverlayAlloc;               // +0x460
    uint32_t m_nAnimOverlayGrowFlags;          // +0x464
    void* m_pOverlayElementsMirror;            // +0x468
    void* m_pOverlayChanged;                   // +0x470
    void* m_pOverlayChainerEntity;             // +0x478
    uint64_t m_nOverlayPathIndex;              // +0x480
    void* m_pOverlayOwner;                     // +0x488
    uint8_t m_nAnimOverlayFlags90;             // +0x490
    bool m_bAnimOverlayDirty;                  // +0x491
    uint16_t m_nAnimOverlayAlign92;            // +0x492
    uint32_t m_nAnimOverlayAlign94;            // +0x494

    // m_iv_AnimOverlay (+0x498..+0x4b8, 32 B schema CUtlVector<CInterpolatedVar<...>>)
    int32_t m_nOverlayInterpCount;             // +0x498
    int32_t m_nOverlayInterpAlign49C;          // +0x49c
    CAnimOverlayInterpVar* m_pOverlayInterps;  // +0x4a0
    int32_t m_nOverlayInterpAlloc;             // +0x4a8
    int32_t m_nOverlayInterpGrow;              // +0x4ac
    void* m_pOverlayInterpsMirror;             // +0x4b0

    // public SDK game/server/BaseAnimatingOverlay.h names
    int AddLayeredSequence(HSequence hSequence, int iPriority); // src: client.dll:0x5fd380
    int AddGestureSequence(HSequence hSequence, float flDuration); // client.dll:0x5fd290
    CAnimationLayer* GetAnimOverlay(int iIndex) { return iIndex < m_nAnimOverlayCount ? &m_pAnimOverlays[iIndex] : nullptr; }
    void EnumerateOverlaySubObjects(IAnimControllerVisitor* pVisitor);                 // src: client.dll:0x5fd1d0 (3ch)
    void UpdateOverlayInterpolation(CAnimUpdateContextArg a, CAnimUpdateContextArg b); // src: client.dll:0x5fbc60 (5ch)
};
static_assert(offsetof(C_BaseAnimatingOverlayControllerOps, m_nAnimOverlayCount) == 0x450, "m_nAnimOverlayCount");
static_assert(offsetof(C_BaseAnimatingOverlayControllerOps, m_bAnimOverlayDirty) == 0x491, "m_bAnimOverlayDirty");
static_assert(offsetof(C_BaseAnimatingOverlayControllerOps, m_nOverlayInterpCount) == 0x498, "m_nOverlayInterpCount");
static_assert(sizeof(C_BaseAnimatingOverlayControllerOps) == 0x4b8, "C_BaseAnimatingOverlayControllerOps size");
