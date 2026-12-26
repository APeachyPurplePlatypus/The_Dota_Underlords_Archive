// src: public Source SDK game/shared/gamemovement.cpp CGameMovement::Accelerate;
//      str "host_timescale" (server.dll); RTTI .?AVCGameMovement@@ (vtable slot 28);
//      server.dll:0x854190 (413 B, 3-chunk CHAININFO; twin of client.dll:0x859ec0).
// Canonical recipe: game (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "source2/server_gamemovement.h"

static inline float GetAccelerateTimeScale(bool bIgnoreTimescale)
{
    if (bIgnoreTimescale)
        return 1.0f;

    static ConVarRef host_timescale("host_timescale");
    float flScale = 1.0f;
    float flHostTimeScale = host_timescale.GetFloat();
    if (flHostTimeScale > 0.0f)
        flScale = 1.0f / flHostTimeScale;
    return flScale;
}

// server.dll:0x854190 (413 B, 3 chunks)
void CGameMovement::Accelerate(Vector& wishdir, float wishspeed, float accel, bool bIgnoreTimescale)
{
    int i;
    float addspeed, accelspeed, currentspeed;

    if (!CanAccelerate())
        return;

    currentspeed = mv->m_vecVelocity.Dot(wishdir);

    addspeed = wishspeed - currentspeed;

    if (addspeed <= 0)
        return;

    float flTimeScale = GetAccelerateTimeScale(bIgnoreTimescale);

    accelspeed = accel * gpGlobals->m_flFrameTime * wishspeed * player->m_surfaceFriction * flTimeScale;

    if (accelspeed > addspeed)
        accelspeed = addspeed;

    for (i = 0; i < 3; i++)
    {
        mv->m_vecVelocity[i] += accelspeed * wishdir[i];
    }
}
