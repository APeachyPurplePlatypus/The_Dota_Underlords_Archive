// src: public Source SDK game/shared/baseplayer_shared.cpp CBasePlayer::UpdateStepSound.
#include "source2/interfaces/ivphysics2.h"
#include "source2/server_entities.h"
#include "source2/mathlib/vector_inlines.h"

extern ConVar sv_footsteps; // src: server.dll:0x1286680 (registered at 0x76b00)

enum { FL_ONGROUND = 1 << 0, FL_DUCKING = 1 << 1, FL_FROZEN = 1 << 5, FL_ATCONTROLS = 1 << 6 };
enum { MOVETYPE_NOCLIP = 8, MOVETYPE_LADDER = 9, MOVETYPE_OBSERVER = 10 };
enum { WL_Feet = 1, WL_Waist = 2 };
enum { STEPSOUNDTIME_NORMAL = 0, STEPSOUNDTIME_ON_LADDER = 1, STEPSOUNDTIME_WATER_KNEE = 2, STEPSOUNDTIME_WATER_FOOT = 3 };
enum : uint32_t { SURFACE_WADE = 0x5f0a183a, SURFACE_WATER = 0x6575c41c }; // the string tokens of "wade" and "water"

// server.dll:0x7eb5e0 (796 B)
void CBasePlayer::UpdateStepSound(surfacedata_t* psurface, const Vector& vecOrigin, const Vector& vecVelocity) {
    float fvol;
    float velrun;
    float velwalk;

    if (m_flStepSoundTime > 0) {
        m_flStepSoundTime -= 1000.0f * gpGlobals->m_flFrameTime;
        if (m_flStepSoundTime < 0)
            m_flStepSoundTime = 0;
    }

    if (m_flStepSoundTime > 0)
        return;

    if (m_fFlags & (FL_FROZEN | FL_ATCONTROLS))
        return;

    if (m_MoveType == MOVETYPE_NOCLIP || m_MoveType == MOVETYPE_OBSERVER)
        return;

    if (!sv_footsteps.GetFloat())
        return;

    float speed = vecVelocity.Length();
    float groundspeed = vecVelocity.Length2D();

    // determine if we are on a ladder
    bool fLadder = m_MoveType == MOVETYPE_LADDER;

    GetStepSoundVelocities(&velwalk, &velrun);

    bool onground = (m_fFlags & FL_ONGROUND) != 0;
    bool movingalongground = groundspeed > 0.0001f;
    bool moving_fast_enough = speed >= velwalk;

    // To hear step sounds you must be either on a ladder or moving along the ground AND
    // You must be moving fast enough
    if (!moving_fast_enough || !(fLadder || (onground && movingalongground)))
        return;

    bool bWalking = speed < velrun;

    Vector knee;
    Vector feet;
    VectorCopy(vecOrigin, knee);
    VectorCopy(vecOrigin, feet);

    float height = GetPlayerMaxs().z - GetPlayerMins().z;
    knee.z = vecOrigin.z + 0.2f * height;

    // find out what we're stepping in or on...
    if (fLadder) {
        psurface = GetLadderSurface(vecOrigin);
        fvol = 0.5f;
        SetStepSoundTime(STEPSOUNDTIME_ON_LADDER, bWalking);
    } else if (m_nWaterLevel == WL_Waist) {
        static int iSkipStep = 0;

        if (iSkipStep == 0) {
            iSkipStep++;
            return;
        }

        if (iSkipStep++ == 3) {
            iSkipStep = 0;
        }
        psurface = g_pPhysics2->GetSurfaceProperties()->GetSurfaceData(SURFACE_WADE, 0);
        fvol = 0.65f;
        SetStepSoundTime(STEPSOUNDTIME_WATER_KNEE, bWalking);
    } else if (m_nWaterLevel == WL_Feet) {
        psurface = g_pPhysics2->GetSurfaceProperties()->GetSurfaceData(SURFACE_WATER, 0);
        fvol = bWalking ? 0.2f : 0.5f;
        SetStepSoundTime(STEPSOUNDTIME_WATER_FOOT, bWalking);
    } else {
        if (!psurface)
            return;

        SetStepSoundTime(STEPSOUNDTIME_NORMAL, bWalking);
        fvol = bWalking ? 0.2f : 0.5f;
    }

    // play the sound
    // 65% volume if ducking
    if (m_fFlags & FL_DUCKING) {
        fvol *= 0.65;
    }

    PlayStepSound(feet, psurface, fvol, false);
}
