// src: RTTI .?AVCDCGGameMovement@@ slot 62 = CGameMovement::PlayerRoughLandingEffects (client.dll:0x85f3c0, 220 B).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp.
#include "../../include/source2/client_gamemovement.h"
#include "../../include/source2/surface_game_props.h"

enum { PITCH = 0, YAW, ROLL }; // public SDK mathlib.h

void CGameMovement::PlayerRoughLandingEffects(float fvol)
{
    if (fvol > 0.0) {
        //
        // Play landing sound right away.
        player->m_flStepSoundTime = 400;

        // Play step sound for current texture.
        player->PlayStepSound(mv->GetAbsOrigin(), player->m_pSurfaceData, MAX(fvol, 0.1f), true);

        //
        // Knock the screen around a little bit, temporary effect.
        //
        QAngle angPunch = player->m_Local.m_vecPunchAngle.Get();
        angPunch[ROLL] = -player->m_Local.m_flFallVelocity * 0.013;

        if (angPunch[PITCH] > 8) {
            angPunch[PITCH] = 8;
        }
        player->m_Local.m_vecPunchAngle.GetForModify() = angPunch;
    }
}
