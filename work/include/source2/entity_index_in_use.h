#pragma once
// Entity lookup by index that first asks whether the index is in use and then reads the slot, as both modules expand it
// (client.dll:0x2633a4..0x2633ed, server.dll:0x75b535..0x75b59a, 0x800b64..0x800bc4).
// guess: names; the shape is the public SDK CUtlLinkedList IsInList / element access pair (tier1/utllinkedlist.h): one function
// tests an index, another one reads the slot without a test. A lookup that returns the identity or null from the same function
// that compares gives a plain `cmp; jne` instead of the shipped `sete al; test al,al` (server_entity_index_lookup.h has that one;
// server.dll:0x800a70 and 0x800cb0 contain both).
#include "source2/entity_handle_parts.h" // EntityHandleParts_t
#include "source2/entityindex.h"
#include "source2/gameentitysystem.h"

// src: public Source 2 SDK entityidentity.h CEntityIdentity::GetEntityIndex, entityhandle.h (m_Parts.m_EntityIndex : 15)
inline CEntityIndex IdentityEntityIndex(const CEntityIdentity* pIdentity) {
    return CEntityIndex(reinterpret_cast<const EntityHandleParts_t&>(pIdentity->m_EHandle).m_Parts.m_EntityIndex);
}

inline CEntityIdentity* IdentityChunk(const CConcreteEntityList* pList, CEntityIndex nIndex) {
    int nChunk = nIndex.Get() >> 9;
    if (static_cast<uint32_t>(nChunk) > 0x3Fu)
        return nullptr;
    return pList->m_pIdentityChunks[nChunk];
}
inline CEntityIdentity* IdentitySlot(const CConcreteEntityList* pList, CEntityIndex nIndex) {
    return &IdentityChunk(pList, nIndex)[nIndex.Get() & 0x1FF];
}
inline bool IsIndexInUse(const CConcreteEntityList* pList, CEntityIndex nIndex) {
    if (static_cast<uint32_t>(nIndex.Get()) > 0x7FFEu || !IdentityChunk(pList, nIndex))
        return false;
    const CEntityIdentity* pIdentity = IdentitySlot(pList, nIndex);
    if (!pIdentity)
        return false;
    return IdentityEntityIndex(pIdentity).Get() == nIndex.Get();
}
inline CBaseEntity* EntityInUseByIndex(const CConcreteEntityList* pList, CEntityIndex nIndex) {
    if (IsIndexInUse(pList, nIndex))
        return IdentitySlot(pList, nIndex)->m_pInstance;
    return nullptr;
}
