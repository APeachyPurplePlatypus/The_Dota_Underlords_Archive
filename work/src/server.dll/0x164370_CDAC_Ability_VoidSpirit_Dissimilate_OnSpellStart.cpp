// src: RTTI CDAC_Ability_VoidSpirit_Dissimilate, server.dll vtable slot 245; str "modifier_void_spirit_dissimilate", "bonus_damage",
//      "disappear_duration", "damage_distance", "armor_reduction", "armor_reduction_duration", "Hero_VoidSpirit.Dissimilate.Cast"
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_gamerules_w20.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_VoidSpirit_Dissimilate : public CDAC_Ability {
public:
    void OnSpellStart() override;

    // named after the modifier key that each list fills
    CUtlVector<int32_t> m_vecBonusDamage;          // +0x538 "bonus_damage"
    CUtlVector<float> m_vecDisappearDuration;      // +0x550 "disappear_duration"
    CUtlVector<int32_t> m_vecDamageDistance;       // +0x568 "damage_distance"
    CUtlVector<int32_t> m_vecArmorReduction;       // +0x580 "armor_reduction"
    CUtlVector<float> m_vecArmorReductionDuration; // +0x598 "armor_reduction_duration"
};
static_assert(offsetof(CDAC_Ability_VoidSpirit_Dissimilate, m_vecArmorReductionDuration) == 0x598, "m_vecArmorReductionDuration");

// server.dll:0x164370 (1,050 B)
void CDAC_Ability_VoidSpirit_Dissimilate::OnSpellStart()
{
    if (DACGameRules()->m_bSuppressZombieCleanup || DACGameRules()->m_bSuppressAttacks)
        return;
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_VoidSpirit.Dissimilate.Cast", nullptr, false);

    KeyValues kv("modifier_void_spirit_dissimilate");
    kv.SetInt("bonus_damage", GetLevelSpecialValue(m_vecBonusDamage, m_iLevel));
    kv.SetFloat("disappear_duration", GetLevelSpecialValue(m_vecDisappearDuration, m_iLevel));
    kv.SetInt("damage_distance", GetLevelSpecialValue(m_vecDamageDistance, m_iLevel));
    kv.SetInt("armor_reduction", GetLevelSpecialValue(m_vecArmorReduction, m_iLevel));
    kv.SetFloat("armor_reduction_duration", GetLevelSpecialValue(m_vecArmorReductionDuration, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_void_spirit_dissimilate", &kv, false);
}
