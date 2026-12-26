#pragma once
// The player of a single-player game, as server.dll expands it (server.dll:0x8090f6..0x80914c, 0x8f0e77..0x8f0ec9).
// src: public Source SDK game/server/util.cpp UTIL_GetLocalPlayer / UTIL_PlayerByIndex.
// The lookup returns null from several places, unlike UTIL_PlayerByIndex of server_entity_index_lookup.h.
#include "source2/server_game_clients.h"

// guess: name (the SDK calls it UTIL_PlayerByIndex)
inline CBasePlayer* WorldPlayerByIndex(int nIndex) {
    if (nIndex < 1 || nIndex > gpGlobals->m_nMaxClients)
        return nullptr;
    CBaseEntity* pEntity = FindWorldEntityByIndex(g_pWorldEntitySystem, nIndex);
    if (!pEntity)
        return nullptr;
    return pEntity->IsPlayer() ? static_cast<CBasePlayer*>(pEntity) : nullptr;
}

inline CBasePlayer* UTIL_GetLocalPlayer() {
    if (gpGlobals->m_nMaxClients > 1)
        return nullptr;
    return WorldPlayerByIndex(1);
}
