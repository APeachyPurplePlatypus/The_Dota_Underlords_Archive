// src: RTTI .?AVCDCGGameMovement@@ (server.dll vtable 0xe0a2b0): slot 26 AirMove (0x853fd0, 404 B).
// Same Source SDK game/shared/gamemovement.cpp body as client.dll 0x859d00
// (work/src/client.dll/0x859d00_CGameMovement_AirMove.cpp), built against the server entity layout
// (CBasePlayer::m_vecBaseVelocity +0x300). The shared server ConVar declaration has no GetFloat(),
// so its inline body (m_pParent->m_fValue) is spelled out; sv_airaccelerate: str "sv_airaccelerate".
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

    AirAccelerate(wishdir, wishspeed, sv_airaccelerate.m_pParent->m_fValue);

    // Add in any base velocity to the current velocity.
    VectorAdd(mv->m_vecVelocity, player->m_vecBaseVelocity, mv->m_vecVelocity);

    TryPlayerMove();

    // Now pull the base velocity back out.
    VectorSubtract(mv->m_vecVelocity, player->m_vecBaseVelocity, mv->m_vecVelocity);
}
