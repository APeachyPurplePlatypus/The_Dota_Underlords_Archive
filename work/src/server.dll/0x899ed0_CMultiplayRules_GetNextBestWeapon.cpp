// src: RTTI .?AVCMultiplayRules@@ slot 33; Source SDK game/shared/multiplay_gamerules.cpp GetNextBestWeapon.
#include "source2/server_entity_handle_lookup.h"

inline CBaseCombatWeapon* MyWeapon(const CBaseCombatCharacter* pCharacter, int i) {
    return static_cast<CBaseCombatWeapon*>(EntityInstanceFromHandle(g_pEntityList, pCharacter->m_hMyWeapons[i]));
}

// server.dll:0x899ed0 (450 B)
CBaseCombatWeapon* CMultiplayRules::GetNextBestWeapon(CBaseCombatCharacter* pPlayer, CBaseCombatWeapon* pCurrentWeapon) {
    CBaseCombatWeapon* pBest = nullptr;
    int nCurrentWeight = -1;
    int nBestWeight = -1;

    // If I have a weapon, make sure I'm allowed to holster it
    if (pCurrentWeapon) {
        if (!pCurrentWeapon->AllowsAutoSwitchFrom() || !pCurrentWeapon->CanHolster())
            return nullptr;
        nCurrentWeight = pCurrentWeapon->GetWeight();
    }

    for (int i = 0; i < pPlayer->m_hMyWeapons.Count(); ++i) {
        CBaseCombatWeapon* pWeapon = MyWeapon(pPlayer, i);
        if (!pWeapon)
            continue;
        // If we have an active weapon and this weapon doesn't allow autoswitching away from another weapon, skip it.
        if (pCurrentWeapon && !pWeapon->AllowsAutoSwitchTo())
            continue;

        if (pWeapon->GetWeight() > -1 && pWeapon->GetWeight() == nCurrentWeight && pWeapon != pCurrentWeapon) {
            // This weapon is from the same category.
            if (pWeapon->HasAnyAmmo()) {
                if (pPlayer->Weapon_CanSwitchTo(pWeapon))
                    return pWeapon;
            }
        } else if (pWeapon->GetWeight() > nBestWeight && pWeapon != pCurrentWeapon) {
            if (pWeapon->HasAnyAmmo()) {
                nBestWeight = pWeapon->GetWeight();
                pBest = pWeapon;
            }
        }
    }
    return pBest;
}
