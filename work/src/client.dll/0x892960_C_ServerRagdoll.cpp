// src: RTTI (.?AVC_ServerRagdoll@@, .?AVC_ServerRagdollAttached@@ in client.dll:0x892960, 0x892bc0)
// Reconstructed C_ServerRagdoll methods: OnNewModel, SetupWeights.

#include "../../include/source2/client_server_ragdoll.h"

#include <string.h>

void C_ServerRagdoll::OnNewModel(WearableModelArg_t a, WearableModelArg_t b) {
    ServerRagdoll_BaseAnimatingSetModel(this, a, b);
    m_iEyeAttachment = LookupAttachment("eyes");
    BuildRagdollBoneOrder();
}

void C_ServerRagdoll::SetupWeights(
    const void* pBoneToWorld,
    int32_t nFlexWeightCount,
    float* pFlexWeights,
    float* pFlexDelayedWeights) {
    (void)pBoneToWorld;
    void* pModel = GetModel();
    if (!pModel) {
        return;
    }
    if (ServerRagdoll_GetModelFlexCount(pModel) != 0) {
        size_t nBytes = static_cast<size_t>(static_cast<int64_t>(nFlexWeightCount)) * sizeof(float);
        memset(pFlexWeights, 0, nBytes);
        if (pFlexDelayedWeights) {
            memset(pFlexDelayedWeights, 0, nBytes);
        }
    }
}
