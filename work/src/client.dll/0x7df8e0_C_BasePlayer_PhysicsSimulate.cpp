// src: public Source SDK 2013 game/client/c_baseplayer.cpp C_BasePlayer::PhysicsSimulate; vtable 0xe60fb0 slot 127.
#include "../../include/source2/client_gamemovement.h"
#include "../../include/source2/client_entities.h"
#include "../../include/source2/client_move_helper.h"
#include "../../include/source2/client_prediction.h"
#include "../../include/source2/game_physics_query.h"

extern CPrediction g_Prediction; // src: client.dll:0x10aead0 (RTTI .?AVCPrediction@@)
inline IPrediction* Prediction() { return &g_Prediction; }

enum { FL_FROZEN = 1 << 5 };

// public SDK CBaseEntity::GetMoveParent: here the entity of the parent scene node
static inline C_BaseEntity* GetMoveParent(C_BaseEntity* pEntity) {
    CGameSceneNode* pParent = pEntity->m_pGameSceneNode->m_pParent;
    return pParent ? static_cast<C_BaseEntity*>(pParent->m_pOwner) : nullptr;
}

// client.dll:0x7df8e0 (320 B)
void C_BasePlayer::PhysicsSimulate() {
    if (m_CBodyComponent) {
        CSkeletonInstance* pSkeleton = static_cast<CSkeletonInstance*>(m_CBodyComponent->m_pSceneNode->GetSkeletonForAnim());
        if (pSkeleton) {
            IPhysAggregateInstance* pAggregate = pSkeleton->m_modelState.m_pVPhysicsAggregate;
            if (pAggregate && pAggregate->GetPartCount() > 0) {
                if (IPhysicsBody* pBody = pAggregate->GetPart(0))
                    pBody->PbSlot202();
            }
        }
    }

    // If we've got a moveparent, we must simulate that first.
    C_BaseEntity* pMoveParent = GetMoveParent(this);
    if (pMoveParent)
        pMoveParent->PhysicsSimulate();

    // Make sure not to simulate this guy twice per frame
    if (m_nSimulationTick == g_pClientGlobalVars->m_nTickCount)
        return;
    m_nSimulationTick = g_pClientGlobalVars->m_nTickCount;

    if (!IsPlayer() || !m_bIsLocalPlayer)
        return;

    C_CommandContext* ctx = &m_CommandContext;
    if (!ctx->needsprocessing)
        return;
    ctx->needsprocessing = false;

    // Handle FL_FROZEN.
    if (m_fFlags & FL_FROZEN) {
        ctx->cmd.forwardmove = 0;
        ctx->cmd.sidemove = 0;
        ctx->cmd.upmove = 0;
        ctx->cmd.buttons = 0;
        ctx->cmd.impulse = 0;
    }

    // Run the next command
    MoveHelper()->SetHost(this);
    Prediction()->RunCommand(this, &ctx->cmd, MoveHelper());
    MoveHelper()->SetHost(nullptr);
}
