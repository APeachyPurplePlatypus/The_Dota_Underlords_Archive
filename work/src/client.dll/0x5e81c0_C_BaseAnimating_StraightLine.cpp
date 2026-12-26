// src: RTTI (.?AVC_BaseAnimating@@ in client.dll, vtable 0xe20598)
// Schema provenance: work/schemas/client.dll.json via work/include/source2/client_entities.h
// Reconstructed Source 2 C_BaseAnimating straight-line virtual methods (8 RVAs):
//   GetSequenceSpeedPlus50 (0x5e93e0, 26 B), ClearSequenceFinished (0x5e81c0, 46 B),
//   GetSequenceGroundSpeed (0x5e93a0, 49 B), GetAttachmentMatrix (0x5e8020, 54 B),
//   GetFadeScale (0x5e6cb0, 56 B), ResetAnimationController (0x074450, 59 B),
//   ShouldUpdateAnimGraph (0x5e8720, 62 B), OnPostAnimUpdate (0x5e6670, 133 B).
// Compiler: MSVC 14.29 (`--profile valve --toolset 14.29 -- /Ob3`)

#define SOURCE2_NO_GLOBAL_NEW
#include <stddef.h>
#include <stdint.h>

#include "../../include/source2/client_entities.h"

struct CAnimHelpers {
    static bool GetSkeletonAttachment(CSkeletonInstance* pSkel, uint8_t nAttachment, void* pOut); // src: client.dll:0x770df0
    static uint32_t GetModelFlags(void* pModel);                                                  // src: client.dll:0xaef220
    static void UpdateSequenceTransitioner(void* pTransitioner, float flAnimTime);                // src: client.dll:0x891660
};

// client.dll:0x5e93e0 (26 B)
float C_BaseAnimating::GetSequenceSpeedPlus50() {
    return GetSequenceBaseSpeed() + 50.0f;
}

// client.dll:0x5e81c0 (46 B)
void C_BaseAnimating::ClearSequenceFinished() {
    CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
    ISkeletonAnimationController* pCtrl = pSkel ? pSkel->m_pAnimationController : nullptr;
    pCtrl->m_bSequenceFinished = false;
}

// client.dll:0x5e93a0 (49 B)
float C_BaseAnimating::GetSequenceGroundSpeed() {
    CSkeletonInstance* pSkel = m_pGameSceneNode->GetSkeletonInstance();
    ISkeletonAnimationController* pCtrl = pSkel ? pSkel->m_pAnimationController : nullptr;
    return pCtrl->m_flGroundSpeed;
}

// client.dll:0x5e8020 (54 B)
bool C_BaseAnimating::GetAttachmentMatrix(uint8_t nAttachment, void* pOut) {
    return CAnimHelpers::GetSkeletonAttachment(m_pGameSceneNode->GetSkeletonInstance(), nAttachment, pOut);
}

// client.dll:0x5e6cb0 (56 B)
float C_BaseAnimating::GetFadeScale() {
    void* pModel = GetModel();
    if (pModel && ((CAnimHelpers::GetModelFlags(pModel) >> 11) & 1u)) {
        return 0.0f;
    }
    return m_flFadeScale;
}

// client.dll:0x074450 (59 B)
void C_BaseAnimating::ResetAnimationController() {
    CSkeletonInstance* pSkel = m_pGameSceneNode->GetSkeletonInstance();
    ISkeletonAnimationController* pCtrl = pSkel ? pSkel->m_pAnimationController : nullptr;
    pCtrl->IsSequenceFinished();
}

// client.dll:0x5e8720 (62 B)
bool C_BaseAnimating::ShouldUpdateAnimGraph() {
    if (ShouldAnimate() && m_bAnimGraphUpdateEnabled) {
        bool bNoAnim = (m_pEntity->m_flags & 0x80u) != 0;
        if (!bNoAnim) {
            return true;
        }
    }
    return false;
}

// client.dll:0x5e6670 (133 B)
void C_BaseAnimating::OnPostAnimUpdate() {
    BasePostAnimUpdate();
    CSkeletonInstance* pSkel = m_pGameSceneNode->GetSkeletonInstance();
    ISkeletonAnimationController* pCtrl = pSkel ? pSkel->m_pAnimationController : nullptr;
    if (!pCtrl->m_bClientSideAnimation && !m_bPredictable && m_bAnimTimeChanged) {
        CSkeletonInstance* pAnimSkel = static_cast<CSkeletonInstance*>(m_pGameSceneNode->GetSkeletonForAnim());
        ISkeletonAnimationController* pAnimCtrl = pAnimSkel ? pAnimSkel->m_pAnimationController : nullptr;
        CAnimHelpers::UpdateSequenceTransitioner(&pAnimCtrl->m_SequenceTransitioner, m_flAnimTime);
    }
}
