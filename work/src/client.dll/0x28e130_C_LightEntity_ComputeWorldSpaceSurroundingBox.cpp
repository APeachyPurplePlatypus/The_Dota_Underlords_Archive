// src: RTTI C_LightEntity (client.dll:0x28e130, 444 B, vtable slot 60 +0x1e0);
//      schema C_LightEntity (client.dll.json: base C_BaseModelEntity 0x6e8, m_CLightComponent +0x6e8);
//      public Source SDK C_BaseEntity::ComputeWorldSpaceSurroundingBox.

#include "source2/client_entity_model.h"
#include "source2/client_light_entity.h"
#include "source2/scene_light_desc.h"

void C_LightEntity::ComputeWorldSpaceSurroundingBox(Vector* pWorldMins, Vector* pWorldMaxs) {
    SceneLightDesc_t desc;
    CGameSceneNode* pSceneNode = GetBodyComponent(this)->m_pSceneNode;
    if (pSceneNode->m_nWorldSpaceDirtyFlags != 0 || *reinterpret_cast<const Vector*>(pSceneNode->m_vRenderOrigin) != vec3_origin)
        pSceneNode->UpdateWorldTransform();
    m_CLightComponent->PopulateLightDesc(&desc, pSceneNode->m_mNodeToWorld);
    *pWorldMins = desc.m_vBoundsMins;
    *pWorldMaxs = desc.m_vBoundsMaxs;
}
