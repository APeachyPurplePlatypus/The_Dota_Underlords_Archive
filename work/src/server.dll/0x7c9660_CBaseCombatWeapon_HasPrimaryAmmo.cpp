// src: RTTI .?AVCBaseCombatWeapon@@ slot 287; Source SDK game/shared/basecombatweapon_shared.cpp HasPrimaryAmmo; twin of
//      client.dll:0x7a9c90
#include "source2/server_entity_handle_lookup.h"
#include "source2/ammo_def.h"

// src: public Source SDK basecombatcharacter.cpp GetAmmoCount
inline int AmmoCount(const CBaseCombatCharacter* pCharacter, int nAmmoIndex) {
    if (nAmmoIndex == -1)
        return 0;
    if (GetAmmoDef()->MaxCarry(nAmmoIndex) == INFINITE_AMMO)
        return 999;
    return pCharacter->m_iAmmo[nAmmoIndex];
}

// src: public Source SDK basecombatweapon_shared.cpp GetOwner
inline CBaseCombatCharacter* WeaponOwner(const CBaseCombatWeapon* pWeapon) {
    CBaseEntity* pOwner = EntitySystemInstance(EntitySystemHandle(pWeapon->m_hOwner));
    return pOwner ? pOwner->MyCombatCharacterPointer() : nullptr;
}

// server.dll:0x7c9660 (298 B)
bool CBaseCombatWeapon::HasPrimaryAmmo() {
    // If I use a clip, and have some ammo in it, then I have ammo
    if (UsesClipsForAmmo1()) {
        if (m_iClip1 > 0)
            return true;
    }

    // Otherwise, I have ammo if I have some in my ammo counts
    CBaseCombatCharacter* pOwner = WeaponOwner(this);
    if (pOwner) {
        if (AmmoCount(pOwner, m_iPrimaryAmmoType) > 0)
            return true;
    } else {
        // No owner, so return how much primary ammo I have along with me
        if (m_iPrimaryAmmoCount > 0)
            return true;
    }

    return false;
}
