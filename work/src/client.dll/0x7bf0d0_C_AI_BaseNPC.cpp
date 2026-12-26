// src: RTTI (.?AVC_AI_BaseNPC@@ in client.dll:0x7bf330)
// Reconstructed C_AI_BaseNPC methods: ComputeBoneBufferSize.

#include "../../include/source2/client_ai_basenpc.h"

static inline int32_t GetSkeletonBoneCount(const CNpcSkeletonState* pSkel) {
    CNpcModelRef* pRef = pSkel->m_pModelRef;
    if (pRef && pRef->m_pModel) {
        return Npc_GetModelBoneCount(pRef->m_pModel);
    }
    return 0;
}

int32_t C_AI_BaseNPC::ComputeBoneBufferSize(const CNpcSkeletonState* pSkel) {
    if (m_vecVelocity[0x41] != 0) {
        return GetSkeletonBoneCount(pSkel) * 48;
    }
    return GetSkeletonBoneCount(pSkel) * 64;
}
