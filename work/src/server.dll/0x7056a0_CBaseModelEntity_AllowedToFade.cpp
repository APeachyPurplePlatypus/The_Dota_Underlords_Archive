// src: vtable slot 213 of CBaseModelEntity; public Source SDK subs.cpp CBaseEntity::SUB_AllowedToFade
#include "source2/server_game_clients.h"
#include "source2/collision_property_inlines.h"

enum { FVPHYSICS_PLAYER_HELD = 0x4 };                  // public Source SDK
enum { EFL_IS_BEING_LIFTED_BY_BARNACLE = 0x100000 };   // public Source SDK

// src: public Source SDK util.cpp UTIL_PlayerByIndex
inline CBasePlayer* UTIL_PlayerByIndex(int nPlayer) {
    CBasePlayer* pPlayer = nullptr;
    if (nPlayer > 0 && nPlayer <= gpGlobals->m_nMaxClients) {
        CBaseEntity* pEntity = FindWorldEntityByIndex(g_pWorldEntitySystem, nPlayer);
        if (pEntity && pEntity->IsPlayer())
            pPlayer = static_cast<CBasePlayer*>(pEntity);
    }
    return pPlayer;
}

// src: public Source SDK util.cpp UTIL_GetLocalPlayer, ai_basenpc.h AI_IsSinglePlayer
inline CBasePlayer* UTIL_GetLocalPlayer() {
    if (gpGlobals->m_nMaxClients > 1)
        return nullptr;
    return UTIL_PlayerByIndex(1);
}
inline bool AI_IsSinglePlayer() { return gpGlobals && gpGlobals->m_nMaxClients == 1; }

// server.dll:0x7056a0 (334 B)
bool CBaseModelEntity::SUB_AllowedToFade() {
    if (VPhysicsGetObject(this)) {
        if (VPhysicsGetObject(this)->GetGameFlags() & FVPHYSICS_PLAYER_HELD || m_iEFlags & EFL_IS_BEING_LIFTED_BY_BARNACLE)
            return false;
    }
    CBasePlayer* pPlayer = AI_IsSinglePlayer() ? UTIL_GetLocalPlayer() : nullptr;
    if (pPlayer && !m_bAllowFadeInView && pPlayer->FInViewCone(this))
        return false;
    return true;
}
