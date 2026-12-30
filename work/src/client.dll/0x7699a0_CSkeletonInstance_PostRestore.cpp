// src: RTTI (.?AVCSkeletonInstance@@) - client.dll:0x7699a0 (261 B)
// src: guess - restores model state, reattaches parent scene node, collects anim controller, clears cached bone masks, and invalidates.
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/client_modelstate_helpers.h"

extern void ModelState_RebuildRenderAndPhysics(CModelState* pState); // src: guess - client.dll:0x76d8e0
extern void UpdatePhysicsMotionType(CModelState* pState, bool bForce); // src: guess - client.dll:0x76ab20

// CUtlVector<ISkeletonAnimationController*>::AddToTail is out-of-line in shipped client.dll (0x0b97f0).
extern int UtlVectorPtr_AddToTail(CUtlVector<ISkeletonAnimationController*>* pVec, ISkeletonAnimationController* const& pItem); // src: client.dll:0x0b97f0

static_assert(offsetof(CSkeletonInstance, m_modelState) + offsetof(CModelState, m_OpaqueModelTail) == 0x39e, "CSkeletonInstance +0x39e");
static_assert(offsetof(CSkeletonInstance, m_NetworkedIKContext) + 0x50 == 0x460, "CSkeletonInstance +0x460");

// client.dll:0x7699a0 (261 B)
void CSkeletonInstance_PostRestore(CSkeletonInstance* pSelf, CUtlVector<ISkeletonAnimationController*>* pAnimControllers) {
    ModelState_UpdateModelInfo(&pSelf->m_modelState);
    ModelState_RebuildRenderAndPhysics(&pSelf->m_modelState);

    CGameSceneNode* pParent = pSelf->m_hParent.Get();
    if (pParent != pSelf->m_pParent) {
        if (pSelf->m_pParent) {
            pSelf->DetachFromCurrentParent();
        }
        if (pParent) {
            pSelf->StartHierarchicalAttachment();
        }
    }

    if (pSelf->m_pAnimationController) {
        UtlVectorPtr_AddToTail(pAnimControllers, pSelf->m_pAnimationController);
    }

    UpdatePhysicsMotionType(&pSelf->m_modelState, true);

    uint32_t* pBoneFlags = reinterpret_cast<uint32_t*>(pSelf->m_NetworkedIKContext + 0x50);
    if (pBoneFlags[0] != 0xFFFFFu) {
        RemoveBoneFlags(pBoneFlags[0], 0xC0000u);
    }
    if (pBoneFlags[1] != 0xFFFFFu) {
        RemoveBoneFlags(pBoneFlags[1], 0xC0000u);
    }
    if (pBoneFlags[2] != 0xFFFFFu) {
        RemoveBoneFlags(pBoneFlags[2], 0xC0000u);
    }

    pSelf->m_modelState.m_OpaqueModelTail[0] = 1;
    pSelf->InvalidateRecursive(0x480);
}
