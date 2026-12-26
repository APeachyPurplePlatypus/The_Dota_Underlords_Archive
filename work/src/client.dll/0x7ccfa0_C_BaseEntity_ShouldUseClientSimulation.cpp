// src: disasm client.dll:0x7ccfa0 (C_BaseEntity hierarchy client-simulation check; uses CEntityInstance::IsEntityInterpolating 0xa68690,
//      C_BaseEntity::m_bPredictable +0x3ea, ISkeletonAnimationController::m_bClientSideAnimation +0xe4, CGameSceneNode::m_nHierarchyType +0x12c;
//      guess: function name)
#define CLIENT_DLL
#include "source2/client_entities.h"

class IBaseEntityAnimQueryView {
public:
    virtual void v00(); virtual void v01(); virtual void v02(); virtual void v03(); virtual void v04();
    virtual void v05(); virtual void v06(); virtual void v07(); virtual void v08(); virtual void v09();
    virtual void v10(); virtual void v11(); virtual void v12(); virtual void v13(); virtual void v14();
    virtual void v15(); virtual void v16(); virtual void v17(); virtual void v18(); virtual void v19();
    virtual void v20(); virtual void v21(); virtual void v22(); virtual void v23(); virtual void v24();
    virtual void v25(); virtual void v26(); virtual void v27(); virtual void v28(); virtual void v29();
    virtual void v30(); virtual void v31(); virtual void v32(); virtual void v33(); virtual void v34();
    virtual void v35(); virtual void v36(); virtual void v37();
    virtual C_BaseEntity* GetBaseAnimatingEntity(); // slot 38 (+0x130)
};

static inline C_BaseEntity* QueryBaseAnimating(C_BaseEntity* pEntity) {
    return reinterpret_cast<IBaseEntityAnimQueryView*>(pEntity)->GetBaseAnimatingEntity();
}

static inline C_BaseEntity* GetMoveParentEntity(const CGameSceneNode* pNode) {
    CGameSceneNode* pParent = pNode->m_pParent;
    if (!pParent)
        return nullptr;
    return static_cast<C_BaseEntity*>(pParent->m_pOwner);
}

// client.dll:0x7ccfa0 (241 B)
// src: guess - checks whether an entity or its attached hierarchy uses client-side simulation/interpolation
bool C_BaseEntity_ShouldUseClientSimulation(C_BaseEntity* pEntity, int32_t nMode) {
    if (pEntity->IsEntityInterpolating() || pEntity->m_bPredictable || nMode == 2) {
        return true;
    }

    if (nMode == 0 && QueryBaseAnimating(pEntity)) {
        CSkeletonInstance* pSkel = QueryBaseAnimating(pEntity)->m_pGameSceneNode->GetSkeletonInstance();
        ISkeletonAnimationController* pCtrl = pSkel ? pSkel->m_pAnimationController : nullptr;
        if (pCtrl->m_bClientSideAnimation) {
            return true;
        }
    }

    CGameSceneNode* pNode = pEntity->m_pGameSceneNode;
    if (pNode->m_nHierarchyType != 0) {
        bool bCheckParent = (pNode->m_nHierarchyType != 3);
        C_BaseEntity* pParent = GetMoveParentEntity(pNode);
        while (pParent) {
            bool bParentSim = C_BaseEntity_ShouldUseClientSimulation(pParent, 0);
            if (bCheckParent && bParentSim) {
                return true;
            }
            CGameSceneNode* pParentNode = pParent->m_pGameSceneNode;
            bCheckParent = (pParentNode->m_nHierarchyType != 3);
            pParent = GetMoveParentEntity(pParentNode);
        }
    }

    return false;
}
