// src: RTTI (.?AVC_BaseAnimatingOverlayController@@ in client.dll:0xe1f8d0, 0xe1f9d0)
//      schema (work/schemas/client.dll.json C_BaseAnimatingController 0x450, C_BaseAnimatingOverlayController 0x4b8)
//      disasm client.dll:0x5fb360 (247 B)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"
#include "../../include/source2/networked_quantized_float.h"
#include "../../include/source2/tier1/utlmemory.h"

extern CEntityInstance* g_pNetworkVarChainerDefault; // src: client.dll:0x111afb8
extern void* AdjustDelegateThis(void* pThis); // src: FastDelegate MI this-adjuster (client.dll:0x074420)

struct CNetworkVarChangeDelegate {
    void* m_pThis; // +0x00
    void* m_pFn;   // +0x08

    CNetworkVarChangeDelegate() : m_pThis(nullptr), m_pFn(nullptr) {}

    static void* operator new(size_t nSize) {
        return g_pMemAlloc->Alloc(nSize);
    }
};
static_assert(sizeof(CNetworkVarChangeDelegate) == 0x10, "CNetworkVarChangeDelegate size");

struct CNetworkVarChainerPtr {
    CEntityInstance* m_pEntity; // +0x00

    CNetworkVarChainerPtr(CEntityInstance* pDefault) : m_pEntity(nullptr) {
        if (pDefault) {
            m_pEntity = pDefault;
        }
    }
};
static_assert(sizeof(CNetworkVarChainerPtr) == 0x08, "CNetworkVarChainerPtr size");

struct CNetworkVarFieldPath { // src: str fieldpath.h (CFieldPath layout, sizeof 0x18)
    union {
        uint16_t* m_pElements;
        uint16_t m_InlineElements[8];
    };
    int16_t m_nCount;
    bool m_bReadOnly;

    CNetworkVarFieldPath() : m_nCount(0), m_bReadOnly(false) {}
};
static_assert(sizeof(CNetworkVarFieldPath) == 0x18, "CNetworkVarFieldPath size");

class C_BaseAnimatingOverlayController;

// src: schema - CNetworkedSequenceOperation (0x40), embedded at +0x18 in CAnimationLayer
struct CNetworkedSequenceOperation {
    void* m_pVtable;
    int32_t m_hSequence;
    float m_flPrevCycle;
    float m_flCycle;
    CNetworkedQuantizedFloat m_flWeight;
    bool m_bSequenceChangeNetworked;
    bool m_bDiscontinuity;
    float m_flPrevCycleFromDiscontinuity;
    float m_flPrevCycleForAnimEventDetection;
};
static_assert(sizeof(CNetworkedSequenceOperation) == 0x40, "CNetworkedSequenceOperation size");

// src: schema (work/schemas/client.dll.json CAnimationLayer, sizeof 176)
class CAnimationLayer {
public:
    void* m_pVtable;
    void* m_pOwner;
    void* m_pChainer;
    CNetworkedSequenceOperation m_op;
    int32_t m_nOrder;
    CNetworkedQuantizedFloat m_flPlaybackRate;
    uint32_t m_bLooping;
    int32_t m_nNewSequenceParity;
    int32_t m_nFlags;
    uint32_t m_bSequenceFinished;
    float m_flKillRate;
    float m_flKillDelay;
    float m_flLayerAnimtime;
    float m_flLayerFadeOuttime;
    int32_t m_nActivity;
    int32_t m_nPriority;
    float m_flLastEventCycle;
    float m_flLastAccess;
    C_BaseAnimatingOverlayController* m_pOverlayController;
};
static_assert(sizeof(CAnimationLayer) == 176, "CAnimationLayer size");

template <typename T>
class C_UtlVectorEmbeddedNetworkVarStorage {
public:
    C_UtlVectorEmbeddedNetworkVarStorage(CEntityInstance* pDefault = g_pNetworkVarChainerDefault)
        : m_Size(0)
        , m_Memory()
        , m_ChainEntity(pDefault)
        , m_pChangeCallback(nullptr)
        , m_FieldPath()
        , m_bNetworkDirty(false)
        , m_bDirty(false)
    {}

    int32_t m_Size;                                // +0x00
    CUtlMemory<T, int> m_Memory;                   // +0x08
    CNetworkVarChainerPtr m_ChainEntity;           // +0x18
    CNetworkVarChangeDelegate* m_pChangeCallback;  // +0x20
    CNetworkVarFieldPath m_FieldPath;              // +0x28
    bool m_bNetworkDirty;                          // +0x40
    bool m_bDirty;                                 // +0x41
};
static_assert(sizeof(C_UtlVectorEmbeddedNetworkVarStorage<CAnimationLayer>) == 0x48, "m_AnimOverlay size");

class CAnimOverlayInterpVar {
public:
    virtual ~CAnimOverlayInterpVar();
    void* m_pValue;
    void* m_pHistory;
    int32_t m_nHistoryCount;
    int32_t m_nLastTick;
    uint32_t m_nFlagsAndCount;
    uint32_t m_nAlign24;
    void* m_pLastNetworked;
    void* m_pLoopHistory;
    const char* m_pszDebugName;
    void* m_pOwnerController;
    void* m_pLerpFuncs;
};
static_assert(sizeof(CAnimOverlayInterpVar) == 0x50, "CAnimOverlayInterpVar size");

struct CInterpolatedVarVectorOverlay {
    CInterpolatedVarVectorOverlay()
        : m_Size(0)
        , m_Memory()
        , m_bInitialized(false)
        , m_bNeedsUpdate(false)
    {}

    int32_t m_Size;                                  // +0x00
    CUtlMemory<CAnimOverlayInterpVar, int> m_Memory; // +0x08
    bool m_bInitialized;                             // +0x18
    bool m_bNeedsUpdate;                             // +0x19
};
static_assert(sizeof(CInterpolatedVarVectorOverlay) == 0x20, "m_iv_AnimOverlay size");

class IAnimGraphSequenceFinishedListener {
public:
    virtual void OnSequenceFinished();
};
static_assert(sizeof(IAnimGraphSequenceFinishedListener) == 0x08, "IAnimGraphSequenceFinishedListener size");

// Schema: work/schemas/client.dll.json C_BaseAnimatingController (sizeof 0x450 = 1104 B)
class C_BaseAnimatingController : public CSkeletonAnimationController, public IAnimGraphSequenceFinishedListener {
public:
    C_BaseAnimatingController(); // src: client.dll:0x5f3d20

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
    C_BaseAnimatingOverlayController(); // src: client.dll:0x5fb360
    void OnAnimOverlayCountChanged();   // src: client.dll:0x5fb7d0 guess: name

    C_UtlVectorEmbeddedNetworkVarStorage<CAnimationLayer> m_AnimOverlay; // +0x0450
    CInterpolatedVarVectorOverlay m_iv_AnimOverlay;                      // +0x0498
};
static_assert(offsetof(C_BaseAnimatingOverlayController, m_AnimOverlay) == 0x450, "m_AnimOverlay offset");
static_assert(offsetof(C_BaseAnimatingOverlayController, m_iv_AnimOverlay) == 0x498, "m_iv_AnimOverlay offset");
static_assert(sizeof(C_BaseAnimatingOverlayController) == 0x4b8, "C_BaseAnimatingOverlayController size");

// client.dll:0x5fb360 (247 B)
C_BaseAnimatingOverlayController::C_BaseAnimatingOverlayController()
    : C_BaseAnimatingController()
    , m_AnimOverlay()
    , m_iv_AnimOverlay()
{
    void* pThis = AdjustDelegateThis(this);
    CNetworkVarChangeDelegate* pCallback = m_AnimOverlay.m_pChangeCallback;
    if (!pCallback) {
        pCallback = new CNetworkVarChangeDelegate();
        m_AnimOverlay.m_pChangeCallback = pCallback;
    }
    union {
        void (C_BaseAnimatingOverlayController::*m_pfnMethod)();
        void* m_pfnCode;
    } cast;
    cast.m_pfnMethod = &C_BaseAnimatingOverlayController::OnAnimOverlayCountChanged;
    pCallback->m_pFn = cast.m_pfnCode;
    pCallback->m_pThis = pThis;
}
