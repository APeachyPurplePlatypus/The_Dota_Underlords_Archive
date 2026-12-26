// src: RTTI (.?AVCDAC_UI_UnitScenePanel@@ in client.dll:0x236e10)
// Reconstructed CDAC_UI_UnitScenePanel::DestroyScene.

#include "../../include/source2/client_ui_unit_scene_panel.h"

bool CDAC_UI_UnitScenePanel::DestroyScene() {
    if (m_nSceneWorldHandle != 0) {
        g_pUnitSceneEngine->DestroySceneWorld(m_nSceneWorldHandle, 0);
        m_nSceneWorldHandle = 0;
        m_bSceneDirty = true;
        UnitScene_ResetWorldCleanup(&m_nWorldCleanupA, &m_nWorldCleanupB);
        if (m_pPanel->m_pWorldRef) {
            m_pPanel->m_pWorldRef->Release();
            m_pPanel->m_pWorldRef = nullptr;
        }
    }
    m_nUnitEntityHandle = -1;
    return true;
}
