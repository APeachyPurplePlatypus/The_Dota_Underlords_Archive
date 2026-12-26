// src: CGameMovement::TryPlayerMove(Vector*, trace_t*) (server.dll:0x855a00, 2,605 B, 4 chunks);
//      client.dll twin: 0x85b6b0 (2,605 B, 4 chunks).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp CGameMovement::TryPlayerMove.
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "../../include/source2/server_gamemovement.h"
#include "../../include/source2/client_move_helper.h"

extern ConVar sv_bounce; // src: str "sv_bounce"
bool operator==(const Vector& a, const Vector& b); // src: mathlib/vector.h

// src: server.dll CConcreteEntityList lookup via g_pGameEntitySystem (matches 0x8549b0 / 0x85b8a0)
static inline const CConcreteEntityListView* GameEntityList()
{
    return reinterpret_cast<const CConcreteEntityListView*>(&g_pGameEntitySystem->m_EntityList);
}

static inline int EntitySystemEntryIndex(const CBaseHandle& h)
{
    if (!h.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

// forceinline: CGameMovement::TryPlayerMove expands CConcreteEntityList::GetEntityByHandle inline
static __forceinline CEntityIdentity* EntityListIdentity(const CConcreteEntityListView* pList, const CBaseHandle& hEnt)
{
    if (hEnt.m_Index == 0xFFFFFFFFu || hEnt.m_Index == 0xFFFFFFFEu)
        return nullptr;
    int i = EntitySystemEntryIndex(hEnt);
    CEntityIdentity* pChunk = pList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index)
        return nullptr;
    return pIdentity;
}

// forceinline: CBaseEntity::GetGroundEntity expands CBaseHandle::Get inline
static __forceinline CBaseEntity* GameEntityFromHandle(const CBaseHandle& h)
{
    CBaseHandle hEnt(EntitySystemEntryIndex(h) | ((int)h.GetSerialNumber() << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS));
    CEntityIdentity* pIdentity = EntityListIdentity(GameEntityList(), hEnt);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

enum {
    MAX_CLIP_PLANES = 5,
    MOVETYPE_WALK = 2,
};

static const float PLAYER_MAX_SAFE_FALL_SPEED = 580.0f;

int CGameMovement::TryPlayerMove(Vector* pFirstDest, trace_t* pFirstTrace)
{
    int bumpcount, numbumps;
    Vector dir;
    float d;
    int numplanes;
    Vector planes[MAX_CLIP_PLANES];
    Vector primal_velocity, original_velocity;
    Vector new_velocity;
    int i, j;
    trace_t pm;
    Vector end;
    float time_left, allFraction;
    int blocked;

    numbumps = 4;

    blocked = 0;
    numplanes = 0;

    VectorCopy(mv->m_vecVelocity, original_velocity);
    VectorCopy(mv->m_vecVelocity, primal_velocity);

    allFraction = 0;
    time_left = gpGlobals->m_flFrameTime;

    new_velocity.Init();

    for (bumpcount = 0; bumpcount < numbumps; bumpcount++)
    {
        if (mv->m_vecVelocity.Length() == 0.0)
            break;

        VectorMA(mv->GetAbsOrigin(), time_left, mv->m_vecVelocity, end);

        if (pFirstDest && (end == *pFirstDest))
        {
            pm = *pFirstTrace;
        }
        else
        {
            TracePlayerBBox(mv->GetAbsOrigin(), end, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, pm);
            if (!pm.m_bStartInSolid && pm.m_flFraction < 1.0f)
            {
                OnTryPlayerMoveCollision(mv->GetAbsOrigin(), end, pm);
            }
        }

        allFraction += pm.m_flFraction;

        if (pm.m_flFraction > COORD_RESOLUTION)
        {
            if (pm.m_flFraction == 1.0f)
            {
                trace_t stuck;
                TracePlayerBBox(pm.m_vEndPos, pm.m_vEndPos, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, stuck);
                if (stuck.m_bStartInSolid || stuck.m_flFraction != 1.0f)
                {
                    VectorCopy(vec3_origin, mv->m_vecVelocity);
                    break;
                }
            }

            mv->SetAbsOrigin(pm.m_vEndPos);
            VectorCopy(mv->m_vecVelocity, original_velocity);
            numplanes = 0;
        }

        if (pm.m_flFraction == 1)
            break;

        MoveHelper()->AddToTouched(&pm, &mv->m_vecVelocity);

        if (pm.m_vHitNormal[2] > GetStandableNormalZ())
        {
            blocked |= 1;
        }

        if (!pm.m_vHitNormal[2])
        {
            blocked |= 2;
        }

        time_left -= time_left * pm.m_flFraction;

        if (numplanes >= MAX_CLIP_PLANES)
        {
            VectorCopy(vec3_origin, mv->m_vecVelocity);
            break;
        }

        VectorCopy(pm.m_vHitNormal, planes[numplanes]);
        numplanes++;

        if (numplanes == 1 &&
            player->m_MoveType == MOVETYPE_WALK &&
            GameEntityFromHandle(player->m_hGroundEntity) == NULL)
        {
            for (i = 0; i < numplanes; i++)
            {
                if (planes[i][2] > GetStandableNormalZ())
                {
                    ClipVelocity(original_velocity, planes[i], new_velocity, 1);
                    VectorCopy(new_velocity, original_velocity);
                }
                else
                {
                    ClipVelocity(original_velocity, planes[i], new_velocity, 1.0f + sv_bounce.GetFloat() * (1.0f - player->m_surfaceFriction));
                }
            }

            VectorCopy(new_velocity, mv->m_vecVelocity);
            VectorCopy(new_velocity, original_velocity);
        }
        else
        {
            for (i = 0; i < numplanes; i++)
            {
                ClipVelocity(original_velocity, planes[i], mv->m_vecVelocity, 1);

                for (j = 0; j < numplanes; j++)
                {
                    if (j != i)
                    {
                        if (mv->m_vecVelocity.Dot(planes[j]) < 0)
                            break;
                    }
                }
                if (j == numplanes)
                    break;
            }

            if (i == numplanes)
            {
                if (numplanes != 2)
                {
                    VectorCopy(vec3_origin, mv->m_vecVelocity);
                    break;
                }
                CrossProduct(planes[0], planes[1], dir);
                dir.NormalizeInPlace();
                d = dir.Dot(mv->m_vecVelocity);
                VectorScale(dir, d, mv->m_vecVelocity);
            }

            d = mv->m_vecVelocity.Dot(primal_velocity);
            if (d <= 0)
            {
                VectorCopy(vec3_origin, mv->m_vecVelocity);
                break;
            }
        }
    }

    if (allFraction == 0)
    {
        VectorCopy(vec3_origin, mv->m_vecVelocity);
    }

    float flSpeedDiff = primal_velocity.Length2D() - mv->m_vecVelocity.Length2D();
    float fvol = 0.0f;
    if (flSpeedDiff > PLAYER_MAX_SAFE_FALL_SPEED * 2.0f)
        fvol = 1.0f;
    else if (flSpeedDiff > PLAYER_MAX_SAFE_FALL_SPEED)
        fvol = 0.85f;
    if (fvol > 0.0f)
        PlayerRoughLandingEffects(fvol);

    return blocked;
}
