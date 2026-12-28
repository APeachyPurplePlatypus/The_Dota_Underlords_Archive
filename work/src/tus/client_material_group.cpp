// Link-time (/GL) group: the functions that set the material group of an entity's model, linked with
// CRenderCallbackManager::MarkChanged (client.dll:0x2d3040), whose object argument the link drops.
// src: public SDK C_BaseEntity::SetSkin; client.dll:0x935f5d calls it with GetSkin() of the item
#include "source2/client_entity_model.h"
#include "source2/client_material_group.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED // client_entities.h defines them
#include "source2/tier1_kv_pool_p26.h"

void CRenderCallbackManager::MarkChanged(RenderCallbackEntry_t* pEntry) {
    int nFrame = m_nFrame[pEntry->m_nLayer];
    if (pEntry->m_nFrame == nFrame)
        return;
    pEntry->m_nActiveIndex = m_Active[pEntry->m_nLayer][nFrame & 1].AddToTail(pEntry);
    pEntry->m_nFrame = nFrame;
}

// client.dll:0x12eba0 (111 B) guess: name; `this` of the shipped function is the body component of an entity
void SetBodyMaterialGroup(C_BaseEntity::CBodyComponentPtr* pBody, uint32_t nMaterialGroup) {
    SetMaterialGroupOfBody(pBody, nMaterialGroup);
}

static inline const CBodyGroupTable* GetEntityModelData(C_BaseModelEntity* pEntity) {
    CSkeletonInstance* pSkeleton = GetEntitySkeleton(pEntity);
    return pSkeleton && pSkeleton->m_modelState.m_hModel ? *static_cast<const CBodyGroupTable**>(pSkeleton->m_modelState.m_hModel) : nullptr;
}

// The same test and call are expanded in client.dll:0x7b73a0, 0x876be0, 0x8c24d0 and 0x8c3bb0 (SetEntityMaterialGroup in
// client_material_group.h). The name is a guess.
static inline void SetMaterialGroup(C_BaseModelEntity* pEntity, uint32_t nMaterialGroup) {
    if (pEntity->m_CBodyComponent)
        SetBodyMaterialGroup(pEntity->m_CBodyComponent, nMaterialGroup);
}

// client.dll:0x6009f0 (232 B)
void C_BaseModelEntity::SetSkin(int nSkin) {
    const CBodyGroupTable* pModel = GetEntityModelData(this);
    if (!pModel)
        return;
    CMaterialGroupToken nMaterialGroup = pModel->GetMaterialGroup(nSkin);
    SetMaterialGroup(this, nMaterialGroup.m_nHashCode);
}
