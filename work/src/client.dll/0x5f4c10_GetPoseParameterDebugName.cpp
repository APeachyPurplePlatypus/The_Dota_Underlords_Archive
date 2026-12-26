// src: passed with the entity of the controller to the pose parameter history (client.dll:0x5f4d69); str "%d"
#include "../../include/source2/client_anim_overlay_controller_ops.h"
#include "../../include/source2/tier1/utlstring.h"

const char* AnimCtrlModel_GetPoseParamName(void* pModel, int nIndex); // src: client.dll:0xaedce0 guess: name

// client.dll:0x5f4c10 (122 B)
// guess: name. The name of a pose parameter, or its number when the model has none.
CUtlString C_BaseAnimatingControllerOps::GetPoseParameterDebugName(int nIndex) {
    CUtlString sName;
    sName.Format("%d", nIndex);
    CAnimModelStrongHandle* pModelHandle = static_cast<CAnimModelStrongHandle*>(m_pSkeletonInstance->m_modelState.m_hModel);
    void* pModel = pModelHandle ? pModelHandle->m_pModel : nullptr;
    if (pModel && AnimCtrlModel_GetPoseParamCount(pModel) > 0)
        sName = AnimCtrlModel_GetPoseParamName(pModel, nIndex);
    return sName;
}
