#pragma once
// Walk over every active entity, as the shipped code expands it at each use (server.dll:0x802073..0x802107).
// src: public Source SDK game/server/entitylist.cpp CGlobalEntityList::NextEnt; the entity list is the Source 2
//      CConcreteEntityList (entity_common.h), chained through CEntityIdentity::m_pNext.
// Matched with it: server.dll:0x708e60 (prop_debug), 0x40da10, 0x977550, 0x8f3300.
#include "source2/server_entities.h"
#include "source2/server_world_gamesystem.h" // g_pWorldEntitySystem

// The entry index a handle names: ENT_ENTRY_MASK for an invalid handle (public Source 2 SDK CEntityHandle::GetEntryIndex).
inline int HandleEntryIndex(const CBaseHandle& hEntity) {
    if (!hEntity.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return hEntity.GetEntryIndex();
}

// Entity-system form of a handle: the entry index above, the serial number kept.
inline CBaseHandle EntitySystemHandle(const CBaseHandle& hEntity) {
    return CBaseHandle(HandleEntryIndex(hEntity) | (static_cast<int>(hEntity.GetSerialNumber()) << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS));
}

// guess: name. The identity a handle refers to; null when the slot was reused.
inline CEntityIdentity* IdentityFromHandle(CBaseHandle hEntity) {
    if (hEntity.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int nEntry = HandleEntryIndex(hEntity);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[nEntry / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[nEntry % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEntity.m_Index)
        return nullptr;
    return pIdentity;
}

inline CBaseEntity* NextEnt(CBaseEntity* pCurrentEnt) {
    CEntityIdentity* pInfo;
    if (!pCurrentEnt) {
        pInfo = g_pWorldEntitySystem->m_EntityList.m_pFirstActiveEntity;
    } else {
        pInfo = IdentityFromHandle(EntitySystemHandle(pCurrentEnt->GetEntityHandle()));
        if (!pInfo)
            return nullptr;
        pInfo = pInfo->m_pNext;
    }
    while (pInfo) {
        if (pInfo->m_pInstance)
            return pInfo->m_pInstance;
        pInfo = pInfo->m_pNext;
    }
    return nullptr;
}
