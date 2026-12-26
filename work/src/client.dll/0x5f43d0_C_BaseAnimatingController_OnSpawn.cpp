// src: RTTI (.?AVC_BaseAnimatingController@@), schema (C_BaseAnimatingController),
//      disasm client.dll:0x5f43d0 (313 B); guess: method name OnSpawn and callee names
#include <string.h>

#include "source2/client_base_animating_controller.h"
#include "source2/client_info_visibility_box.h"

extern void SequenceOp_OnSpawn(void* pBaseLayer, void* pContext, void* pModel, CEntityKeyValues* pKV); // src: client.dll:0x7629b0 guess: name
extern void AnimCtrl_InitPoseParameters(C_BaseAnimatingController* pCtrl);                             // src: client.dll:0x5f6610 guess: name
extern void AnimCtrl_OnClientSideAnimationChanged(C_BaseAnimatingController* pCtrl);                   // src: client.dll:0x5f4f40 guess: name
extern void SkeletonInstance_InitIK(CSkeletonInstance* pSkeleton);                                     // src: client.dll:0x775a20 guess: name

struct C_BaseAnimatingControllerSpawn : C_BaseAnimatingController {
    void OnSpawn(void* pContext, CEntityKeyValues* pKV);
};

// client.dll:0x5f43d0 (313 B)
void C_BaseAnimatingControllerSpawn::OnSpawn(void* pContext, CEntityKeyValues* pKV) {
    void* const* pModelHandle = static_cast<void* const*>(m_pSkeletonInstance->m_modelState.m_hModel);
    void* pModel = pModelHandle ? *pModelHandle : nullptr;
    SequenceOp_OnSpawn(m_baseLayer, pContext, pModel, pKV);
    m_flPrevAnimTime = 0.0f;
    AnimCtrl_InitPoseParameters(this);
    m_flIKGroundContactTime = 0.0f;
    m_flIKGroundMinHeight = 0.0f;
    m_flIKGroundMaxHeight = 0.0f;
    memset(m_flIkZAdjustAmount, 0, sizeof(float));

    constexpr uint32_t kClientSideAnimKey = 0x45a57351u;
    if (pKV->HasKey(kClientSideAnimKey)) {
        if (GetOwner()->GetBaseAnimating() != nullptr) {
            const CEntityKeyValues::KeyValueInfo_t& kv = GetEntityKeyValue(pKV, kClientSideAnimKey);
            bool bClientSideAnim;
            if (kv.m_nType != 0 && EntityKeyValueToBool(&kv, &bClientSideAnim)) {
                if (m_bClientSideAnimation != bClientSideAnim) {
                    m_bClientSideAnimation = bClientSideAnim;
                    AnimCtrl_OnClientSideAnimationChanged(this);
                }
            }
        }
    }

    SkeletonInstance_InitIK(m_pSkeletonInstance);
}
