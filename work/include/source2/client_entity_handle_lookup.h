#pragma once
// Entity of a handle in the client, as the callers expand it (client.dll:0x5f6bc0, 0x5f6c60, 0x5f6d10, 0x07c430).
// src: public Source 2 SDK CHandle::Get. Server form: server_entity_handle_lookup.h.
#include "source2/client_entities.h"
#include "source2/entity_common.h"
#include "source2/entity_handle_parts.h" // EntityHandleEntryIndex
#include "source2/gameentitysystem.h"

extern CConcreteEntityList* g_pClientEntityList; // src: client.dll:0x1131258; guess: name

// The identity a handle refers to; null when the slot was reused.
inline CEntityIdentity* ClientHandleIdentity(const CEntityHandle& hEntity) {
    if (hEntity.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int nEntry = EntityHandleEntryIndex(hEntity);
    CEntityIdentity* pChunk = g_pClientEntityList->m_pIdentityChunks[nEntry / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[nEntry % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index)
        return nullptr;
    return pIdentity;
}

inline C_BaseEntity* ClientEntityFromHandle(const CEntityHandle& hEntity) {
    CEntityIdentity* pIdentity = ClientHandleIdentity(hEntity);
    return pIdentity ? reinterpret_cast<C_BaseEntity*>(pIdentity->m_pInstance) : nullptr;
}

// The second list, the one of the entity system, takes a handle in entity-system form (the entry index of an invalid handle is
// ENT_ENTRY_MASK, the serial number stays) and by value. Server form: EntitySystemInstance, EntitySystemHandle.
extern CGameEntitySystem* g_pGameEntitySystem; // src: client.dll:0x111b040

inline CEntityHandle ClientSystemHandle(const CEntityHandle& hEntity) {
    return CEntityHandle(EntityHandleEntryIndex(hEntity) | (static_cast<int>(hEntity.GetSerialNumber()) << CEntityHandle::NUM_SERIAL_NUM_SHIFT_BITS));
}

inline CEntityIdentity* ClientSystemHandleIdentity(CEntityHandle hEntity) {
    if (hEntity.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int nEntry = EntityHandleEntryIndex(hEntity);
    CEntityIdentity* pChunk = g_pGameEntitySystem->m_EntityList.m_pIdentityChunks[nEntry / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[nEntry % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index)
        return nullptr;
    return pIdentity;
}

inline C_BaseEntity* ClientSystemEntityFromHandle(const CEntityHandle& hEntity) {
    CEntityIdentity* pIdentity = ClientSystemHandleIdentity(ClientSystemHandle(hEntity));
    return pIdentity ? reinterpret_cast<C_BaseEntity*>(pIdentity->m_pInstance) : nullptr;
}
