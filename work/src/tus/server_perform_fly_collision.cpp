// src: RTTI .?AVCDCGGameMovement@@ (base class CGameMovement), public Source SDK 2013 game/shared/gamemovement.cpp; twin of
//      client.dll:0x861280.
// Build scope: /GL LTCG. gpGlobals (server.dll:0x125e630) is a module-internal global whose address is not taken, so its pointer is
// read before the velocity store (same as server_color_correction_inputs.cpp and the client twin).
#include "source2/server_gamemovement.h"
#include "source2/client_move_helper.h"
#include "include/server_gpglobals.h"

extern ConVar sv_gravity; // src: server.dll:0x1285e90 (its m_pParent is read at 0x1285ec8)

// Public Source SDK 2013 gamemovement.cpp. An inline SDK member, not a group member: the
// shipped caller expands it.
inline void CGameMovement::PushEntity(Vector& push, trace_t* pTrace)
{
    Vector end;
    VectorAdd(mv->GetAbsOrigin(), push, end);
    TracePlayerBBox(mv->GetAbsOrigin(), end, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, *pTrace);
    mv->SetAbsOrigin(pTrace->m_vEndPos);

    // So we can run impact function afterwards.
    if (pTrace->m_flFraction < 1.0f && !pTrace->m_bStartInSolid) {
        MoveHelper()->AddToTouched(pTrace, &mv->m_vecVelocity);
    }
}

enum MoveCollide_t { // public SDK const.h
    MOVECOLLIDE_DEFAULT = 0,
    MOVECOLLIDE_FLY_BOUNCE,
    MOVECOLLIDE_FLY_CUSTOM,
};

// server.dll:0x85bcf0 (573 B)
void CGameMovement::PerformFlyCollisionResolution(trace_t& pm, Vector& move)
{
    Vector base;
    float vel;
    float backoff;

    switch (player->m_MoveCollide) {
    case MOVECOLLIDE_FLY_CUSTOM:
        break;

    case MOVECOLLIDE_FLY_BOUNCE:
    case MOVECOLLIDE_DEFAULT:
        if (player->m_MoveCollide == MOVECOLLIDE_FLY_BOUNCE)
            backoff = 2.0f - player->m_surfaceFriction;
        else
            backoff = 1;

        ClipVelocity(mv->m_vecVelocity, pm.m_vHitNormal, mv->m_vecVelocity, backoff);
        break;

    default:
        // Invalid collide type!
        break;
    }

    // stop if on ground
    if (pm.m_vHitNormal[2] > GetStandableNormalZ()) {
        base.Init();
        if (mv->m_vecVelocity[2] < sv_gravity.GetFloat() * gpGlobals->m_flFrameTime) {
            // we're rolling on the ground, add static friction.
            SetGroundEntity(&pm);
            mv->m_vecVelocity[2] = 0;
        }

        vel = DotProduct(mv->m_vecVelocity, mv->m_vecVelocity);

        if (vel < (30 * 30) || (player->m_MoveCollide != MOVECOLLIDE_FLY_BOUNCE)) {
            SetGroundEntity(&pm);
            mv->m_vecVelocity.Init();
        } else {
            VectorScale(mv->m_vecVelocity, (1.0f - pm.m_flFraction) * gpGlobals->m_flFrameTime * 0.9, move);
            PushEntity(move, &pm);
        }
        VectorSubtract(mv->m_vecVelocity, base, mv->m_vecVelocity);
    }
}
