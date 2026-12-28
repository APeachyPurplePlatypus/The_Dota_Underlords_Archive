// src: public Source SDK game/shared/gamemovement.cpp CGameMovement::SetGroundEntity; RTTI .?AVCDCGGameMovement@@
//      (vtable server.dll:0xe0a2b0) slot 80. The client twin is client.dll:0x85e0a0.
#include "source2/server_gamemovement.h"
#include "source2/client_move_helper.h"
#include "source2/game_entity_of_handle.h"
#include "source2/networkvar_set_reference.h"
#include "source2/mathlib/vector_compare.h"

enum { EFL_DIRTY_ABSVELOCITY = 1 << 12 }; // public Source SDK const.h

NETWORK_VAR_CHANGER_PATH_FIRST(CBaseEntity, m_vecBaseVelocity)

// src: public Source SDK baseentity.h CBaseEntity::GetAbsVelocity
static inline const Vector& GetAbsVelocity(CBaseEntity* pEntity)
{
    if (pEntity->IsEFlagSet(EFL_DIRTY_ABSVELOCITY))
        pEntity->CalcAbsoluteVelocity();
    return pEntity->m_vecAbsVelocity;
}

// server.dll:0x858290 (743 B)
void CGameMovement::SetGroundEntity(trace_t* pm)
{
    CBaseEntity* newGround = pm ? static_cast<CBaseEntity*>(pm->m_pEnt) : nullptr;

    CBaseEntity* oldGround = GameEntityOfHandle<CBaseEntity>(player->m_hGroundEntity);
    Vector vecBaseVelocity = player->m_vecBaseVelocity;

    if (!oldGround && newGround) {
        // Subtract ground velocity at instant we hit ground jumping
        vecBaseVelocity -= GetAbsVelocity(newGround);
        vecBaseVelocity.z = GetAbsVelocity(newGround).z;
    } else if (oldGround && !newGround) {
        // Add in ground velocity at instant we started jumping
        vecBaseVelocity += GetAbsVelocity(oldGround);
        vecBaseVelocity.z = GetAbsVelocity(oldGround).z;
    }

    SetNetworkVarByReference<CBaseEntity_NetworkVar_m_vecBaseVelocity>(player->m_vecBaseVelocity, vecBaseVelocity);
    player->SetGroundEntity(newGround);

    // If we are on something...
    if (newGround) {
        CategorizeGroundSurface(*pm);

        // Then we are not in water jump sequence
        player->m_flWaterJumpTime = 0;

        // Standing on an entity other than the world, so signal that we are touching something.
        if (!pm->DidHitWorld())
            MoveHelper()->AddToTouched(pm, &mv->m_vecVelocity);

        MoveHelper()->SetGroundNormal(pm->m_vHitNormal);
    } else {
        m_vecGroundNormal.Init(0.0f, 0.0f, 1.0f);
    }
}
