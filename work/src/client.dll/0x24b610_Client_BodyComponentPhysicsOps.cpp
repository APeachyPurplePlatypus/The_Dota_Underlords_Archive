// src: RTTI (.?AVCBodyComponent@@, .?AVC_BodyComponentBaseAnimatingOverlay@@ in client.dll)
//      str ("CBodyComponent", "AddVelocity", "AddImpulseAtPosition" in client.dll:0x249f37)
//      disasm client.dll:0x24b610, 0x24b6c0, 0x24b800, 0x24b890, 0x24b900 (5 roots / 13 .pdata rows, 586 B)
//      reads client_body_component_base_animating.h, client_entities.h, client_base_animating_controller.h 100% read-only.
// Canonical recipe: MSVC 14.29.30037 --profile valve (/Iwork/include, 0 /d2*).

#include "source2/client_body_component_physics_ops.h"

static inline IBodyPhysicsAggregate* ReadSkeletonPhysicsAggregate(const CSkeletonInstance* pSkel) {
    const uint8_t* pClothFlag = static_cast<const uint8_t*>(
        static_cast<const void*>(&pSkel->m_modelState.m_bClientClothCreationSuppressed));
    return *static_cast<IBodyPhysicsAggregate* const*>(static_cast<const void*>(pClothFlag - 8));
}

// client.dll:0x24b610 (162 B, 7 .pdata rows, exact-refs)
void CBodyComponentPhysicsOps::AddVelocity(const Vector& vel, const Vector& angVel) {
    CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(
        m_pSceneNode->GetSkeletonForAnim());
    if (!pSkel) {
        return;
    }
    IBodyPhysicsAggregate* pAgg = ReadSkeletonPhysicsAggregate(pSkel);
    if (!pAgg) {
        return;
    }
    int32_t nCount = pAgg->GetBodyCount();
    for (int32_t i = 0; i < nCount; ++i) {
        IBodyPhysicsObject* pBody = pAgg->GetBody(i);
        pBody->AddLinearVelocity(vel);
        pBody->AddAngularVelocity(angVel);
    }
}

// client.dll:0x24b6c0 (144 B, 3 .pdata rows, exact-refs)
void CBodyComponentPhysicsOps::AddImpulseAtPosition(const Vector& impulse, const Vector& pos) {
    CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(
        m_pSceneNode->GetSkeletonForAnim());
    IBodyPhysicsAggregate* pAgg = ReadSkeletonPhysicsAggregate(pSkel);
    if (!pAgg) {
        return;
    }
    int32_t nCount = pAgg->GetBodyCount();
    for (int32_t i = 0; i < nCount; ++i) {
        IBodyPhysicsObject* pBody = pAgg->GetBody(i);
        pBody->AddImpulseAtPosition(impulse, pos);
    }
}

// client.dll:0x24b800 (93 B, 1 .pdata row)
void CBodyComponentPhysicsOps::ResetSequenceByName(const char* pszName) {
    ISkeletonAnimationController* pCtrl = GetAnimationController();
    CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(pCtrl->m_pSkeletonInstance);
    CAnimModelStrongHandle* pHandle = static_cast<CAnimModelStrongHandle*>(pSkel->m_modelState.m_hModel);
    if (!pHandle) {
        return;
    }
    int32_t nSeq;
    AnimModel_LookupSequence(pHandle->m_pModel, &nSeq, pszName);
    if (nSeq != -1) {
        static_cast<IBodyAnimControllerVTable*>(static_cast<void*>(pCtrl))->SetSequenceReset(nSeq, 1);
    }
}

// client.dll:0x24b890 (101 B, 1 .pdata row)
float CBodyComponentPhysicsOps::GetSequenceDurationByName(const char* pszName) {
    ISkeletonAnimationController* pCtrl = GetAnimationController();
    CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(pCtrl->m_pSkeletonInstance);
    CAnimModelStrongHandle* pHandle = static_cast<CAnimModelStrongHandle*>(pSkel->m_modelState.m_hModel);
    if (!pHandle) {
        return 0.0f;
    }
    int32_t nSeq;
    AnimModel_LookupSequence(pHandle->m_pModel, &nSeq, pszName);
    if (nSeq != -1) {
        return static_cast<IBodyAnimControllerVTable*>(static_cast<void*>(pCtrl))->GetSequenceDuration(nSeq);
    }
    return 0.0f;
}

// client.dll:0x24b900 (86 B, 1 .pdata row)
CBodySequenceHandle CBodyComponentPhysicsOps::LookupSequenceByName(const char* pszName) {
    ISkeletonAnimationController* pCtrl = GetAnimationController();
    CSkeletonInstance* pSkel = static_cast<CSkeletonInstance*>(pCtrl->m_pSkeletonInstance);
    CAnimModelStrongHandle* pHandle = static_cast<CAnimModelStrongHandle*>(pSkel->m_modelState.m_hModel);
    CBodySequenceHandle hSeq;
    if (!pHandle) {
        hSeq.m_nValue = -1;
        return hSeq;
    }
    AnimModel_LookupSequence(pHandle->m_pModel, &hSeq.m_nValue, pszName);
    return hSeq;
}
