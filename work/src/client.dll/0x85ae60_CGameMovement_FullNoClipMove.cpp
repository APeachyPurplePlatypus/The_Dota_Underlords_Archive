// src: CGameMovement::FullNoClipMove (client.dll:0x85ae60, 1031 B, 3 chunks);
//      server.dll twin: 0x855170 (1031 B, 3 chunks); str "host_timescale".
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp; /GL TU-internal gpGlobals
//      lets MSVC PRE hoist `mov rcx, [gpGlobals]` into both branches of `if (maxacceleration > 0)`.
// Canonical recipe: game area /GL (14.29.30148 --profile valve -- /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "../../include/source2/client_gamemovement.h"

extern ConVar sv_noclipspeed_min; // src: str "sv_noclipspeed_min", client.dll object 0x1173880
extern ConVar sv_noclipfriction;  // src: str "sv_noclipfriction", client.dll object 0x1173910

enum {
    IN_SPEED = (1 << 16),
};

CGlobalVarsClient* gpGlobals = nullptr;

void CGameMovement::FullNoClipMove(float factor, float maxacceleration)
{
    Vector wishvel;
    Vector forward, right, up;
    Vector wishdir;
    float fmove, smove, umove;

    float maxspeed = sv_maxspeed.GetFloat() * factor;

    AngleVectors(mv->m_vecViewAngles, &forward, &right, &up);

    if (mv->m_nButtons & IN_SPEED)
    {
        factor /= 2.0f;
    }

    bool bMoving = (mv->m_flForwardMove != 0.0f || mv->m_flSideMove != 0.0f || mv->m_flUpMove != 0.0f);

    fmove = mv->m_flForwardMove * factor;
    smove = mv->m_flSideMove * factor;
    umove = mv->m_flUpMove * factor;

    VectorNormalize(forward);
    VectorNormalize(right);
    VectorNormalize(up);

    VectorScale(right, smove, wishvel);
    VectorMA(wishvel, fmove, forward, wishvel);
    VectorMA(wishvel, umove, up, wishvel);

    VectorCopy(wishvel, wishdir);
    float wishspeed = VectorNormalize(wishdir);

    if (wishspeed > maxspeed)
    {
        VectorScale(wishvel, maxspeed / wishspeed, wishvel);
        wishspeed = maxspeed;
    }

    if (maxacceleration > 0.0f)
    {
        Accelerate(wishdir, wishspeed, maxacceleration);

        float spd = mv->m_vecVelocity.Length();
        if (spd < sv_noclipspeed_min.GetFloat())
        {
            mv->m_vecVelocity.Init();
            return;
        }

        float control = (spd < maxspeed / 4.0) ? (maxspeed / 4.0) : spd;
        float friction = sv_noclipfriction.GetFloat();

        static ConVarRef host_timescale("host_timescale");
        float flScale = 1.0f;
        if (host_timescale.GetFloat() > 0.0f)
        {
            flScale = 1.0f / host_timescale.GetFloat();
        }

        float newspeed = spd;
        if (!bMoving)
        {
            float drop = (flScale * gpGlobals->m_flFrameTime) * (friction * control);
            newspeed = spd - drop;
            if (newspeed < 0.0f)
                newspeed = 0.0f;
        }
        newspeed /= spd;
        VectorScale(mv->m_vecVelocity, newspeed, mv->m_vecVelocity);
    }
    else
    {
        VectorCopy(wishvel, mv->m_vecVelocity);
    }

    Vector out;
    VectorMA(mv->GetAbsOrigin(), gpGlobals->m_flFrameTime, mv->m_vecVelocity, out);
    mv->SetAbsOrigin(out);

    if (maxacceleration < 0.0f)
    {
        mv->m_vecVelocity.Init();
    }
}
