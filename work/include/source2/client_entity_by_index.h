#pragma once
// Client entity lookup by entity index, as the shipped code expands it: the list pointer is taken once and the identity is looked
// up twice, for the test and for the instance (client.dll:0x818e4a..0x818e92). The server header with the same functions is
// server_entity_index_lookup.h; entity_index_in_use.h has the other form (`sete al; test al,al`).
#include "source2/client_entities.h"
#include "source2/entityindex.h"
#include "source2/gameentitysystem.h"

// guess: names (public Source 2 SDK: GetEntityIdentity / GetBaseEntity (CEntityIndex))
inline CEntityIdentity* ClientIdentityByIndex(const CConcreteEntityList* pList, CEntityIndex nIndex) {
    if (static_cast<uint32_t>(nIndex.Get()) > 0x7FFEu)
        return nullptr;
    int nChunk = nIndex.Get() >> 9;
    if (static_cast<uint32_t>(nChunk) > 0x3Fu)
        return nullptr;
    CEntityIdentity* pChunk = pList->m_pIdentityChunks[nChunk];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[nIndex.Get() & 0x1FF];
    if (!pIdentity)
        return nullptr;
    if ((pIdentity->m_EHandle & 0x7FFFu) != static_cast<uint32_t>(nIndex.Get()))
        return nullptr;
    return pIdentity;
}
inline C_BaseEntity* ClientEntityByIndex(const CConcreteEntityList* pList, CEntityIndex nIndex) {
    return ClientIdentityByIndex(pList, nIndex) ? reinterpret_cast<C_BaseEntity*>(ClientIdentityByIndex(pList, nIndex)->m_pInstance) : nullptr;
}
