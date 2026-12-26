// src: RTTI of each class (vtable slot 7 = the address below); item and ability keys, member offsets and element types (int or
//      float loader) from the code of each address. Base Spawn: CDAC_Ability server.dll:0xc9570, CDAC_Item 0x2208a0.
//      Members are named after their keys.
// Unproven references: 13 of 25 in each ability, 22 of 43 in an item with seven lists, 25 of 49 with eight. They match, but no record confirms the called names:
//      MurmurHash2, g_bTrackStringTokens, the base Spawn, LoadKV3IntVector and LoadKV3FloatVector.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/dac_item_dtors.h"
#include "source2/dac_ability_item_dtors.h"
#include "source2/server_dac_ability_razor_plasma_field.h"
#include "source2/server_dac_item_bloodthorn.h"
#include "source2/server_dac_item_heart_of_tarrasque.h"
#include "source2/dac_kv3_special_loaders.h"

// guess: names. Every Spawn override expands this for each of its keys.
inline const KeyValues3* FindAbilitySpecial(CDAC_Ability& ability, const char* pszKey)
{
    KeyValues3* pAbilityKV = ability.GetAbilityKeyValues();
    return pAbilityKV ? pAbilityKV->FindMemberByName(pszKey) : nullptr;
}

inline void LoadAbilitySpecial(CDAC_Ability& ability, const char* pszKey, CUtlVector<int32_t>& vecValues)
{
    if (const KeyValues3* pMember = FindAbilitySpecial(ability, pszKey))
        LoadKV3IntVector(vecValues, pMember);
}

inline void LoadAbilitySpecial(CDAC_Ability& ability, const char* pszKey, CUtlVector<float>& vecValues)
{
    if (const KeyValues3* pMember = FindAbilitySpecial(ability, pszKey))
        LoadKV3FloatVector(vecValues, pMember);
}

class CDAC_Ability_Terrorblade_Metamorph : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;

    CUtlVector<int32_t> m_vecDuration; // +0x538
    CUtlVector<int32_t> m_vecBonusAttackDamage; // +0x550
    CUtlVector<int32_t> m_vecBonusAttackRange; // +0x568
    CUtlVector<int32_t> m_vecBonusAttackSpeed; // +0x580
};
static_assert(offsetof(CDAC_Ability_Terrorblade_Metamorph, m_vecBonusAttackSpeed) == 0x580, "CDAC_Ability_Terrorblade_Metamorph");

// server.dll:0xe5bf0 (541 B)
void CDAC_Ability_Terrorblade_Metamorph::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
    LoadAbilitySpecial(*this, "bonus_attack_damage", m_vecBonusAttackDamage);
    LoadAbilitySpecial(*this, "bonus_attack_range", m_vecBonusAttackRange);
    LoadAbilitySpecial(*this, "bonus_attack_speed", m_vecBonusAttackSpeed);
}

class CDAC_Ability_Slardar_Amplify_Damage : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;

    CUtlVector<int32_t> m_vecArmorReduction; // +0x538
    CUtlVector<float> m_vecDuration; // +0x550
    CUtlVector<int32_t> m_vecBashDamage; // +0x568
    CUtlVector<float> m_vecBashDuration; // +0x580
};
static_assert(offsetof(CDAC_Ability_Slardar_Amplify_Damage, m_vecBashDuration) == 0x580, "CDAC_Ability_Slardar_Amplify_Damage");

// server.dll:0xebec0 (541 B)
void CDAC_Ability_Slardar_Amplify_Damage::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "armor_reduction", m_vecArmorReduction);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
    LoadAbilitySpecial(*this, "bash_damage", m_vecBashDamage);
    LoadAbilitySpecial(*this, "bash_duration", m_vecBashDuration);
}

// server.dll:0xf61f0 (541 B)
void CDAC_Ability_Razor_PlasmaField::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "speed", m_vecSpeed);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
    LoadAbilitySpecial(*this, "damage_min", m_vecDamageMin);
    LoadAbilitySpecial(*this, "damage_max", m_vecDamageMax);
}

class CDAC_Juggernaut_BladeFury : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<int32_t> m_vecRadius; // +0x550
    CUtlVector<float> m_vecDuration; // +0x568
    CUtlVector<float> m_vecDamageTick; // +0x580
};
static_assert(offsetof(CDAC_Juggernaut_BladeFury, m_vecDamageTick) == 0x580, "CDAC_Juggernaut_BladeFury");

// server.dll:0x105e50 (541 B)
void CDAC_Juggernaut_BladeFury::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
    LoadAbilitySpecial(*this, "damage_tick", m_vecDamageTick);
}

class CDAC_Necrophos_DeathPulse : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<int32_t> m_vecHeal; // +0x550
    CUtlVector<int32_t> m_vecRadius; // +0x568
    CUtlVector<int32_t> m_vecProjectileSpeed; // +0x580
};
static_assert(offsetof(CDAC_Necrophos_DeathPulse, m_vecProjectileSpeed) == 0x580, "CDAC_Necrophos_DeathPulse");

// server.dll:0x10cd90 (541 B)
void CDAC_Necrophos_DeathPulse::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "heal", m_vecHeal);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
    LoadAbilitySpecial(*this, "projectile_speed", m_vecProjectileSpeed);
}

class CDAC_TechiesBomb : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;

    CUtlVector<float> m_vecExplodeTime; // +0x538
    CUtlVector<int32_t> m_vecDamage; // +0x550
    CUtlVector<int32_t> m_vecRange; // +0x568
    CUtlVector<int32_t> m_vecSummonID; // +0x580
};
static_assert(offsetof(CDAC_TechiesBomb, m_vecSummonID) == 0x580, "CDAC_TechiesBomb");

// server.dll:0x1217c0 (541 B)
void CDAC_TechiesBomb::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "explode_time", m_vecExplodeTime);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "range", m_vecRange);
    LoadAbilitySpecial(*this, "summonID", m_vecSummonID);
}

class CDAC_Ability_Disruptor_StaticStorm : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;

    CUtlVector<int32_t> m_vecRadius; // +0x538
    CUtlVector<int32_t> m_vecPulses; // +0x550
    CUtlVector<int32_t> m_vecDamageTotal; // +0x568
    CUtlVector<float> m_vecDuration; // +0x580
};
static_assert(offsetof(CDAC_Ability_Disruptor_StaticStorm, m_vecDuration) == 0x580, "CDAC_Ability_Disruptor_StaticStorm");

// server.dll:0x1249c0 (541 B)
void CDAC_Ability_Disruptor_StaticStorm::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
    LoadAbilitySpecial(*this, "pulses", m_vecPulses);
    LoadAbilitySpecial(*this, "damage_total", m_vecDamageTotal);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
}

class CDAC_Ability_Bristleback_QuillSpray : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;

    CUtlVector<int32_t> m_vecRadius; // +0x538
    CUtlVector<float> m_vecQuillBaseDamage; // +0x550
    CUtlVector<float> m_vecQuillStackDamage; // +0x568
    CUtlVector<int32_t> m_vecMaxStacks; // +0x580
};
static_assert(offsetof(CDAC_Ability_Bristleback_QuillSpray, m_vecMaxStacks) == 0x580, "CDAC_Ability_Bristleback_QuillSpray");

// server.dll:0x1592c0 (541 B)
void CDAC_Ability_Bristleback_QuillSpray::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
    LoadAbilitySpecial(*this, "quill_base_damage", m_vecQuillBaseDamage);
    LoadAbilitySpecial(*this, "quill_stack_damage", m_vecQuillStackDamage);
    LoadAbilitySpecial(*this, "max_stacks", m_vecMaxStacks);
}

class CDAC_Item_Hand_Of_Midas : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;

    CUtlVector<int32_t> m_vecAttackSpeed; // +0x578
    CUtlVector<int32_t> m_vecGold; // +0x590
    CUtlVector<int32_t> m_vecPercentGold; // +0x5a8
    CUtlVector<int32_t> m_vecSupportSummonPercentGold; // +0x5c0
    CUtlVector<int32_t> m_vecOffensiveTargetHealthPercent; // +0x5d8
    CUtlVector<int32_t> m_vecOffensivePercentCrit; // +0x5f0
    CUtlVector<int32_t> m_vecDefensiveHealAmount; // +0x608
};
static_assert(offsetof(CDAC_Item_Hand_Of_Midas, m_vecDefensiveHealAmount) == 0x608, "CDAC_Item_Hand_Of_Midas");

// server.dll:0x26ad70 (874 B)
void CDAC_Item_Hand_Of_Midas::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "attack_speed", m_vecAttackSpeed);
    LoadAbilitySpecial(*this, "gold", m_vecGold);
    LoadAbilitySpecial(*this, "percent_gold", m_vecPercentGold);
    LoadAbilitySpecial(*this, "support_summon_percent_gold", m_vecSupportSummonPercentGold);
    LoadAbilitySpecial(*this, "offensive_target_health_percent", m_vecOffensiveTargetHealthPercent);
    LoadAbilitySpecial(*this, "offensive_percent_crit", m_vecOffensivePercentCrit);
    LoadAbilitySpecial(*this, "defensive_heal_amount", m_vecDefensiveHealAmount);
}

class CDAC_Item_StonehallPike : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;

    CUtlVector<int32_t> m_vecDamagePerKillKillMult; // +0x578
    CUtlVector<int32_t> m_vecMaxDamage; // +0x590
    CUtlVector<int32_t> m_vecOffensiveDamagePerKill; // +0x5a8
    CUtlVector<int32_t> m_vecDefensiveHealEachKill; // +0x5c0
    CUtlVector<int32_t> m_vecSupportKillThreshold; // +0x5d8
    CUtlVector<int32_t> m_vecSupportBonusAspd; // +0x5f0
    CUtlVector<int32_t> m_vecAttackDamage; // +0x608
};
static_assert(offsetof(CDAC_Item_StonehallPike, m_vecAttackDamage) == 0x608, "CDAC_Item_StonehallPike");

// server.dll:0x28de40 (874 B)
void CDAC_Item_StonehallPike::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "damage_per_kill_kill_mult", m_vecDamagePerKillKillMult);
    LoadAbilitySpecial(*this, "max_damage", m_vecMaxDamage);
    LoadAbilitySpecial(*this, "offensive_damage_per_kill", m_vecOffensiveDamagePerKill);
    LoadAbilitySpecial(*this, "defensive_heal_each_kill", m_vecDefensiveHealEachKill);
    LoadAbilitySpecial(*this, "support_kill_threshold", m_vecSupportKillThreshold);
    LoadAbilitySpecial(*this, "support_bonus_aspd", m_vecSupportBonusAspd);
    LoadAbilitySpecial(*this, "attack_damage", m_vecAttackDamage);
}

// server.dll:0xee0a0 (541 B)
void CDAC_Ability_Puck_IllusoryOrb::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
    LoadAbilitySpecial(*this, "max_distance", m_vecMaxDistance);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "orb_speed", m_vecOrbSpeed);
}

// server.dll:0x232fd0 (992 B)
void CDAC_Item_Bloodthorn::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "cooldown", m_vecCooldown);
    LoadAbilitySpecial(*this, "attack_damage", m_vecAttackDamage);
    LoadAbilitySpecial(*this, "mana_trigger_percentage", m_vecManaTriggerPercentage);
    LoadAbilitySpecial(*this, "silence_duration", m_vecSilenceDuration);
    LoadAbilitySpecial(*this, "target_crit_multiplier", m_vecTargetCritMultiplier);
    LoadAbilitySpecial(*this, "offensive_crit_percent", m_vecOffensiveCritPercent);
    LoadAbilitySpecial(*this, "defensive_silence_duration", m_vecDefensiveSilenceDuration);
    LoadAbilitySpecial(*this, "support_cooldown", m_vecSupportCooldown);
}

class CDAC_Item_Shivas_Guard_Old : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override;

    CUtlVector<int32_t> m_vecBonusArmor; // +0x578
    CUtlVector<int32_t> m_vecBlastSpeed; // +0x590
    CUtlVector<int32_t> m_vecBlastRadius; // +0x5a8
    CUtlVector<int32_t> m_vecBlastDamage; // +0x5c0
    CUtlVector<int32_t> m_vecBlastDebuffMoveSpeed; // +0x5d8
    CUtlVector<int32_t> m_vecBlastDebuffAttackSpeed; // +0x5f0
    CUtlVector<float> m_vecBlastDebuffDuration; // +0x608
};
static_assert(offsetof(CDAC_Item_Shivas_Guard_Old, m_vecBlastDebuffDuration) == 0x608, "CDAC_Item_Shivas_Guard_Old");

// server.dll:0x249f90 (992 B)
void CDAC_Item_Shivas_Guard_Old::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "cooldown", m_vecCooldown);
    LoadAbilitySpecial(*this, "bonus_armor", m_vecBonusArmor);
    LoadAbilitySpecial(*this, "blast_speed", m_vecBlastSpeed);
    LoadAbilitySpecial(*this, "blast_radius", m_vecBlastRadius);
    LoadAbilitySpecial(*this, "blast_damage", m_vecBlastDamage);
    LoadAbilitySpecial(*this, "blast_debuff_move_speed", m_vecBlastDebuffMoveSpeed);
    LoadAbilitySpecial(*this, "blast_debuff_attack_speed", m_vecBlastDebuffAttackSpeed);
    LoadAbilitySpecial(*this, "blast_debuff_duration", m_vecBlastDebuffDuration);
}

// server.dll:0x26db80 (874 B)
void CDAC_Item_HeartOfTarrasque::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "health_bonus", m_vecHealthBonus);
    LoadAbilitySpecial(*this, "bonus_hp_regen", m_vecBonusHpRegen);
    LoadAbilitySpecial(*this, "offensive_bonus_damage_multiplier", m_vecOffensiveBonusDamageMultiplier);
    LoadAbilitySpecial(*this, "offensive_bonus_damage_divisor", m_vecOffensiveBonusDamageDivisor);
    LoadAbilitySpecial(*this, "defensive_bonus_hp_regen", m_vecDefensiveBonusHpRegen);
    LoadAbilitySpecial(*this, "support_health_bonus", m_vecSupportHealthBonus);
    LoadAbilitySpecial(*this, "support_health_aoe", m_vecSupportHealthAoe);
}
