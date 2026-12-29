// game/server/baseflex.cpp
// src: vtable slot 17 of CBaseFlex (overrides CBaseModelEntity::OnRestore server.dll:0x703fa0);
//      str "const unsigned int __cdecl IChoreoAnimNodeInstance::MyTypeID(void)" (server.dll:0xf04a60)
#define SOURCE2_NO_GLOBAL_NEW
#include "source2/server_animating_controller.h"
#include "source2/client_anim_graph_save_restore_ops.h"
#include "source2/anim_tag_listener_helper.h"

// src: str "const unsigned int __cdecl IChoreoAnimNodeInstance::MyTypeID(void)" (server.dll:0xf04a60)
class IChoreoAnimNodeInstance {
public:
    static const unsigned int MyTypeID() {
        static const unsigned int s_nID = AnimTagHashFuncSig(__FUNCSIG__);
        return s_nID;
    }
};

inline CBaseAnimatingController* GetAnimationController(CBaseAnimating* pAnimating) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pAnimating->m_pGameSceneNode->GetSkeletonForAnim());
    return pSkeleton ? reinterpret_cast<CBaseAnimatingController*>(pSkeleton->m_pAnimationController) : nullptr;
}

// server.dll:0x7e73d0 (252 B, 3 unwind chunks)
void CBaseFlex::OnRestore() {
    CBaseModelEntity::OnRestore();
    if (!IsAnimatingModel())
        return;

    CAnimGraphInstanceRef pGraph(GetAnimationController(this)->m_pAnimGraphInstance);
    m_pChoreoAnimNode = pGraph->FindNodeByTypeID(IChoreoAnimNodeInstance::MyTypeID());
}
