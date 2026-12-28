// server.dll:0x3fcc40, client.dll:0x2bd9d0 (426 B, client with /DCLIENT_DLL): CPhysicsGameSystem::AddUpdater
// src: caller server.dll:0x7877c0, client.dll:0x76a8c0; RTTI CPhysicsGameSystem
#include "source2/server_entities.h"
#include "source2/model_state_physics.h"
#include "source2/physics_game_system.h"
#include "source2/client_skeleton_bone_setup_helper.h"

void CPhysicsGameSystem::AddUpdater(CSkeletonInstance* pSkeleton) {
    if (pSkeleton->m_bInPhysicsUpdateList)
        return;

    IPhysAggregateInstance* pAggregate = static_cast<IPhysAggregateInstance*>(pSkeleton->m_modelState.m_pVPhysicsAggregate);
    if (!pAggregate || !(pAggregate->GetFlags() & IPhysAggregateInstance::FLAG_UPDATED_BY_PHYSICS))
        return;

    void** ppModel = static_cast<void**>(pSkeleton->m_modelState.m_hModel);
    void* pModel = ppModel ? *ppModel : nullptr;
    const PhysicsAggregateData_t* pData = pAggregate->GetAggregateData();
    if (!pModel || !pData || GetModelNumBones(pModel) <= 0 || pData->m_nBoneCount <= 0)
        return;

    pSkeleton->m_bInPhysicsUpdateList = true;
    m_vecUpdaters.AddToTail(pSkeleton);
}
