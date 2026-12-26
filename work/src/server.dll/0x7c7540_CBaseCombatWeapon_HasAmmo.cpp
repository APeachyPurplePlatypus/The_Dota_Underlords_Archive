// src: RTTI .?AVCBaseCombatWeapon@@ slot 270; Source SDK game/shared/basecombatweapon_shared.cpp HasAmmo.
#include "source2/server_entity_handle_lookup.h"
#include "source2/ammo_def.h"

enum { ITEM_FLAG_SELECTONEMPTY = 1 << 0 }; // public Source SDK shareddefs.h

// src: public Source SDK basecombatcharacter.cpp GetAmmoCount
inline int AmmoCount(const CBaseCombatCharacter* pCharacter, int nAmmoIndex) {
    if (nAmmoIndex == -1)
        return 0;
    if (GetAmmoDef()->MaxCarry(nAmmoIndex) == INFINITE_AMMO)
        return 999;
    return pCharacter->m_iAmmo[nAmmoIndex];
}

// src: public Source SDK util.h ToBasePlayer
inline CBasePlayer* ToBasePlayer(CBaseEntity* pEntity) {
    if (!pEntity || !pEntity->IsPlayer())
        return nullptr;
    return static_cast<CBasePlayer*>(pEntity);
}

// src: public Source SDK basecombatweapon_shared.cpp GetOwner
inline CBaseCombatCharacter* WeaponOwner(const CBaseCombatWeapon* pWeapon) {
    CBaseEntity* pOwner = EntitySystemInstance(EntitySystemHandle(pWeapon->m_hOwner));
    return pOwner ? pOwner->MyCombatCharacterPointer() : nullptr;
}

// server.dll:0x7c7540 (445 B)
bool CBaseCombatWeapon::HasAmmo() {
    // Weapons with no ammo types can always be selected
    if (m_iPrimaryAmmoType == -1 && m_iSecondaryAmmoType == -1)
        return true;
    if (GetWeaponFlags() & ITEM_FLAG_SELECTONEMPTY)
        return true;

    CBasePlayer* pPlayer = ToBasePlayer(WeaponOwner(this));
    if (!pPlayer)
        return false;
    return m_iClip1 > 0 || AmmoCount(pPlayer, m_iPrimaryAmmoType) || m_iClip2 > 0 || AmmoCount(pPlayer, m_iSecondaryAmmoType);
}
