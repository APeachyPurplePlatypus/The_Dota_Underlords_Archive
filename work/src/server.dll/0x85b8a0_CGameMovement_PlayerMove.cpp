// src: RTTI .?AVCDCGGameMovement@@ slot 16 = CGameMovement::PlayerMove (server.dll:0x85b8a0, 1096 B, 5 chunks);
//      client.dll twin: 0x860dd0 (1188 B, 5 chunks); str "host_timescale", "Bogus pmove player movetype %i on (%i) 0=cl 1=sv\n".
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp.
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "../../include/source2/server_gamemovement.h"
#include "../../include/source2/client_move_helper.h"
#include "../../include/source2/networkvar_plain_member.h"
#include "../../include/source2/usercmd.h"
#include "../../include/source2/server_entity_motion.h"

extern ConVar sv_optimizedmovement; // src: str "sv_optimizedmovement", server.dll object 0x1283bd0
extern ConVar sv_noclipaccelerate;  // src: str "sv_noclipaccelerate", server.dll object 0x1285fc0
extern ConVar sv_noclipspeed;       // src: str "sv_noclipspeed", server.dll object 0x1286050

extern "C" __declspec(dllimport) void DevMsg(int nLevel, const char* pMsg, ...); // src: imp:tier0.dll!DevMsg

NETWORK_VAR_CHANGER(CPlayerLocalData, m_flFallVelocity)
NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_MoveCollide)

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

// forceinline: Source 2 CHandle::Get identity-then-instance lookup expanded inline in CGameMovement::PlayerMove (server.dll:0x85b8a0)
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

// forceinline: Source 2 CHandle::Get identity-then-instance lookup expanded inline in CGameMovement::PlayerMove (server.dll:0x85b8a0)
static __forceinline CBaseEntity* GameEntityFromHandle(const CBaseHandle& h)
{
    CBaseHandle hEnt(EntitySystemEntryIndex(h) | ((int)h.GetSerialNumber() << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS));
    CEntityIdentity* pIdentity = EntityListIdentity(GameEntityList(), hEnt);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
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
            player->QueryEntIndex(&entidx);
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

    m_nOldWaterLevel = player->m_nWaterLevel;

    if (GameEntityFromHandle(player->m_hGroundEntity) == NULL)
    {
        if (player->m_Local.m_flFallVelocity > 0.0f && player->m_MoveType == MOVETYPE_WALK)
        {
            SetNetworkVar<CPlayerLocalData_NetworkVar_m_flFallVelocity>(
                player->m_Local.m_flFallVelocity,
                MAX(-mv->m_vecVelocity.z, player->m_Local.m_flFallVelocity));
        }
        else
        {
            SetNetworkVar<CPlayerLocalData_NetworkVar_m_flFallVelocity>(
                player->m_Local.m_flFallVelocity,
                -mv->m_vecVelocity.z);
        }
    }

    m_nOnLadder = 0;

    player->UpdateStepSound(player->m_pSurfaceData, mv->GetAbsOrigin(), mv->m_vecVelocity);

    UpdateDuckJumpEyeOffset();
    Duck();

    if (!player->m_pl.deadflag && !(player->m_fFlags & FL_ONTRAIN))
    {
        if (!LadderMove() && player->m_MoveType == MOVETYPE_LADDER)
        {
            EntitySetMoveType(player, MOVETYPE_WALK, MOVECOLLIDE_DEFAULT);
            SetNetworkVar<CBaseEntity_NetworkVar_m_MoveCollide>(player->m_MoveCollide, static_cast<uint8_t>(MOVECOLLIDE_DEFAULT));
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
        DevMsg(1, "Bogus pmove player movetype %i on (%i) 0=cl 1=sv\n", player->m_MoveType, 1);
        break;
    }
}
