// src: RTTI .?AVC_DAC_Wearable@@; guess: name. The steps are those of the public SDK CEconWearable::Equip, but slot 296 (Equip) is another function; server twin server.dll:0x9dbe50 has the same steps. Caller client.dll:0x6219c7.
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w193_entity_lookup.h"
#include "../../include/source2/client_dac_wearable.h"
#include "../../include/source2/entity_handle_parts.h"

enum { FCOLLISION_FUNC_ENABLE_TOUCH_PERSISTS = 1 << 5 }; // public Source 2 SDK const.h; guess: the same value in this build

// guess: name (server twin 0x9dbe50 calls it out of line)
static inline void DisableCollisionFunction(CCollisionProperty* pCollision, int nFunction) {
    auto& mask = pCollision->m_collisionAttribute.m_nCollisionFunctionMask.m_Value;
    if (mask & nFunction) {
        mask &= ~nFunction;
        static_cast<C_BaseEntity*>(pCollision->m_pOuter)->CollisionRulesChanged();
    }
}

static inline void SetOwnerEntity(C_BaseEntity* pThis, C_BaseEntity* pOwner) {
    if (EntityFromHandle(pThis->m_hOwnerEntity) != pOwner)
        SetHandlePartsFromEntity(pThis->m_hOwnerEntity, pOwner);
}

// client.dll:0x6325f0 (280 B)
void C_DAC_Wearable::AttachToOwner(C_BaseEntity* pOwner) {
    DisableCollisionFunction(&m_Collision, FCOLLISION_FUNC_ENABLE_TOUCH_PERSISTS);
    m_pfnTouch = nullptr;
    SetAbsVelocity(vec3_origin);
    FollowOwner(pOwner);
    SetOwnerEntity(this, pOwner);
    ReapplyProvision();
    ChangeTeam(pOwner->m_iTeamNum);
}
