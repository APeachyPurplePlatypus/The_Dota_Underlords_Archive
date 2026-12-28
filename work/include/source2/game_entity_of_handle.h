#pragma once
// The entity that a networked handle refers to, looked up in the entity system. For the server and the client.
// src: public Source SDK basehandle.h / Source 2 CHandle::Get. The form that takes the handle by value in every step, tests the two
//      reserved values apart and returns early. Read from CGameMovement::SetGroundEntity (server.dll:0x858290, client.dll:0x85e0a0):
//      an empty handle jumps straight to the code for "no entity". With the lookup by reference that jump is missing.
#include "gameentitysystem.h"

extern CGameEntitySystem* g_pGameEntitySystem; // src: server.dll:0x12538a0, client.dll:0x111b040

const uint32_t INVALID_HANDLE_VALUE_NONE = 0xFFFFFFFFu;     // guess: name
const uint32_t INVALID_HANDLE_VALUE_RESERVED = 0xFFFFFFFEu; // guess: name; nothing seen so far stores it
const int ENTITIES_PER_CHUNK = 512;                         // guess: name

// src: public Source 2 SDK CEntityHandle::GetEntryIndex
inline int GameEntityEntryIndex(const CBaseHandle& hEntity) // guess: name
{
    if (!hEntity.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return hEntity.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

inline CEntityIdentity* GameEntityIdentity(CBaseHandle hEntity) // guess: name
{
    if (hEntity.m_Index == INVALID_HANDLE_VALUE_NONE || hEntity.m_Index == INVALID_HANDLE_VALUE_RESERVED)
        return nullptr;
    int nEntry = GameEntityEntryIndex(hEntity);
    CEntityIdentity* pChunk = reinterpret_cast<const CConcreteEntityListView*>(&g_pGameEntitySystem->m_EntityList)->m_pChunks[nEntry / ENTITIES_PER_CHUNK];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[nEntry % ENTITIES_PER_CHUNK];
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index)
        return nullptr;
    return pIdentity;
}

template <class Entity>
inline Entity* GameEntityInstanceOf(CBaseHandle hEntity) // guess: name
{
    CEntityIdentity* pIdentity = GameEntityIdentity(hEntity);
    if (!pIdentity)
        return nullptr;
    return reinterpret_cast<Entity*>(pIdentity->m_pInstance);
}

template <class Entity>
inline Entity* GameEntityOfHandle(const CBaseHandle& hEntity) // guess: name
{
    int nSerialBits = static_cast<int>(hEntity.GetSerialNumber()) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS;
    return GameEntityInstanceOf<Entity>(CBaseHandle(GameEntityEntryIndex(hEntity) | nSerialBits));
}
