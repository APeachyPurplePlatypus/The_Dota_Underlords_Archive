#pragma once
// Server entity lookup by entity index, as the shipped code expands it: the list pointer is taken once and the identity is looked up
// twice, for the test and for the instance (server.dll:0x766f3b..0x766f80, 0x769897..0x769906; work/notes/networkvar-arg-order.md).
#include "entityindex.h"
#include "server_entities.h"
#include "server_world_gamesystem.h"

// guess: names (public Source 2 SDK: GetEntityIdentity / GetBaseEntity (CEntityIndex))
inline CEntityIdentity* IdentityByIndex(const CConcreteEntityList* pList, CEntityIndex nIndex) {
    if (static_cast<uint32_t>(nIndex.Get()) > 0x7FFEu)
        return nullptr;
    int nChunk = nIndex.Get() >> 9;
    if (static_cast<uint32_t>(nChunk) > 0x3Fu)
        return nullptr;
    CEntityIdentity* pChunk = pList->m_pIdentityChunks[nChunk];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[nIndex.Get() & 0x1FFu];
    if (!pIdentity)
        return nullptr;
    if ((pIdentity->m_EHandle & 0x7FFFu) != static_cast<uint32_t>(nIndex.Get()))
        return nullptr;
    return pIdentity;
}
inline CBaseEntity* EntityByIndex(const CConcreteEntityList* pList, CEntityIndex nIndex) {
    return IdentityByIndex(pList, nIndex) ? IdentityByIndex(pList, nIndex)->m_pInstance : nullptr;
}

// src: public Source 2 SDK CEntityIndex::operator== (`return other._Data == _Data;`), written outside the class because
//      entityindex.h is shared by both modules
inline bool operator==(const CEntityIndex& index, const CEntityIndex& other) { return other.m_Data == index.m_Data; }

// src: public Source SDK game/server/util.cpp UTIL_PlayerByIndex
inline CBasePlayer* UTIL_PlayerByIndex(int nPlayer) {
    CBasePlayer* pPlayer = nullptr;
    if (nPlayer > 0 && nPlayer <= gpGlobals->m_nMaxClients) {
        CBaseEntity* pEntity = EntityByIndex(&g_pWorldEntitySystem->m_EntityList, nPlayer);
        if (pEntity && pEntity->IsPlayer())
            pPlayer = static_cast<CBasePlayer*>(pEntity);
    }
    return pPlayer;
}

// src: public Source SDK ToBasePlayer
inline CBasePlayer* ToBasePlayer(CBaseEntity* pEntity) {
    if (!pEntity)
        return nullptr;
    return pEntity->IsPlayer() ? static_cast<CBasePlayer*>(pEntity) : nullptr;
}

// guess: name and parameter type. The typed-index form of the player lookup that the command client goes through; unlike
// UTIL_PlayerByIndex in server.dll:0x766f00 its null results stay apart. Matched with it: server.dll:0x7dc7c0,
// 0x800760, 0x82e0c0, 0x82e240, 0x8334f0, 0x989db0. Unverified: the open console commands that read the command client index.
inline CBasePlayer* PlayerByEntityIndex(CEntityIndex nPlayer) {
    if (nPlayer.Get() <= 0 || !gpGlobals || nPlayer.Get() > gpGlobals->m_nMaxClients)
        return nullptr;
    return ToBasePlayer(EntityByIndex(&g_pWorldEntitySystem->m_EntityList, nPlayer));
}

extern int32_t g_nCommandClientIndex; // src: server.dll:0x127eeb8 (same name as server_nav_concommands.h); guess: name

// src: public Source SDK game/server/util.cpp UTIL_GetCommandClientIndex / UTIL_GetCommandClient (the player who typed the command
//      being run; index 0 is the server console). guess: the index type
inline CEntityIndex UTIL_GetCommandClientIndex() {
    return CEntityIndex(g_nCommandClientIndex + 1);
}
inline CBasePlayer* UTIL_GetCommandClient() {
    return PlayerByEntityIndex(UTIL_GetCommandClientIndex());
}
