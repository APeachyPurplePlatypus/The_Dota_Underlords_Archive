// src: RTTI (.?AVC_BaseCombatWeapon@@ in client.dll); public Source SDK 2013 basecombatweapon_shared.cpp
//      ShouldDisplayReloadHUDHint (client.dll:0x7a8e60, 358 B).
//      Uses frozen include/w193_entity_lookup.h and ../../include/source2/ammo_def.h read-only.
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include "include/w193_entity_lookup.h"
#include "../../include/source2/ammo_def.h"

// C_BaseCombatCharacter::GetAmmoCount (Source c_basecombatcharacter.cpp), matching client.dll:0x7a9c90.
inline int GetAmmoCount_ReloadHint(const C_BaseCombatCharacter* pCharacter, int iAmmoIndex) {
    if (iAmmoIndex == -1) {
        return 0;
    }

    if (GetAmmoDef()->MaxCarry(iAmmoIndex) == INFINITE_AMMO) {
        return 999;
    }

    return pCharacter->m_iAmmo[iAmmoIndex];
}

// forceinline: C_BaseCombatWeapon::GetOwner inlined in shipped code (client.dll:0x7a8e60, 0x7a9c90).
__forceinline C_BaseCombatCharacter* WeaponOwner_ReloadHint(const C_BaseCombatWeapon* pWeapon) {
    C_BaseEntity* pOwner = GameEntityFromHandle(pWeapon->m_hOwner);
    return pOwner ? static_cast<C_BaseCombatCharacter*>(pOwner->IsVisiblePointTarget()) : nullptr;
}

// Minimal local derived view declaring the virtual slots used by ShouldDisplayReloadHUDHint
// without modifying frozen work/include/source2/client_entities.h.
class C_ReloadHintOwner : public C_BaseCombatCharacter {
public:
    bool CallIsAlive() {
        typedef bool (*Fn)(C_ReloadHintOwner*);
        return (*reinterpret_cast<Fn* const*>(this))[0x4a0 / 8](this);
    }
};

class C_BaseCombatWeapon_ReloadHint : public C_BaseCombatWeapon {
public:
    int GetMaxClip1() {
        typedef int (*Fn)(C_BaseCombatWeapon_ReloadHint*);
        return (*reinterpret_cast<Fn* const*>(this))[0xaf8 / 8](this);
    }

    bool ShouldDisplayReloadHUDHint(); // client.dll:0x7a8e60 (358 B)
};

// client.dll:0x7a8e60 (358 B)
bool C_BaseCombatWeapon_ReloadHint::ShouldDisplayReloadHUDHint() {
    if (m_iReloadHudHintCount >= 1) {
        return false;
    }

    C_BaseCombatCharacter* pOwner = WeaponOwner_ReloadHint(this);
    if (!pOwner) {
        return false;
    }

    if (!static_cast<C_ReloadHintOwner*>(pOwner)->CallIsAlive()) {
        return false;
    }

    if (!UsesClipsForAmmo1()) {
        return false;
    }

    if (m_iClip1 >= (GetMaxClip1() / 2)) {
        return false;
    }

    if (GetAmmoCount_ReloadHint(pOwner, m_iPrimaryAmmoType) > 0) {
        return true;
    }

    return false;
}