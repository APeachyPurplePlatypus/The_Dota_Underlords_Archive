// src: RTTI .?AVC_GameInstructor@@; public SDK (Alien Swarm) c_gameinstructor.cpp
#define CLIENT_DLL
#include "include/w193_entity_lookup.h"
#include "source2/client_game_instructor.h"
#include "source2/entity_handle_set.h"

extern C_BasePlayer* g_pLocalPlayer; // src: client.dll:0x11622d8
extern ConVar developer;             // src: client.dll:0x1163300
enum { TEAM_SPECTATOR = 1 };                      // public SDK shareddefs.h
enum { OBS_MODE_IN_EYE = 4, OBS_MODE_CHASE = 5 }; // public SDK shareddefs.h

// client.dll:0x7fa470 (339 B)
C_BasePlayer* C_GameInstructor::GetLocalPlayer() {
    C_BasePlayer* pLocalPlayer = g_pLocalPlayer;
    if (!developer.GetBool())
        return pLocalPlayer;
    if (!pLocalPlayer || pLocalPlayer->m_iTeamNum != TEAM_SPECTATOR)
        return pLocalPlayer;

    C_BasePlayer* pSpectatedPlayer = nullptr;
    if (pLocalPlayer->GetObserverMode() == OBS_MODE_IN_EYE || pLocalPlayer->GetObserverMode() == OBS_MODE_CHASE)
        pSpectatedPlayer = ToBasePlayer(pLocalPlayer->GetObserverTarget());

    if (EntityFromHandle(m_hLastSpectatedPlayer) != pSpectatedPlayer) {
        m_bSpectatedPlayerChanged = true;
        SetHandleFromEntity(m_hLastSpectatedPlayer, pSpectatedPlayer);
    }
    return pSpectatedPlayer;
}
