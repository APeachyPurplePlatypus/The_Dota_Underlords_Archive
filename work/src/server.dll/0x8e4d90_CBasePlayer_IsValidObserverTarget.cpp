// src: RTTI .?AVCBasePlayer@@ slot 468; Source SDK game/server/player.cpp CBasePlayer::IsValidObserverTarget.
#include "source2/server_entity_index_lookup.h"

extern ConVar mp_forcecamera; // src: server.dll:0x1285510

enum { LIFE_DYING = 1, LIFE_DEAD = 2, LIFE_RESPAWNABLE = 3 }; // public Source SDK const.h
enum { EF_NODRAW = 0x020 };                                   // public Source SDK const.h
enum { TEAM_SPECTATOR = 1 };                                  // public Source SDK shareddefs.h
enum { OBS_ALLOW_ALL = 0, OBS_ALLOW_TEAM, OBS_ALLOW_NONE };   // public Source SDK shareddefs.h
const float DEATH_ANIMATION_TIME = 6.0f;                      // server.dll:0xfb635c

// server.dll:0x8e4d90 (295 B)
bool CBasePlayer::IsValidObserverTarget(CBaseEntity* pTarget) {
    if (!pTarget)
        return false;

    if (!pTarget->IsPlayer())
        return false;

    CBasePlayer* pPlayer = ToBasePlayer(pTarget);

    if (pPlayer == this)
        return false; // We can't observe ourselves.

    if (pPlayer->IsEffectActive(EF_NODRAW))
        return false; // don't watch invisible players

    if (pPlayer->m_lifeState == LIFE_RESPAWNABLE)
        return false; // target is dead, waiting for respawn

    if (pPlayer->m_lifeState == LIFE_DEAD || pPlayer->m_lifeState == LIFE_DYING) {
        if ((pPlayer->m_flDeathTime + DEATH_ANIMATION_TIME) < (!gpGlobals ? 0.0f : gpGlobals->GetCurTime()))
            return false; // allow watching until 3 seconds after death to see death animation
    }

    // check forcecamera settings for active players
    if (m_iTeamNum != TEAM_SPECTATOR) {
        switch (mp_forcecamera.GetInt()) {
        case OBS_ALLOW_ALL:
            break;
        case OBS_ALLOW_TEAM:
            if (m_iTeamNum != pTarget->m_iTeamNum)
                return false;
            break;
        case OBS_ALLOW_NONE:
            return false;
        }
    }

    if (!CanObserveTarget(pPlayer))
        return false;

    return true; // passed all tests
}
