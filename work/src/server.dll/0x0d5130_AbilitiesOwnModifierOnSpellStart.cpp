// Three abilities that put their own modifier on the unit that casts them, all numbers of the level handed over as key values.
// src: RTTI CDAC_Ability_Enchantress_NaturesAttendants, CDAC_Clockwerk_BatteryAssault, CDAC_Ability_Razor_PlasmaField; the key strings
#include "include/dac_modifier_events.h"
#include "include/dac_ability_owner_handles.h"
#include "source2/dac_npc_modifiers.h"
#include "source2/server_dac_ability_cast.h"

// server.dll:0x0d5130 (928 B)
class CDAC_Ability_Enchantress_NaturesAttendants : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<float> m_vecHealInterval; // +0x538 str "heal_interval"
    CUtlVector<float> m_vecHeal;         // +0x550 str "heal"
    CUtlVector<int32_t> m_vecRadius;     // +0x568 str "radius"
    CUtlVector<float> m_vecDuration;     // +0x580 str "duration"
    CUtlVector<int32_t> m_vecWispCount;  // +0x598 str "wisp_count"
};
static_assert(offsetof(CDAC_Ability_Enchantress_NaturesAttendants, m_vecHealInterval) == 0x538, "m_vecHealInterval");
static_assert(offsetof(CDAC_Ability_Enchantress_NaturesAttendants, m_vecWispCount) == 0x598, "m_vecWispCount");

void CDAC_Ability_Enchantress_NaturesAttendants::OnSpellStart()
{
    KeyValues kv("modifier_enchantress_natures_attendants");
    kv.SetFloat("heal_interval", GetLevelSpecialValue(m_vecHealInterval, m_iLevel));
    kv.SetFloat("heal", GetLevelSpecialValue(m_vecHeal, m_iLevel));
    kv.SetInt("radius", GetLevelSpecialValue(m_vecRadius, m_iLevel));
    kv.SetInt("wisp_count", GetLevelSpecialValue(m_vecWispCount, m_iLevel));
    kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel) + GetLevelSpecialValue(m_vecHealInterval, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_enchantress_natures_attendants", &kv, false);
}

// server.dll:0x10de20 (863 B)
class CDAC_Clockwerk_BatteryAssault : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecDamage;        // +0x538 str "damage"
    CUtlVector<int32_t> m_vecRadiusInCells; // +0x550 str "radius_in_cells"
    CUtlVector<float> m_vecDuration;        // +0x568 str "duration"
    CUtlVector<float> m_vecDamageTick;      // +0x580 str "damage_tick"
    CUtlVector<float> m_vecStun;            // +0x598 str "stun"
};
static_assert(offsetof(CDAC_Clockwerk_BatteryAssault, m_vecStun) == 0x598, "m_vecStun");

void CDAC_Clockwerk_BatteryAssault::OnSpellStart()
{
    KeyValues kv("modifier_clockwerk_battery_assault");
    kv.SetFloat("duration", GetLevelSpecialValue(m_vecDuration, m_iLevel));
    kv.SetInt("damage", GetLevelSpecialValue(m_vecDamage, m_iLevel));
    kv.SetInt("radius_in_cells", GetLevelSpecialValue(m_vecRadiusInCells, m_iLevel));
    kv.SetFloat("damage_tick", GetLevelSpecialValue(m_vecDamageTick, m_iLevel));
    kv.SetFloat("stun", GetLevelSpecialValue(m_vecStun, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_clockwerk_battery_assault", &kv, false);
}

// server.dll:0x0f6410 (766 B)
class CDAC_Ability_Razor_PlasmaField : public CDAC_Ability {
public:
    void OnSpellStart() override;

    CUtlVector<int32_t> m_vecSpeed;     // +0x538 str "speed"
    CUtlVector<int32_t> m_vecRadius;    // +0x550 str "radius"
    CUtlVector<int32_t> m_vecDamageMin; // +0x568 str "damage_min"
    CUtlVector<int32_t> m_vecDamageMax; // +0x580 str "damage_max"
};
static_assert(offsetof(CDAC_Ability_Razor_PlasmaField, m_vecDamageMax) == 0x580, "m_vecDamageMax");

void CDAC_Ability_Razor_PlasmaField::OnSpellStart()
{
    KeyValues kv("modifier_razor_plasma_field");
    kv.SetInt("speed", GetLevelSpecialValue(m_vecSpeed, m_iLevel));
    kv.SetInt("radius", GetLevelSpecialValue(m_vecRadius, m_iLevel));
    kv.SetInt("damage_min", GetLevelSpecialValue(m_vecDamageMin, m_iLevel));
    kv.SetInt("damage_max", GetLevelSpecialValue(m_vecDamageMax, m_iLevel));
    GetOwnerUnit(this)->AddNewModifier(GetOwnerUnit(this), this, "modifier_razor_plasma_field", &kv, false);
}
