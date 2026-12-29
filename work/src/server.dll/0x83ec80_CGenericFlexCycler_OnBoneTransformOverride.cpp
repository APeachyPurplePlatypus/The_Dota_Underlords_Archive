// src: RTTI (.?AVCGenericFlexCycler@@, .?AVIBoneTransformOverride@@ at +0x2878, vtable server.dll:0xf1ba50);
//      schema (work/schemas/server.dll.json: CGenericFlexCycler::m_nBoneOverrideIndex +0x28b8, m_flLastSimTime +0x28bc);
//      server.dll:0x78e896 caller of IBoneTransformOverride slot 0.
//      guess: method name OnBoneTransformOverride.
#define GAME_DLL
#include <math.h>

#include "source2/server_generic_flex_cycler.h"
#include "source2/server_entity_component.h"
#include "source2/studio_hdr.h"
#include "source2/model_skeleton.h"

extern void MatrixBuildRotationAboutAxis(const Vector& vAxisOfRot, float angleDegrees, matrix3x4_t& dst); // src: server.dll:0xb8c710
extern void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out);            // src: server.dll:0xb8ad30

// server.dll:0x83ec80 (290 B) — inlined adjustor thunk [thunk]:CGenericFlexCycler::OnBoneTransformOverride adjustor{10360}
int CGenericFlexCycler::OnBoneTransformOverride(
    CSkeletonInstance* pSkeleton,
    int nBoneIndex,
    const matrix3x4_t& matBoneToWorld,
    void* pTransform,
    bool* pbFlag,
    const matrix3x4_t* pParentToWorld,
    matrix3x4_t& matOut)
{
    if (nBoneIndex != m_nBoneOverrideIndex)
        return 0;

    float flAngle = static_cast<float>(sin(m_flLastSimTime / (3.14f / 6.0f)) * 90.0);

    CBodyComponentServer* pBody = GetBodyComponent(m_pEntity);
    CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(pBody->m_pSceneNode->GetSkeletonForAnim());
    CStudioHdr* pStudioHdr = nullptr;
    if (pSkel) {
        CStudioHdr** hModel = static_cast<CStudioHdr**>(pSkel->m_modelState.m_hModel);
        if (hModel)
            pStudioHdr = *hModel;
    }

    matrix3x4_t matRot;
    MatrixBuildRotationAboutAxis(Vector(1.0f, 0.0f, 0.0f), flAngle, matRot);

    matrix3x4_t matBind;
    pStudioHdr->GetSkeletonData().GetBoneBindPoseMatrix(nBoneIndex, matBind);

    ConcatTransforms(matBind, matRot, matOut);
    return 1;
}
