// src: public Source SDK game/server/player.cpp CBasePlayer::BumpWeapon; slot 486 of the player vtables
#define GAME_DLL
#include "source2/server_entities.h"
#include "source2/server_entity_effects.h"
#include "source2/server_combat_weapon.h"
#include "source2/server_collision_attribute_change.h"
#include "source2/entity_io.h"

extern ConVar hl2_episodic;  // src: server.dll:0x1276c10, str "hl2_episodic"
extern int gEvilImpulse101;  // src: server.dll:0x126e698; set while impulse 101 gives everything
bool UTIL_ItemCanBeTouchedByPlayer(CBaseEntity* pItem, CBasePlayer* pPlayer); // server.dll:0x8734e0

enum { FL_NOTARGET = 1 << 15 };             // public Source SDK const.h, one bit lower in this build
const uint64_t MASK_SOLID = 0x83001;        // public Source SDK bspflags.h; guess: value of this build from the trace calls

inline void UTIL_Remove(CBaseEntity* pEntity) { FUN_00b2b7e0(g_pGameEntitySystem, pEntity); }

// server.dll:0x8ee350 (769 B)
bool CBasePlayer::BumpWeapon(CBaseCombatWeapon* pWeapon) {
    CBaseCombatCharacter* pOwner = pWeapon->GetOwner();

    // Can I have this weapon type?
    if (m_bPreventWeaponPickup)
        return false;

    if (pOwner || !Weapon_CanUse(pWeapon) || !g_pGameRules->CanHavePlayerItem(this, pWeapon)) {
        if (gEvilImpulse101)
            UTIL_Remove(pWeapon);
        return false;
    }

    // Act differently in the episodes
    if (hl2_episodic.GetBool()) {
        // Don't let the player touch the item unless unobstructed
        if (!UTIL_ItemCanBeTouchedByPlayer(pWeapon, this) && !gEvilImpulse101)
            return false;
    } else {
        // Don't let the player fetch weapons through walls
        if (!pWeapon->FVisible(this, MASK_SOLID, nullptr) && !(m_fFlags & FL_NOTARGET))
            return false;
    }

    // If I already have it just take the ammo
    if (Weapon_OwnsThisType(pWeapon->m_pEntity->GetClassname(), pWeapon->GetSubType())) {
        if (Weapon_EquipAmmoOnly(pWeapon)) {
            // Only remove me if I have no ammo left
            if (pWeapon->HasPrimaryAmmo())
                return false;
            UTIL_Remove(pWeapon);
            return true;
        } else {
            return false;
        }
    }
    // Otherwise take the weapon
    else {
        pWeapon->CheckRespawn();
        CollisionProp_RemoveFunctionMask(&pWeapon->m_Collision, COLLISION_FUNCTION_MASK_DEFAULT);
        AddEffects(pWeapon, EF_NODRAW);
        Weapon_Equip(pWeapon);
        if (IsInAVehicle())
            pWeapon->Holster(nullptr);
        return true;
    }
}
