// src: RTTI .?AVCBasePlayer@@ slot 324; Source SDK game/server/basecombatcharacter.cpp Weapon_EquipAmmoOnly.
#define GAME_DLL
#include "source2/server_entity_handle_lookup.h"

bool EntityIdentityNameMatches(CEntityIdentity* pIdentity, const char* pszClassName); // src: server.dll:0xb152f0 (public Source SDK CBaseEntity::ClassMatches)

inline CBaseCombatWeapon* MyWeapon(const CBaseCombatCharacter* pCharacter, int i) {
    return static_cast<CBaseCombatWeapon*>(EntityInstanceFromHandle(g_pEntityList, pCharacter->m_hMyWeapons[i]));
}

// server.dll:0x7be8e0 (495 B)
bool CBaseCombatCharacter::Weapon_EquipAmmoOnly(CBaseCombatWeapon* pWeapon) {
    // Check for duplicates
    for (int i = 0; i < m_hMyWeapons.Count(); i++) {
        CBaseCombatWeapon* pOwned = MyWeapon(this, i);
        if (pOwned && EntityIdentityNameMatches(pOwned->m_pEntity, pWeapon->m_pEntity->GetClassname())) {
            // Just give the ammo from the clip
            int primaryGiven = pWeapon->UsesClipsForAmmo1() ? pWeapon->m_iClip1 : pWeapon->m_iPrimaryAmmoCount;
            int secondaryGiven = pWeapon->UsesClipsForAmmo2() ? pWeapon->m_iClip2 : pWeapon->m_iSecondaryAmmoCount;

            int takenPrimary = GiveAmmo(primaryGiven, pWeapon->m_iPrimaryAmmoType, false);
            int takenSecondary = GiveAmmo(secondaryGiven, pWeapon->m_iSecondaryAmmoType, false);

            if (pWeapon->UsesClipsForAmmo1())
                pWeapon->m_iClip1 = pWeapon->m_iClip1 - takenPrimary;
            else
                pWeapon->m_iPrimaryAmmoCount -= takenPrimary;

            if (pWeapon->UsesClipsForAmmo2())
                pWeapon->m_iClip2 = pWeapon->m_iClip2 - takenSecondary;
            else
                pWeapon->m_iSecondaryAmmoCount -= takenSecondary;

            // Only succeed if we've taken ammo from the weapon
            return takenPrimary > 0 || takenSecondary > 0;
        }
    }
    return false;
}
