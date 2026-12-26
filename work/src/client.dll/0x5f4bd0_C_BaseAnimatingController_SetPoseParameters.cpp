// src: disasm client.dll:0x5f4bd0 (49 B); guess - copies pose parameters into C_BaseAnimatingController and invalidates skeleton
//      reads client_base_animating_controller.h read-only.

#include <string.h>

#include "source2/client_base_animating_controller.h"

// client.dll:0x5f4bd0 (49 B): C_BaseAnimatingController::SetPoseParameters
void C_BaseAnimatingController_SetPoseParameters(C_BaseAnimatingController* pCtrl, const float* pPoseParameters, int nCount) {
    memcpy(pCtrl->m_flPoseParameter, pPoseParameters, static_cast<size_t>(nCount) * sizeof(float));
    pCtrl->m_pSkeletonInstance->InvalidateRecursive(0x10);
}
