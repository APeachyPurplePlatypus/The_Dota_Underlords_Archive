// src: RTTI (.?AVCSkeletonInstance@@) - CSkeletonInstance::DetachFromOwner (client.dll:0x769e50, 270 B)
// Tears down scene node base, entity spawn entry, model state, child owned objects, anim controller, and hitbox/activity handle.
#define SOURCE2_NO_GLOBAL_NEW
#define SOURCE2_NO_GLOBAL_DELETE
#include <stddef.h>
#include <stdint.h>

#include "source2/client_entities.h"
#include "source2/game_resource_service.h"

struct IAnimControllerDetach {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6();
    virtual void OnOwnerDetach(void* pOwner); // +0x38
};

struct IDeletableChild {
    virtual ~IDeletableChild(); // +0x00 scalar deleting dtor
};

struct IModelStateAttachment {
    virtual ~IModelStateAttachment();
};

struct IModelStateBoneCache {
    virtual ~IModelStateBoneCache();
};

struct IModelStateFlexHelper {
    virtual ~IModelStateFlexHelper();
};

struct ISkeletonSystemRelease {
    virtual void v0(); virtual void v1(); virtual void v2(); virtual void v3();
    virtual void v4(); virtual void v5(); virtual void v6(); virtual void v7();
    virtual void v8(); virtual void v9(); virtual void v10(); virtual void v11();
    virtual void v12(); virtual void v13(); virtual void v14(); virtual void v15();
    virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23();
    virtual void v24(); virtual void v25(); virtual void v26(); virtual void v27();
    virtual void v28(); virtual void v29(); virtual void v30(); virtual void v31();
    virtual void v32(); virtual void v33(); virtual void v34(); virtual void v35();
    virtual void v36(); virtual void v37(); virtual void v38(); virtual void v39();
    virtual void v40(); virtual void v41(); virtual void v42(); virtual void v43();
    virtual void v44(); virtual void v45(); virtual void v46(); virtual void v47();
    virtual void v48(); virtual void v49(); virtual void v50(); virtual void v51();
    virtual void v52(); virtual void v53(); virtual void v54(); virtual void v55();
    virtual void v56(); virtual void v57(); virtual void v58();
    virtual void DestroyHandle(void* pHandle); // +0x1d8
};

struct SkeletonAuxBlock {
    uint64_t m_Words[11]; // 0x58 bytes
    ~SkeletonAuxBlock(); // src: guess - client.dll:0xc241c0
};
static_assert(sizeof(SkeletonAuxBlock) == 0x58, "SkeletonAuxBlock size");

extern ISkeletonSystemRelease* g_pSkeletonAuxSystem;   // src: guess - client.dll:0x111bba8
extern void GameSceneNode_Detach(CGameSceneNode* pNode, void* pOwner);       // src: guess - client.dll:0x717130

// The three owned objects below are read out of this span; their names are not known.
static_assert(offsetof(CSkeletonInstance, m_modelState) + offsetof(CModelState, m_OpaqueMeshHeader) == 0x268, "first owned object of the model state");

void CSkeletonInstance_Detach(CSkeletonInstance* pSelf, void* pOwner) {
    GameSceneNode_Detach(pSelf, pOwner);

    if (pSelf->m_hResourceManifest) {
        g_pGameResourceService->FreeGameResourceManifest(pSelf->m_hResourceManifest);
        pSelf->m_hResourceManifest = nullptr;
    }

    pSelf->m_modelState.DestroySceneObject(pSelf);

    IModelStateAttachment*& pChild268 = *reinterpret_cast<IModelStateAttachment**>(pSelf->m_modelState.m_OpaqueMeshHeader); // +0x268
    IModelStateBoneCache*& pChild2F0 = *reinterpret_cast<IModelStateBoneCache**>(pSelf->m_modelState.m_OpaqueMeshHeader + 0x88); // +0x2f0
    IModelStateFlexHelper*& pChild2E8 = *reinterpret_cast<IModelStateFlexHelper**>(pSelf->m_modelState.m_OpaqueMeshHeader + 0x80); // +0x2e8
    delete pChild268;
    IModelStateBoneCache* pNext2F0 = pChild2F0;
    pChild268 = nullptr;
    delete pNext2F0;
    IModelStateFlexHelper* pNext2E8 = pChild2E8;
    pChild2F0 = nullptr;
    delete pNext2E8;
    pChild2E8 = nullptr;

    if (pSelf->m_pAnimationController) {
        reinterpret_cast<IAnimControllerDetach*>(pSelf->m_pAnimationController)->OnOwnerDetach(pOwner);
    }

    void** ppAuxHandle = reinterpret_cast<void**>(&pSelf->m_pIKSolver); // +0x3e8
    if (*ppAuxHandle) {
        g_pSkeletonAuxSystem->DestroyHandle(*ppAuxHandle);
        SkeletonAuxBlock** ppAuxBlock = reinterpret_cast<SkeletonAuxBlock**>(&pSelf->m_pIKContext); // +0x3f0
        if (*ppAuxBlock) {
            delete *ppAuxBlock;
        }
        *ppAuxHandle = nullptr;
    }
}
