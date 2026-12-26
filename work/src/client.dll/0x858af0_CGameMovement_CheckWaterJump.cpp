// src: public Source SDK 2013 game/shared/gamemovement.cpp CGameMovement::CheckWaterJump;
//      client.dll:0x858af0 (1,114 B, 5 chunks), VectorNormalize (0xadd1d0), CGameTrace::Init (0xaef360),
//      vec3_origin (0x111d0b0), CModelState::m_pVPhysicsAggregate (+0xe0), IPhysicsObjectBody::GetGameFlags (+0x440).
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include "source2/client_gamemovement.h"
#include "source2/model_state_physics.h"
#include "source2/physics_object_body.h"

#define FL_WATERJUMP (1u << 2)
#define COLLISION_GROUP_PLAYER_MOVEMENT 11
#define FVPHYSICS_PLAYER_HELD 0x0004

extern Vector vec3_origin; // src: client.dll:0x111d0b0

static inline IPhysicsObjectBody* GetEntityVPhysicsObject(void* pEntVoid)
{
    C_BaseEntity* pEnt = static_cast<C_BaseEntity*>(pEntVoid);
    if (!pEnt->m_CBodyComponent)
        return nullptr;
    CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pEnt->m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
    if (!pSkeleton)
        return nullptr;
    IPhysAggregateInstance* pAgg = pSkeleton->m_modelState.m_pVPhysicsAggregate;
    if (pAgg && pAgg->GetPartCount() > 0)
        return reinterpret_cast<IPhysicsObjectBody*>(pAgg->GetPart(0));
    return nullptr;
}

// client.dll:0x858af0 (1,114 B, 5 chunks)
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
        IPhysicsObjectBody* pPhysObj = GetEntityVPhysicsObject(tr.m_pEnt);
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
                SetNetworkedValue(player->m_fFlags, player->m_fFlags | FL_WATERJUMP);
                player->m_flWaterJumpTime = 2000.0f;
            }
        }
    }
}
