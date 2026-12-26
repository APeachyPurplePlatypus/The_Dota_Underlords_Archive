// src: RTTI (.?AVC_BasePlayer@@ in client.dll); public Source SDK 2013 basecombatcharacter_shared.cpp
//      switch to m_hLastWeapon if active weapon is absent or can holster (client.dll:0x7b2b50, 322 B).
//      Uses frozen include/w193_entity_lookup.h read-only.
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast /Iwork/include

#include "include/w193_entity_lookup.h"

class C_BaseCombatWeapon_CanHolster : public C_BaseCombatWeapon {
public:
    bool CallCanHolster() {
        typedef bool (*Fn)(C_BaseCombatWeapon_CanHolster*);
        return (*reinterpret_cast<Fn* const*>(this))[0x910 / 8](this);
    }
};

class C_BasePlayer_SwitchLast : public C_BasePlayer {
public:
    C_BaseCombatWeapon* CallGetActiveWeapon() {
        typedef C_BaseCombatWeapon* (*Fn)(C_BasePlayer_SwitchLast*);
        return (*reinterpret_cast<Fn* const*>(this))[0x900 / 8](this);
    }

    void CallWeaponSwitch(C_BaseCombatWeapon* pWeapon) {
        typedef void (*Fn)(C_BasePlayer_SwitchLast*, C_BaseCombatWeapon*);
        (*reinterpret_cast<Fn* const*>(this))[0xb50 / 8](this, pWeapon);
    }

    void SwitchToLastWeapon(); // src: guess - switch to m_hLastWeapon if active weapon can holster (client.dll:0x7b2b50, 322 B)
};

// client.dll:0x7b2b50 (322 B)
void C_BasePlayer_SwitchLast::SwitchToLastWeapon() {
    if (GameEntityFromHandle(m_hLastWeapon) &&
        (!CallGetActiveWeapon() || static_cast<C_BaseCombatWeapon_CanHolster*>(CallGetActiveWeapon())->CallCanHolster())) {
        CallWeaponSwitch(static_cast<C_BaseCombatWeapon*>(GameEntityFromHandle(m_hLastWeapon)));
    }
}