// src: RTTI (.?AVC_BaseCombatWeapon@@ in client.dll); public Source SDK 2013 basecombatweapon_shared.cpp
//      HasSecondaryAmmo (client.dll:0x7a9dc0, 280 B).
//      Uses frozen include/w193_entity_lookup.h and ../../include/source2/ammo_def.h read-only.
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include "include/w193_entity_lookup.h"
#include "../../include/source2/ammo_def.h"

// C_BaseCombatCharacter::GetAmmoCount (Source c_basecombatcharacter.cpp), matching client.dll:0x7a9c90.
inline int GetAmmoCount_SecondaryAmmo(const C_BaseCombatCharacter* pCharacter, int iAmmoIndex) {
    if (iAmmoIndex == -1) {
        return 0;
    }

    if (GetAmmoDef()->MaxCarry(iAmmoIndex) == INFINITE_AMMO) {
        return 999;
    }

    return pCharacter->m_iAmmo[iAmmoIndex];
}

// forceinline: C_BaseCombatWeapon::GetOwner inlined in shipped code (client.dll:0x7a9dc0, 0x7a8e60).
__forceinline C_BaseCombatCharacter* WeaponOwner_SecondaryAmmo(const C_BaseCombatWeapon* pWeapon) {
    C_BaseEntity* pOwner = GameEntityFromHandle(pWeapon->m_hOwner);
    return pOwner ? static_cast<C_BaseCombatCharacter*>(pOwner->IsVisiblePointTarget()) : nullptr;
}

class C_BaseCombatWeapon_SecondaryAmmo : public C_BaseCombatWeapon {
public:
    bool HasSecondaryAmmo(); // client.dll:0x7a9dc0 (280 B)
};

// client.dll:0x7a9dc0 (280 B)
bool C_BaseCombatWeapon_SecondaryAmmo::HasSecondaryAmmo() {
    if (UsesClipsForAmmo2() && m_iClip2 > 0) {
        return true;
    }

    C_BaseCombatCharacter* pOwner = WeaponOwner_SecondaryAmmo(this);
    if (!pOwner) {
        return false;
    }

    if (GetAmmoCount_SecondaryAmmo(pOwner, m_iSecondaryAmmoType) > 0) {
        return true;
    }

    return false;
}