// game/server/player_move.cpp
// src: RTTI (.?AVCPlayerMove@@, vtable server.dll:0xe0a618 slot 3);
//      Source SDK 2013 game/server/player_move.cpp CPlayerMove::FinishMove;
//      schema (work/schemas/server.dll.json: CBasePlayer::m_flMaxspeed +0x1320,
//              m_vecPreviouslyPredictedOrigin +0x141c, m_nBodyPitchPoseParam +0x1428,
//              CPlayerLocalData::m_nOldButtons +0x54, CBaseAnimatingController::m_flPoseParameter +0x84).
// Reconstructed Source 2 server CPlayerMove::FinishMove (server.dll:0x8f6550, 453 B, 3-chunk chain).
// Compiler: MSVC 14.29.30148 (`--profile valve`, `/Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include`).

#define SOURCE2_NO_GLOBAL_NEW
#include <string.h>
#include "source2/dac_player_move.h"
#include "source2/server_gamemovement.h"
#include "source2/server_animating_controller.h"
#include "source2/studio_hdr.h"

float Studio_SetPoseParameter(const CStudioHdr* pStudioHdr, int iParameter, float flValue, float& ctlValue); // src: server.dll:0xb9cf80

static inline void SetPoseParameterValue(CBaseAnimatingController* pController, int iParameter, float flValue) {
    CStudioHdr** ppModel = static_cast<CStudioHdr**>(pController->m_pSkeletonInstance->m_modelState.m_hModel);
    if (!ppModel)
        return;
    CStudioHdr* pStudioHdr = *ppModel;
    if (!pStudioHdr)
        return;

    float flNewValue;
    Studio_SetPoseParameter(pStudioHdr, iParameter, flValue, flNewValue);
    if (iParameter < pStudioHdr->GetNumPoseParameters()) {
        if (pController->m_flPoseParameter[iParameter] != flNewValue) {
            if (memcmp(&pController->m_flPoseParameter[iParameter], &flNewValue, sizeof(float)) != 0) {
                int16_t nInvalidPath = -1;
                pController->NetworkStateChanged(offsetof(CBaseAnimatingController, m_flPoseParameter), iParameter, ChangeAccessorFieldPathIndex_t(nInvalidPath));
                pController->m_flPoseParameter[iParameter] = flNewValue;
            }
            if (!pController->m_pAnimGraphInstance) {
                pController->m_pSkeletonInstance->InvalidateRecursive(0x10);
            }
        }
    }
}

static inline const float& SetPlayerMaxspeed(float* pField, const float& val) {
    if (*pField != val) {
        NetworkVarStateChanged<CBasePlayer>(pField, offsetof(CBasePlayer, m_flMaxspeed), ChangeAccessorFieldPathIndex_t());
        *pField = val;
    }
    return *pField;
}

// server.dll:0x8f6550 (453 B, 3-chunk chain, vtable slot 3)
void CPlayerMove::FinishMove(CBasePlayer* player, CUserCmd* ucmd, CMoveData* move) {
    (void)ucmd;

    SetPlayerMaxspeed(&player->m_flMaxspeed, move->m_flClientMaxSpeed);

    player->m_pGameSceneNode->SetAbsOrigin(move->GetAbsOrigin());
    player->m_vecPreviouslyPredictedOrigin = move->GetAbsOrigin();
    player->SetAbsVelocity(move->m_vecVelocity);
    player->m_Local.m_nOldButtons = static_cast<int32_t>(move->m_nButtons);

    float flPitch = move->m_vecAngles.x;
    if (flPitch > 180.0f) {
        flPitch -= 360.0f;
    }
    if (flPitch < -90.0f) {
        flPitch = -90.0f;
    }
    if (flPitch > 90.0f) {
        flPitch = 90.0f;
    }
    move->m_vecAngles.x = flPitch;

    int nBodyPitchPoseParam = player->m_nBodyPitchPoseParam;
    if (nBodyPitchPoseParam >= 0) {
        CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(player->m_pGameSceneNode->GetSkeletonForAnim());
        CBaseAnimatingController* pController = pSkeleton
            ? static_cast<CBaseAnimatingController*>(static_cast<CSkeletonAnimationController*>(pSkeleton->m_pAnimationController))
            : nullptr;
        SetPoseParameterValue(pController, nBodyPitchPoseParam, flPitch);
    }

    player->SetLocalAngles(move->m_vecAngles);
}
