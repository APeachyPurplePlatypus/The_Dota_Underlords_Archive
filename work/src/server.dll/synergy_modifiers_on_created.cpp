// src: RTTI CDAC_Modifier_Synergy_* (server.dll): the OnCreated override (vtable slot 68) of the alliance modifiers.
//      Each one reads "synergy_keyword", looks up the synergy definition and loads its per-level values.
//      Value names come from the strings of the shipped functions; +0x840 / +0x848 belong to CDAC_Modifier_Synergy.
// Built with /GL as one translation unit: the shipped code loads g_pDACGameManager before it stores the keyword.
#include "include/dac_modifier_events.h"
#include "include/i2_dac_modifier_synergy.h"
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED // kv3.h: Vector, QAngle and Color come from the entity headers
#include "source2/server_dac_synergy_lookup.h"
#include "source2/dac_kv3_special_loaders.h"
#include "source2/server_timers.h"
#include "source2/tier1/keyvalues.h"


class CDAC_Modifier_Synergy_Dwarf : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;
};

// server.dll:0x333df0 (67 B; also in the vtables of Satyr, Druid and DemonHunter_DisableDemons)
void CDAC_Modifier_Synergy_Dwarf::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
}

class CDAC_Modifier_Synergy_Beast : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecDamagePct; // +0x850 str "damage_pct"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Beast, m_vecDamagePct) == 0x850, "m_vecDamagePct");

// server.dll:0x333e40 (129 B)
void CDAC_Modifier_Synergy_Beast::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecDamagePct, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x93a04c3f, "damage_pct"));
}

class CDAC_Modifier_Synergy_Mech : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecHealthRegen; // +0x850 str "health_regen"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Mech, m_vecHealthRegen) == 0x850, "m_vecHealthRegen");

// server.dll:0x333f50 (129 B)
void CDAC_Modifier_Synergy_Mech::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecHealthRegen, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x62be3d65, "health_regen"));
}

class CDAC_Modifier_Synergy_Shaman_Old : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecManaDampen; // +0x850 str "mana_dampen"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Shaman_Old, m_vecManaDampen) == 0x850, "m_vecManaDampen");

// server.dll:0x333fe0 (129 B)
void CDAC_Modifier_Synergy_Shaman_Old::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecManaDampen, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x93394edf, "mana_dampen"));
}

class CDAC_Modifier_Synergy_Mage_Debuff : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecMagicResistDebuff; // +0x850 str "magic_resist_debuff"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Mage_Debuff, m_vecMagicResistDebuff) == 0x850, "m_vecMagicResistDebuff");

// server.dll:0x3346e0 (129 B)
void CDAC_Modifier_Synergy_Mage_Debuff::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecMagicResistDebuff, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x3e83177c, "magic_resist_debuff"));
}

class CDAC_Modifier_Synergy_Ogre : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecEnrageBonus; // +0x850 str "enrage_bonus"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Ogre, m_vecEnrageBonus) == 0x850, "m_vecEnrageBonus");

// server.dll:0x337a30 (129 B)
void CDAC_Modifier_Synergy_Ogre::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecEnrageBonus, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xb7284eec, "enrage_bonus"));
}

class CDAC_Modifier_Synergy_Orc : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecHpBonus; // +0x850 str "hp_bonus"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Orc, m_vecHpBonus) == 0x850, "m_vecHpBonus");

// server.dll:0x3383e0 (129 B)
void CDAC_Modifier_Synergy_Orc::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecHpBonus, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xed7f2f79, "hp_bonus"));
}

class CDAC_Modifier_Synergy_DemonHunter_DemonBuff : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecDamageBonusPct; // +0x850 str "damage_bonus_pct"
};
static_assert(offsetof(CDAC_Modifier_Synergy_DemonHunter_DemonBuff, m_vecDamageBonusPct) == 0x850, "m_vecDamageBonusPct");

// server.dll:0x3393d0 (129 B)
void CDAC_Modifier_Synergy_DemonHunter_DemonBuff::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecDamageBonusPct, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xa5e8571b, "damage_bonus_pct"));
}

class CDAC_Modifier_Synergy_Warrior : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecArmorBonus; // +0x850 str "armor_bonus"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Warrior, m_vecArmorBonus) == 0x850, "m_vecArmorBonus");

// server.dll:0x33b200 (129 B)
void CDAC_Modifier_Synergy_Warrior::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecArmorBonus, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x8c9361ea, "armor_bonus"));
}

class CDAC_Modifier_Synergy_Naga : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecMagicResist; // +0x850 str "magic_resist"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Naga, m_vecMagicResist) == 0x850, "m_vecMagicResist");

// server.dll:0x33b600 (129 B)
void CDAC_Modifier_Synergy_Naga::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecMagicResist, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xd124994f, "magic_resist"));
}

class CDAC_Modifier_Synergy_Undead_Debuff : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecArmorDebuff; // +0x850 str "armor_debuff"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Undead_Debuff, m_vecArmorDebuff) == 0x850, "m_vecArmorDebuff");

// server.dll:0x33b690 (129 B)
void CDAC_Modifier_Synergy_Undead_Debuff::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecArmorDebuff, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xa4dd4373, "armor_debuff"));
}

class CDAC_Modifier_Synergy_Human : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecManaRegen; // +0x850 str "mana_regen"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Human, m_vecManaRegen) == 0x850, "m_vecManaRegen");

// server.dll:0x33c190 (129 B)
void CDAC_Modifier_Synergy_Human::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecManaRegen, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x7abaaca3, "mana_regen"));
}

class CDAC_Modifier_Synergy_Healer : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecHealBonus; // +0x850 str "heal_bonus"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Healer, m_vecHealBonus) == 0x850, "m_vecHealBonus");

// server.dll:0x341b70 (129 B)
void CDAC_Modifier_Synergy_Healer::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecHealBonus, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x396fe2d7, "heal_bonus"));
}

class CDAC_Modifier_Synergy_Summoner : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecDamagePercent; // +0x850 str "damage_percent"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Summoner, m_vecDamagePercent) == 0x850, "m_vecDamagePercent");

// server.dll:0x347960 (129 B)
void CDAC_Modifier_Synergy_Summoner::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecDamagePercent, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x490903e1, "damage_percent"));
}

class CDAC_Modifier_Synergy_Vigilant : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CDAC_NPC* m_pFocusTarget;               // +0x850 guess: unit that the VALIDATE_TARGET handler 0x347dc0 compares with
    bool m_bCritReady;                      // +0x858 guess: cleared when the crit is used
    CUtlVector<int32_t> m_vecDamagePercent; // +0x860 str "damage_percent"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Vigilant, m_vecDamagePercent) == 0x860, "m_vecDamagePercent");

// server.dll:0x347c60 (129 B)
void CDAC_Modifier_Synergy_Vigilant::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecDamagePercent, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x490903e1, "damage_percent"));
}

class CDAC_Modifier_Synergy_Poisoner : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecAttackSpeedLossPerStack; // +0x850 str "attack_speed_loss_per_stack"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Poisoner, m_vecAttackSpeedLossPerStack) == 0x850, "m_vecAttackSpeedLossPerStack");

// server.dll:0x34be00 (129 B)
void CDAC_Modifier_Synergy_Poisoner::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecAttackSpeedLossPerStack, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x81f6f47b, "attack_speed_loss_per_stack"));
}

class CDAC_Modifier_Synergy_Savage : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecBonusDamagePerAttack; // +0x850 str "bonus_damage_per_attack"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Savage, m_vecBonusDamagePerAttack) == 0x850, "m_vecBonusDamagePerAttack");

// server.dll:0x33ea40 (143 B)
void CDAC_Modifier_Synergy_Savage::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecBonusDamagePerAttack, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x5d95a709, "bonus_damage_per_attack"));
    SetStackCount(0);
}

class CDAC_Modifier_Synergy_Swordsman : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecDamageBonusPct; // +0x850 str "damage_bonus_pct"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Swordsman, m_vecDamageBonusPct) == 0x850, "m_vecDamageBonusPct");

// server.dll:0x34b710 (150 B)
void CDAC_Modifier_Synergy_Swordsman::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecDamageBonusPct, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xa5e8571b, "damage_bonus_pct"));
    m_flThinkInterval = 0.0f;
    m_flThinkTimeAccumulator = 0.0f;
    OnIntervalThink();
}

class CDAC_Modifier_Synergy_Shaman : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<CDAC_NPC*> m_vecConvertedUnits; // +0x850 guess: the handler 0x3342f0 skips units listed here
    CUtlVector<int32_t> m_vecHops;             // +0x868 str "hops"
    CUtlVector<int32_t> m_vecPercentChance;    // +0x880 str "percent_chance"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Shaman, m_vecPercentChance) == 0x880, "m_vecPercentChance");

// server.dll:0x334210 (198 B)
void CDAC_Modifier_Synergy_Shaman::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecHops, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x131acc28, "hops"));
    LoadKV3IntVector(m_vecPercentChance, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x3a26952f, "percent_chance"));
}

class CDAC_Modifier_Synergy_Warlock : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecLifestealPct; // +0x850 str "lifesteal_pct"
    CUtlVector<float> m_vecDuration;       // +0x868 str "duration"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Warlock, m_vecDuration) == 0x868, "m_vecDuration");

// server.dll:0x3364e0 (198 B)
void CDAC_Modifier_Synergy_Warlock::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecLifestealPct, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x56a36606, "lifesteal_pct"));
    LoadKV3FloatVector(m_vecDuration, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x596322e2, "duration"));
}

class CDAC_Modifier_Synergy_Troll : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecAttackSpeedBonusTrolls; // +0x850 str "attack_speed_bonus_trolls"
    CUtlVector<int32_t> m_vecAttackSpeedBonusOthers; // +0x868 str "attack_speed_bonus_others"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Troll, m_vecAttackSpeedBonusOthers) == 0x868, "m_vecAttackSpeedBonusOthers");

// server.dll:0x33b290 (198 B)
void CDAC_Modifier_Synergy_Troll::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecAttackSpeedBonusTrolls, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x574ef40f, "attack_speed_bonus_trolls"));
    LoadKV3IntVector(m_vecAttackSpeedBonusOthers, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x0f8bf0da, "attack_speed_bonus_others"));
}

class CDAC_Modifier_Synergy_Element : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecSlowAttackSpeed; // +0x850 str "slow_attack_speed"
    CUtlVector<int32_t> m_vecSlowChance;      // +0x868 str "slow_chance"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Element, m_vecSlowChance) == 0x868, "m_vecSlowChance");

// server.dll:0x33d2d0 (198 B)
void CDAC_Modifier_Synergy_Element::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecSlowAttackSpeed, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x679d54ff, "slow_attack_speed"));
    LoadKV3IntVector(m_vecSlowChance, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xd65ebcf3, "slow_chance"));
}

class CDAC_Modifier_Synergy_Champion : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecDmgPctPerAlliance; // +0x850 str "dmg_pct_per_alliance"
    CUtlVector<int32_t> m_vecHpPctPerAlliance;  // +0x868 str "hp_pct_per_alliance"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Champion, m_vecHpPctPerAlliance) == 0x868, "m_vecHpPctPerAlliance");

// server.dll:0x347640 (198 B)
void CDAC_Modifier_Synergy_Champion::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecDmgPctPerAlliance, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x01883511, "dmg_pct_per_alliance"));
    LoadKV3IntVector(m_vecHpPctPerAlliance, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xd39dc8dc, "hp_pct_per_alliance"));
}

class CDAC_Modifier_Synergy_Wild : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecSummonId;  // +0x850 str "summon_id"
    CUtlVector<float> m_vecSummonDelay; // +0x868 str "summon_delay"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Wild, m_vecSummonDelay) == 0x868, "m_vecSummonDelay");

// server.dll:0x34ac80 (198 B)
void CDAC_Modifier_Synergy_Wild::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecSummonId, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xcf64ec5b, "summon_id"));
    LoadKV3FloatVector(m_vecSummonDelay, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xe5568360, "summon_delay"));
}

class CDAC_Modifier_Synergy_Rogue : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecEvasionPct;        // +0x850 str "evasion_pct"
    CUtlVector<int32_t> m_vecBonusAttackDamage; // +0x868 str "bonus_attack_damage"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Rogue, m_vecBonusAttackDamage) == 0x868, "m_vecBonusAttackDamage");

// server.dll:0x34b9b0 (198 B)
void CDAC_Modifier_Synergy_Rogue::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecEvasionPct, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xd2f979ad, "evasion_pct"));
    LoadKV3IntVector(m_vecBonusAttackDamage, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x3cd7226d, "bonus_attack_damage"));
}

class CDAC_Modifier_Synergy_Magus : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    bool m_bTriggered;                  // +0x850 guess: the handler 0x34c2b0 returns at once when set
    CUtlVector<int32_t> m_vecHealthPct; // +0x858 str "health_pct"
    CUtlVector<float> m_vecDuration;    // +0x870 str "duration"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Magus, m_vecDuration) == 0x870, "m_vecDuration");

// server.dll:0x34c1d0 (198 B)
void CDAC_Modifier_Synergy_Magus::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecHealthPct, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x7cbadc74, "health_pct"));
    LoadKV3FloatVector(m_vecDuration, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x596322e2, "duration"));
}

class CDAC_Modifier_Synergy_DemonHunter : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecCritBonus;           // +0x850 str "crit_bonus"
    CUtlVector<int32_t> m_vecTargetDemonDistance; // +0x868 str "target_demon_distance"
    bool m_bCritAttack;                           // +0x880 guess: set while the current attack record is a crit
};
static_assert(offsetof(CDAC_Modifier_Synergy_DemonHunter, m_bCritAttack) == 0x880, "m_bCritAttack");

// server.dll:0x339630 (205 B)
void CDAC_Modifier_Synergy_DemonHunter::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecCritBonus, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xb068daf4, "crit_bonus"));
    LoadKV3IntVector(m_vecTargetDemonDistance, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xeb6c9139, "target_demon_distance"));
    m_bCritAttack = false;
}

class CDAC_Modifier_Synergy_Brawny : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;
    void RefreshTeamBonus(); // src: guess - server.dll:0x33d0a0 recomputes the bonus at +0x880 for the owner's team

    CUtlVector<int32_t> m_vecHpBonusKillMult; // +0x850 str "hp_bonus_kill_mult"
    CUtlVector<int32_t> m_vecRankMultiplier;  // +0x868 str "rank_multiplier"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Brawny, m_vecRankMultiplier) == 0x868, "m_vecRankMultiplier");

// server.dll:0x33cfc0 (205 B)
void CDAC_Modifier_Synergy_Brawny::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecHpBonusKillMult, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x20f7f550, "hp_bonus_kill_mult"));
    LoadKV3IntVector(m_vecRankMultiplier, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x60c9005d, "rank_multiplier"));
    RefreshTeamBonus();
}

class CDAC_Modifier_Synergy_Hunter : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecChance;           // +0x850 str "chance"
    CUtlVector<int32_t> m_vecNumAttacks;       // +0x868 str "num_attacks"
    CUtlVector<int32_t> m_vecBonusAttackSpeed; // +0x880 str "bonus_attack_speed"
    int32_t m_nBonusAttacksLeft;               // +0x898 guess: -1 means no volley is running
};
static_assert(offsetof(CDAC_Modifier_Synergy_Hunter, m_nBonusAttacksLeft) == 0x898, "m_nBonusAttacksLeft");

// server.dll:0x3347e0 (277 B)
void CDAC_Modifier_Synergy_Hunter::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    m_nBonusAttacksLeft = -1;
    LoadKV3IntVector(m_vecChance, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x8a9a5a4f, "chance"));
    LoadKV3IntVector(m_vecNumAttacks, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xbb02240c, "num_attacks"));
    LoadKV3IntVector(m_vecBonusAttackSpeed, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x0eb81d36, "bonus_attack_speed"));
}

class CDAC_Modifier_Synergy_Elf : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecEvasionBonus; // +0x850 str "evasion_bonus"
    CUtlVector<int32_t> m_vecAttackSpeed;  // +0x868 str "attack_speed"
    CUtlVector<int32_t> m_vecProcChance;   // +0x880 str "proc_chance"
    CUtlVector<float> m_vecBuffDuration;   // +0x898 str "buff_duration"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Elf, m_vecBuffDuration) == 0x898, "m_vecBuffDuration");

// server.dll:0x33b720 (336 B)
void CDAC_Modifier_Synergy_Elf::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecEvasionBonus, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x5c8aa405, "evasion_bonus"));
    LoadKV3IntVector(m_vecAttackSpeed, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xa6ba6473, "attack_speed"));
    LoadKV3IntVector(m_vecProcChance, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x7797a90a, "proc_chance"));
    LoadKV3FloatVector(m_vecBuffDuration, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xea9746ed, "buff_duration"));
}

class CDAC_Modifier_Synergy_SpiritBrother : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecDamage;        // +0x850 str "damage"
    CUtlVector<int32_t> m_vecBonusDamage;   // +0x868 str "bonus_damage"
    CUtlVector<float> m_vecDisableDuration; // +0x880 str "disable_duration"
    CUtlVector<float> m_vecMultiplier2star; // +0x898 str "multiplier_2star"
    CUtlVector<float> m_vecMultiplier3star; // +0x8b0 str "multiplier_3star"
};
static_assert(offsetof(CDAC_Modifier_Synergy_SpiritBrother, m_vecMultiplier3star) == 0x8b0, "m_vecMultiplier3star");

// server.dll:0x341c10 (392 B)
void CDAC_Modifier_Synergy_SpiritBrother::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecDamage, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x8c929c1b, "damage"));
    LoadKV3IntVector(m_vecBonusDamage, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x8f35c1be, "bonus_damage"));
    LoadKV3FloatVector(m_vecDisableDuration, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xc8ffa408, "disable_duration"));
    LoadKV3FloatVector(m_vecMultiplier2star, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x96073365, "multiplier_2star"));
    LoadKV3FloatVector(m_vecMultiplier3star, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x12791c3d, "multiplier_3star"));
}

class CDAC_Modifier_Synergy_Insect : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecInsectUnitId;          // +0x850 str "insect_unit_id"
    CUtlVector<int32_t> m_vecAlternateInsectUnitId; // +0x868 str "alternate_insect_unit_id"
    CUtlVector<int32_t> m_vecNumInsects;            // +0x880 str "num_insects"
    CUtlVector<float> m_vecMissChance;              // +0x898 str "miss_chance"
    CUtlVector<float> m_vecMissChanceDuration;      // +0x8b0 str "miss_chance_duration"
    CUtlVector<float> m_vecTickRate;                // +0x8c8 str "tick_rate"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Insect, m_vecTickRate) == 0x8c8, "m_vecTickRate");

// server.dll:0x33fd00 (482 B)
void CDAC_Modifier_Synergy_Insect::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecInsectUnitId, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x63a7a11a, "insect_unit_id"));
    LoadKV3IntVector(m_vecAlternateInsectUnitId, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xac6c1837, "alternate_insect_unit_id"));
    LoadKV3IntVector(m_vecNumInsects, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x6b9596f2, "num_insects"));
    LoadKV3FloatVector(m_vecMissChance, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xc770b1d1, "miss_chance"));
    LoadKV3FloatVector(m_vecMissChanceDuration, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x526758d4, "miss_chance_duration"));
    LoadKV3FloatVector(m_vecTickRate, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x454fe848, "tick_rate"));
    m_flThinkInterval = gpGlobals->m_flTickInterval;
    m_flThinkTimeAccumulator = 0.0f;
}

class CDAC_Modifier_Synergy_Knight : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecPhysicalReduction;       // +0x850 str "physical_reduction"
    CUtlVector<int32_t> m_vecPhysicalReductionExtra;  // +0x868 str "physical_reduction_extra"
    CUtlVector<int32_t> m_vecMagicalReduction;        // +0x880 str "magical_reduction"
    CUtlVector<int32_t> m_vecMagicalReductionExtra;   // +0x898 str "magical_reduction_extra"
    CUtlVector<int32_t> m_vecUnitIdForAlwaysAdjacent; // +0x8b0 str "unit_id_for_always_adjacent"
    CUtlVector<float> m_vecDuration;                  // +0x8c8 str "duration"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Knight, m_vecDuration) == 0x8c8, "m_vecDuration");

// server.dll:0x3358d0 (494 B)
void CDAC_Modifier_Synergy_Knight::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecPhysicalReduction, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xa049006f, "physical_reduction"));
    LoadKV3IntVector(m_vecMagicalReduction, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xc1058652, "magical_reduction"));
    LoadKV3IntVector(m_vecPhysicalReductionExtra, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x8c618f13, "physical_reduction_extra"));
    LoadKV3IntVector(m_vecMagicalReductionExtra, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xae4802ab, "magical_reduction_extra"));
    LoadKV3IntVector(m_vecUnitIdForAlwaysAdjacent, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x3f210183, "unit_id_for_always_adjacent"));
    LoadKV3FloatVector(m_vecDuration, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x596322e2, "duration"));
    m_flThinkInterval = gpGlobals->m_flTickInterval;
    m_flThinkTimeAccumulator = 0.0f;
    OnIntervalThink();
}

class CDAC_Modifier_Synergy_Void : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecPureDamagePercent; // +0x850 str "pure_damage_percent"
    CUtlVector<int32_t> m_vecProcChance;        // +0x868 str "proc_chance"
    CUtlVector<float> m_vecCooldown;            // +0x880 str "cooldown"
    CountdownTimer m_CooldownTimer;             // +0x898 guess: name; started with "cooldown"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Void, m_CooldownTimer) == 0x898, "m_CooldownTimer");

// server.dll:0x3488b0 (502 B)
void CDAC_Modifier_Synergy_Void::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecProcChance, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x7797a90a, "proc_chance"));
    LoadKV3IntVector(m_vecPureDamagePercent, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xf30e4733, "pure_damage_percent"));
    LoadKV3FloatVector(m_vecCooldown, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xfec90d22, "cooldown"));
    const float flCooldown = GetSynergyLevelValue(m_vecCooldown, GetSynergyLevel());
    const CGlobalVarsBase* pGlobals = gpGlobals;
    m_CooldownTimer.m_timestamp = (pGlobals ? pGlobals->GetCurTime() : 0.0f) + flCooldown;
    m_CooldownTimer.m_duration = flCooldown;
}

class CDAC_Modifier_Synergy_Assassin : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecCritChance;        // +0x850 str "crit_chance"
    CUtlVector<int32_t> m_vecCritBonus;         // +0x868 str "crit_bonus"
    CUtlVector<int32_t> m_vecBlindDuration;     // +0x880 str "blind_duration"
    CUtlVector<int32_t> m_vecBlindChance;       // +0x898 str "blind_chance"
    CUtlVector<int32_t> m_vecManaGainReduction; // +0x8b0 str "mana_gain_reduction"
    CUtlVector<int32_t> m_vecHealDamp;          // +0x8c8 str "heal_damp"
    CUtlVector<float> m_vecDuration;            // +0x8e0 str "duration"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Assassin, m_vecDuration) == 0x8e0, "m_vecDuration");

// server.dll:0x33aa50 (520 B)
void CDAC_Modifier_Synergy_Assassin::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecCritChance, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x6ade4306, "crit_chance"));
    LoadKV3IntVector(m_vecCritBonus, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xb068daf4, "crit_bonus"));
    LoadKV3IntVector(m_vecBlindDuration, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x9b33c788, "blind_duration"));
    LoadKV3IntVector(m_vecBlindChance, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xf16e7d5a, "blind_chance"));
    LoadKV3IntVector(m_vecManaGainReduction, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xedbfcb0f, "mana_gain_reduction"));
    LoadKV3IntVector(m_vecHealDamp, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xcab03705, "heal_damp"));
    LoadKV3FloatVector(m_vecDuration, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x596322e2, "duration"));
}

class CDAC_Modifier_Synergy_Fallen : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override;

    CUtlVector<int32_t> m_vecRadius;               // +0x850 str "radius"
    CUtlVector<int32_t> m_vecHeal;                 // +0x868 str "heal"
    CUtlVector<int32_t> m_vecDamageBonusPct;       // +0x880 str "damage_bonus_pct"
    CUtlVector<int32_t> m_vecResurrectHpPct;       // +0x898 str "resurrect_hp_pct"
    CUtlVector<int32_t> m_vecReviveTimes;          // +0x8b0 str "revive_times"
    CUtlVector<int32_t> m_vecCopyItems;            // +0x8c8 str "copy_items"
    CUtlVector<int32_t> m_vecCopyAbilityCooldowns; // +0x8e0 str "copy_ability_cooldowns"
    CUtlVector<int32_t> m_vecCopyItemCooldowns;    // +0x8f8 str "copy_item_cooldowns"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Fallen, m_vecCopyItemCooldowns) == 0x8f8, "m_vecCopyItemCooldowns");

// server.dll:0x348ff0 (622 B)
void CDAC_Modifier_Synergy_Fallen::OnCreated(KeyValues* pKV)
{
    m_nSynergyKeyword = pKV->GetInt("synergy_keyword");
    m_pSynergyData = LookupSynergy(m_nSynergyKeyword);
    LoadKV3IntVector(m_vecRadius, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x6dabcddc, "radius"));
    LoadKV3IntVector(m_vecHeal, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x243761f6, "heal"));
    LoadKV3IntVector(m_vecDamageBonusPct, m_pSynergyData->m_pKeyValues->FindMemberStatic(0xa5e8571b, "damage_bonus_pct"));
    LoadKV3IntVector(m_vecResurrectHpPct, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x76c9caff, "resurrect_hp_pct"));
    LoadKV3IntVector(m_vecReviveTimes, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x5fb7dcdb, "revive_times"));
    LoadKV3IntVector(m_vecCopyItems, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x7f3143c9, "copy_items"));
    LoadKV3IntVector(m_vecCopyAbilityCooldowns, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x1c1a86d1, "copy_ability_cooldowns"));
    LoadKV3IntVector(m_vecCopyItemCooldowns, m_pSynergyData->m_pKeyValues->FindMemberStatic(0x6d1fd90f, "copy_item_cooldowns"));
    m_flThinkInterval = gpGlobals->m_flTickInterval;
    m_flThinkTimeAccumulator = 0.0f;
    OnIntervalThink();
}
