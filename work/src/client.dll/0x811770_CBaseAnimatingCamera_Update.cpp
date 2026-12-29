// src: RTTI (.?AVCBaseAnimatingCamera@@ in client.dll, vtable 0xe770b8 slot 3, client.dll:0x811770..0x8118c0, 336 B)
//      Updates camera delta time and follows the attached entity's attachment or world-space origin/angles.
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/client_base_animating_camera.h"

static inline bool EntityGetAttachment(C_BaseEntity* pEntity, int nAttachment, Vector& vecOrigin, QAngle& angAngles) {
    if (nAttachment != 0) {
        return GetSkeletonAttachmentTransform(pEntity->m_pGameSceneNode->GetSkeletonInstance(), static_cast<uint8_t>(nAttachment), &vecOrigin, &angAngles);
    }
    vecOrigin = pEntity->m_pGameSceneNode->GetAbsOrigin();
    angAngles = pEntity->m_pGameSceneNode->GetAbsAngles();
    return true;
}

// client.dll:0x811770 (336 B)
void CBaseAnimatingCamera::Update() {
    float flCurTime = GetCurrentTime();
    m_flFrameTime = (m_flLastUpdateTime >= 0.0f) ? (flCurTime - m_flLastUpdateTime) : 0.0f;
    m_flLastUpdateTime = flCurTime;

    C_BaseEntity* pEntity = ClientEntityFromHandle(m_hEntity);
    if (!pEntity) {
        m_bOwnsChildren = true;
        return;
    }

    Vector* pOrigin = &m_vecOrigin;
    QAngle* pAngles = &m_angAngles;
    EntityGetAttachment(pEntity, m_nAttachmentIndex, *pOrigin, *pAngles);
}
