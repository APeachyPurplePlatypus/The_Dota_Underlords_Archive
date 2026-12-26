// src: RTTI .?AVC_InfoVisibilityBox@@; callers client.dll:0x28bf80 (UpdateOnRemove), 0x28c230 (OnPostAnimUpdate)
#include "source2/client_info_visibility_box.h"
#include "source2/client_scene_world_lookup.h"
#include "source2/interfaces/iscenesystem.h"

// client.dll:0x28c0b0 (383 B): the culling box of the scene system follows the enabled state
void C_InfoVisibilityBox::UpdateVisibilityBox() {
    ISceneWorld* pWorld = GetSceneWorldForGroup(m_worldGroupId);
    if (m_bEnabled && m_nCullingBox == 0) {
        int nBoxMode = m_nMode != 0 ? 1 : 0;
        m_nCullingBox = g_pSceneSystem->AddCullingBox(pWorld, nBoxMode, m_pGameSceneNode->GetAbsOrigin(), m_pGameSceneNode->GetAbsAngles(), m_vBoxSize);
    } else if (!m_bEnabled && m_nCullingBox != 0) {
        g_pSceneSystem->RemoveCullingBox(pWorld, m_nCullingBox);
        m_nCullingBox = 0;
    }
}
