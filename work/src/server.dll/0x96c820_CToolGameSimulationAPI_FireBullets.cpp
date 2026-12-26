// src: str "Pistol", "UTIL_GetListenServerHost() called from a dedicated server or single-player game."; public Source SDK
//      game/shared/shareddefs.h FireBulletsInfo_t, ammodef.cpp CAmmoDef::Index.
#include "source2/server_entity_index_lookup.h"
#include "source2/server_toolgamesimapi.h"
#include "source2/server_world_gamesystem.h"
#include "source2/ammo_def.h"
#include "source2/fire_bullets_info.h"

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

// server.dll:0x96c820 (564 B)
void CToolGameSimulationAPI::FireBullets(int nShots, const Vector& vecSrc, const Vector& vecDir, const Vector& vecSpread, float flDistance, const char* pszAmmoType) {
    int nAmmoType = GetAmmoDef()->Index(pszAmmoType);
    if (nAmmoType == -1)
        nAmmoType = GetAmmoDef()->Index("Pistol");

    FireBulletsInfo_t info(nShots, vecSrc, vecDir, vecSpread, flDistance, nAmmoType);
    info.m_nFlags = 0x80;

    CBasePlayer* pPlayer = UTIL_GetListenServerHost();
    if (pPlayer)
        pPlayer->FireBullets(info);
}
