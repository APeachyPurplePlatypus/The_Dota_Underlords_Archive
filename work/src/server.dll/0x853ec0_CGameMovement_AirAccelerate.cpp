// src: RTTI .?AVCDCGGameMovement@@ slot 25 = CGameMovement::AirAccelerate (client.dll:0x859bf0, server.dll:0x853ec0;
//      263 B each). Body: public Source SDK game/shared/gamemovement.cpp CGameMovement::AirAccelerate; the air speed
//      cap is the SDK's 30 units.
// Server build of work/src/client.dll/0x859bf0_CGameMovement_AirAccelerate.cpp (same text, server entity classes).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "../../include/source2/server_gamemovement.h"

void CGameMovement::AirAccelerate(Vector& wishdir, float wishspeed, float accel)
{
    int i;
    float addspeed, accelspeed, currentspeed;
    float wishspd;

    wishspd = wishspeed;

    if (player->m_pl.deadflag)
        return;

    if (player->m_flWaterJumpTime)
        return;

    // Cap speed
    if (wishspd > 30)
        wishspd = 30;

    // Determine veer amount
    currentspeed = mv->m_vecVelocity.Dot(wishdir);

    // See how much to add
    addspeed = wishspd - currentspeed;

    // If not adding any, done.
    if (addspeed <= 0)
        return;

    // Determine acceleration speed after acceleration
    accelspeed = accel * wishspeed * gpGlobals->m_flFrameTime * player->m_surfaceFriction;

    // Cap it
    if (accelspeed > addspeed)
        accelspeed = addspeed;

    // Adjust pmove vel.
    for (i = 0; i < 3; i++) {
        mv->m_vecVelocity[i] += accelspeed * wishdir[i];
        mv->m_outWishVel[i] += accelspeed * wishdir[i];
    }
}
