// src: RTTI .?AVCDCGGameMovement@@ slot 80 = CGameMovement::SetGroundEntity (client.dll:0x85e0a0, 640 B).
//      Body: public Source SDK 2013 game/shared/gamemovement.cpp
#include "source2/client_gamemovement.h"
#include "source2/game_entity_of_handle.h"
#include "source2/client_move_helper.h"
#include "source2/mathlib/vector_compare.h"

// C_BaseEntity::SetGroundEntity (public SDK name); client_entities.h does not declare it yet.
extern void SetGroundEntity(C_BaseEntity* pEntity, C_BaseEntity* pGround); // src: client.dll:0x8733d0

// C_BaseEntity::GetAbsVelocity (public SDK): brings the absolute velocity up to date, then reads it.
static inline const Vector& GetAbsVelocity(C_BaseEntity* pEntity)
{
    pEntity->CalcAbsoluteVelocity();
    return pEntity->m_vecAbsVelocity;
}

void CGameMovement::SetGroundEntity(trace_t* pm)
{
    C_BaseEntity* newGround = pm ? static_cast<C_BaseEntity*>(pm->m_pEnt) : NULL;

    C_BaseEntity* oldGround = GameEntityOfHandle<C_BaseEntity>(player->m_hGroundEntity);
    Vector vecBaseVelocity = player->GetBaseVelocity();

    if (!oldGround && newGround) {
        // Subtract ground velocity at instant we hit ground jumping
        vecBaseVelocity -= GetAbsVelocity(newGround);
        vecBaseVelocity.z = GetAbsVelocity(newGround).z;
    } else if (oldGround && !newGround) {
        // Add in ground velocity at instant we started jumping
        vecBaseVelocity += GetAbsVelocity(oldGround);
        vecBaseVelocity.z = GetAbsVelocity(oldGround).z;
    }

    player->SetBaseVelocity(vecBaseVelocity);
    ::SetGroundEntity(player, newGround);

    // If we are on something...
    if (newGround) {
        CategorizeGroundSurface(*pm);

        // Then we are not in water jump sequence
        player->m_flWaterJumpTime = 0;

        // Standing on an entity other than the world, so signal that we are touching something.
        if (!pm->DidHitWorld()) {
            MoveHelper()->AddToTouched(pm, &mv->m_vecVelocity);
        }

        MoveHelper()->SetGroundNormal(pm->m_vHitNormal);
    } else {
        m_vecGroundNormal.Init(0.0f, 0.0f, 1.0f);
    }
}
