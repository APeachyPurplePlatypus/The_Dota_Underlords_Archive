// src: RTTI .?AVCDCGGameMovement@@ slot 23 = CGameMovement::WaterJump (server.dll:0x8531c0, 262 B, 3 chunks)
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "../../include/source2/server_gamemovement.h"
#include "../../include/source2/networkvar.h"
#include "../../include/source2/networkvar_plain_member.h"

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_fFlags)

#define FL_WATERJUMP (1 << 2)

extern void OnEntityFlagsChanged(CBaseEntity* pEntity, uint32_t nOldFlags, uint32_t nNewFlags); // src: server.dll:0x3e5600

static inline void RemoveFlagPathFirst(CBaseEntity* pEntity, uint32_t nFlagsToRemove)
{
    uint32_t nOldFlags = pEntity->m_fFlags;
    SetNetworkVar<CBaseEntity_NetworkVar_m_fFlags>(pEntity->m_fFlags, nOldFlags & ~nFlagsToRemove);
    OnEntityFlagsChanged(pEntity, nOldFlags, pEntity->m_fFlags);
}

void CGameMovement::WaterJump()
{
    if (player->m_flWaterJumpTime > 10000.0f) {
        player->m_flWaterJumpTime = 10000.0f;
    }

    if (!player->m_flWaterJumpTime)
        return;

    player->m_flWaterJumpTime -= 1000.0f * gpGlobals->m_flFrameTime;

    if (player->m_flWaterJumpTime <= 0.0f || !player->m_nWaterLevel) {
        player->m_flWaterJumpTime = 0.0f;
        RemoveFlagPathFirst(player, FL_WATERJUMP);
    }

    mv->m_vecVelocity[0] = player->m_vecWaterJumpVel[0];
    mv->m_vecVelocity[1] = player->m_vecWaterJumpVel[1];
}
