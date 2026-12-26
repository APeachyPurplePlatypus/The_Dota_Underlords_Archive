// src: RTTI (.?AVCBaseAnimatingController@@, .?AVCBaseAnimatingOverlayController@@ in server.dll);
//      schema (work/schemas/server.dll.json via work/include/source2/server_animating_controller.h);
//      reads server_entities.h read-only.
// Reconstructed Source 2 server CBaseAnimatingController & CBaseAnimatingOverlayController methods (2 RVAs / 163 B):
//   OnModelChanged (0x6fb1c0, 123 B), UpdateAnimationInterval (0x700470, 40 B).
// Compiler: MSVC 14.29.30037 (`--profile valve --toolset 14.29.30037`, 0 extra flags).

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_animating_controller.h"

// server.dll:0x6fb1c0 (123 B, slot 6)
void CBaseAnimatingController::OnModelChanged(C_BaseEntity* /*pOwner*/, int32_t /*nUpdateType*/) {
    m_flPrevAnimTime = 0.0f;
    CBaseEntity* pOwner = m_pSkeletonInstance ? static_cast<CBaseEntity*>(m_pSkeletonInstance->m_pOwner) : nullptr;
    pOwner->EntSlot37();
    CBaseEntity* pOwner2 = m_pSkeletonInstance ? static_cast<CBaseEntity*>(m_pSkeletonInstance->m_pOwner) : nullptr;
    CGameSceneNode* pNode = pOwner2->m_pGameSceneNode;
    pNode->UpdateWorldSpace();
    m_flIkZAdjustAmount[4] = pNode->m_vecAbsOrigin.z;
    m_flIkZAdjustAmount[2] = pNode->m_vecAbsOrigin.z;
    m_flIkZAdjustAmount[3] = m_flIkZAdjustAmount[1];
}

// server.dll:0x700470 (40 B, slot 16)
void CBaseAnimatingOverlayController::UpdateAnimationInterval(CAnimSequenceArg a, CAnimSequenceArg b) {
    CBaseAnimatingController::UpdateAnimationInterval(a, b);
}
