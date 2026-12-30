// src: RTTI (.?AVCGameSceneNode@@, client.dll slot 6, 0x717130, 481 B)
//      twin of server.dll:0x758040 (CGameSceneNode::DetachFromEntity) plus client VarMap removal & deletion
//      of the two interpolated variable pointers (+0x70, +0x68).
//      callees: CGameSceneNode::ClearParentHandle (client.dll:0x71b460), memmove (client.dll:0xc32060).
//      rip_ref: g_nBodyComponentIndex (client.dll:0x10a9940).

#include "source2/client_entities.h"
#include "source2/entity_class_init.h"

extern int g_nBodyComponentIndex; // src: client.dll:0x10a9940; guess: name

enum { INVALID_COMPONENT_OFFSET = 0xffff };

static inline uint16_t EntityComponentOffset(const CEntityIdentity* pIdentity, int nComponentIndex) {
    const CEntityClass* pClass = static_cast<const CEntityClass*>(pIdentity->m_pClass);
    return pClass->m_ComponentOffsets.Base()[nComponentIndex].m_nOffset;
}

static inline C_BaseEntity::CBodyComponentPtr* GetBodyComponent(const CEntityIdentity* pIdentity) {
    if (uint8_t* pInstance = reinterpret_cast<uint8_t*>(pIdentity->m_pInstance)) {
        uint16_t nOffset = EntityComponentOffset(pIdentity, g_nBodyComponentIndex);
        if (nOffset != INVALID_COMPONENT_OFFSET)
            return *reinterpret_cast<C_BaseEntity::CBodyComponentPtr**>(pInstance + nOffset);
    }
    return nullptr;
}

// src: guess - detaches this scene node and its children, removes it from body component and entity VarMap
void CGameSceneNode::DetachFromEntity(CEntityInstance* pEntity) {
    ClearParentHandle();
    for (CGameSceneNode* pChild = static_cast<CGameSceneNode*>(m_pChild); pChild != nullptr; ) {
        CGameSceneNode* pNext = pChild->m_pNextSibling;
        pChild->ClearParentHandle();
        pChild = pNext;
    }

    if (C_BaseEntity::CBodyComponentPtr* pBody = GetBodyComponent(pEntity->m_pEntity)) {
        pBody->m_vecSceneNodes.FindAndFastRemove(this);
    }

    if (m_pInterpState) {
        static_cast<C_BaseEntity*>(pEntity)->RemoveFromVarMap(m_pInterpState);
        delete m_pInterpState;
        m_pInterpState = nullptr;
    }

    if (m_pInterpVar) {
        static_cast<C_BaseEntity*>(pEntity)->RemoveFromVarMap(m_pInterpVar);
        delete m_pInterpVar;
        m_pInterpVar = nullptr;
    }
}
