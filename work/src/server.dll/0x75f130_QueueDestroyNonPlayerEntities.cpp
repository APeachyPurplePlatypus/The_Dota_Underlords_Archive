// src: server.dll:0x75d20a, 0x75d967 (passed as a callback); entity list head CConcreteEntityList::m_pFirstActiveEntity (+0x218)
#include "source2/gameentitysystem.h"
#include "source2/server_entities.h"

extern CGameEntitySystem* g_pGameEntitySystem; // src: server.dll:0x12538a0

// server.dll:0x75f130. guess: name. Queues every entity but the players for deletion.
void QueueDestroyNonPlayerEntities() {
    for (CEntityIdentity* pIdentity = g_pGameEntitySystem->m_EntityList.m_pFirstActiveEntity; pIdentity; pIdentity = pIdentity->m_pNext) {
        if (!pIdentity->m_pInstance->IsPlayer())
            g_pGameEntitySystem->QueueDestroyEntity(pIdentity);
    }
}
