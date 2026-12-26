// src: disasm server.dll:0x78c0e0 / client.dll:0x771610 (72 B x2, ResetModelState),
//             server.dll:0x786120 / client.dll:0x768c10 (87 B x2, UpdateHierarchy).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/skeleton_instance_ops_g14.h"

void CSkeletonInstanceOps::ResetModelState() { // src: server.dll:0x78c0e0, client.dll:0x771610 (72 B x2)
    *static_cast<uint32_t*>(static_cast<void*>(m_NetworkedIKContext + 0x50)) = 0;
    if (GetModelStateResourceHandle(&m_modelState.m_Pose)) {
        ReleaseModelStateResourceHandle(&m_modelState.m_Pose);
    }
    v12(); // slot 12, reports the reset model state
}

bool CSkeletonInstanceOps::UpdateHierarchy(void* pArg1, void* pArg2) { // src: server.dll:0x786120, client.dll:0x768c10 (87 B x2)
    bool bChanged = BaseUpdateHierarchy(pArg1, pArg2);
    if (m_pAnimationController) {
        ISkeletonAnimHierarchyNotifier* pNotifier =
            static_cast<ISkeletonAnimHierarchyNotifier*>(static_cast<void*>(m_pAnimationController));
        pNotifier->OnSkeletonHierarchyChanged(pArg1, pArg2);
    }
    return bChanged;
}
