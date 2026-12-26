// src: RTTI .?AVCBasePlayer@@ slot 320; public Source SDK game/server/basecombatcharacter.cpp Weapon_GetSlot.
#include "source2/server_entity_handle_lookup.h"

inline CBaseCombatWeapon* MyWeapon(const CBaseCombatCharacter* pCharacter, int i) {
    return static_cast<CBaseCombatWeapon*>(EntityInstanceFromHandle(g_pEntityList, pCharacter->m_hMyWeapons[i]));
}

// server.dll:0x7c3380 (264 B)
CBaseCombatWeapon* CBaseCombatCharacter::Weapon_GetSlot(int slot) const {
    for (int i = 0; i < m_hMyWeapons.Count(); i++) {
        CBaseCombatWeapon* pWeapon = MyWeapon(this, i);
        if (pWeapon && pWeapon->GetSlot() == slot)
            return MyWeapon(this, i);
    }
    return nullptr;
}
