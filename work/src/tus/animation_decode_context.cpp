// src: str "CAnimationDecodeContext::AddAnimationDecodeDesc ran out of allocator memory (1)\n"
// server.dll:0xba3b50 (210 B), 0xba3c30 (529 B); client.dll:0xaf2c00, 0xaf2ce0
#include <string.h>

#include "source2/animation_decode_context.h"
#include "source2/studio_hdr.h"

extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...); // tier0

// guess: name. The model of a loaded handle, null otherwise
static const CModel* GetModel(const CWeakHandle<InfoForResourceTypeCModel>& hModel) {
    if (hModel.m_pBinding && hModel.m_pBinding->m_nRefCount > 0)
        return static_cast<const CModel*>(hModel.m_pBinding->m_pData);
    return nullptr;
}

// guess: name. Blocks of 16 bytes and more are aligned to 16
static void* AllocForSize(CUtlScratchMemoryPool* pPool, int nSize) {
    return pPool->AllocAligned(nSize, nSize >= 16 ? 16 : 8);
}

#define WARNING_ONCE(msg)          \
    do {                           \
        static int s_nWarnings;    \
        if (s_nWarnings < 1) {     \
            ++s_nWarnings;         \
            Warning(msg);          \
        }                          \
    } while (0)

AnimationDecodeDesc_t* CAnimationDecodeContext::AddAnimationDecodeDesc(const void* pSourcePose, const CWeakHandle<InfoForResourceTypeCModel>& hModel,
                                                                       float flCycle, const void* pSequence, int nEntityIndex, bool bFlag, int nMode) {
    if (!GetModel(hModel))
        return nullptr;

    AnimationDecodeDesc_t* pDesc = static_cast<AnimationDecodeDesc_t*>(AllocForSize(m_pMemoryPool, sizeof(AnimationDecodeDesc_t)));
    if (!pDesc) {
        WARNING_ONCE("CAnimationDecodeContext::AddAnimationDecodeDesc ran out of allocator memory (1)\n");
        return nullptr;
    }

    pDesc->m_pSourcePose = pSourcePose;
    pDesc->m_nEntityIndex = nEntityIndex;
    pDesc->m_hModel.m_pBinding = hModel.m_pBinding;
    pDesc->m_pSequence = pSequence;
    pDesc->m_bFlag0d = bFlag;
    pDesc->m_nTransforms = 0;
    pDesc->m_nLayerMask = 0;
    pDesc->m_pTarget = nullptr;
    pDesc->m_flCycle = flCycle + m_flCycleOffset;
    pDesc->m_pNext = nullptr;
    pDesc->m_nMode = nMode;
    return pDesc;
}

AnimationDecodeDesc_t* CAnimationDecodeContext::AddAnimationDecodeDesc(const CWeakHandle<InfoForResourceTypeCModel>& hModel, float flCycle,
                                                                       const void* pSequence, int nTransforms, const __m128* pTransforms,
                                                                       int nPoseParameters, const float* pPoseParameters, int nEntityIndex, bool bFlag,
                                                                       int nMode) {
    const CModel* pModel = GetModel(hModel);
    if (!pModel)
        return nullptr;

    AnimationDecodeDesc_t* pDesc = static_cast<AnimationDecodeDesc_t*>(AllocForSize(m_pMemoryPool, sizeof(AnimationDecodeDesc_t)));
    if (!pDesc) {
        WARNING_ONCE("CAnimationDecodeContext::AddAnimationDecodeDesc ran out of allocator memory (1)\n");
        return nullptr;
    }

    pDesc->m_pSourcePose = nullptr;
    pDesc->m_nEntityIndex = nEntityIndex;
    pDesc->m_hModel.m_pBinding = hModel.m_pBinding;
    pDesc->m_pSequence = pSequence;
    pDesc->m_bFlag0d = bFlag;
    pDesc->m_nTransforms = nTransforms;
    pDesc->m_nLayerMask = 0;
    pDesc->m_pTarget = nullptr;
    pDesc->m_flCycle = flCycle + m_flCycleOffset;
    pDesc->m_pNext = nullptr;
    pDesc->m_nMode = nMode;

    if (nTransforms) {
        pDesc->m_pTransforms = static_cast<__m128*>(AllocForSize(m_pMemoryPool, nTransforms * sizeof(__m128)));
        if (!pDesc->m_pTransforms) {
            WARNING_ONCE("CAnimationDecodeContext::AddAnimationDecodeDesc ran out of allocator memory (2)\n");
            return nullptr;
        }
        memcpy(pDesc->m_pTransforms, pTransforms, nTransforms * sizeof(__m128));
    } else {
        pDesc->m_pTransforms = nullptr;
    }

    if (nPoseParameters) {
        int nModelParameters = pModel->GetNumPoseParameters();
        pDesc->m_pPoseParameters = static_cast<float*>(AllocForSize(m_pMemoryPool, nModelParameters * sizeof(float)));
        if (!pDesc->m_pPoseParameters) {
            WARNING_ONCE("CAnimationDecodeContext::AddAnimationDecodeDesc ran out of allocator memory (3)\n");
            return nullptr;
        }
        int nCopied = nModelParameters < nPoseParameters ? nModelParameters : nPoseParameters;
        memcpy(pDesc->m_pPoseParameters, pPoseParameters, nCopied * sizeof(float));
        if (nModelParameters > nPoseParameters)
            memset(pDesc->m_pPoseParameters + nPoseParameters, 0, (nModelParameters - nPoseParameters) * sizeof(float));
    } else {
        pDesc->m_pPoseParameters = nullptr;
    }
    return pDesc;
}
