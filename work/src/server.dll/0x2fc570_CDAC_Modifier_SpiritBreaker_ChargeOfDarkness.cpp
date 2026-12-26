// src: RTTI CDAC_Modifier_SpiritBreaker_ChargeOfDarkness (CDAC_Modifier vtable slot 21, +0xa8), RTTI CBaseEntity /
//      CDAC_Ability (dynamic_cast), schema CDAC_Ability_SpiritBreaker_ChargeOfDarkness (m_vProjectileLocation +0x538).
// Same form as server.dll:0x0e35f0 (CDAC_Modifier_Storm_Spirit_Ball_Lightning slot 21).
// Recipe: game area, 14.29.30037 valve /d2OptimizeMagicStatics- /fp:fast.

#include "include/w189_dac_modifier_calls.h"

// ---- CDAC_Ability_SpiritBreaker_ChargeOfDarkness (schema server.dll.json: base CDAC_Ability, sizeof 0x630) ----
class CDAC_Ability_SpiritBreaker_ChargeOfDarkness : public CDAC_Ability {
public:
    Vector m_vProjectileLocation; // +0x538
};
static_assert(offsetof(CDAC_Ability_SpiritBreaker_ChargeOfDarkness, m_vProjectileLocation) == 0x538, "m_vProjectileLocation");

// ---- CDAC_Modifier_SpiritBreaker_ChargeOfDarkness (server.dll:0x2fc570, 227 B) ----
class CDAC_Modifier_SpiritBreaker_ChargeOfDarkness : public CDAC_Modifier {
public:
    bool FUN_2fc570(); // vtable slot 21 (+0xa8)
};

// Keeps the parent unit on the charge's projectile.
bool CDAC_Modifier_SpiritBreaker_ChargeOfDarkness::FUN_2fc570()
{
    CDAC_Ability_SpiritBreaker_ChargeOfDarkness* pAbility = static_cast<CDAC_Ability_SpiritBreaker_ChargeOfDarkness*>(GetModifierAbility(this));
    CDAC_NPC* pParent = GetModifierParent(this);
    FUN_759bd0(pParent->m_pGameSceneNode, &pAbility->m_vProjectileLocation);
    return true;
}
