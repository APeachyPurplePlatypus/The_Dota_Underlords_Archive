// src: RTTI (.?AVC_BaseViewModel@@ in client.dll) + str "attach_camera" (0xe6b8d0)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BaseViewModel straight-line virtual methods (5 RVAs):
//   UpdateViewModelAttachment (0x7edf50, 53 B), RemoveEffects (0x7b7350, 65 B),
//   AdjustViewModelOrigin (0x7eb520, 72 B), SetViewModelModel (0x7edf00, 74 B),
//   AdjustViewModelMatrix (0x7eb490, 141 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

struct CViewModelHelpers {
    static void GetSkeletonAttachmentTransform(CSkeletonInstance* pSkel, uint8_t nIndex, Vector* pOrigin, QAngle* pAngles); // src: client.dll:0x770ca0
    static void ApplyViewModelOffset(C_BasePlayer* pPlayer, Vector* pOrigin, bool bInvert);                                 // src: client.dll:0x7eb180
};

// client.dll:0x7edf50 (53 B)
void C_BaseViewModel::UpdateViewModelAttachment() {
    BaseViewModelUpdate();
    Vector vPos;
    QAngle angRot;
    CViewModelHelpers::GetSkeletonAttachmentTransform(m_pGameSceneNode->GetSkeletonInstance(), 1, &vPos, &angRot);
}

// client.dll:0x7b7350 (65 B)
void C_BaseViewModel::RemoveEffects(uint32_t nEffects) {
    SetEffects(m_fEffects & ~nEffects);
    if (nEffects & 0x20u) {
        OnShadowEffectChanged();
    }
}

// client.dll:0x7eb520 (72 B)
void C_BaseViewModel::AdjustViewModelOrigin(Vector* pOrigin) {
    C_BaseEntity* pOwner = GetOwnerEntity();
    C_BasePlayer* pPlayer = (pOwner && pOwner->IsPlayer()) ? static_cast<C_BasePlayer*>(pOwner) : nullptr;
    CViewModelHelpers::ApplyViewModelOffset(pPlayer, pOrigin, true);
}

// client.dll:0x7edf00 (74 B)
void C_BaseViewModel::SetViewModelModel(WearableModelArg_t arg1, WearableModelArg_t arg2) {
    BaseViewModelSetModel(arg1, arg2);
    m_iCameraAttachment = LookupAttachment("attach_camera");
}

// client.dll:0x7eb490 (141 B)
void C_BaseViewModel::AdjustViewModelMatrix(void* pUnused, float (*pMat)[4]) {
    (void)pUnused;
    C_BaseEntity* pOwner = GetOwnerEntity();
    C_BasePlayer* pPlayer = (pOwner && pOwner->IsPlayer()) ? static_cast<C_BasePlayer*>(pOwner) : nullptr;
    Vector vOrigin;
    vOrigin.x = pMat[0][3];
    vOrigin.y = pMat[1][3];
    vOrigin.z = pMat[2][3];
    CViewModelHelpers::ApplyViewModelOffset(pPlayer, &vOrigin, false);
    pMat[0][3] = vOrigin.x;
    pMat[1][3] = vOrigin.y;
    pMat[2][3] = vOrigin.z;
}
