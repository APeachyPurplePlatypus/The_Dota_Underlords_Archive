// src: RTTI .?AVCDCGGameMovement@@ slot 33 = CGameMovement::FullWalkMove (client.dll:0x85a6e0, 1101 B).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp; the hard landing step at the end is not in the SDK.
#include "../../include/source2/client_gamemovement.h"
#include "include/w193_entity_lookup.h"

extern ConVar move_fall_sound_z; // src: str "move_fall_sound_z", client.dll object 0x11724d0

void CGameMovement::FullWalkMove()
{
    if (!CheckWater()) {
        StartGravity();
    }

    // If we are leaping out of the water, just update the counters.
    if (player->m_flWaterJumpTime) {
        WaterJump();
        TryPlayerMove(NULL, NULL);
        // See if we are still in water?
        CheckWater();
        return;
    }

    // If we are swimming in the water, see if we are nudging against a place we can jump up out
    //  of, and, if so, start out jump.  Otherwise, if we are not moving up, then reset jump timer to 0
    if (player->GetWaterLevel() >= WL_Waist) {
        if (player->GetWaterLevel() == WL_Waist) {
            CheckWaterJump();
        }

        // If we are falling again, then we must not trying to jump out of water any more.
        if (mv->m_vecVelocity[2] < 0 && player->m_flWaterJumpTime) {
            player->m_flWaterJumpTime = 0;
        }

        // Was jump button pressed?
        if (mv->m_nButtons & IN_JUMP) {
            CheckJumpButton();
        } else {
            mv->m_nOldButtons &= ~IN_JUMP;
        }
        Unk_40();

        // Perform regular water movement
        WaterMove();

        // Redetermine position vars
        CategorizePosition();

        // If we are on ground, no downward velocity.
        if (GameEntityFromHandle(player->m_hGroundEntity) != NULL) {
            mv->m_vecVelocity[2] = 0;
        }
    } else {
        // Not fully underwater
        // Was jump button pressed?
        if (mv->m_nButtons & IN_JUMP) {
            CheckJumpButton();
        } else {
            mv->m_nOldButtons &= ~IN_JUMP;
        }
        Unk_40();

        // Fricion is handled before we add in any base velocity. That way, if we are on a conveyor,
        //  we don't slow when standing still, relative to the conveyor.
        C_BaseEntity* pGround = GameEntityFromHandle(player->m_hGroundEntity);
        bool bHardLanding = false;
        if (pGround != NULL) {
            if (mv->m_vecVelocity[2] < move_fall_sound_z.GetFloat()) {
                bHardLanding = true;
            }
            mv->m_vecVelocity[2] = 0.0f;
            SetNetworkedValue(player->m_Local.m_flFallVelocity, 0.0f);
            Friction();
        }

        // Make sure velocity is valid.
        CheckVelocity("FullWalkMovePreMove");

        bool bWalked = false;
        if (GameEntityFromHandle(player->m_hGroundEntity) != NULL) {
            bWalked = Unk_30();
            WalkMove();
        } else {
            AirMove(); // Take into account movement when in air.
        }

        // Set final flags.
        CategorizePosition(bWalked);

        // Make sure velocity is valid.
        CheckVelocity("FullWalkMovePostMove");

        // Add any remaining gravitational component.
        if (!CheckWater()) {
            FinishGravity();
        }

        // If we are on ground, no downward velocity.
        if (GameEntityFromHandle(player->m_hGroundEntity) != NULL) {
            mv->m_vecVelocity[2] = 0;
        }
        CheckFalling();

        if (bHardLanding && player->IsAlive()) {
            Vector vecOrigin = player->m_pGameSceneNode->GetAbsOrigin();
            Unk_63(vecOrigin);
        }
    }

    if ((m_nOldWaterLevel == WL_NotInWater && player->GetWaterLevel() != WL_NotInWater) ||
        (m_nOldWaterLevel != WL_NotInWater && player->GetWaterLevel() == WL_NotInWater)) {
        PlaySwimSound();
    }
}
