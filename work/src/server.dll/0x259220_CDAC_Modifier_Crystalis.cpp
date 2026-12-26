// src: RTTI CDAC_Modifier_Crystalis (base CDAC_Modifier; vtable server.dll:0xd60978);
//      str "attack_damage", "bonus_damage_chance", "bonus_damage_multiplier", "offensive_bonus_damage_multiplier",
//      "support_bonus_damage" (OnCreated FUN_259090, OnRefresh FUN_259130)
#include "include/dac_modifier_events.h"

class CDAC_Modifier_Crystalis : public CDAC_Modifier {
public:
    int32_t m_nAttackDamage;               // +0x840 str "attack_damage"
    int32_t m_nBonusDamageChance;          // +0x844 str "bonus_damage_chance"
    int32_t m_nBonusDamageMultiplier;      // +0x848 str "bonus_damage_multiplier"
    int32_t m_nOffensiveBonusDamageMultiplier; // +0x84c str "offensive_bonus_damage_multiplier"
    int32_t m_nSupportBonusDamage;         // +0x850 str "support_bonus_damage"
    bool m_bBonusDamageProcced;            // +0x854 guess: set by the attack handler (FUN_2593b0 chain) when the bonus-damage roll succeeds, consumed by the evasion handler
    CModifierFunctionResult GetModifierPreAttack_BonusDamage(const CModifierParams& params);
    CModifierFunctionResult GetModifierEvasion_Constant(const CModifierParams& params);
    CModifierFunctionResult FUN_2592e0(const CModifierParams& params);
};
static_assert(offsetof(CDAC_Modifier_Crystalis, m_nAttackDamage) == 0x840, "m_nAttackDamage");
static_assert(offsetof(CDAC_Modifier_Crystalis, m_nSupportBonusDamage) == 0x850, "m_nSupportBonusDamage");
static_assert(offsetof(CDAC_Modifier_Crystalis, m_bBonusDamageProcced) == 0x854, "m_bBonusDamageProcced");

// src: schema enum modifierfunction MODIFIER_PROPERTY_EVASION_CONSTANT (+0x260); registered by FUN_2591d0
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Crystalis::GetModifierEvasion_Constant(const CModifierParams& params)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    if (!HasModifierState(pParent, MODIFIER_STATE_PASSIVES_DISABLED) && m_bBonusDamageProcced && HasDefensiveGem()) {
        m_bBonusDamageProcced = false;
        return 100.0f;
    }
    return 0.0f;
}

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_CRITICALSTRIKE_FLAT (+0x7d8); registered by FUN_2591d0
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Crystalis::FUN_2592e0(const CModifierParams& params)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    if (HasModifierState(pParent, MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasDefensiveGem())
        return 1.0f;
    return 0.0f;
}

// src: schema enum modifierfunction MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE (+0xc8); registered by FUN_2591d0
//      (vtable slot 75)
CModifierFunctionResult CDAC_Modifier_Crystalis::GetModifierPreAttack_BonusDamage(const CModifierParams& params)
{
    CDAC_NPC* pParent = GetModifierParent(this);
    if (HasModifierState(pParent, MODIFIER_STATE_PASSIVES_DISABLED))
        return 0.0f;
    if (HasSupportGem())
        return m_nAttackDamage + m_nSupportBonusDamage;
    return m_nAttackDamage;
}
