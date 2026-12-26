// src: public Source SDK game/shared/multiplay_gamerules.cpp CMultiplayRules::Think; RTTI .?AVCMultiplayRules@@ slot 50.
#include "source2/server_entity_index_lookup.h"
#include "source2/server_voice_gamemgr.h"

extern ConVar skill;          // src: server.dll:0x1283280 (registered as "skill")
extern ConVar mp_timelimit;   // src: server.dll:0x12873f0 (registered as "mp_timelimit")
extern ConVar mp_fraglimit;   // src: server.dll:0x1282690 (registered as "mp_fraglimit")
extern bool g_fGameOver;      // src: server.dll:0x125e64d

inline float CurTime() {
    CGlobalVarsBase* pGlobals = gpGlobals;
    if (!pGlobals)
        return 0.0f;
    return pGlobals->GetCurTime();
}

// server.dll:0x899b20 (457 B)
void CMultiplayRules::Think() {
    GetVoiceGameMgr()->Update(gpGlobals->m_flFrameTime);

    SetSkillLevel(skill.GetInt());

    ///// Check game rules /////
    if (g_fGameOver) // someone else quit the game already
    {
        ChangeLevel(); // intermission is over
        return;
    }

    float flTimeLimit = mp_timelimit.GetFloat() * 60;
    float flFragLimit = mp_fraglimit.GetFloat();

    if (flTimeLimit != 0 && CurTime() >= flTimeLimit) {
        GoToIntermission();
        return;
    }

    if (flFragLimit) {
        // check if any player is over the frag limit
        for (int i = 1; i <= gpGlobals->m_nMaxClients; i++) {
            CBasePlayer* pPlayer = UTIL_PlayerByIndex(i);

            if (pPlayer && pPlayer->FragCount() >= flFragLimit) {
                GoToIntermission();
                return;
            }
        }
    }
}
