// src: RTTI (.?AVCNoClipCamera@@ in client.dll:0x811ac0, 0x811af0)
// Reconstructed CNoClipCamera::ActivateCamera and CopyFromCamera.

#include "../../include/source2/client_noclip_camera.h"

bool CNoClipCamera::ActivateCamera() {
    m_flStartTime = GetCurrentTime();
    m_bMouseLook = false;
    m_bFirstUpdate = true;
    return true;
}

void CNoClipCamera::CopyFromCamera(INoClipCameraSource* pSrc) {
    const CNoClipVec3& vOrigin = pSrc->GetOrigin();
    m_vecOrigin.x = vOrigin.x;
    m_vecOrigin.y = vOrigin.y;
    m_vecOrigin.z = vOrigin.z;
    const CNoClipVec3& vAngles = pSrc->GetAngles();
    m_angAngles.x = vAngles.x;
    m_angAngles.y = vAngles.y;
    m_angAngles.z = vAngles.z;
    m_flFOV = pSrc->GetFOV();
}
