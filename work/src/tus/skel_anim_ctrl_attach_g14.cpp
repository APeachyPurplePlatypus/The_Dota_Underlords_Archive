// src: disasm server.dll:0x6faea0 / client.dll:0x5f4260 (78 B x2, CSkeletonAnimationController, exact-refs).
// Canonical recipe: `14.29.30037 --profile valve`, flags=["/Iwork/include"], zero /d2.

#include "source2/skel_anim_ctrl_attach_g14.h"

void CSkeletonAnimationControllerBind::AttachSkeleton(CSkeletonInstance* pSkeleton) { // src: server.dll:0x6faea0, client.dll:0x5f4260 (78 B x2)
    m_pSkeletonInstance = pSkeleton;
    if (pSkeleton) {
        if (pSkeleton->m_pAnimationController != nullptr) {
            if (AssertMsg_ConditionFailed(
                    &g_pSkelAnimAttachAssertLoc,
                    "CSkeletonInstance::SetAnimationController can only be called once!\n")) {
                __debugbreak();
            }
        }
        pSkeleton->m_pAnimationController =
            static_cast<ISkeletonAnimationController*>(static_cast<void*>(this));
    }
}
