// src: RTTI .?AVC_BaseCombatCharacter@@; schema C_BaseCombatCharacter (m_hMyWeapons +0xae0/+0xae8)
// Area: game | Canonical recipe: 14.29.30148 --profile valve -- /Ob3 /fp:fast /Iwork/include
#define CLIENT_DLL
#include "include/w193_entity_lookup.h"

class C_BaseCombatWeapon_Slot : public C_BaseCombatWeapon {
public:
    int GetWeaponSlot() {
        typedef int (*Fn)(C_BaseCombatWeapon_Slot*);
        return (*reinterpret_cast<Fn* const*>(this))[0xb38 / 8](this);
    }
};

class C_BaseCombatCharacter_SlotLookup : public C_BaseCombatCharacter {
public:
    C_BaseCombatWeapon_Slot* GetWeaponAt(int i) const {
        const CBaseHandle* pWeapons = reinterpret_cast<const CBaseHandle*>(m_hMyWeapons.m_Memory.m_pMemory);
        return static_cast<C_BaseCombatWeapon_Slot*>(EntityFromHandle(pWeapons[i]));
    }
    // src: guess - finds weapon matching virtual int at vtbl+0xb38 (client.dll:0x7a5a20, 264 B)
    C_BaseCombatWeapon* Weapon_FindBySlot(int nSlot) const;
};

// client.dll:0x7a5a20 (264 B)
C_BaseCombatWeapon* C_BaseCombatCharacter_SlotLookup::Weapon_FindBySlot(int nSlot) const {
    for (int i = 0; i < m_hMyWeapons.m_Size; ++i) {
        C_BaseCombatWeapon_Slot* pWeapon = GetWeaponAt(i);
        if (pWeapon && pWeapon->GetWeaponSlot() == nSlot) {
            return GetWeaponAt(i);
        }
    }
    return nullptr;
}