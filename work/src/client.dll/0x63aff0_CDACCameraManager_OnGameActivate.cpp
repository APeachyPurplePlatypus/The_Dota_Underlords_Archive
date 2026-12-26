// src: RTTI CDACCameraManager slot 38, str CBaseCameraManager::OnGameActivate
#include "source2/client_dac_camera_manager.h"

void CDACCameraManager::OnGameActivate() {
    m_ViewTimer.Invalidate();
    CBaseCameraManager::OnGameActivate();
    GetActiveCamera()->m_flFOV = 10.0f;
}
