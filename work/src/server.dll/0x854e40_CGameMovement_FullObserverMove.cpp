// src: CGameMovement::FullObserverMove (server.dll:0x854e40, 814 B, 5 chunks);
//      client.dll twin: 0x85ab30 (801 B, 5 chunks); str "FullObserverMove".
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp.
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "../../include/source2/server_gamemovement.h"

extern ConVar sv_specnoclip;     // src: str "sv_specnoclip"
extern ConVar sv_specspeed;      // src: str "sv_specspeed"
extern ConVar sv_specaccelerate; // src: str "sv_specaccelerate"
extern ConVar sv_maxvelocity;    // src: str "sv_maxvelocity"
extern ConVar sv_friction;       // src: str "sv_friction"

enum {
    OBS_MODE_IN_EYE = 4,
    OBS_MODE_CHASE = 5,
    OBS_MODE_ROAMING = 6,
    IN_SPEED = (1 << 16),
    EFL_DIRTY_ABSVELOCITY = (1 << 12),
};

void CGameMovement::FullObserverMove()
{
    int mode = player->GetObserverMode();

    if (mode == OBS_MODE_IN_EYE || mode == OBS_MODE_CHASE)
    {
        CBaseEntity* target = player->GetObserverTarget();
        if (target != NULL)
        {
            mv->SetAbsOrigin(target->m_pGameSceneNode->GetAbsOrigin());
            mv->m_vecViewAngles = target->m_pGameSceneNode->GetAbsAngles();
            if (target->IsEFlagSet(EFL_DIRTY_ABSVELOCITY))
                target->CalcAbsoluteVelocity();
            mv->m_vecVelocity = target->m_vecAbsVelocity;
            return;
        }
        mode = OBS_MODE_ROAMING;
    }

    if (mode != OBS_MODE_ROAMING)
    {
        return;
    }

    if (sv_specnoclip.GetInt())
    {
        FullNoClipMove(sv_specspeed.GetFloat(), sv_specaccelerate.GetFloat());
        return;
    }

    Vector wishvel;
    Vector forward, right, up;
    Vector wishdir;
    float wishspeed;

    AngleVectors(mv->m_vecViewAngles, &forward, &right, &up);

    float factor = sv_specspeed.GetFloat();
    if (mv->m_nButtons & IN_SPEED)
    {
        factor /= 2.0f;
    }

    float fmove = mv->m_flForwardMove * factor;
    float smove = mv->m_flSideMove * factor;

    VectorNormalize(forward);
    VectorNormalize(right);

    for (int i = 0; i < 3; i++)
        wishvel[i] = forward[i] * fmove + right[i] * smove;
    wishvel[2] += mv->m_flUpMove;

    VectorCopy(wishvel, wishdir);
    wishspeed = VectorNormalize(wishdir);

    float maxspeed = sv_maxvelocity.GetFloat();
    if (wishspeed > maxspeed)
    {
        VectorScale(wishvel, maxspeed / wishspeed, wishvel);
        wishspeed = maxspeed;
    }

    Accelerate(wishdir, wishspeed, sv_specaccelerate.GetFloat(), true);

    float spd = mv->m_vecVelocity.Length();
    if (spd < 1.0f)
    {
        mv->m_vecVelocity.Init();
        return;
    }

    float friction = sv_friction.GetFloat();
    float drop = spd * friction * gpGlobals->m_flFrameTime;
    float newspeed = spd - drop;
    if (newspeed < 0.0f)
        newspeed = 0.0f;
    newspeed /= spd;

    VectorScale(mv->m_vecVelocity, newspeed, mv->m_vecVelocity);

    CheckVelocity("FullObserverMove");
    TryPlayerMove(NULL, NULL);
}
