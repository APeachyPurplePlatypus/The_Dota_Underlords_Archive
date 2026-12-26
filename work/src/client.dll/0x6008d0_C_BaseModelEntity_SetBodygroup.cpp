// src: str "CBaseModelEntity::SetBodygroup(%d,%d) failed" (client.dll:0xe255b0); RTTI .?AVC_BaseModelEntity@@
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

// client.dll:0x6008d0 (277 B)
void C_BaseModelEntity::SetBodygroup(int nGroup, int nValue) {
    if (nGroup < 0)
        return;
    const CBodyGroupTable* pModel = GetModelOf(this);
    if (pModel) {
        uint64_t nMask = GetMeshGroupMask(this);
        SetBodygroupBits(pModel, &nMask, nGroup, nValue);
        SetMeshGroupMask(nMask);
    } else {
        Warning("CBaseModelEntity::SetBodygroup(%d,%d) failed: CBaseModelEntity has no model!\n", nGroup, nValue);
    }
}
