// src: RTTI (.?AVCVRHandModelOverride@@ slot 266, server.dll:0x98d330..0x98d47c, 332 B)
//      Overrides CBaseVRHandAttachment::UpdateTransformFromHand to align the model override to the
//      VR controller root when the attached hand has a loaded model, then makes the override opaque.
#define GAME_DLL
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_vr_hand_attachment.h"
#include "source2/server_entity_component.h"
#include "source2/server_entity_handle_lookup.h"

// src: guess - computes world origin/angles aligned to "vr_controller_root" (server.dll:0x91cbb0)
bool ComputeVRControllerRootTransform(CBaseEntity* pEntity, Vector* pOrigin, QAngle* pAngles, bool bUseParentModel);

// server.dll:0x98d330 (332 B)
void CVRHandModelOverride::UpdateTransformFromHand(const Vector& vecOrigin, const QAngle& angles, float flScale) {
    CBaseVRHandAttachment::UpdateTransformFromHand(vecOrigin, angles, flScale);

    CBaseEntity* pHand = EntitySystemInstance(EntitySystemHandle(m_hAttachedHand));
    if (!pHand) {
        return;
    }

    CBodyComponentServer* pBody = GetBodyComponent(pHand->m_pEntity);
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pBody->m_pSceneNode->GetSkeletonForAnim());
    if (!pSkeleton || !pSkeleton->m_modelState.m_hModel) {
        return;
    }

    Vector vecOverrideOrigin;
    QAngle angOverrideAngles;
    if (ComputeVRControllerRootTransform(this, &vecOverrideOrigin, &angOverrideAngles, false)) {
        m_pGameSceneNode->SetAbsOrigin(vecOverrideOrigin);
        m_pGameSceneNode->SetAbsAngles(angOverrideAngles);
        if (m_clrRender[3] != 255) {
            NetworkStateChanged(offsetof(CBaseModelEntity, m_clrRender), -1, ChangeAccessorFieldPathIndex_t());
            m_clrRender[3] = 255;
        }
    }
}
