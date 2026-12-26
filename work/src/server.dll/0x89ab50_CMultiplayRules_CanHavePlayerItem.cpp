// src: RTTI .?AVCMultiplayRules@@ (vtable server.dll:0xf4f9c8, slot 91 +0x2d8 -> 0x89ab50, 175 B);
//      str "mp_weaponstay" (ConVar object server.dll:0x12827b0, registered by dynamic initializer 0x06ec20);
//      body = Source SDK CMultiplayRules::CanHavePlayerItem (multiplay_gamerules.cpp).
// Recipe: game area, toolset 14.29 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/w174_dac_entity_lookup.h"

extern ConVar weaponstay; // src: server.dll:0x12827b0 ("mp_weaponstay"; Source SDK game.cpp name)

#define ITEM_FLAG_LIMITINWORLD 8 // Source SDK weapon_parse.h

// server.dll:0x89ab50 (175 B)
bool CMultiplayRules::CanHavePlayerItem(CBasePlayer* pPlayer, CBaseCombatWeapon* pWeapon)
{
    if (weaponstay.GetInt() > 0)
    {
        if (pWeapon->GetWeaponFlags() & ITEM_FLAG_LIMITINWORLD)
            return true;

        // check if the player already has this weapon
        for (int i = 0; i < pPlayer->m_hMyWeapons.Count(); i++)
        {
            if (EntityFromHandle(pPlayer->m_hMyWeapons[i]) == pWeapon)
                return false;
        }
    }
    return true;
}
