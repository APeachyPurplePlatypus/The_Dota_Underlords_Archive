#define GAME_DLL
// src: str "UTIL_GetListenServerHost() called from a dedicated server or single-player game."; public Source SDK
//      game/server/util.cpp UTIL_GetListenServerHost, game/server/player.h UTIL_PlayerByIndex, const.h FL_ values.
#include "source2/server_entity_index_lookup.h"
#include "source2/server_toolgamesimapi.h"
#include "source2/server_world_gamesystem.h"

enum { FL_GODMODE = 1 << 14, FL_NOTARGET = 1 << 15 };

inline CBasePlayer* PlayerByIndex(int nPlayer) {
    if (!gpGlobals || gpGlobals->m_nMaxClients < nPlayer)
        return nullptr;
    CEntityIdentity* pIdentity = IdentityByIndex(&g_pWorldEntitySystem->m_EntityList, nPlayer);
    return ToBasePlayer(pIdentity ? pIdentity->m_pInstance : nullptr);
}

inline CBasePlayer* UTIL_GetListenServerHost() {
    if (IsDedicatedServer()) {
        Warning("UTIL_GetListenServerHost() called from a dedicated server or single-player game.\n");
        return nullptr;
    }
    return PlayerByIndex(1);
}

// server.dll:0x96cd30 (149 B across 3 chunks: 0x96cd30, 0x96cd6a, 0x96cdb5)
bool CToolGameSimulationAPI::IsGodModeEnabled() {
    CBasePlayer* pPlayer = UTIL_GetListenServerHost();
    if (!pPlayer)
        return false;
    return (pPlayer->m_fFlags & FL_GODMODE) != 0;
}

// server.dll:0x96ced0 (149 B across 3 chunks: 0x96ced0, 0x96cf0a, 0x96cf55)
bool CToolGameSimulationAPI::IsNoTargetEnabled() {
    CBasePlayer* pPlayer = UTIL_GetListenServerHost();
    if (!pPlayer)
        return false;
    return (pPlayer->m_fFlags & FL_NOTARGET) != 0;
}
