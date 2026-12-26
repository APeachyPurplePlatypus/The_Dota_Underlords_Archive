// src: RTTI CDAC_Modifier_Synergy_Rogue (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdd11b8);
//      str "synergy_keyword", "evasion_pct", "bonus_attack_damage" (OnCreated server.dll:0x34b9b0)
// Modifier-function handler of the class (registered by DeclareFunctions server.dll:0x34ba80, vtable slot 75).
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#include "include/dac_modifier_events.h"
#include "include/i2_dac_modifier_synergy.h"

class CDAC_Modifier_Synergy_Rogue : public CDAC_Modifier_Synergy {
public:
    CModifierFunctionResult OnEvade(const CModifierParams& params);

    CUtlVector<int32_t> m_vecEvasionPct;         // +0x850 str "evasion_pct" (per synergy level)
    CUtlVector<int32_t> m_vecBonusAttackDamage;  // +0x868 str "bonus_attack_damage"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Rogue, m_vecEvasionPct) == 0x850, "m_vecEvasionPct");

// src: schema enum modifierfunction MODIFIER_EVENT_ON_EVADE (+0x7b8); registered by FUN_34ba80
// server.dll:0x34bd30 (207 B): each evaded attack on the parent adds a stack (the bonus damage of the next attack).
CModifierFunctionResult CDAC_Modifier_Synergy_Rogue::OnEvade(const CModifierParams& params)
{
    CDAC_NPC* pTarget = ToDACNPC(EntityFromHandle(params.htarget));
    if (!pTarget)
        return 0.0f;
    if (pTarget != LookupModifierParent(this))
        return 0.0f;
    IncrementStackCount();
    return 0.0f;
}
