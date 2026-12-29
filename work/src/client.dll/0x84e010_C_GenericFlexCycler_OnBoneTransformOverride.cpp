// src: RTTI (.?AVC_GenericFlexCycler@@, .?AVIBoneTransformOverride@@); client.dll:0x84e010 (355 B, 3 chunks)
// Direct client counterpart of server.dll:0x83ec80 (CGenericFlexCycler::OnBoneTransformOverride).
#include <math.h>
#include <stddef.h>
#include <stdint.h>

#include "source2/client_generic_flex_cycler.h"
#include "source2/mathlib_types.h"

extern void AxisAngleMatrix(const Vector& axis, float angle, matrix3x4_t& mat);              // src: client.dll:0xada030
extern void* ModelGetSkeletonData(void* pModel);                                             // src: client.dll:0xaee480
extern void ModelGetBoneTransform(void* pBoneData, int nBoneIndex, matrix3x4_t& matOut);     // src: client.dll:0xaec6e0
extern void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out); // src: client.dll:0xad80a0

static inline FlexCyclerRenderComp_t* GetFlexRenderComp(FlexCyclerIdentityView_t* pId) {
    if (pId->m_pComponentBase) {
        uint16_t nSlot = pId->m_pClass->m_pComponentSlots[g_nFlexCyclerRenderCompIdx];
        if (nSlot != 0xFFFFu) {
            return *static_cast<FlexCyclerRenderComp_t**>(static_cast<void*>(pId->m_pComponentBase + nSlot));
        }
    }
    return nullptr;
}

// client.dll:0x84e010 (355 B)
int C_GenericFlexCycler::OnBoneTransformOverride(
    CSkeletonInstance* pSkeleton,
    int nBoneIndex,
    const matrix3x4_t& matBoneToWorld,
    void* pTransform,
    bool* pbFlag,
    const matrix3x4_t* pParentToWorld,
    matrix3x4_t& matOut)
{
    int nResult = C_BaseFlex::OnBoneTransformOverride(pSkeleton, nBoneIndex, matBoneToWorld, pTransform, pbFlag, pParentToWorld, matOut);
    if (nResult != 0) {
        return nResult;
    }
    if (nBoneIndex != m_nBoneOverrideIndex) {
        return 0;
    }

    float flAngle = static_cast<float>(sin(m_flLastSimTime / (3.14f / 6.0f)) * 90.0);

    FlexCyclerIdentityView_t* pId = static_cast<FlexCyclerIdentityView_t*>(static_cast<void*>(m_pEntity));
    FlexCyclerRenderComp_t* pRenderComp = GetFlexRenderComp(pId);
    FlexCyclerModelSkeleton_t* pModelSkel = pRenderComp->m_pSceneObj->GetModel();
    void* pModel = (pModelSkel && pModelSkel->m_pSkeletonHolder) ? *pModelSkel->m_pSkeletonHolder : nullptr;

    Vector vAxis;
    vAxis.x = 1.0f;
    vAxis.y = 0.0f;
    vAxis.z = 0.0f;

    matrix3x4_t matRot;
    AxisAngleMatrix(vAxis, flAngle, matRot);

    matrix3x4_t matBind;
    ModelGetBoneTransform(ModelGetSkeletonData(pModel), nBoneIndex, matBind);
    ConcatTransforms(matBind, matRot, matOut);
    return 1;
}
