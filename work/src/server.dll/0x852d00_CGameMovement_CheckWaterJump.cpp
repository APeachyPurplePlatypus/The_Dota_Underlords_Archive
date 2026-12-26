// src: public Source SDK 2013 game/shared/gamemovement.cpp CGameMovement::CheckWaterJump;
//      server.dll:0x852d00 (1,201 B, 7 chunks), VectorNormalize (0xb8f280), CGameTrace::Init (0xb9ca20),
//      vec3_origin (0x12557a0), VPhysicsGetObject, AddFlag (OnEntityFlagsChanged 0x3e5600).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include "source2/server_gamemovement.h"
#include "source2/server_physics_object.h"
#include "source2/networkvar.h"
#include "source2/networkvar_plain_member.h"

#define FL_WATERJUMP (1u << 2)
#define COLLISION_GROUP_PLAYER_MOVEMENT 11
#define FVPHYSICS_PLAYER_HELD 0x0004

extern Vector vec3_origin; // src: server.dll:0x12557a0
extern void OnEntityFlagsChanged(CBaseEntity* pEntity, uint32_t nOldFlags, uint32_t nNewFlags); // src: server.dll:0x3e5600

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_fFlags)

static inline void AddWaterJumpFlag(CBaseEntity* pEntity, uint32_t nFlags)
{
    uint32_t nOldFlags = pEntity->m_fFlags;
    SetNetworkVar<CBaseEntity_NetworkVar_m_fFlags>(pEntity->m_fFlags, nOldFlags | nFlags);
    OnEntityFlagsChanged(pEntity, nOldFlags, pEntity->m_fFlags);
}

// server.dll:0x852d00 (1,201 B, 7 chunks)
void CGameMovement::CheckWaterJump(void)
{
    Vector flatforward;
    Vector forward = m_vecForward;
    Vector flatvelocity;
    float curspeed;

    if (player->m_flWaterJumpTime)
        return;

    if (mv->m_vecVelocity.z < -180)
        return;

    flatvelocity[0] = mv->m_vecVelocity[0];
    flatvelocity[1] = mv->m_vecVelocity[1];
    flatvelocity[2] = 0;

    curspeed = VectorNormalize(flatvelocity);

    flatforward[0] = forward[0];
    flatforward[1] = forward[1];
    flatforward.z = 0;
    VectorNormalize(flatforward);

    if (curspeed != 0.0f && (DotProduct(flatforward, flatvelocity) < 0.0f))
        return;

    Vector vecStart;
    vecStart = mv->GetAbsOrigin() + (GetPlayerMins() + GetPlayerMaxs()) * 0.5f;

    Vector vecEnd;
    VectorMA(vecStart, 24.0f, flatforward, vecEnd);

    trace_t tr;
    TracePlayerBBox(vecStart, vecEnd, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, tr);
    if (tr.m_flFraction < 1.0f)
    {
        IPhysicsObjectBody* pPhysObj = VPhysicsGetObject(static_cast<CBaseEntity*>(tr.m_pEnt));
        if (pPhysObj)
        {
            if (pPhysObj->GetGameFlags() & FVPHYSICS_PLAYER_HELD)
                return;
        }

        vecStart.z = mv->GetAbsOrigin().z + player->GetViewOffset().z + 8.0f;
        VectorMA(vecStart, 24.0f, flatforward, vecEnd);
        VectorMA(vec3_origin, -50.0f, tr.m_vHitNormal, player->m_vecWaterJumpVel);

        TracePlayerBBox(vecStart, vecEnd, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, tr);
        if (tr.m_flFraction == 1.0f)
        {
            VectorCopy(vecEnd, vecStart);
            vecEnd.z -= 1024.0f;
            TracePlayerBBox(vecStart, vecEnd, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, tr);
            if ((tr.m_flFraction < 1.0f) && (tr.m_vHitNormal.z >= GetStandableNormalZ()))
            {
                mv->m_vecVelocity[2] = 256.0f;
                mv->m_nOldButtons |= IN_JUMP;
                AddWaterJumpFlag(player, FL_WATERJUMP);
                player->m_flWaterJumpTime = 2000.0f;
            }
        }
    }
}
