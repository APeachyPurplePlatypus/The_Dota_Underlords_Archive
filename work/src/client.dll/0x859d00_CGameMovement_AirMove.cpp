// src: RTTI .?AVCDCGGameMovement@@ (client.dll vtable 0xe57da8): slot 26 AirMove (0x859d00, 404 B),
//      slot 75 FixPlayerCrouchStuck (0x85f4a0, 399 B chain). Bodies are the Source SDK
//      game/shared/gamemovement.cpp CGameMovement methods; sv_airaccelerate: str "sv_airaccelerate".
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.
#include "include/w182_gamemovement.h"

void CGameMovement::AirMove(void)
{
    Vector wishvel;
    float fmove, smove;
    Vector wishdir;
    float wishspeed;
    Vector forward, right, up;

    AngleVectors(mv->m_vecViewAngles, &forward, &right, &up); // Determine movement angles

    // Copy movement amounts
    fmove = mv->m_flForwardMove;
    smove = mv->m_flSideMove;

    // Zero out z components of movement vectors
    forward.z = 0;
    right.z = 0;
    VectorNormalize(forward); // Normalize remainder of vectors
    VectorNormalize(right);

    // Determine x and y parts of velocity
    wishvel.x = forward.x * fmove + right.x * smove;
    wishvel.y = forward.y * fmove + right.y * smove;
    wishvel.z = 0; // Zero out z part of velocity

    VectorCopy(wishvel, wishdir); // Determine maginitude of speed of move
    wishspeed = VectorNormalize(wishdir);

    // clamp to server defined max speed
    if (wishspeed != 0 && (wishspeed > mv->m_flMaxSpeed)) {
        VectorScale(wishvel, mv->m_flMaxSpeed / wishspeed, wishvel);
        wishspeed = mv->m_flMaxSpeed;
    }

    AirAccelerate(wishdir, wishspeed, sv_airaccelerate.GetFloat());

    // Add in any base velocity to the current velocity.
    VectorAdd(mv->m_vecVelocity, player->m_vecBaseVelocity, mv->m_vecVelocity);

    TryPlayerMove();

    // Now pull the base velocity back out.
    VectorSubtract(mv->m_vecVelocity, player->m_vecBaseVelocity, mv->m_vecVelocity);
}

void CGameMovement::FixPlayerCrouchStuck(bool upward)
{
    CBaseHandle hitent;
    int i;
    Vector test;
    trace_t dummy;

    int direction = upward ? 1 : 0;

    hitent = TestPlayerPosition(mv->GetAbsOrigin(), COLLISION_GROUP_PLAYER_MOVEMENT, dummy);
    if (!hitent.IsValid())
        return;

    VectorCopy(mv->GetAbsOrigin(), test);
    for (i = 0; i < 36; i++) {
        Vector org = mv->GetAbsOrigin();
        org.z += direction;
        mv->SetAbsOrigin(org);
        hitent = TestPlayerPosition(mv->GetAbsOrigin(), COLLISION_GROUP_PLAYER_MOVEMENT, dummy);
        if (!hitent.IsValid())
            return;
    }

    mv->SetAbsOrigin(test); // Failed
}
