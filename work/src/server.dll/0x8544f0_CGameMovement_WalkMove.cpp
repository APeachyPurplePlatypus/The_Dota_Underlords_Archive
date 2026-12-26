// src: RTTI .?AVCDCGGameMovement@@ slot 29 = CGameMovement::WalkMove (server.dll:0x8544f0, 1210 B; client.dll:0x85a220, 1210 B).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp (sv_accelerate held in a local before Accelerate, as in SDK).
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include <math.h>
#include "include/gamemovement_netvars.h"
#include "source2/entity_handle_parts.h"

extern ConVar sv_accelerate; // src: str "sv_accelerate" (server.dll:0x1286440)

void CGameMovement::WalkMove(void)
{
    int i;

    Vector wishvel;
    float spd;
    float fmove, smove;
    Vector wishdir;
    float wishspeed;

    Vector dest;
    trace_t pm;
    Vector forward, right, up;

    AngleVectors(mv->m_vecViewAngles, &forward, &right, &up); // Determine movement angles

    CBaseEntity* pGround = GameEntityFromHandle(player->m_hGroundEntity);
    CBaseHandle oldground;
    SetHandlePartsFromEntity(oldground, pGround);

    // Copy movement amounts
    fmove = mv->m_flForwardMove;
    smove = mv->m_flSideMove;

    // Zero out z components of movement vectors
    if (forward[2] != 0) {
        forward[2] = 0;
        VectorNormalize(forward);
    }

    if (right[2] != 0) {
        right[2] = 0;
        VectorNormalize(right);
    }

    for (i = 0; i < 2; i++) // Determine x and y parts of velocity
        wishvel[i] = forward[i] * fmove + right[i] * smove;

    wishvel[2] = 0; // Zero out z part of velocity

    VectorCopy(wishvel, wishdir); // Determine magnitude of speed of move
    wishspeed = VectorNormalize(wishdir);

    // Clamp to server defined max speed
    if ((wishspeed != 0.0f) && (wishspeed > mv->m_flMaxSpeed)) {
        VectorScale(wishvel, mv->m_flMaxSpeed / wishspeed, wishvel);
        wishspeed = mv->m_flMaxSpeed;
    }

    // Set pmove velocity
    mv->m_vecVelocity[2] = 0;
    float accelerate = sv_accelerate.GetFloat();
    Accelerate(wishdir, wishspeed, accelerate, true);
    mv->m_vecVelocity[2] = 0;

    // Add in any base velocity to the current velocity.
    VectorAdd(mv->m_vecVelocity, player->m_vecBaseVelocity, mv->m_vecVelocity);

    spd = mv->m_vecVelocity.Length();

    if (spd < 1.0f) {
        mv->m_vecVelocity.Init();
        // Now pull the base velocity back out.
        VectorSubtract(mv->m_vecVelocity, player->m_vecBaseVelocity, mv->m_vecVelocity);
        return;
    }

    // first try just moving to the destination
    dest[0] = mv->GetAbsOrigin()[0] + mv->m_vecVelocity[0] * gpGlobals->m_flFrameTime;
    dest[1] = mv->GetAbsOrigin()[1] + mv->m_vecVelocity[1] * gpGlobals->m_flFrameTime;
    dest[2] = mv->GetAbsOrigin()[2];

    // first try moving directly to the next spot
    TracePlayerBBox(mv->GetAbsOrigin(), dest, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, pm);

    // If we made it all the way, then copy trace end as new player position.
    mv->m_outWishVel += wishdir * wishspeed;

    if (pm.m_flFraction == 1) {
        mv->SetAbsOrigin(pm.m_vEndPos);
        // Now pull the base velocity back out.
        VectorSubtract(mv->m_vecVelocity, player->m_vecBaseVelocity, mv->m_vecVelocity);
        StayOnGround();
        return;
    }

    // Don't walk up stairs if not on ground.
    if (EntityFromHandle(oldground) == NULL && player->m_nWaterLevel == 0) {
        // Now pull the base velocity back out.
        VectorSubtract(mv->m_vecVelocity, player->m_vecBaseVelocity, mv->m_vecVelocity);
        return;
    }

    // If we are jumping out of water, don't do anything more.
    if (player->m_flWaterJumpTime) {
        // Now pull the base velocity back out.
        VectorSubtract(mv->m_vecVelocity, player->m_vecBaseVelocity, mv->m_vecVelocity);
        return;
    }

    StepMove(dest, pm);

    // Now pull the base velocity back out.
    VectorSubtract(mv->m_vecVelocity, player->m_vecBaseVelocity, mv->m_vecVelocity);

    StayOnGround();
}
