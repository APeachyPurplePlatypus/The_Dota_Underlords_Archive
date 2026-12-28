// src: public Source 2 SDK CGameSceneNodeHandle::Get (scene_node_handle.h)
//      server.dll:0x755e80 / client.dll:0x713af0 (272 B x 2)
#include "source2/server_entity_component.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/scene_node_handle.h"

CGameSceneNode* CGameSceneNodeHandle::Get() const {
    CBaseEntity* pOwner = EntityInstanceFromHandle(g_pEntityList, m_hOwner);
    if (!pOwner)
        return nullptr;
    CBodyComponentServer* pBody = GetBodyComponent(pOwner->m_pEntity);
    if (!pBody)
        return nullptr;
    CUtlStringToken name = m_name;
    CGameSceneNode* pResult;
    if (name.m_nHashCode == 0) {
        pResult = pBody->m_pSceneNode;
    } else {
        pResult = nullptr;
        for (int i = 0; i < pBody->m_vecSceneNodes.Count(); ++i) {
            if (name.m_nHashCode == pBody->m_vecSceneNodes[i]->m_name.m_nHashCode) {
                pResult = pBody->m_vecSceneNodes[i];
                break;
            }
        }
    }
    return pResult;
}
