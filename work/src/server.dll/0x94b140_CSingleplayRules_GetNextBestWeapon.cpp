// src: public Source SDK game/shared/singleplay_gamerules.cpp CSingleplayRules::GetNextBestWeapon; slot 33 of the CDACGameRules vtable.
#include "source2/server_combat_weapon.h"
#include "source2/server_entity_handle_lookup.h"
#include "source2/server_singleplay_rules.h"

inline CBaseCombatWeapon* MyWeapon(const CBaseCombatCharacter* pCharacter, int i) {
    return static_cast<CBaseCombatWeapon*>(EntityInstanceFromHandle(g_pEntityList, pCharacter->m_hMyWeapons[i]));
}

// server.dll:0x94b140 (473 B)
CBaseCombatWeapon* CSingleplayRules::GetNextBestWeapon(CBaseCombatCharacter* pPlayer, CBaseCombatWeapon* pCurrentWeapon) {
    if (pCurrentWeapon && !pCurrentWeapon->AllowsAutoSwitchFrom())
        return nullptr;

    CBaseCombatWeapon* pBestWeapon = nullptr;
    int iBestWeight = -1;

    // Search for the best weapon to use next based on its weight
    for (int i = 0; i < pPlayer->m_hMyWeapons.Count(); ++i) {
        CBaseCombatWeapon* pWeapon = MyWeapon(pPlayer, i);
        if (!pWeapon)
            continue;

        // If we have an active weapon and this weapon doesn't allow autoswitching away from another weapon, skip it.
        if (pCurrentWeapon && !pWeapon->AllowsAutoSwitchTo())
            continue;

        // Must be eligible for switching to.
        if (!pPlayer->Weapon_CanSwitchTo(pWeapon))
            continue;

        // Must be of higher quality.
        if (pWeapon->GetWeight() <= iBestWeight)
            continue;

        // We must have primary ammo
        if (pWeapon->UsesClipsForAmmo1() && pWeapon->m_iClip1 <= 0 && !pPlayer->GetAmmoCount(pWeapon->GetPrimaryAmmoType()))
            continue;

        // This is a better candidate than what we had.
        iBestWeight = pWeapon->GetWeight();
        pBestWeapon = pWeapon;
    }

    return pBestWeapon;
}
