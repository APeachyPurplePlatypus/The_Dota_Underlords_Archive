// src: RTTI CDAC_Modifier_DiffusalBlade (base CDAC_Modifier; vtable server.dll:0xd5e320);
//      str "damage_per_burn", "mana_per_hit", "offensive_bonus_burn", "defensive_burn_amp" (OnCreated FUN_25bc50)
// Recipe: game area, --toolset 14.29 (MSVC 14.29.30133) --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"

class CDAC_Modifier_DiffusalBlade : public CDAC_Modifier {
public:
    int32_t m_nDamagePerBurn;     // +0x840 str "damage_per_burn"
    int32_t m_nManaPerHit;        // +0x844 str "mana_per_hit"
    int32_t m_nOffensiveBonusBurn; // +0x848 str "offensive_bonus_burn"
    float m_flDefensiveBurnAmp;   // +0x84c str "defensive_burn_amp"
    CModifierFunctionResult FUN_25c250(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_DiffusalBlade, m_flDefensiveBurnAmp) == 0x84c, "m_flDefensiveBurnAmp");

// src: schema enum modifierfunction MODIFIER_PROPERTY_MANA_GENERATED_BY_OUTGOING_ATTACKS_PERCENTAGE (+0x538);
//      registered by FUN_25bd60 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_DiffusalBlade::FUN_25c250(const CModifierParams& params)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    if (HasModifierState(pParent, MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    CDAC_NPC* pAttacker = ToDACNPC(EntityFromHandle(params.hattacker));
    if (pAttacker && pAttacker == GetModifierParent(this))
        return -100.0f;
    return 0.0f;
}
