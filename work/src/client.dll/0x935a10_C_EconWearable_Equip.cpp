// src: RTTI .?AVC_EconWearable@@ (client.dll vtable 0xeb9518); public SDK econ_wearable.cpp, c_basecombatcharacter.cpp.
//   RemoveFrom (0x935a10, slot 294; guess: name), Equip (0x935bb0, slot 296).
#define SOURCE2_NO_GLOBAL_NEW
#include "include/w193_entity_lookup.h"
#include "../../include/source2/client_think_list.h"
#include "../../include/source2/entity_handle_parts.h"
#include "../../include/source2/tier1/utlvector.h"

extern void Npc_ClientThinkThunk(); // src: client.dll:0x08fbfc

enum { FCOLLISION_FUNC_ENABLE_TOUCH_PERSISTS = 1 << 5 }; // public Source 2 SDK const.h; guess: the same value in this build

// guess: name; the shipped RemoveFrom has it expanded, with its own copy of the two checks.
static inline void RemoveWearable(C_BaseCombatCharacter* pCharacter, C_EconWearable* pItem, bool bDelete) {
    if (!pCharacter->IsEntityInterpolating() || !pItem->IsEntityInterpolating()) {
        return;
    }
    CUtlVector<CBaseHandle>& wearables = pCharacter->m_hMyWearables;
    for (int i = wearables.Count() - 1; i >= 0; --i) {
        C_BaseEntity* pWearable = EntityFromHandle(wearables[i]);
        if (pWearable == pItem) {
            pItem->UnEquip(pCharacter);
            g_ClientThinkList.SetNextClientThink(pWearable->GetEntityHandle(), {}, &Npc_ClientThinkThunk, -1.0f);
            if (bDelete) {
                UTIL_Remove(pWearable);
            }
            wearables.Remove(i);
            break;
        }
    }
}

// client.dll:0x935a10 (412 B)
void C_EconWearable::RemoveFrom(C_BaseEntity* pOwner, bool bDelete) {
    if (!pOwner) {
        return;
    }
    C_BaseCombatCharacter* pCharacter = static_cast<C_BaseCombatCharacter*>(pOwner->IsVisiblePointTarget());
    if (pCharacter && pCharacter->IsEntityInterpolating() && IsEntityInterpolating()) {
        RemoveWearable(pCharacter, this, bDelete);
    }
}

// guess: name (the server has it out of line, server.dll:0x804e80)
inline void DisableCollisionFunction(CCollisionProperty* pCollision, int nFunction) {
    auto& mask = pCollision->m_collisionAttribute.m_nCollisionFunctionMask.m_Value;
    if (mask & nFunction) {
        mask &= ~nFunction;
        static_cast<C_BaseEntity*>(pCollision->m_pOuter)->CollisionRulesChanged();
    }
}

inline void SetOwnerEntity(C_BaseEntity* pThis, C_BaseEntity* pOwner) {
    if (EntityFromHandle(pThis->m_hOwnerEntity) != pOwner) {
        SetHandlePartsFromEntity(pThis->m_hOwnerEntity, pOwner);
    }
}

// client.dll:0x935bb0 (355 B)
void C_EconWearable::Equip(C_BaseEntity* pOwner) {
    if (!CanEquip(pOwner)) {
        RemoveFrom(pOwner, true);
        return;
    }
    DisableCollisionFunction(&m_Collision, FCOLLISION_FUNC_ENABLE_TOUCH_PERSISTS);
    m_pfnTouch = nullptr;
    SetAbsVelocity(vec3_origin);
    FollowOwner(pOwner);
    SetOwnerEntity(this, pOwner);
    ReapplyProvision();
    ChangeTeam(pOwner->m_iTeamNum);
    if (IsEntityInterpolating()) {
        UpdateBodygroups(static_cast<C_BaseCombatCharacter*>(pOwner), 1);
    }
}
