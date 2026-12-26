// src: RTTI (.?AVC_BaseCombatWeapon@@ in client.dll); public Source SDK 2013 basecombatweapon_shared.cpp
//      holster weapon if it is currently the owner's active weapon (client.dll:0x7aac40, 310 B).
//      Uses frozen include/w193_entity_lookup.h read-only.
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include "include/w193_entity_lookup.h"

// forceinline: C_BaseCombatWeapon::GetOwner inlined in shipped code (client.dll:0x7aac40, 0x7a8e60).
__forceinline C_BaseCombatCharacter* WeaponOwner_Holster(const C_BaseCombatWeapon* pWeapon) {
    C_BaseEntity* pOwner = GameEntityFromHandle(pWeapon->m_hOwner);
    return pOwner ? static_cast<C_BaseCombatCharacter*>(pOwner->IsVisiblePointTarget()) : nullptr;
}

class C_BaseCombatCharacter_ActiveWeapon : public C_BaseCombatCharacter {
public:
    C_BaseCombatWeapon* CallGetActiveWeapon() {
        typedef C_BaseCombatWeapon* (*Fn)(C_BaseCombatCharacter_ActiveWeapon*);
        return (*reinterpret_cast<Fn* const*>(this))[0x900 / 8](this);
    }
};

class C_BaseCombatWeapon_Holster : public C_BaseCombatWeapon {
public:
    void CallHolster(C_BaseCombatWeapon* pSwitchingTo) {
        typedef void (*Fn)(C_BaseCombatWeapon_Holster*, C_BaseCombatWeapon*);
        (*reinterpret_cast<Fn* const*>(this))[0x940 / 8](this, pSwitchingTo);
    }

    void HolsterIfActive(); // src: guess - holster if owner's active weapon is this (client.dll:0x7aac40, 310 B)
};

// client.dll:0x7aac40 (310 B)
void C_BaseCombatWeapon_Holster::HolsterIfActive() {
    if (WeaponOwner_Holster(this) &&
        static_cast<C_BaseCombatCharacter_ActiveWeapon*>(WeaponOwner_Holster(this))->CallGetActiveWeapon() == this) {
        CallHolster(nullptr);
    }
}