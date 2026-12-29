// src: RTTI (.?AVCPropVRTrackedObject@@ in server.dll, vtable 0xf6d468 slot 212);
//      disasm server.dll:0x920940..0x920b99 (601 B, 5 chained .pdata chunks).
//      Uses cross-FP LTCG with mathlib_vec_compare_precise.cpp (0x0b4970 operator!=) so xmm6..xmm8 survive the compare.
#define GAME_DLL
#include "source2/server_prop_vr_tracked_object.h"
#include "source2/game_physics_query.h"

extern QAngle vec3_angle; // src: server.dll:0x12557b0

static inline IPhysicsBody* VPhysicsGetBody(const CBaseEntity* pEntity) {
    IPhysAggregateInstance* pAggregate = nullptr;
    if (pEntity->m_CBodyComponent) {
        CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEntity->m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
        if (pSkeleton)
            pAggregate = static_cast<IPhysAggregateInstance*>(pSkeleton->m_modelState.m_pVPhysicsAggregate);
    }
    if (pAggregate && pAggregate->GetPartCount() > 0)
        return pAggregate->GetPart(0);
    return nullptr;
}

static inline const matrix3x4_t& EntityToWorldTransform(const CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    return reinterpret_cast<const matrix3x4_t&>(pNode->m_mNodeToWorld);
}

// server.dll:0x920940 (601 B)
void CPropVRTrackedObject::OnModelChanged() {
    m_vWeldTransformPosition = vec3_origin;
    m_qWeldTransformAngles = vec3_angle;

    if (CollisionProp_SetSolidParams(&m_Collision, 1, 8, false)) {
        IPhysicsBody* pBody = VPhysicsGetBody(static_cast<CBaseEntity*>(m_Collision.m_pOuter));
        pBody->EnableGravity(false);
        for (int i = 0; i < pBody->GetShapeCount(); ++i) {
            IPhysicsShape* pShape = pBody->GetShape(i);
            RnShapeMaterial_t material = *pShape->GetMaterial();
            material.m_flFriction = 0.1f;
            material.m_flRestitution = 0.0f;
            pShape->SetMaterial(material);
        }

        CreateWeldJoint(EntityToWorldTransform(this));
    }
}
