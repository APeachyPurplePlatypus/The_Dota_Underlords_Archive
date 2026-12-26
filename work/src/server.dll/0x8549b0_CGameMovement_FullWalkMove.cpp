// src: RTTI .?AVCDCGGameMovement@@ slot 33 = CGameMovement::FullWalkMove (server.dll:0x8549b0, 1156 B, 8 chunks);
//      client.dll twin: 0x85a6e0 (1101 B); str "FullWalkMovePreMove", "FullWalkMovePostMove".
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp (server adds player->Splash() at slot 193).
// Canonical recipe: game area (14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include).

#include "../../include/source2/server_gamemovement.h"
#include "../../include/source2/networkvar_plain_member.h"

NETWORK_VAR_CHANGER(CPlayerLocalData, m_flFallVelocity)

extern ConVar move_fall_sound_z; // src: str "move_fall_sound_z"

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

// forceinline: Source 2 CHandle::Get identity-then-instance lookup expanded inline at 4 sites in CGameMovement::FullWalkMove (server.dll:0x8549b0)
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

// forceinline: Source 2 CHandle::Get identity-then-instance lookup expanded inline at 4 sites in CGameMovement::FullWalkMove (server.dll:0x8549b0)
static __forceinline CBaseEntity* GameEntityFromHandle(const CBaseHandle& h)
{
    CBaseHandle hEnt(EntitySystemEntryIndex(h) | ((int)h.GetSerialNumber() << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS));
    CEntityIdentity* pIdentity = EntityListIdentity(GameEntityList(), hEnt);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

void CGameMovement::FullWalkMove()
{
    if (!CheckWater()) {
        StartGravity();
    }

    if (player->m_flWaterJumpTime) {
        WaterJump();
        TryPlayerMove(NULL, NULL);
        CheckWater();
        return;
    }

    if (player->m_nWaterLevel >= WL_Waist) {
        if (player->m_nWaterLevel == WL_Waist) {
            CheckWaterJump();
        }

        if (mv->m_vecVelocity[2] < 0 && player->m_flWaterJumpTime) {
            player->m_flWaterJumpTime = 0;
        }

        if (mv->m_nButtons & IN_JUMP) {
            CheckJumpButton();
        } else {
            mv->m_nOldButtons &= ~IN_JUMP;
        }
        Unk_40();

        WaterMove();
        CategorizePosition();

        if (GameEntityFromHandle(player->m_hGroundEntity) != NULL) {
            mv->m_vecVelocity[2] = 0;
        }
    } else {
        if (mv->m_nButtons & IN_JUMP) {
            CheckJumpButton();
        } else {
            mv->m_nOldButtons &= ~IN_JUMP;
        }
        Unk_40();

        CBaseEntity* pGround = GameEntityFromHandle(player->m_hGroundEntity);
        bool bHardLanding = false;
        if (pGround != NULL) {
            if (mv->m_vecVelocity[2] < move_fall_sound_z.GetFloat()) {
                bHardLanding = true;
            }
            mv->m_vecVelocity[2] = 0.0f;
            SetNetworkVar<CPlayerLocalData_NetworkVar_m_flFallVelocity>(player->m_Local.m_flFallVelocity, 0.0f);
            Friction();
        }

        CheckVelocity("FullWalkMovePreMove");

        bool bWalked = false;
        if (GameEntityFromHandle(player->m_hGroundEntity) != NULL) {
            bWalked = Unk_30();
            WalkMove();
        } else {
            AirMove();
        }

        CategorizePosition(bWalked);

        CheckVelocity("FullWalkMovePostMove");

        if (!CheckWater()) {
            FinishGravity();
        }

        if (GameEntityFromHandle(player->m_hGroundEntity) != NULL) {
            mv->m_vecVelocity[2] = 0;
        }
        CheckFalling();

        if (bHardLanding && player->IsAlive()) {
            Vector vecOrigin = player->m_pGameSceneNode->GetAbsOrigin();
            Unk_63(vecOrigin);
        }
    }

    if ((m_nOldWaterLevel == WL_NotInWater && player->m_nWaterLevel != WL_NotInWater) ||
        (m_nOldWaterLevel != WL_NotInWater && player->m_nWaterLevel == WL_NotInWater)) {
        PlaySwimSound();
        player->EntSlot193(); // public SDK CBaseEntity::Splash()
    }
}
