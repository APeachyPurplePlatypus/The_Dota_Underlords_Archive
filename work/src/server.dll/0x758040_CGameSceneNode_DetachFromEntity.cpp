// src: RTTI (.?AVCGameSceneNode@@, server.dll vtable 0xef24d8 slot 6, 0x758040, 192 B, 5 chained chunks)
//      calls CGameSceneNode::ClearParentHandle (server.dll:0x75b350),
//      reads g_nBodyComponentIndex (server.dll:0x11ee720) and removes from CBodyComponentServer::m_vecSceneNodes.

#define SOURCE2_NO_GLOBAL_NEW
#include "../../include/source2/server_entity_component.h"

// src: guess - detaches this scene node and its children from parent handles and removes it from the entity's body component
void CGameSceneNode::DetachFromEntity(CEntityInstance* pEntity) {
    ClearParentHandle();
    for (CGameSceneNode* pChild = static_cast<CGameSceneNode*>(m_pChild); pChild != nullptr; ) {
        CGameSceneNode* pNext = pChild->m_pNextSibling;
        pChild->ClearParentHandle();
        pChild = pNext;
    }

    if (CBodyComponentServer* pBody = GetBodyComponent(pEntity->m_pEntity)) {
        pBody->m_vecSceneNodes.FindAndFastRemove(this);
    }
}
