// src: RTTI .?AVC_BaseCombatWeapon@@ slot 271; Source SDK game/shared/basecombatweapon_shared.cpp HasAmmo; twin of server.dll:0x7c7540
#include "include/w193_entity_lookup.h"
#include "../../include/source2/ammo_def.h"

enum { ITEM_FLAG_SELECTONEMPTY = 1 << 0 }; // public Source SDK shareddefs.h

// src: public Source SDK basecombatcharacter.cpp GetAmmoCount
inline int AmmoCount(const C_BaseCombatCharacter* pCharacter, int nAmmoIndex) {
    if (nAmmoIndex == -1)
        return 0;
    if (GetAmmoDef()->MaxCarry(nAmmoIndex) == INFINITE_AMMO)
        return 999;
    return pCharacter->m_iAmmo[nAmmoIndex];
}

// src: public Source SDK basecombatweapon_shared.cpp GetOwner; slot 154 is the client's combat character cast
inline C_BaseEntity* WeaponOwner(const C_BaseCombatWeapon* pWeapon) {
    C_BaseEntity* pOwner = GameEntityFromHandle(pWeapon->m_hOwner);
    return pOwner ? static_cast<C_BaseEntity*>(pOwner->IsVisiblePointTarget()) : nullptr;
}

// client.dll:0x7a8860 (445 B)
bool C_BaseCombatWeapon::HasAmmo() {
    // Weapons with no ammo types can always be selected
    if (m_iPrimaryAmmoType == -1 && m_iSecondaryAmmoType == -1)
        return true;
    if (GetWeaponFlags() & ITEM_FLAG_SELECTONEMPTY)
        return true;

    C_BasePlayer* pPlayer = ToBasePlayer(WeaponOwner(this));
    if (!pPlayer)
        return false;
    return m_iClip1 > 0 || AmmoCount(pPlayer, m_iPrimaryAmmoType) || m_iClip2 > 0 || AmmoCount(pPlayer, m_iSecondaryAmmoType);
}
