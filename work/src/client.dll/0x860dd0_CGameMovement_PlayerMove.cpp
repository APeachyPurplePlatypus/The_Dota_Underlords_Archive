// src: RTTI .?AVCDCGGameMovement@@ slot 16 = CGameMovement::PlayerMove (client.dll:0x860dd0, 1188 B, 5 chunks);
//      server.dll twin: 0x85b8a0 (1096 B, 5 chunks); str "host_timescale", "Bogus pmove player movetype %i on (%i) 0=cl 1=sv\n".
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp; client expands C_BaseEntity::SetMoveType(MOVETYPE_WALK)
//      inline (same body as work/src/client.dll/0x7c68d0_C_BaseEntity_SetMoveType.cpp).
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "../../include/source2/client_gamemovement.h"
#include "../../include/source2/client_move_helper.h"
#include "../../include/source2/client_client_ragdoll.h"
#include "../../include/source2/usercmd.h"
#include "include/w193_entity_lookup.h"

extern ConVar sv_optimizedmovement; // src: str "sv_optimizedmovement", client.dll object 0x1172830
extern ConVar sv_noclipaccelerate;  // src: str "sv_noclipaccelerate", client.dll object 0x1173760
extern ConVar sv_noclipspeed;       // src: str "sv_noclipspeed", client.dll object 0x11737f0

extern "C" __declspec(dllimport) void DevMsg(int nLevel, const char* pMsg, ...); // src: imp:tier0.dll!DevMsg

enum {
    MOVETYPE_NONE = 0,
    MOVETYPE_ISOMETRIC = 1,
    MOVETYPE_WALK = 2,
    MOVETYPE_STEP = 3,
    MOVETYPE_FLY = 4,
    MOVETYPE_FLYGRAVITY = 5,
    MOVETYPE_VPHYSICS = 6,
    MOVETYPE_PUSH = 7,
    MOVETYPE_NOCLIP = 8,
    MOVETYPE_LADDER = 9,
    MOVETYPE_OBSERVER = 10,
    MOVETYPE_CUSTOM = 11,
};

enum {
    MOVECOLLIDE_DEFAULT = 0,
};

enum {
    FL_ONTRAIN = (1 << 3),
};

enum {
    IDEAL_MOTION_DYNAMIC = 1,
    IDEAL_MOTION_KEYFRAMED = 3,
};

void UpdatePhysicsMotionType(CModelState* pModelState, bool bForce); // src: client.dll:0x76ab20 (same as 0x7c68d0_C_BaseEntity_SetMoveType.cpp)

template <typename T>
static inline T* GetComponentT(CEntityIdentity* pIdentity, int nComponentIndex)
{
    CRagdollEntityIdentityView* pView = static_cast<CRagdollEntityIdentityView*>(static_cast<void*>(pIdentity));
    if (!pView->m_pComponentBase)
        return nullptr;
    uint16_t nOffset = pView->m_pClassInfo->m_pComponentSlots[nComponentIndex];
    return nOffset != 0xFFFFu ? *reinterpret_cast<T**>(pView->m_pComponentBase + nOffset) : nullptr;
}

static inline void* GetComponent(CEntityIdentity* pIdentity, int nComponentIndex)
{
    return GetComponentT<void>(pIdentity, nComponentIndex);
}

static inline C_BaseEntity::CBodyComponentPtr* GetBodyComponent(CEntityIdentity* pIdentity)
{
    return static_cast<C_BaseEntity::CBodyComponentPtr*>(GetComponent(pIdentity, g_nRagdollBodyComponentIdx));
}

static inline void SetIdealMotionType(CModelState* pModelState, int nMotionType)
{
    if (nMotionType != pModelState->m_nIdealMotionType)
    {
        if (pModelState->m_nIdealMotionType != (int8_t)nMotionType)
            pModelState->m_nIdealMotionType = (int8_t)nMotionType;
        UpdatePhysicsMotionType(pModelState, true);
    }
}

static inline void SetBodyMotionType(C_BaseEntity::CBodyComponentPtr* pBody, int nMotionType)
{
    for (int i = 0; i < pBody->m_vecSceneNodes.Count(); i++)
    {
        CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(pBody->m_vecSceneNodes[i]->GetSkeletonForAnim());
        if (pSkeleton)
            SetIdealMotionType(&pSkeleton->m_modelState, nMotionType);
    }
}

// Inline expansion of C_BaseEntity::SetMoveType (client.dll:0x7c68d0) in Valve's /GL build.
static inline void ClientSetMoveType(C_BaseEntity* pThis, uint8_t nMoveType)
{
    if (pThis->m_MoveType != nMoveType)
        pThis->m_MoveType = nMoveType;
    if (pThis->m_MoveCollide != MOVECOLLIDE_DEFAULT)
        pThis->m_MoveCollide = MOVECOLLIDE_DEFAULT;
    if (pThis->m_pEntity)
    {
        C_BaseEntity::CBodyComponentPtr* pBody = GetBodyComponent(pThis->m_pEntity);
        if (nMoveType == MOVETYPE_VPHYSICS)
            SetBodyMotionType(pBody, IDEAL_MOTION_DYNAMIC);
        else
            SetBodyMotionType(pBody, IDEAL_MOTION_KEYFRAMED);
    }
    pThis->CheckHasGamePhysicsSimulation();
}

void CGameMovement::PlayerMove()
{
    CheckParameters();

    IMoveHelper* pMoveHelper = MoveHelper();
    mv->m_outWishVel.Init();
    mv->m_outJumpVel.Init();

    pMoveHelper->ResetTouchList();

    ReduceTimers();

    AngleVectors(mv->m_vecViewAngles, &m_vecForward, &m_vecRight, &m_vecUp);

    if (player->m_MoveType != MOVETYPE_NONE &&
        player->m_MoveType != MOVETYPE_ISOMETRIC &&
        player->m_MoveType != MOVETYPE_NOCLIP &&
        player->m_MoveType != MOVETYPE_OBSERVER &&
        !player->m_pl.deadflag)
    {
        if (Unk_55())
        {
            int tickInterval = GetCheckInterval(STUCK);
            int cmdnum = (player->m_pCurrentCommand == nullptr)
                ? 0
                : static_cast<CUserCmd*>(player->m_pCurrentCommand)->command_number;
            int32_t entidx;
            player->QueryEntityIndex(&entidx);
            if ((entidx + cmdnum) % tickInterval == 0)
            {
                if (CheckStuck())
                {
                    return;
                }
            }
        }
    }

    if (player->m_MoveType != MOVETYPE_WALK ||
        mv->m_bGameCodeMovedPlayer ||
        !sv_optimizedmovement.GetInt())
    {
        CategorizePosition();
    }
    else
    {
        if (mv->m_vecVelocity.z > 250.0f)
        {
            SetGroundEntity(NULL);
        }
    }

    m_nOldWaterLevel = player->GetWaterLevel();

    if (GameEntityFromHandle(player->m_hGroundEntity) == NULL)
    {
        if (player->m_Local.m_flFallVelocity > 0.0f && player->m_MoveType == MOVETYPE_WALK)
        {
            SetNetworkedValue(player->m_Local.m_flFallVelocity, MAX(-mv->m_vecVelocity.z, player->m_Local.m_flFallVelocity));
        }
        else
        {
            SetNetworkedValue(player->m_Local.m_flFallVelocity, -mv->m_vecVelocity.z);
        }
    }

    m_nOnLadder = 0;

    player->UpdateStepSound(player->m_pSurfaceData, mv->GetAbsOrigin(), mv->m_vecVelocity);

    UpdateDuckJumpEyeOffset();
    Duck();

    if (!player->m_pl.deadflag && !(player->GetFlags() & FL_ONTRAIN))
    {
        if (!LadderMove() && player->m_MoveType == MOVETYPE_LADDER)
        {
            ClientSetMoveType(player, MOVETYPE_WALK);
            SetNetworkedValue(player->m_MoveCollide, static_cast<uint8_t>(MOVECOLLIDE_DEFAULT));
        }
    }

    switch (player->m_MoveType)
    {
    case MOVETYPE_NONE:
    case MOVETYPE_PUSH:
        break;

    case MOVETYPE_NOCLIP:
        {
            static ConVarRef host_timescale("host_timescale");
            float flScale = 1.0f;
            if (host_timescale.GetFloat() > 0.0f)
            {
                flScale = 1.0f / host_timescale.GetFloat();
            }
            FullNoClipMove(sv_noclipspeed.GetFloat() * flScale, sv_noclipaccelerate.GetFloat());
        }
        break;

    case MOVETYPE_FLY:
    case MOVETYPE_FLYGRAVITY:
        FullTossMove();
        break;

    case MOVETYPE_LADDER:
        FullLadderMove();
        break;

    case MOVETYPE_WALK:
    case MOVETYPE_ISOMETRIC:
        FullWalkMove();
        break;

    case MOVETYPE_OBSERVER:
        FullObserverMove();
        break;

    case MOVETYPE_CUSTOM:
        FullCustomMove();
        break;

    default:
        DevMsg(1, "Bogus pmove player movetype %i on (%i) 0=cl 1=sv\n", player->m_MoveType, 0);
        break;
    }
}
