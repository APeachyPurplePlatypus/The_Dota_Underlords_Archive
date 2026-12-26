// src: RTTI (.?AVCDAC_UI_RewardItemScenePanel@@ in client.dll:0x1e2530, 0x1e34f0, 0x1f00b0)
// Reconstructed CDAC_UI_RewardItemScenePanel dtor, OnSceneLoaded, and DestroyScene.

#include "../../include/source2/client_ui_reward_item_scene_panel.h"

CDAC_UI_RewardItemScenePanel::~CDAC_UI_RewardItemScenePanel() {
    if (m_hPreviewEntity.IsValid()) {
        m_hPreviewEntity.m_Index = CBaseHandle::INVALID_EHANDLE_INDEX;
    }
    delete m_pCamState;
}

bool CDAC_UI_RewardItemScenePanel::OnSceneLoaded(uint32_t nWorldHandle) {
    RewardScene_BaseOnSceneLoaded(this, nWorldHandle);
    if (nWorldHandle == m_nSceneWorldHandle) {
        void* pEnt = RewardScene_GetPreviewEntity(this);
        if (pEnt) {
            RewardScene_BindEntityPreview(m_PreviewState, pEnt);
        }
    }
    return true;
}

bool CDAC_UI_RewardItemScenePanel::DestroyScene() {
    if (m_nSceneWorldHandle != 0) {
        g_pRewardSceneEngine->DestroySceneWorld(m_nSceneWorldHandle, 0);
        m_nSceneWorldHandle = 0;
        m_bSceneDirty = true;
        RewardScene_ResetWorldCleanup(&m_nWorldCleanupA, &m_nWorldCleanupB);
        if (m_pPanel->m_pWorldRef) {
            m_pPanel->m_pWorldRef->Release();
            m_pPanel->m_pWorldRef = nullptr;
        }
    }
    return true;
}
