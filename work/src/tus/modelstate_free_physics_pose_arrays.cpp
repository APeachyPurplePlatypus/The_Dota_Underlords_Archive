// src: RTTI .?AVCModelState@@; called when the physics aggregate is torn down (server.dll:0x787bf0, client.dll:0x76ae6b).
//      Matches server.dll:0x7876e0 (216 B) and client.dll:0x76a7e0 (216 B) under canonical game /GL recipe.
//      Note: +0x208 and +0x218 are CUtlVector<int16_t, CUtlMemoryConservative<int16_t>> in the shipped layout
//      (represented as count/pointer pairs in source2/client_entities.h); PurgeConservativeMap mirrors their Purge().
#include "source2/client_entities.h"

static void PurgeConservativeMap(int32_t& nCount, int16_t*& pData) {
    nCount = 0;
    g_pMemAlloc->Free(pData);
    pData = nullptr;
}

// src: guess - CModelState::FreePhysicsPoseArrays (server.dll:0x7876e0, client.dll:0x76a7e0)
void CModelState::FreePhysicsPoseArrays() {
    m_vecPhysicsToModelBone.Purge();
    m_vecModelToPhysicsBone.Purge();
    PurgeConservativeMap(m_nAnimGraphBoneMapCount, m_pAnimGraphBoneMap);
    PurgeConservativeMap(m_nAnimGraphNameMapCount, m_pAnimGraphNameMap);
}
