// src: RTTI CDAC_Ability_DeathProphet_Exorcism, server.dll vtable slot 245; strings: the modifier, key, sound and particle names below
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_gamerules_w20.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_DeathProphet_Exorcism : public CDAC_Ability {
public:
    void OnSpellStart() override;

    // named after the modifier key that each list fills
    CUtlVector<int32_t> m_vecRadius; // +0x538 "radius"
    CUtlVector<int32_t> m_vecMaxRadius; // +0x550 "max_radius"
    CUtlVector<int32_t> m_vecNumber; // +0x568 "number"
    CUtlVector<int32_t> m_vecUnk580; // +0x580 not read here
    CUtlVector<int32_t> m_vecDamage; // +0x598 "damage"
    CUtlVector<int32_t> m_vecHealPercent; // +0x5b0 "heal_percent"
    CUtlVector<int32_t> m_vecSpiritUnitID; // +0x5c8 "spirit_unit_id"
    CUtlVector<float> m_vecDuration; // +0x5e0 "duration"
    CUtlVector<float> m_vecSpiritDuration; // +0x5f8 "spirit_duration"
    CUtlVector<float> m_vecSpawnRate; // +0x610 "spawn_rate"
    CUtlVector<float> m_vecPullAmount; // +0x628 "pull_amount"
    CUtlVector<int32_t> m_vecSpeed; // +0x640 "speed"
    CUtlVector<int32_t> m_vecHitTargetRadius; // +0x658 "hit_target_radius"
};
static_assert(offsetof(CDAC_Ability_DeathProphet_Exorcism, m_vecHitTargetRadius) == 0x658, "m_vecHitTargetRadius");

// server.dll:0x2f6920 (1,414 B)
void CDAC_Ability_DeathProphet_Exorcism::OnSpellStart()
{
    KeyValues kv("modifier_death_prophet_exorcism");
    kv.SetInt("damage", GetLevelSpecialValue(m_vecDamage, m_iLevel));
    kv.SetInt("heal_percent", GetLevelSpecialValue(m_vecHealPercent, m_iLevel));
    kv.SetInt("max_radius", GetLevelSpecialValue(m_vecMaxRadius, m_iLevel));
    kv.SetInt("radius", GetLevelSpecialValue(m_vecRadius, m_iLevel));
    kv.SetInt("number", GetLevelSpecialValue(m_vecNumber, m_iLevel));
    kv.SetInt("speed", GetLevelSpecialValue(m_vecSpeed, m_iLevel));
    kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
    kv.SetFloat("spirit_duration", GetLevelSpecialValue(m_vecSpiritDuration, m_iLevel));
    kv.SetFloat("spawn_rate", GetLevelSpecialValue(m_vecSpawnRate, m_iLevel));
    kv.SetInt("hit_target_radius", GetLevelSpecialValue(m_vecHitTargetRadius, m_iLevel));
    kv.SetFloat("pull_amount", GetLevelSpecialValue(m_vecPullAmount, m_iLevel));
    kv.SetInt("spirit_unit_id", GetLevelSpecialValue(m_vecSpiritUnitID, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_death_prophet_exorcism", &kv, false);
}
