#pragma once
// src: str "CAnimationDecodeContext::AddAnimationDecodeDesc ran out of allocator memory (1)\n" .. "(3)\n" (server.dll:0xba3c30, 0xba3b50);
//      callers server.dll:0x7880c0 (CSimSequenceSetup::Setup) and 0x788160. guess: member names
#include <stddef.h>
#include <stdint.h>

#include "mathlib_types.h"
#include "resource_strong_handle.h"
#include "tier1/utlscratchmemory.h"

struct InfoForResourceTypeCModel;

// One sequence to be decoded, in the scratch memory of the context.
struct AnimationDecodeDesc_t {
    CWeakHandle<InfoForResourceTypeCModel> m_hModel; // +0x00
    float m_flCycle;                         // +0x08 with the offset of the context
    uint8_t m_nLayerMask;                    // +0x0c a bit per layer slot (server.dll:0xba3ae2)
    bool m_bFlag0d;                          // +0x0d use not known
    uint8_t m_nTransforms;                   // +0x0e number of elements at +0x10
    __m128* m_pTransforms;                   // +0x10
    float* m_pPoseParameters;                // +0x18 one per pose parameter of the model
    const void* m_pTarget;                   // +0x20 set when the description is added to the list (server.dll:0xba3b06)
    const void* m_pSequence;                 // +0x28
    int32_t m_nEntityIndex;                  // +0x30
    int32_t m_nMode;                         // +0x34
    const void* m_pSourcePose;               // +0x38
    AnimationDecodeDesc_t* m_pNext;          // +0x40 (server.dll:0xba3b44)
};
static_assert(sizeof(AnimationDecodeDesc_t) == 0x48, "AnimationDecodeDesc_t size");

class CAnimationDecodeContext {
public:
    // src: server.dll:0xba3b50. A description that starts from a pose
    AnimationDecodeDesc_t* AddAnimationDecodeDesc(const void* pSourcePose, const CWeakHandle<InfoForResourceTypeCModel>& hModel, float flCycle,
                                                  const void* pSequence, int nEntityIndex, bool bFlag, int nMode);
    // src: server.dll:0xba3c30. A description with the poses and pose parameters copied
    AnimationDecodeDesc_t* AddAnimationDecodeDesc(const CWeakHandle<InfoForResourceTypeCModel>& hModel, float flCycle, const void* pSequence,
                                                  int nTransforms, const __m128* pTransforms, int nPoseParameters, const float* pPoseParameters,
                                                  int nEntityIndex, bool bFlag, int nMode);

    float m_flCycleOffset;             // +0x00
    uint32_t m_nUnreferenced04;        // use not known
    int32_t m_nDescs;                  // +0x08
    AnimationDecodeDesc_t* m_pFirst;   // +0x10
    AnimationDecodeDesc_t* m_pLast;    // +0x18
    CUtlScratchMemoryPool* m_pMemoryPool; // +0x20
};
