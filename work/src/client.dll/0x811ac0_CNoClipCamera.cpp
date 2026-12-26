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
    m_vOrigin.x = vOrigin.x;
    m_vOrigin.y = vOrigin.y;
    m_vOrigin.z = vOrigin.z;
    const CNoClipVec3& vAngles = pSrc->GetAngles();
    m_vAngles.x = vAngles.x;
    m_vAngles.y = vAngles.y;
    m_vAngles.z = vAngles.z;
    m_flFOV = pSrc->GetFOV();
}
