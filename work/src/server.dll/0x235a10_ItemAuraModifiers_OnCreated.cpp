// Items that give their owner an aura modifier: the modifier of the item reads its numbers and creates the aura with the same key values.
// src: RTTI CDAC_Modifier_ChainMail, CDAC_Modifier_Headdress, CDAC_Modifier_Hood_Of_Defiance; the key strings
#include "include/dac_modifier_events.h"
#include "include/dac_modifier_handles.h"
#include "source2/server_dac_ability_cast.h"

class CDAC_Modifier_ChainMail : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x235a10

    int32_t m_nBonusArmor;            // +0x840 str "bonus_armor"
    int32_t m_nDefensiveBonusArmor;   // +0x844 str "defensive_bonus_armor"
    int32_t m_nOffensiveDamageReturn; // +0x848 str "offensive_damage_return"
    int32_t m_nSupportAoeArmor;       // +0x84c str "support_aoe_armor"
    int32_t m_nSupportAoeRadius;      // +0x850 str "support_aoe_radius"
    CDAC_Modifier* m_pAuraModifier;   // +0x858 guess: name
};
static_assert(offsetof(CDAC_Modifier_ChainMail, m_pAuraModifier) == 0x858, "m_pAuraModifier");

// server.dll:0x235a10 (658 B)
void CDAC_Modifier_ChainMail::OnCreated(KeyValues* pKV)
{
    m_nBonusArmor = pKV->GetInt("bonus_armor", 0);
    m_nDefensiveBonusArmor = pKV->GetInt("defensive_bonus_armor", 0);
    m_nOffensiveDamageReturn = pKV->GetInt("offensive_damage_return", 0);
    m_nSupportAoeArmor = pKV->GetInt("support_aoe_armor", 0);
    m_nSupportAoeRadius = pKV->GetInt("support_aoe_radius", 0);
    m_pAuraModifier = GetParentUnit(this)->AddNewModifier(GetParentUnit(this), GetSourceAbility(this), "modifier_chainmail_buff_aura", pKV, false);
}

class CDAC_Modifier_Headdress : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x26be40

    int32_t m_nHealthRegen;           // +0x840 str "health_regen"
    int32_t m_nDefensiveHealthRegen;  // +0x844 str "defensive_health_regen"
    int32_t m_nSupportAuraAoe;        // +0x848 str "support_aura_aoe"
    int32_t m_nOffensiveExplosionAoe; // +0x84c str "offensive_explosion_aoe"
    int32_t m_nMaxDamage;             // +0x850 str "max_damage"
    CDAC_Modifier* m_pAuraModifier;   // +0x858 guess: name
};
static_assert(offsetof(CDAC_Modifier_Headdress, m_pAuraModifier) == 0x858, "m_pAuraModifier");

// server.dll:0x26be40 (658 B)
void CDAC_Modifier_Headdress::OnCreated(KeyValues* pKV)
{
    m_nHealthRegen = pKV->GetInt("health_regen", 0);
    m_nMaxDamage = pKV->GetInt("max_damage", 0);
    m_nDefensiveHealthRegen = pKV->GetInt("defensive_health_regen", 0);
    m_nSupportAuraAoe = pKV->GetInt("support_aura_aoe", 0);
    m_nOffensiveExplosionAoe = pKV->GetInt("offensive_explosion_aoe", 0);
    m_pAuraModifier = GetParentUnit(this)->AddNewModifier(GetParentUnit(this), GetSourceAbility(this), "modifier_headdress_buff_aura", pKV, false);
}

class CDAC_Modifier_Hood_Of_Defiance : public CDAC_Modifier {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x26f780

    int32_t m_nBonusMagicalResistance;          // +0x840 str "bonus_magical_resistance"
    int32_t m_nDefensiveHealthRegen;            // +0x844 str "defensive_health_regen"
    int32_t m_nHealthRegen;                     // +0x848 str "health_regen"
    int32_t m_nDefensiveBonusMagicalResistance; // +0x84c str "defensive_bonus_magical_resistance"
    int32_t m_nOffensiveMagicresDebuff;         // +0x850 str "offensive_magicres_debuff"
    int32_t m_nOffensiveAuraAoe;                // +0x854 str "offensive_aura_aoe"
    CDAC_Modifier* m_pAuraModifier;             // +0x858 guess: name
};
static_assert(offsetof(CDAC_Modifier_Hood_Of_Defiance, m_pAuraModifier) == 0x858, "m_pAuraModifier");

// server.dll:0x26f780 (683 B)
void CDAC_Modifier_Hood_Of_Defiance::OnCreated(KeyValues* pKV)
{
    m_nBonusMagicalResistance = pKV->GetInt("bonus_magical_resistance", 0);
    m_nDefensiveHealthRegen = pKV->GetInt("defensive_health_regen", 0);
    m_nHealthRegen = pKV->GetInt("health_regen", 0);
    m_nDefensiveBonusMagicalResistance = pKV->GetInt("defensive_bonus_magical_resistance", 0);
    m_nOffensiveMagicresDebuff = pKV->GetInt("offensive_magicres_debuff", 0);
    m_nOffensiveAuraAoe = pKV->GetInt("offensive_aura_aoe", 0);
    m_pAuraModifier = GetParentUnit(this)->AddNewModifier(GetParentUnit(this), GetSourceAbility(this), "modifier_hood_of_defiance_debuff_aura", pKV, false);
}
