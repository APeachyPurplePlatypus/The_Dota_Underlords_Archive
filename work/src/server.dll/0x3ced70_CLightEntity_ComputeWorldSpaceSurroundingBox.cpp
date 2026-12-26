// src: RTTI CLightEntity (server.dll:0x3ced70, 408 B, vtable slot 66 +0x210);
//      schema CLightEntity (server.dll.json: base CBaseModelEntity 0x638, m_CLightComponent +0x638);
//      public Source SDK CBaseEntity::ComputeWorldSpaceSurroundingBox.

#include "source2/server_light_entity.h"
#include "source2/scene_light_desc.h"
#include "source2/client_client_ragdoll.h"

class CLightComponent {
public:
    void PopulateLightDesc(SceneLightDesc_t* pDesc, const void* pNodeToWorld); // src: server.dll:0x0a98a0; guess: name
};

static inline C_BaseEntity::CBodyComponentPtr* GetEntityBodyComponent(const CBaseEntity* pEntity) {
    const CRagdollEntityIdentityView* pView = static_cast<const CRagdollEntityIdentityView*>(static_cast<const void*>(pEntity->m_pEntity));
    if (!pView->m_pComponentBase)
        return nullptr;
    uint16_t nOffset = pView->m_pClassInfo->m_pComponentSlots[g_nRagdollBodyComponentIdx];
    return nOffset != 0xFFFFu ? *static_cast<C_BaseEntity::CBodyComponentPtr**>(static_cast<void*>(pView->m_pComponentBase + nOffset)) : nullptr;
}

void CLightEntity::ComputeWorldSpaceSurroundingBox(Vector* pWorldMins, Vector* pWorldMaxs) {
    SceneLightDesc_t desc;
    CGameSceneNode* pSceneNode = GetEntityBodyComponent(this)->m_pSceneNode;
    pSceneNode->UpdateWorldSpace();
    m_CLightComponent->PopulateLightDesc(&desc, pSceneNode->m_mNodeToWorld);
    *pWorldMins = desc.m_vBoundsMins;
    *pWorldMaxs = desc.m_vBoundsMaxs;
}
