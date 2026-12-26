// src: RTTI .?AVCBaseCombatWeapon@@ slot 264; public Source SDK basecombatweapon_shared.cpp Equip.
#include "source2/server_combat_weapon.h"
#include "source2/server_econ_wearable.h"
#include "source2/server_entity_effects.h"

#define EF_ITEM_BLINK 0x100 // public Source SDK const.h

void Server_CollisionRemoveTrigger(CCollisionProperty* pProp);                        // src: server.dll:0x8065f0; guess: name
void Server_WeaponSetOwner(CBaseCombatWeapon* pWeapon, CBaseCombatCharacter* pOwner); // src: server.dll:0x7c7410; public Source SDK SetOwner

// server.dll:0x7c8920 (642 B)
void CBaseCombatWeapon::Equip(CBaseCombatCharacter* pOwner) {
    // Attach the weapon to an owner
    SetAbsVelocity(g_WearableVecOrigin);
    Server_CollisionRemoveTrigger(&m_Collision);
    Server_WearableFollowEntity(this, pOwner, true);
    Server_WeaponSetOwner(this, pOwner);
    SetOwnerEntity(pOwner);

    // Break any constraint I might have to the world.
    RemoveEffects(this, EF_ITEM_BLINK);

    m_flNextPrimaryAttack = CurTime();
    m_flNextSecondaryAttack = CurTime();
    Server_WearableDisableCollision(&m_Collision);
    m_pfnTouch = nullptr;
    Entity_SetThink(this, nullptr, 0.0f, ThinkContextToken(), nullptr);
    VPhysicsDestroyObject();

    if (!pOwner->IsPlayer()) {
        // Make the weapon ready as soon as any NPC picks it up.
        m_flNextPrimaryAttack = CurTime();
        m_flNextSecondaryAttack = CurTime();
        SetModel(GetWorldModel());
    }
}
