// server.dll:0x78a850, client.dll:0x76f870 (241 B): the two poses of a model state start as the bind pose of the model
// src: ModelSkeletonData_t::GetScaledBindPose is server.dll:0xb9db10. guess: name of the function
#include "source2/client_entities.h"
#include "source2/model_skeleton.h"
#include "source2/studio_hdr.h"

void CModelState::InitBindPoses() {
    int nBones = m_Pose.GetBoneCount();
    int nSecondBones = m_SecondPose.GetBoneCount();
    if (nSecondBones == 0)
        return;

    const CModel* pModel = m_hModel ? *static_cast<CModel**>(m_hModel) : nullptr;
    const ModelSkeletonData_t& bones = pModel->GetSkeletonData();
    bones.GetScaledBindPose(1.0f, nBones, m_Pose.GetTransforms());
    bones.GetScaledBindPose(1.0f, nSecondBones, m_SecondPose.GetTransforms());
}
