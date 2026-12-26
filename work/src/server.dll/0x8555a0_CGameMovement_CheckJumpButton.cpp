// src: RTTI .?AVCDCGGameMovement@@ slot 39 = CGameMovement::CheckJumpButton (server.dll:0x8555a0, 910 B, 8 chunks);
//      client.dll twin: 0x85b290 (833 B, 7 chunks).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp CGameMovement::CheckJumpButton.
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "../../include/source2/server_gamemovement.h"
#include "../../include/source2/client_move_helper.h"
#include "../../include/source2/surface_game_props.h"
#include "../../include/source2/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CPlayerLocalData, m_nJumpTimeMsecs)
NETWORK_VAR_CHANGER(CPlayerLocalData, m_bInDuckJump)

enum {
    FL_DUCKING = (1 << 1),
    PLAYER_JUMP = 2,
};

static const uint64_t CONTENTS_WATER = 0x8000ULL;
static const uint64_t CONTENTS_SLIME = 0x10000ULL;
static const float JUMP_VELOCITY_BASE = 268.3281572999747f; // sqrt(2 * 800 * GAMEMOVEMENT_JUMP_HEIGHT)

static inline int EntitySystemEntryIndex(const CBaseHandle& h)
{
    if (!h.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

// forceinline: CBaseEntity::GetGroundEntity expands CConcreteEntityList lookup inline
static __forceinline CBaseEntity* GameEntityFromHandle(const CBaseHandle& h)
{
    CEntityIdentity* const* chunks = reinterpret_cast<const CConcreteEntityListView*>(&g_pGameEntitySystem->m_EntityList)->m_pChunks;
    CBaseHandle hEnt(EntitySystemEntryIndex(h) | ((int)h.GetSerialNumber() << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS));
    if (hEnt.m_Index == 0xFFFFFFFFu || hEnt.m_Index == 0xFFFFFFFEu)
        return nullptr;
    int i = EntitySystemEntryIndex(hEnt);
    CEntityIdentity* pChunk = chunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[static_cast<uint32_t>(i) % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index)
        return nullptr;
    return pIdentity->m_pInstance;
}

static inline uint64_t GetPlayerWaterType(const CBasePlayer* p)
{
    uint64_t out = 0;
    if (p->m_nWaterType & 1)
        out |= CONTENTS_WATER;
    if (p->m_nWaterType & 2)
        out |= CONTENTS_SLIME;
    return out;
}

bool CGameMovement::CheckJumpButton(void)
{
    if (player->m_pl.deadflag)
    {
        mv->m_nOldButtons |= IN_JUMP;
        return false;
    }

    if (!player->CanJump())
    {
        return false;
    }

    if (player->m_flWaterJumpTime)
    {
        player->m_flWaterJumpTime -= gpGlobals->m_flFrameTime;
        if (player->m_flWaterJumpTime < 0)
            player->m_flWaterJumpTime = 0;
        return false;
    }

    if (player->m_nWaterLevel >= WL_Waist)
    {
        SetGroundEntity(NULL);

        if (GetPlayerWaterType(player) == CONTENTS_WATER)
            mv->m_vecVelocity[2] = 100;
        else if (GetPlayerWaterType(player) == CONTENTS_SLIME)
            mv->m_vecVelocity[2] = 80;

        if (player->m_flSwimSoundTime <= 0)
        {
            player->m_flSwimSoundTime = 1000;
            PlaySwimSound();
        }
        return false;
    }

    if (GameEntityFromHandle(player->m_hGroundEntity) == NULL)
    {
        mv->m_nOldButtons |= IN_JUMP;
        return false;
    }

    if (player->m_Local.m_bSlowMovement)
        return false;

    if (mv->m_nOldButtons & IN_JUMP)
        return false;

    if (player->m_Local.m_bDucking && (player->m_fFlags & FL_DUCKING))
        return false;

    if (player->m_Local.m_nDuckJumpTimeMsecs > 0)
        return false;

    SetGroundEntity(NULL);

    player->PlayStepSound(mv->GetAbsOrigin(), player->m_pSurfaceData, 1.0f, true);

    MoveHelper()->PlayerSetAnimation(PLAYER_JUMP);

    float flGroundFactor = 1.0f;
    if (player->m_pSurfaceData)
    {
        flGroundFactor = GetSurfaceGameProps(player->m_pSurfaceData).jumpFactor;
    }

    float flMul = JUMP_VELOCITY_BASE;
    float startz = mv->m_vecVelocity[2];

    if ((player->m_Local.m_bDucking) || (player->m_fFlags & FL_DUCKING))
    {
        mv->m_vecVelocity[2] = flGroundFactor * flMul;
    }
    else
    {
        mv->m_vecVelocity[2] += flGroundFactor * flMul;
    }

    FinishGravity();

    mv->m_outJumpVel.z += mv->m_vecVelocity[2] - startz;
    mv->m_outStepHeight += 0.15f;

    if (gpGlobals->m_nMaxClients == 1)
    {
        SetNetworkVar<CPlayerLocalData_NetworkVar_m_nJumpTimeMsecs>(player->m_Local.m_nJumpTimeMsecs, static_cast<uint32_t>(GAMEMOVEMENT_JUMP_TIME));
        SetNetworkVar<CPlayerLocalData_NetworkVar_m_bInDuckJump>(player->m_Local.m_bInDuckJump, true);
    }

    mv->m_nOldButtons |= IN_JUMP;
    return true;
}
