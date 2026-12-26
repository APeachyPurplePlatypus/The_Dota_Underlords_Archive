// src: RTTI .?AVCBasePlayer@@ slot 172; public Source SDK game/server/player.cpp CBasePlayer::EyePosition, CacheVehicleView.
#include "source2/server_entities.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/mathlib/vector_inlines.h"

void SceneNode_UpdateWorldSpace(CGameSceneNode* pNode); // src: server.dll:0x0b49a0

inline const Vector& EntityAbsOrigin(CBaseEntity* pEntity) {
    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    SceneNode_UpdateWorldSpace(pNode);
    return pNode->m_vecAbsOrigin;
}

inline void CBasePlayer::CacheVehicleView() {
    if (m_nVehicleViewSavedFrame == gpGlobals->m_nFrameCount)
        return;

    IPlayerVehicle* pVehicle = static_cast<const CBasePlayer*>(this)->GetVehicle();
    if (pVehicle) {
        int nRole = pVehicle->GetPassengerRole(this);

        // Get our view for this frame
        pVehicle->GetVehicleViewPosition(nRole, &m_vecVehicleViewOrigin, &m_vecVehicleViewAngles, &m_flVehicleViewFOV);
        m_nVehicleViewSavedFrame = gpGlobals->m_nFrameCount;
    }
}

// server.dll:0x7eb170 (416 B)
Vector CBasePlayer::EyePosition() {
    if (static_cast<const CBasePlayer*>(this)->GetVehicle()) {
        // Return the cached result
        CacheVehicleView();
        return m_vecVehicleViewOrigin;
    }
    if (CBaseEntity* pViewEntity = EntitySystemInstance(EntitySystemHandle(m_hViewEntity)))
        return pViewEntity->EyePosition();
    return EntityAbsOrigin(this) + GetViewOffset();
}
