// src: RTTI CDAC_Modifier_Synergy_Rogue (bases CDAC_Modifier_Synergy, CDAC_Modifier; vtable server.dll:0xdd11b8);
//      str "synergy_keyword", "evasion_pct", "bonus_attack_damage" (OnCreated FUN_34b9b0)
#include "include/dac_modifier_events.h"

// src: RTTI CDAC_Modifier_Synergy; every synergy OnCreated fills +0x840/+0x848 the same way.
#include "include/i2_dac_modifier_synergy.h"

// guess: per-synergy-level value lookup shared by the synergy handlers (level 1 is element 0, clamped to the last element;
//        an empty table yields 0). Local helper, not a recovered function.
template <class T>
static inline T ValueForLevel(const CUtlVector<T>& vecValues, int nLevel)
{
    int i = nLevel - 1;
    if (vecValues.Count() == 0)
        return 0;
    i = (i < vecValues.Count() - 1) ? i : vecValues.Count() - 1;
    if (i < 0)
        return vecValues[0];
    return vecValues[i];
}

class CDAC_Modifier_Synergy_Rogue : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecEvasionPct;         // +0x850 str "evasion_pct" (per synergy level, int parser FUN_20f210)
    CUtlVector<int32_t> m_vecBonusAttackDamage;  // +0x868 str "bonus_attack_damage"
    CModifierFunctionResult GetModifierEvasion_Constant(const CModifierParams& params);
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);
    CModifierFunctionResult FUN_34bd30(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Synergy_Rogue, m_vecEvasionPct) == 0x850, "m_vecEvasionPct");
static_assert(offsetof(CDAC_Modifier_Synergy_Rogue, m_vecBonusAttackDamage) == 0x868, "m_vecBonusAttackDamage");

// src: schema enum modifierfunction MODIFIER_PROPERTY_EVASION_CONSTANT (+0x260); registered by FUN_34ba80 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Synergy_Rogue::GetModifierEvasion_Constant(const CModifierParams& params)
{
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_ROOTED))
        return 0.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_BLIND))
        return 0.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_HEXED))
        return 0.0f;
    if (HasModifierState(GetModifierParent(this), MODIFIER_STATE_STUNNED))
        return 0.0f;
    return ValueForLevel(m_vecEvasionPct, GetSynergyLevel());
}

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE (+0xc8); registered by FUN_34ba80 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Synergy_Rogue::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    return ValueForLevel(m_vecBonusAttackDamage, GetSynergyLevel()) * GetStackCount();
}

// src: schema enum modifierfunction MODIFIER_EVENT_ON_EVADE (+0x778); registered by FUN_34ba80 (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Synergy_Rogue::FUN_34bd30(const CModifierParams& params)
{
    if (GetModifierParent(this) == EntityFromHandle(params.htarget))
        IncrementStackCount();
    return 0.0f;
}
