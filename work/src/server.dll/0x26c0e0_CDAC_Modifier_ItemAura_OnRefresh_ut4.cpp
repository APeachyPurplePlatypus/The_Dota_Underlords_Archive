// KeyValues refresh hooks (CDAC_Modifier vtable slot 69) of the two item modifiers that own a gem aura modifier:
// each re-reads its item values and forwards the refresh to the aura modifier it created in OnCreated.
// Classes from RTTI, member names from the KeyValues keys each method reads.
// Recipe: game area (14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast).

#include "include/w174_dac_entity_lookup.h"

// src: RTTI CDAC_Modifier_Headdress (CDAC_Modifier vtable slot 69, +0x228); str "health_regen", "max_damage",
//      "defensive_health_regen", "support_aura_aoe", "offensive_explosion_aoe".
class CDAC_Modifier_Headdress : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228)

    int32_t m_nHealthRegen;           // +0x840 ("health_regen")
    int32_t m_nDefensiveHealthRegen;  // +0x844 ("defensive_health_regen")
    int32_t m_nSupportAuraAoe;        // +0x848 ("support_aura_aoe")
    int32_t m_nOffensiveExplosionAoe; // +0x84c ("offensive_explosion_aoe")
    int32_t m_nMaxDamage;             // +0x850 ("max_damage")
    CDAC_Modifier* m_pAuraModifier;   // +0x858 guess: name; the "modifier_headdress_buff_aura" modifier OnCreated (FUN_26be40) adds
};
static_assert(offsetof(CDAC_Modifier_Headdress, m_pAuraModifier) == 0x858, "m_pAuraModifier");

// ---- server.dll:0x26c0e0 (180 B) ----
void CDAC_Modifier_Headdress::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nHealthRegen = pKV->GetInt("health_regen", 0);
    m_nMaxDamage = pKV->GetInt("max_damage", 0);
    m_nDefensiveHealthRegen = pKV->GetInt("defensive_health_regen", 0);
    m_nSupportAuraAoe = pKV->GetInt("support_aura_aoe", 0);
    m_nOffensiveExplosionAoe = pKV->GetInt("offensive_explosion_aoe", 0);
    if (m_pAuraModifier)
        m_pAuraModifier->OnRefresh(pKV);
}

// src: RTTI CDAC_Modifier_Hood_Of_Defiance (CDAC_Modifier vtable slot 69, +0x228); str "bonus_magical_resistance",
//      "defensive_health_regen", "health_regen" (read by OnCreated FUN_26f780), "defensive_bonus_magical_resistance",
//      "offensive_magicres_debuff", "offensive_aura_aoe".
class CDAC_Modifier_Hood_Of_Defiance : public CDAC_Modifier {
public:
    void OnRefresh(KeyValues* pKV); // vtable slot 69 (+0x228)

    int32_t m_nBonusMagicalResistance;          // +0x840 ("bonus_magical_resistance")
    int32_t m_nDefensiveHealthRegen;            // +0x844 ("defensive_health_regen")
    int32_t m_nHealthRegen;                     // +0x848 ("health_regen")
    int32_t m_nDefensiveBonusMagicalResistance; // +0x84c ("defensive_bonus_magical_resistance")
    int32_t m_nOffensiveMagicresDebuff;         // +0x850 ("offensive_magicres_debuff")
    int32_t m_nOffensiveAuraAoe;                // +0x854 ("offensive_aura_aoe")
    CDAC_Modifier* m_pAuraModifier;             // +0x858 guess: name; the "modifier_hood_of_defiance_debuff_aura" modifier OnCreated adds
};
static_assert(offsetof(CDAC_Modifier_Hood_Of_Defiance, m_pAuraModifier) == 0x858, "m_pAuraModifier");

// ---- server.dll:0x26fa30 (180 B) ----
void CDAC_Modifier_Hood_Of_Defiance::OnRefresh(KeyValues* pKV)
{
    if (!pKV)
        return;
    m_nBonusMagicalResistance = pKV->GetInt("bonus_magical_resistance", 0);
    m_nDefensiveHealthRegen = pKV->GetInt("defensive_health_regen", 0);
    m_nDefensiveBonusMagicalResistance = pKV->GetInt("defensive_bonus_magical_resistance", 0);
    m_nOffensiveMagicresDebuff = pKV->GetInt("offensive_magicres_debuff", 0);
    m_nOffensiveAuraAoe = pKV->GetInt("offensive_aura_aoe", 0);
    if (m_pAuraModifier)
        m_pAuraModifier->OnRefresh(pKV);
}
