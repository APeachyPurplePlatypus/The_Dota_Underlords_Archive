// src: RTTI .?AVCDCGGameMovement@@ slot 21 = CGameMovement::WaterMove (client.dll:0x859000, 1539 B, 5 chunks).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp; /GL TU-internal gpGlobals (client.dll:0x105fa28).
// Canonical recipe: game area (14.29.30148 --profile valve -- /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/src/client.dll).

#include "source2/client_gamemovement.h"
#include "../client.dll/include/w193_entity_lookup.h"

CGlobalVarsClient* gpGlobals = nullptr; // src: client.dll:0x105fa28 (TU-internal under /GL)

// src: public Source SDK tier0/basetypes.h Clamp<T>
template <typename T>
static inline T Clamp(T const& val, T const& minVal, T const& maxVal)
{
    if (val > maxVal)
        return maxVal;
    else if (val < minVal)
        return minVal;
    else
        return val;
}

void CGameMovement::WaterMove(void)
{
    int i;
    Vector wishvel;
    float wishspeed;
    Vector wishdir;
    Vector start, dest;
    Vector temp;
    trace_t pm;
    float speed, newspeed, addspeed, accelspeed;
    Vector forward, right, up;

    AngleVectors(mv->m_vecViewAngles, &forward, &right, &up); // Determine movement angles

    // user intentions
    for (i = 0; i < 3; i++) {
        wishvel[i] = forward[i] * mv->m_flForwardMove + right[i] * mv->m_flSideMove;
    }

    // if we have the jump key down, move us up as well
    if ((mv->m_nButtons & IN_JUMP) && Unk_22()) {
        wishvel[2] += mv->m_flClientMaxSpeed;
    }
    // Sinking after no other movement occurs
    else if ((!mv->m_flForwardMove && !mv->m_flSideMove && !mv->m_flUpMove) || !Unk_22()) {
        wishvel[2] = -60; // drift towards bottom
    } else // Go straight up by upmove amount.
    {
        if (Unk_22()) {
            // exaggerate upward movement along forward as well
            float upwardMovt = mv->m_flForwardMove * forward.z * 2;
            upwardMovt = Clamp(upwardMovt, 0.f, mv->m_flClientMaxSpeed);
            wishvel[2] += mv->m_flUpMove + upwardMovt;
        }
    }

    // Copy it over and determine speed
    VectorCopy(wishvel, wishdir);
    wishspeed = VectorNormalize(wishdir);

    // Cap speed.
    if (wishspeed > mv->m_flMaxSpeed) {
        VectorScale(wishvel, mv->m_flMaxSpeed / wishspeed, wishvel);
        wishspeed = mv->m_flMaxSpeed;
    }

    // Slow us down a bit.
    wishspeed *= 0.8;

    // Water friction
    VectorCopy(mv->m_vecVelocity, temp);
    speed = VectorNormalize(temp);
    if (speed) {
        newspeed = speed - gpGlobals->m_flFrameTime * speed * sv_friction.GetFloat() * player->m_surfaceFriction;
        if (newspeed < 0.1f) {
            newspeed = 0;
        }
        VectorScale(mv->m_vecVelocity, newspeed / speed, mv->m_vecVelocity);
    } else {
        newspeed = 0;
    }

    // water acceleration
    if (wishspeed >= 0.1f) {
        addspeed = wishspeed - newspeed;
        if (addspeed > 0) {
            VectorNormalize(wishvel);
            accelspeed = sv_accelerate.GetFloat() * wishspeed * gpGlobals->m_flFrameTime * player->m_surfaceFriction;
            if (accelspeed > addspeed) {
                accelspeed = addspeed;
            }

            for (i = 0; i < 3; i++) {
                float deltaSpeed = accelspeed * wishvel[i];
                mv->m_vecVelocity[i] += deltaSpeed;
                mv->m_outWishVel[i] += deltaSpeed;
            }
        }
    }

    VectorAdd(mv->m_vecVelocity, player->GetBaseVelocity(), mv->m_vecVelocity);

    // Now move
    // assume it is a stair or a slope, so press down from stepheight above
    VectorMA(mv->GetAbsOrigin(), gpGlobals->m_flFrameTime, mv->m_vecVelocity, dest);

    TracePlayerBBox(mv->GetAbsOrigin(), dest, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, pm);
    if (pm.m_flFraction == 1.0f) {
        VectorCopy(dest, start);
        if (player->m_Local.m_bAllowAutoMovement) {
            start[2] += player->m_Local.m_flStepSize + 1;
        }

        TracePlayerBBox(start, dest, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, pm);
        if (!pm.m_bStartInSolid) {
            float stepDist = pm.m_vEndPos.z - mv->GetAbsOrigin().z;
            mv->m_outStepHeight += stepDist;
            // walked up the step, so just keep result and exit
            mv->SetAbsOrigin(pm.m_vEndPos);
            VectorSubtract(mv->m_vecVelocity, player->GetBaseVelocity(), mv->m_vecVelocity);
            return;
        }

        // Try moving straight along out normal path.
        TryPlayerMove(NULL, NULL);
    } else {
        if (!GameEntityFromHandle(player->m_hGroundEntity)) {
            TryPlayerMove(NULL, NULL);
            VectorSubtract(mv->m_vecVelocity, player->GetBaseVelocity(), mv->m_vecVelocity);
            return;
        }

        StepMove(dest, pm);
    }

    VectorSubtract(mv->m_vecVelocity, player->GetBaseVelocity(), mv->m_vecVelocity);
}
