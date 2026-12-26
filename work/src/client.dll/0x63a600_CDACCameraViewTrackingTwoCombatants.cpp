// src: RTTI (.?AVCDACCameraViewTrackingTwoCombatants@@ in client.dll:0x63a600, 0x63a690)
// Reconstructed CDACCameraViewTrackingTwoCombatants::~CDACCameraViewTrackingTwoCombatants & ApplyToCamera.

#include "../../include/source2/client_dac_camera_view_two_combatants.h"

CDACCameraViewTrackingTwoCombatants::~CDACCameraViewTrackingTwoCombatants() {
    if (m_pCombatantA) {
        g_pMemAlloc->Free(m_pCombatantA);
        m_pCombatantA = nullptr;
    }
    if (m_pCombatantB) {
        g_pMemAlloc->Free(m_pCombatantB);
        m_pCombatantB = nullptr;
    }
}

void CDACCameraViewTrackingTwoCombatants::ApplyToCamera(CSimpleCamera* pCamera) {
    IDacTrackedCombatantCamera* pTracked = nullptr;
    switch (m_nActiveTarget) {
    case 1:
        pTracked = m_pCombatantA;
        break;
    case 2:
        pTracked = m_pCombatantB;
        break;
    default:
        return;
    }
    if (!pTracked) {
        return;
    }
    pTracked->Update();
    const CDacCamVec3& vecOrigin = pTracked->GetOrigin();
    pCamera->m_vecOrigin.x = vecOrigin.x;
    pCamera->m_vecOrigin.y = vecOrigin.y;
    pCamera->m_vecOrigin.z = vecOrigin.z;
    const CDacCamVec3& angAngles = pTracked->GetAngles();
    pCamera->m_angAngles.x = angAngles.x;
    pCamera->m_angAngles.y = angAngles.y;
    pCamera->m_angAngles.z = angAngles.z;
    pCamera->m_flFOV = pTracked->GetFOV();
    pCamera->m_flZNear = pTracked->GetZNear(7.0f);
    pCamera->m_flZFar = pTracked->GetZFar(2500.0f);
}
