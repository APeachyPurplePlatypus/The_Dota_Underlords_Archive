#define GAME_DLL
// src: str "UTIL_GetListenServerHost() called from a dedicated server or single-player game."; public Source SDK
//      game/server/util.cpp UTIL_GetListenServerHost, baseentity_shared.h ToggleFlag, const.h FL_ values.
#include "source2/networkvar.h"
#include "source2/server_entity_index_lookup.h"
#include "source2/server_toolgamesimapi.h"
#include "source2/server_world_gamesystem.h"
#include "include/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_fFlags)

void OnEntityFlagsChanged(CBaseEntity* pEntity, uint32_t nOldFlags, uint32_t nNewFlags); // src: server.dll:0x3e5600

enum { FL_GODMODE = 1 << 14, FL_NOTARGET = 1 << 15 };

inline CBasePlayer* PlayerByIndex(int nPlayer) {
    if (!gpGlobals || gpGlobals->m_nMaxClients < nPlayer)
        return nullptr;
    CEntityIdentity* pIdentity = IdentityByIndex(&g_pWorldEntitySystem->m_EntityList, nPlayer);
    return ToBasePlayer(pIdentity ? pIdentity->m_pInstance : nullptr);
}

inline CBasePlayer* UTIL_GetListenServerHost() {
    // no "local player" if this is a dedicated server or a single player game
    if (IsDedicatedServer()) {
        Warning("UTIL_GetListenServerHost() called from a dedicated server or single-player game.\n");
        return nullptr;
    }
    return PlayerByIndex(1);
}

inline void ToggleFlag(CBaseEntity* pEntity, uint32_t nFlagToToggle) {
    uint32_t nOldFlags = pEntity->m_fFlags;
    SetNetworkVar<CBaseEntity_NetworkVar_m_fFlags>(pEntity->m_fFlags, nOldFlags ^ nFlagToToggle);
    OnEntityFlagsChanged(pEntity, nOldFlags, pEntity->m_fFlags);
}

// server.dll:0x96cdd0 (242 B)
void CToolGameSimulationAPI::SetGodModeEnabled(bool bEnable) {
    if (IsGodModeEnabled() == bEnable)
        return;

    CBasePlayer* pPlayer = UTIL_GetListenServerHost();
    if (pPlayer)
        ToggleFlag(pPlayer, FL_GODMODE);
}

// server.dll:0x96cf70 (242 B)
void CToolGameSimulationAPI::SetNoTargetEnabled(bool bEnable) {
    if (IsNoTargetEnabled() == bEnable)
        return;

    CBasePlayer* pPlayer = UTIL_GetListenServerHost();
    if (pPlayer)
        ToggleFlag(pPlayer, FL_NOTARGET);
}
