// src: RTTI CDAC_Ability_Lifestealer_Rage, server.dll vtable slot 245; str "modifier_life_stealer_3star", "duration",
//      "bonus_movement_speed_pct", "bonus_attack_speed", "Hero_LifeStealer.Rage"
#include "include/dac_modifier_events.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"
#include "source2/server_dac_gamerules_w20.h"
#include "include/dac_ability_owner_handles.h"

class CDAC_Ability_Lifestealer_Rage : public CDAC_Ability {
public:
    void OnSpellStart() override;

    // named after the modifier key that each list fills
    CUtlVector<int32_t> m_vecBonusMovementSpeedPct; // +0x538 "bonus_movement_speed_pct"
    CUtlVector<int32_t> m_vecBonusAttackSpeed;      // +0x550 "bonus_attack_speed"
    CUtlVector<float> m_vecDuration;                // +0x568 "duration"
};
static_assert(offsetof(CDAC_Ability_Lifestealer_Rage, m_vecDuration) == 0x568, "m_vecDuration");

// server.dll:0x17e180 (1,122 B)
void CDAC_Ability_Lifestealer_Rage::OnSpellStart()
{
    DACGameRules()->EmitSoundOnUnit(GetAbilityCaster(this), true, "Hero_LifeStealer.Rage", nullptr, false);
    DAC_Purge(GetAbilityCaster(this), this, DAC_PURGE_DEBUFFS);

    KeyValues kv("modifier_life_stealer_3star");
    kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
    kv.SetInt("bonus_movement_speed_pct", GetLevelSpecialValue(m_vecBonusMovementSpeedPct, m_iLevel));
    kv.SetInt("bonus_attack_speed", GetLevelSpecialValue(m_vecBonusAttackSpeed, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_life_stealer_3star", &kv, false);
}
