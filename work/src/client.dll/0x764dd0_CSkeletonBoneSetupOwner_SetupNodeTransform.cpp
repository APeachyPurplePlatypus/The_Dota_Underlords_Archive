// src: guess - CSkeletonBoneSetupOwner::SetupNodeTransform (client.dll:0x764dd0, 1221 B, 3 chunks)

#include "source2/client_skeleton_bone_setup_helper.h"

void CSkeletonBoneSetupOwner::SetupNodeTransform(CGameSceneNode* pNode, float flTime, const InterpolatedNodeTransform_t* pTransform) {
    InterpolatedNodeTransform_t localTransform;
    if (!pTransform) {
        EvalInterpolatedNodeTransform(pNode->m_pInterpState, m_nInterpMode, &localTransform, flTime, 1, 0);
        pTransform = &localTransform;
    }
    if (pTransform->m_bHasAbsTransform) {
        float flScale = pTransform->m_flAbsScale;
        const CTransform& tx = pTransform->m_AbsTransform;
        m_matRoot = tx.m_orientation.ToMatrix(tx.m_vPosition);
        m_matRoot[0][0] *= flScale;
        m_matRoot[1][0] *= flScale;
        m_matRoot[2][0] *= flScale;
        m_matRoot[0][1] *= flScale;
        m_matRoot[1][1] *= flScale;
        m_matRoot[2][1] *= flScale;
        m_matRoot[0][2] *= flScale;
        m_matRoot[1][2] *= flScale;
        m_matRoot[2][2] *= flScale;
        return;
    }
    CGameSceneNode* pParent = pNode->m_pParent;
    if (!pParent) {
        float flScale = pTransform->m_flLocalScale;
        const CTransform& tx = pTransform->m_LocalTransform;
        m_matRoot = tx.m_orientation.ToMatrix(tx.m_vPosition);
        m_matRoot[0][0] *= flScale;
        m_matRoot[1][0] *= flScale;
        m_matRoot[2][0] *= flScale;
        m_matRoot[0][1] *= flScale;
        m_matRoot[1][1] *= flScale;
        m_matRoot[2][1] *= flScale;
        m_matRoot[0][2] *= flScale;
        m_matRoot[1][2] *= flScale;
        m_matRoot[2][2] *= flScale;
        return;
    }
    CSkeletonBoneSetupOwner parentSetup(m_nInterpMode);
    if (pParent->GetSkeletonForAnim()) {
        parentSetup.SetupSkeleton(static_cast<CSkeletonInstance*>(pParent->GetSkeletonForAnim()), flTime, nullptr);
    } else {
        if (!parentSetup.m_hModel) {
            CEntityInstance* pOwner = static_cast<CEntityInstance*>(pParent->m_pOwner);
            if (pOwner && pOwner->m_pEntity) {
                parentSetup.m_hOwner = HandleFromEntity(pOwner);
            }
        }
        parentSetup.SetupNodeTransform(pParent, flTime, nullptr);
    }
    uint32_t nBoneMask;
    switch (static_cast<uint8_t>(pNode->m_nHierarchyType)) {
    case 1:
    case 4:
        nBoneMask = 0xfffffu;
        break;
    case 2:
        nBoneMask = 0x20u;
        break;
    case 3:
    default:
        nBoneMask = 0u;
        break;
    }
    float flScale = pTransform->m_flLocalScale;
    matrix3x4a_t matLocal;
    const CTransform& tx = pTransform->m_LocalTransform;
    static_cast<matrix3x4_t&>(matLocal) = tx.m_orientation.ToMatrix(tx.m_vPosition);
    matLocal[0][0] *= flScale;
    matLocal[1][0] *= flScale;
    matLocal[2][0] *= flScale;
    matLocal[0][1] *= flScale;
    matLocal[1][1] *= flScale;
    matLocal[2][1] *= flScale;
    matLocal[0][2] *= flScale;
    matLocal[1][2] *= flScale;
    matLocal[2][2] *= flScale;
    CBoneToWorldCache parentBones;
    int nNumBones = (parentSetup.HasValidModel() && parentSetup.GetModel()) ? GetModelNumBones(parentSetup.GetModel()) : 0;
    parentBones.Init(nNumBones);
    parentSetup.SetupBones(flTime, nBoneMask, &parentBones);
    ComputeChildWorldTransform(pNode, parentSetup.m_matRoot, parentBones, matLocal, &m_matRoot);
}
