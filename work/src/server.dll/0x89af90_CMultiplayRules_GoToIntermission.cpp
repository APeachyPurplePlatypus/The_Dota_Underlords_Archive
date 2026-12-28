// src: RTTI CMultiplayRules vtable slot 165; public Source SDK game/shared/multiplay_gamerules.cpp CMultiplayRules::GoToIntermission
#include "source2/server_entity_index_lookup.h"

const int MAX_PLAYERS = 33;          // src: loop bound server.dll:0x89b098; public Source SDK const.h name
#define PANEL_SCOREBOARD "scores"    // src: public Source SDK viewport_panel_names.h

extern bool g_fGameOver;             // src: server.dll:0x125e64d (public Source SDK name)
extern ConVar mp_chattime;           // src: server.dll:0x1287360 guess: name from the public Source SDK body

inline CBasePlayer* PlayerByIndexChecked(CEntityIndex nPlayer) {
    if (nPlayer.Get() <= 0 || !gpGlobals || nPlayer.Get() > gpGlobals->m_nMaxClients)
        return nullptr;
    CBaseEntity* pEntity = EntityByIndex(&g_pWorldEntitySystem->m_EntityList, nPlayer);
    if (!pEntity || !pEntity->IsPlayer())
        return nullptr;
    return static_cast<CBasePlayer*>(pEntity);
}

// server.dll:0x89af90
void CMultiplayRules::GoToIntermission() {
    if (g_fGameOver)
        return;
    float flWaitTime = mp_chattime.GetInt();
    g_fGameOver = true;
    m_flIntermissionEndTime = (!gpGlobals ? 0.0f : gpGlobals->GetCurTime()) + flWaitTime;
    for (int i = 1; i <= MAX_PLAYERS; i++) {
        CBasePlayer* pPlayer = PlayerByIndexChecked(i);
        if (!pPlayer)
            continue;
        pPlayer->ShowViewPortPanel(PANEL_SCOREBOARD);
    }
}
