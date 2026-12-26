// src: guess - modellib attachment transform lookup wrappers (server.dll:0xba0060 / client.dll:0xaeef90,
//      134 B x2; server.dll:0xba00f0 / client.dll:0xaef020, 128 B x2).
// Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include.

#include "source2/model_attachment.h"

extern const Vector g_vecAttachmentOriginZero;

void SetTransformIdentity(void* pOutTransform);
void ComputeAttachmentTransform(
    int nInfluenceCount,
    const void* pInfluenceBones,
    const void* pInfluenceWeights,
    const void* pInfluenceOffsets,
    const void* pInfluenceRotations,
    const void* pBoneToWorld,
    const void* pRootToWorld,
    void* pOutTransform,
    bool bIgnoreRotation);

bool CModelAttachmentTable::GetAttachmentTransformWithOffset(
    uint8_t nAttachmentIndex,
    const Vector* pLocalOffset,
    const void* pBoneTransforms,
    void* pOutTransform) const {
    if (nAttachmentIndex == 0) {
        SetTransformIdentity(pOutTransform);
        return false;
    }
    const CAttachmentSlot* pSlot = &m_Attachments[nAttachmentIndex - 1];
    const CAttachment* pAttachment = pSlot->m_pAttachment;
    ComputeAttachmentTransform(
        pAttachment->m_nInfluences,
        pSlot->m_nInfluenceBones,
        pSlot->m_flInfluenceWeights,
        pAttachment->m_vInfluenceOffsets,
        pAttachment->m_vInfluenceRotations,
        pBoneTransforms,
        pLocalOffset,
        pOutTransform,
        pAttachment->m_bIgnoreRotation);
    return true;
}

bool CModelAttachmentTable::GetAttachmentTransform(
    uint8_t nAttachmentIndex,
    const void* pBoneTransforms,
    void* pOutTransform) const {
    if (nAttachmentIndex == 0) {
        SetTransformIdentity(pOutTransform);
        return false;
    }
    const CAttachmentSlot* pSlot = &m_Attachments[nAttachmentIndex - 1];
    const CAttachment* pAttachment = pSlot->m_pAttachment;
    ComputeAttachmentTransform(
        pAttachment->m_nInfluences,
        pSlot->m_nInfluenceBones,
        pSlot->m_flInfluenceWeights,
        pAttachment->m_vInfluenceOffsets,
        pAttachment->m_vInfluenceRotations,
        pBoneTransforms,
        &g_vecAttachmentOriginZero,
        pOutTransform,
        pAttachment->m_bIgnoreRotation);
    return true;
}

// server.dll:0xba0170, client.dll:0xaef0a0 (201 B each)
void CModelAttachmentTable::GetAttachmentTransforms(const matrix3x4_t* pBoneToWorld, const matrix3x4_t* pRootToWorld,
                                                    matrix3x4_t* pAttachmentToWorld) const {
    for (int i = 0; i < m_Attachments.Count(); i++) {
        const CAttachmentSlot& slot = m_Attachments[i];
        const CAttachment* pAttachment = slot.m_pAttachment;
        ComputeAttachmentTransform(
            pAttachment->m_nInfluences,
            slot.m_nInfluenceBones,
            slot.m_flInfluenceWeights,
            pAttachment->m_vInfluenceOffsets,
            pAttachment->m_vInfluenceRotations,
            pBoneToWorld,
            pRootToWorld,
            &pAttachmentToWorld[slot.m_nIndex],
            pAttachment->m_bIgnoreRotation);
    }
}
