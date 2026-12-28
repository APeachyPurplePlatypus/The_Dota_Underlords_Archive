// src: RTTI CBaseCombatWeapon slot 7; public Source SDK game/shared/basecombatweapon_shared.cpp CBaseCombatWeapon::Spawn
#define GAME_DLL
#include "source2/server_entities.h"
#include "include/collision_trigger_bounds.h"

NETWORK_VAR_CHANGER(CBaseModelEntity, m_flFadeScale)

enum { EFL_USE_PARTITION_WHEN_NOT_SOLID = 1 << 18, EFL_DONTBLOCKLOS = 1 << 25 }; // public Source SDK const.h
enum { WEAPON_PICKUP_BOX_BLOAT = 36 };                                           // guess: name; the number is the public SDK's

void WeaponGiveDefaultAmmo(CBaseCombatWeapon* pWeapon);                       // src: server.dll:0x7c6010
void CollisionProp_UpdateServerPartitionMask(CCollisionProperty* pCollision); // src: server.dll:0x806810

// server.dll:0x7c6a60 (375 B)
void CBaseCombatWeapon::Spawn(const CEntityKeyValues* pKeyValues) {
    CBaseAnimating::Spawn(pKeyValues);
    LoadWeaponData();

    // Weapons won't show up in trace calls if they are being carried...
    m_iEFlags &= ~EFL_USE_PARTITION_WHEN_NOT_SOLID;
    if (GetCollisionProp())
        CollisionProp_UpdateServerPartitionMask(GetCollisionProp());

    SetNetworkVar<CBaseModelEntity_NetworkVar_m_flFadeScale>(m_flFadeScale, 0.0f);
    WeaponGiveDefaultAmmo(this);
    SetModel(GetWorldModel());
    FallInit();

    m_iEFlags |= EFL_DONTBLOCKLOS;

    // Default to non-removeable, because we don't want the
    // game_weapon_manager entity to arbitrarily delete weapons
    m_bRemoveable = false;

    // Bloat the box for player pickup
    CollisionProp_UseTriggerBounds(&m_Collision, true, WEAPON_PICKUP_BOX_BLOAT);
}
