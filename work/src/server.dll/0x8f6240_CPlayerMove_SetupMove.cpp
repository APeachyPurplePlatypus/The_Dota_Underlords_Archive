// game/server/player_move.cpp
// src: RTTI (.?AVCPlayerMove@@, vtable server.dll:0xe0a618 slot 2);
//      Source SDK 2013 game/server/player_move.cpp CPlayerMove::SetupMove;
//      schema (work/schemas/server.dll.json: CBasePlayer::m_flMaxspeed +0x1320,
//              m_vecPreviouslyPredictedOrigin +0x141c, m_hConstraintEntity +0x13a0,
//              m_vecConstraintCenter +0x13a4, m_flConstraintRadius +0x13b0,
//              m_flConstraintWidth +0x13b4, m_flConstraintSpeedFactor +0x13b8,
//              m_bConstraintPastRadius +0x13bc, CPlayerLocalData::m_nOldButtons +0x54,
//              CPlayerState::v_angle +0x0c, CBaseEntity::m_fFlags +0x288,
//              CBaseEntity::m_vecAbsVelocity +0x28c, CBaseEntity::m_iEFlags +0x33c).
// Reconstructed Source 2 server CPlayerMove::SetupMove (server.dll:0x8f6240, 772 B, 5-chunk chain).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include "source2/dac_player_move.h"
#include "source2/server_gamemovement.h"
#include "source2/mathlib_types.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/entity_handle_parts.h"
#include "source2/collision_property_inlines.h"

extern void AngleMatrix(const QAngle& angles, matrix3x4_t& matrix);                                // src: server.dll:0xb88850
extern void ConcatTransforms(const matrix3x4_t& in1, const matrix3x4_t& in2, matrix3x4_t& out);    // src: server.dll:0xb8ad30
extern void MatrixAngles(const matrix3x4_t& matrix, QAngle& angles);                               // src: server.dll:0xb8c030

enum {
    FL_FROZEN = (1 << 6),
    EFL_DIRTY_ABSVELOCITY = (1 << 12),
};

static inline CBaseEntity* GetMoveParent(const CBaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<CBaseEntity*>(pParent->m_pOwner) : nullptr;
}

// server.dll:0x8f6240 (772 B, 5-chunk chain, vtable slot 2)
void CPlayerMove::SetupMove(CBasePlayer* player, CUserCmd* ucmd, IMoveHelper* pHelper, CMoveData* move) {
    (void)pHelper;

    move->m_bFirstRunOfFunctions = true;
    move->m_bGameCodeMovedPlayer = false;
    if (player->m_vecPreviouslyPredictedOrigin != player->m_pGameSceneNode->GetAbsOrigin()) {
        move->m_bGameCodeMovedPlayer = true;
    }

    move->m_nImpulseCommand = ucmd->impulse;
    move->m_vecViewAngles = ucmd->viewangles;

    CBaseEntity* pMoveParent = GetMoveParent(player);
    if (!pMoveParent) {
        move->m_vecAbsViewAngles = move->m_vecViewAngles;
    } else {
        matrix3x4_t viewToParent, viewToWorld;
        AngleMatrix(move->m_vecViewAngles, viewToParent);
        ConcatTransforms(EntityToWorldTransform(pMoveParent->m_pGameSceneNode), viewToParent, viewToWorld);
        MatrixAngles(viewToWorld, move->m_vecAbsViewAngles);
    }

    move->m_nButtons = ucmd->buttons;

    if (player->m_fFlags & FL_FROZEN) {
        move->m_flForwardMove = 0.0f;
        move->m_flSideMove = 0.0f;
        move->m_flUpMove = 0.0f;
    } else {
        move->m_flForwardMove = ucmd->forwardmove;
        move->m_flSideMove = ucmd->sidemove;
        move->m_flUpMove = ucmd->upmove;
    }

    move->m_flClientMaxSpeed = player->m_flMaxspeed;
    move->m_nOldButtons = player->m_Local.m_nOldButtons;
    move->m_vecAngles = player->m_pl.v_angle;

    if (player->IsEFlagSet(EFL_DIRTY_ABSVELOCITY)) {
        player->CalcAbsoluteVelocity();
    }
    move->m_vecVelocity = player->m_vecAbsVelocity;

    SetHandlePartsFromEntity(move->m_nPlayerHandle, player);
    move->SetAbsOrigin(player->m_pGameSceneNode->GetAbsOrigin());

    CBaseEntity* pConstraintEntity = EntitySystemInstance(EntitySystemHandle(player->m_hConstraintEntity));
    if (pConstraintEntity) {
        move->m_vecConstraintCenter = pConstraintEntity->m_pGameSceneNode->GetAbsOrigin();
    } else {
        move->m_vecConstraintCenter = player->m_vecConstraintCenter;
    }
    move->m_flConstraintRadius = player->m_flConstraintRadius;
    move->m_flConstraintWidth = player->m_flConstraintWidth;
    move->m_flConstraintSpeedFactor = player->m_flConstraintSpeedFactor;
    move->m_bConstraintPastRadius = player->m_bConstraintPastRadius;
}
