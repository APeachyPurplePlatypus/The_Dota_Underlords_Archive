// src: RTTI (.?AVCBaseAnimatingController@@ in server.dll, vtable slot 5 at +0x28);
//      schema (work/schemas/server.dll.json via server_animating_controller.h);
//      reads server_entity_key_values.h.
// server.dll:0x6fb060 (338 B): CBaseAnimatingController::OnSpawn (guess: name - initializes base layer, IK, and clientside animation from spawn KVs)
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_animating_controller.h"
#include "source2/server_entity_key_values.h"

static inline CModel* GetSkeletonModel(const CSkeletonInstance* pSkeleton) { // src: guess - dereferences m_modelState.m_hModel
    CModel** ppModel = static_cast<CModel**>(pSkeleton->m_modelState.m_hModel);
    return ppModel ? *ppModel : nullptr;
}

void CBaseAnimatingController::OnSpawn(CBaseEntity* pOwner, CEntityKeyValues* pKV) {
    m_baseLayer.OnSpawn(pOwner, GetSkeletonModel(m_pSkeletonInstance), pKV);
    m_flPrevAnimTime = 0.0f;
    ResetAnimGraph();
    m_flIKGroundContactTime = 0.0f;
    m_flIKGroundMinHeight = 0.0f;
    m_flIKGroundMaxHeight = 0.0f;
    m_flIkZAdjustAmount[0] = 0.0f;

    if (pKV->HasKey(0x45a57351)) {
        CBaseEntity* pEnt = m_pSkeletonInstance ? static_cast<CBaseEntity*>(m_pSkeletonInstance->m_pOwner) : nullptr;
        if (pEnt->GetBaseAnimating()) {
            const CEntityKeyValues::KeyValueInfo_t& value = GetEntityKeyValue(pKV, 0x45a57351);
            bool bClientSideAnimation;
            if (value.m_nType != 0 && EntityKeyValueToBool(&value, &bClientSideAnimation)) {
                bool bVal = bClientSideAnimation;
                m_bClientSideAnimation = bVal;
            }
        }
    }

    Skeleton_UpdateAnimGraphState(m_pSkeletonInstance);
}
