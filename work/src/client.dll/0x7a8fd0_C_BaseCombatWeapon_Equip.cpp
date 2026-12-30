// src: RTTI .?AVC_BaseCombatWeapon@@ slot 265 (+0x848); public Source SDK game/shared/basecombatweapon_shared.cpp CBaseCombatWeapon::Equip.
#include "source2/client_collision_attribute_change.h"
#include "source2/client_entities.h"
#include "source2/client_entity_handle_lookup.h"
#include "source2/client_entity_think.h"

enum {
    COLLISION_GROUP_WEAPON = 4, // public Source SDK const.h
    EF_ITEM_BLINK = 0x100,      // public Source SDK const.h
    FCOLLISION_FUNC_ENABLE_TOUCH = 0x20,
};

// client.dll:0x7a8fd0 (886 B)
void C_BaseCombatWeapon::Equip(C_BaseCombatCharacter* pOwner) {
    SetAbsVelocity(vec3_origin);
    CollisionProp_SetCollisionGroup(&m_Collision, COLLISION_GROUP_WEAPON);
    FollowEntity(pOwner);

    if (ClientEntityFromHandle(m_hOwner) != pOwner) {
        SetHandlePartsFromEntity(m_hOwner, pOwner);
    }
    OnShadowEffectChanged();

    if (ClientEntityFromHandle(m_hOwnerEntity) != pOwner) {
        SetHandlePartsFromEntity(m_hOwnerEntity, pOwner);
    }

    RemoveEffects(EF_ITEM_BLINK);

    float flCurTime = ReadClientCurTime();
    if (m_flNextPrimaryAttack != flCurTime) {
        m_flNextPrimaryAttack = flCurTime;
    }
    flCurTime = ReadClientCurTime();
    if (m_flNextSecondaryAttack != flCurTime) {
        m_flNextSecondaryAttack = flCurTime;
    }

    CollisionProp_RemoveFunctionMask(&m_Collision, FCOLLISION_FUNC_ENABLE_TOUCH);
    m_pfnTouch = nullptr;
    Entity_SetThink(this, nullptr, 0.0f, CUtlStringToken(), nullptr);

    if (!pOwner->IsPlayer()) {
        flCurTime = ReadClientCurTime();
        if (m_flNextPrimaryAttack != flCurTime) {
            m_flNextPrimaryAttack = flCurTime;
        }
        flCurTime = ReadClientCurTime();
        if (m_flNextSecondaryAttack != flCurTime) {
            m_flNextSecondaryAttack = flCurTime;
        }
        SetModel(GetWorldModel());
    }
}
