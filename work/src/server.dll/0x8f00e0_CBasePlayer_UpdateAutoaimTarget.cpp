// CBasePlayer slot 511: asks ten times a second whether the autoaim query has a target, for the players who dampen their joystick there.
// src: str "joy_autoaimdampen"; public Source SDK hl2_player.cpp, the autoaim block of CHL2_Player::UpdateWeaponPosture
#define GAME_DLL
#include <stdlib.h>
#include "source2/networkvar.h"
#include "source2/server_entities.h"
#include "source2/server_simtimer.h"
#include "source2/interfaces/ivengineserver2.h"

extern ConVar* g_pAutoaimMaxDistCvar; // src: server.dll:0x1289358 "autoaim_max_dist"

#define AUTOAIM_SCALE_DEFAULT 1.0f // public Source SDK autoaim constants

// server.dll:0x8f00e0 (453 B)
void CBasePlayer::UpdateAutoaimTarget() {
    if (ShouldAutoaim()) {
        CEntityIndex playerIndex = GetEntityIndex();
        if (atof(engine->GetClientConVarValue(playerIndex.Get(), "joy_autoaimdampen")) > 0) {
            if (!m_AutoaimTimer.Expired())
                return;
            m_AutoaimTimer.Set(.1);

            autoaim_params_t params;
            params.m_fScale = AUTOAIM_SCALE_DEFAULT;
            params.m_fMaxDist = g_pAutoaimMaxDistCvar->m_fValue;
            params.m_fMaxDeflection = -1.0f;
            params.m_bStopShooting = true;
            GetAutoaimVectorParams(params);
            m_Local.m_bAutoAimTarget = params.m_bAutoAimTarget;
            return;
        }
    }
    m_Local.m_bAutoAimTarget = false;
}
