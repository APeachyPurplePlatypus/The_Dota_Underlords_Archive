// src: RTTI (.?AVCSimpleCamera@@ in client.dll:0x811150, 0x816b60)
// Reconstructed CSimpleCamera::ActivateCamera and CopyFOVFrom.

#include "../../include/source2/client_simple_camera.h"

bool CSimpleCamera::ActivateCamera() {
    m_flStartTime = GetCurrentTime();
    return true;
}

void CSimpleCamera::CopyFOVFrom(ISimpleCameraFovSource* pSource) {
    if (pSource) {
        m_flFOV = pSource->GetFOV();
    }
}
