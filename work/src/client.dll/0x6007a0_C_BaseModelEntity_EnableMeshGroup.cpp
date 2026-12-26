// src: str "CBaseModelEntity::EnableMeshGroup_LegacyDoNotUse failed" (client.dll:0xe25530); RTTI .?AVC_BaseModelEntity@@
#include "../../include/source2/client_entities.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "../../include/source2/client_client_ragdoll.h"
#include "../../include/source2/tier1_kv_pool_p26.h"
extern "C" __declspec(dllimport) void Warning(const char* pMsg, ...);

// The entity's body component, found through its class's component table (as in C_BaseEntity::ShouldInterpolate).
static inline void* GetComponent(CEntityIdentity* pIdentity, int nComponentIndex) {
    CRagdollEntityIdentityView* pView = static_cast<CRagdollEntityIdentityView*>(static_cast<void*>(pIdentity));
    if (!pView->m_pComponentBase)
        return nullptr;
    uint16_t nOffset = pView->m_pClassInfo->m_pComponentSlots[nComponentIndex];
    return nOffset != 0xFFFFu ? *static_cast<void**>(static_cast<void*>(pView->m_pComponentBase + nOffset)) : nullptr;
}
static inline C_BaseEntity::CBodyComponentPtr* GetBodyComponent(CEntityIdentity* pIdentity) {
    return static_cast<C_BaseEntity::CBodyComponentPtr*>(GetComponent(pIdentity, g_nRagdollBodyComponentIdx));
}

static inline const CBodyGroupTable* GetModelOf(C_BaseModelEntity* pEntity) {
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(GetBodyComponent(pEntity->m_pEntity)->m_pSceneNode->GetSkeletonForAnim());
    return pSkeleton && pSkeleton->m_modelState.m_hModel ? *static_cast<const CBodyGroupTable**>(pSkeleton->m_modelState.m_hModel) : nullptr;
}

static inline uint64_t GetMeshGroupMask(C_BaseModelEntity* pEntity) {
    C_BaseEntity::CBodyComponentPtr* pBody = GetBodyComponent(pEntity->m_pEntity);
    if (pBody) {
        CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pBody->m_pSceneNode->GetSkeletonForAnim());
        if (pSkeleton)
            return pSkeleton->m_modelState.m_MeshGroupMask;
    }
    return 0;
}

uint64_t FindMeshGroupMask(const CBodyGroupTable* pModel, const char* pszMeshGroup); // src: client.dll:0xaed700 guess: name

// client.dll:0x6007a0 (293 B)
void C_BaseModelEntity::EnableMeshGroup_LegacyDoNotUse(const char* pszMeshGroup, bool bEnable) {
    const CBodyGroupTable* pModel = GetModelOf(this);
    if (pModel) {
        uint64_t nGroupMask = FindMeshGroupMask(pModel, pszMeshGroup);
        uint64_t nMask = GetMeshGroupMask(this);
        if (bEnable)
            SetMeshGroupMask(nMask | nGroupMask);
        else
            SetMeshGroupMask(nMask & ~nGroupMask);
    } else {
        Warning("CBaseModelEntity::EnableMeshGroup_LegacyDoNotUse failed: no model!\n");
    }
}
