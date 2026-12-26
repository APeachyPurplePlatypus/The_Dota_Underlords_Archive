// src: RTTI .?AVCDCGGameMovement@@ slot 41 = CGameMovement::FullTossMove (server.dll:0x85bf30, 1057 B, 7 chunks);
//      str "FullTossMovePreGravity", "FullTossMoveBaseVelocity", "FullTossMovePush".
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp.
// Build scope: /GL LTCG TU with CGameMovement::PerformFlyCollisionResolution (server.dll:0x85bcf0, same gamemovement.cpp
//      TU) and TU-internal gpGlobals (server_gpglobals.h): /GL interprocedural escape analysis proves
//      PerformFlyCollisionResolution does not escape &move, avoiding move reloads across VectorSubtract and sharing
//      the forward/move stack slot (sub rsp, 0x160).
// Canonical recipe: game area (14.29.30148 --profile valve -- /GL /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include /Iwork/src/server.dll).

#include "source2/server_gamemovement.h"
#include "source2/client_move_helper.h"
#include "include/server_gpglobals.h"

extern ConVar sv_gravity;    // src: server.dll:0x1285e90
extern ConVar sv_accelerate; // src: str "sv_accelerate" (server.dll:0x1286440)
extern bool operator==(const Vector& a, const Vector& b); // src: server.dll:0x0a3960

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

// forceinline: Source 2 CHandle::Get identity-then-instance lookup expanded inline in CGameMovement::FullTossMove (server.dll:0x85bf30)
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

// forceinline: Source 2 CHandle::Get identity-then-instance lookup expanded inline in CGameMovement::FullTossMove (server.dll:0x85bf30)
static __forceinline CBaseEntity* GameEntityFromHandle(const CBaseHandle& h)
{
    CBaseHandle hEnt(EntitySystemEntryIndex(h) | ((int)h.GetSerialNumber() << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS));
    CEntityIdentity* pIdentity = EntityListIdentity(GameEntityList(), hEnt);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

#define MOVETYPE_FLYGRAVITY 5 // public SDK const.h

enum MoveCollide_t { // public SDK const.h
    MOVECOLLIDE_DEFAULT = 0,
    MOVECOLLIDE_FLY_BOUNCE,
    MOVECOLLIDE_FLY_CUSTOM,
};

// forceinline: public Source SDK 2013 gamemovement.cpp PushEntity expanded at both call sites (server.dll:0x85be44, 0x85c237)
__forceinline void CGameMovement::PushEntity(Vector& push, trace_t* pTrace)
{
    Vector end;
    VectorAdd(mv->GetAbsOrigin(), push, end);
    TracePlayerBBox(mv->GetAbsOrigin(), end, PlayerSolidMask(), COLLISION_GROUP_PLAYER_MOVEMENT, *pTrace);
    mv->SetAbsOrigin(pTrace->m_vEndPos);

    if (pTrace->m_flFraction < 1.0f && !pTrace->m_bStartInSolid) {
        MoveHelper()->AddToTouched(pTrace, &mv->m_vecVelocity);
    }
}

// server.dll:0x85bcf0 (573 B; real SDK sibling from gamemovement.cpp, matched in server_perform_fly_collision.cpp)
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
        break;
    }

    if (pm.m_vHitNormal[2] > GetStandableNormalZ()) {
        base.Init();
        if (mv->m_vecVelocity[2] < sv_gravity.GetFloat() * gpGlobals->m_flFrameTime) {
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

// server.dll:0x85bf30 (1057 B, 7 chunks)
void CGameMovement::FullTossMove(void)
{
    trace_t pm;
    Vector move;

    CheckWater();

    if (mv->m_flForwardMove != 0.0f || mv->m_flSideMove != 0.0f || mv->m_flUpMove != 0.0f) {
        Vector forward, right, up;
        float fmove, smove;
        Vector wishvel;
        float wishspeed;

        AngleVectors(mv->m_vecViewAngles, &forward, &right, &up);

        fmove = mv->m_flForwardMove;
        smove = mv->m_flSideMove;

        VectorNormalize(forward);
        VectorNormalize(right);

        for (int i = 0; i < 2; i++) {
            wishvel[i] = forward[i] * fmove + right[i] * smove;
        }
        wishvel[2] = forward[2] * fmove + right[2] * smove + mv->m_flUpMove;

        Vector wishdir;
        VectorCopy(wishvel, wishdir);
        wishspeed = VectorNormalize(wishdir);

        if (wishspeed > mv->m_flMaxSpeed) {
            VectorScale(wishvel, mv->m_flMaxSpeed / wishspeed, wishvel);
            wishspeed = mv->m_flMaxSpeed;
        }

        Accelerate(wishdir, wishspeed, sv_accelerate.GetFloat(), true);
    }

    if (mv->m_vecVelocity[2] > 0) {
        SetGroundEntity(NULL);
    }

    if (GameEntityFromHandle(player->m_hGroundEntity) != NULL) {
        if (player->m_vecBaseVelocity == vec3_origin && mv->m_vecVelocity == vec3_origin)
            return;
    }

    CheckVelocity("FullTossMovePreGravity");

    if (player->m_MoveType == MOVETYPE_FLYGRAVITY) {
        AddGravity();
    }

    VectorAdd(mv->m_vecVelocity, player->m_vecBaseVelocity, mv->m_vecVelocity);

    CheckVelocity("FullTossMoveBaseVelocity");

    VectorScale(mv->m_vecVelocity, gpGlobals->m_flFrameTime, move);
    VectorSubtract(mv->m_vecVelocity, player->m_vecBaseVelocity, mv->m_vecVelocity);

    PushEntity(move, &pm);

    CheckVelocity("FullTossMovePush");

    if (pm.m_flFraction != 1.0f) {
        PerformFlyCollisionResolution(pm, move);
    }

    CheckWater();
}
