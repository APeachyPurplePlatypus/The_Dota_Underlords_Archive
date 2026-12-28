#pragma once
// Alliance modifiers of server.dll whose class no other shared header declares.
// src: names and bases from RTTI; member names from the strings that each OnCreated reads (work/src/server.dll/synergy_modifiers_on_created.cpp).
#include "../../src/server.dll/include/dac_modifier_events.h"
#include "../../src/server.dll/include/i2_dac_modifier_synergy.h"
#include "server_timers.h"

class CDAC_Modifier_Synergy_Vigilant : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x347c60 (129 B)

    CDAC_NPC* m_pFocusTarget;               // +0x850 guess: unit that the VALIDATE_TARGET handler 0x347dc0 compares with
    bool m_bCritReady;                      // +0x858 guess: cleared when the crit is used
    CUtlVector<int32_t> m_vecDamagePercent; // +0x860 str "damage_percent"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Vigilant, m_vecDamagePercent) == 0x860, "m_vecDamagePercent");

class CDAC_Modifier_Synergy_Swordsman : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x34b710 (150 B)

    CUtlVector<int32_t> m_vecDamageBonusPct; // +0x850 str "damage_bonus_pct"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Swordsman, m_vecDamageBonusPct) == 0x850, "m_vecDamageBonusPct");

class CDAC_Modifier_Synergy_Shaman : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x334210 (198 B)
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_LANDED
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params); // server.dll:0x3342f0 (1008 B)

    CUtlVector<CDAC_NPC*> m_vecConvertedUnits; // +0x850 guess: the handler 0x3342f0 skips units listed here
    CUtlVector<int32_t> m_vecHops;             // +0x868 str "hops"
    CUtlVector<int32_t> m_vecPercentChance;    // +0x880 str "percent_chance"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Shaman, m_vecPercentChance) == 0x880, "m_vecPercentChance");

class CDAC_Modifier_Synergy_Warlock : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x3364e0 (198 B)

    CUtlVector<int32_t> m_vecLifestealPct; // +0x850 str "lifesteal_pct"
    CUtlVector<float> m_vecDuration;       // +0x868 str "duration"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Warlock, m_vecDuration) == 0x868, "m_vecDuration");

class CDAC_Modifier_Synergy_Troll : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x33b290 (198 B)

    CUtlVector<int32_t> m_vecAttackSpeedBonusTrolls; // +0x850 str "attack_speed_bonus_trolls"
    CUtlVector<int32_t> m_vecAttackSpeedBonusOthers; // +0x868 str "attack_speed_bonus_others"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Troll, m_vecAttackSpeedBonusOthers) == 0x868, "m_vecAttackSpeedBonusOthers");

class CDAC_Modifier_Synergy_Element : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x33d2d0 (198 B)

    CUtlVector<int32_t> m_vecSlowAttackSpeed; // +0x850 str "slow_attack_speed"
    CUtlVector<int32_t> m_vecSlowChance;      // +0x868 str "slow_chance"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Element, m_vecSlowChance) == 0x868, "m_vecSlowChance");

class CDAC_Modifier_Synergy_Champion : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x347640 (198 B)

    CUtlVector<int32_t> m_vecDmgPctPerAlliance; // +0x850 str "dmg_pct_per_alliance"
    CUtlVector<int32_t> m_vecHpPctPerAlliance;  // +0x868 str "hp_pct_per_alliance"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Champion, m_vecHpPctPerAlliance) == 0x868, "m_vecHpPctPerAlliance");

class CDAC_Modifier_Synergy_Wild : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x34ac80 (198 B)

    CUtlVector<int32_t> m_vecSummonId;  // +0x850 str "summon_id"
    CUtlVector<float> m_vecSummonDelay; // +0x868 str "summon_delay"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Wild, m_vecSummonDelay) == 0x868, "m_vecSummonDelay");

class CDAC_Modifier_Synergy_Brawny : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x33cfc0 (205 B)
    void RefreshTeamBonus(); // guess: name; server.dll:0x33d0a0 (545 B)

    CUtlVector<int32_t> m_vecHpBonusKillMult; // +0x850 str "hp_bonus_kill_mult"
    CUtlVector<int32_t> m_vecRankMultiplier;  // +0x868 str "rank_multiplier"
    int32_t m_nBonusHealth;                   // +0x880 guess: name; 0x33d0a0 stores the health for the kills of the owner's player
};
static_assert(offsetof(CDAC_Modifier_Synergy_Brawny, m_nBonusHealth) == 0x880, "m_nBonusHealth");

class CDAC_Modifier_Synergy_Hunter : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x3347e0 (277 B)

    CUtlVector<int32_t> m_vecChance;           // +0x850 str "chance"
    CUtlVector<int32_t> m_vecNumAttacks;       // +0x868 str "num_attacks"
    CUtlVector<int32_t> m_vecBonusAttackSpeed; // +0x880 str "bonus_attack_speed"
    int32_t m_nBonusAttacksLeft;               // +0x898 guess: -1 means no volley is running
};
static_assert(offsetof(CDAC_Modifier_Synergy_Hunter, m_nBonusAttacksLeft) == 0x898, "m_nBonusAttacksLeft");

class CDAC_Modifier_Synergy_Elf : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x33b720 (336 B)

    CUtlVector<int32_t> m_vecEvasionBonus; // +0x850 str "evasion_bonus"
    CUtlVector<int32_t> m_vecAttackSpeed;  // +0x868 str "attack_speed"
    CUtlVector<int32_t> m_vecProcChance;   // +0x880 str "proc_chance"
    CUtlVector<float> m_vecBuffDuration;   // +0x898 str "buff_duration"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Elf, m_vecBuffDuration) == 0x898, "m_vecBuffDuration");

class CDAC_Modifier_Synergy_SpiritBrother : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x341c10 (392 B)

    CUtlVector<int32_t> m_vecDamage;        // +0x850 str "damage"
    CUtlVector<int32_t> m_vecBonusDamage;   // +0x868 str "bonus_damage"
    CUtlVector<float> m_vecDisableDuration; // +0x880 str "disable_duration"
    CUtlVector<float> m_vecMultiplier2star; // +0x898 str "multiplier_2star"
    CUtlVector<float> m_vecMultiplier3star; // +0x8b0 str "multiplier_3star"
};
static_assert(offsetof(CDAC_Modifier_Synergy_SpiritBrother, m_vecMultiplier3star) == 0x8b0, "m_vecMultiplier3star");

class CDAC_Modifier_Synergy_Insect : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x33fd00 (482 B)
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_UNIT_SUMMONED
    CModifierFunctionResult OnUnitSummoned(const CModifierParams& params); // server.dll:0x340180 (1051 B)

    CUtlVector<int32_t> m_vecInsectUnitId;          // +0x850 str "insect_unit_id"
    CUtlVector<int32_t> m_vecAlternateInsectUnitId; // +0x868 str "alternate_insect_unit_id"
    CUtlVector<int32_t> m_vecNumInsects;            // +0x880 str "num_insects"
    CUtlVector<float> m_vecMissChance;              // +0x898 str "miss_chance"
    CUtlVector<float> m_vecMissChanceDuration;      // +0x8b0 str "miss_chance_duration"
    CUtlVector<float> m_vecTickRate;                // +0x8c8 str "tick_rate"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Insect, m_vecTickRate) == 0x8c8, "m_vecTickRate");

class CDAC_Modifier_Synergy_Knight : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x3358d0 (494 B)
    void OnIntervalThink() override; // slot 67, server.dll:0x335bc0 (2328 B)
    // src: schema enum modifierfunction, the names of the two handlers
    CModifierFunctionResult GetModifierIncomingPhysicalDamage_Percentage(const CModifierParams& params);
    CModifierFunctionResult GetModifierMagicalResistanceDirectModification(const CModifierParams& params);

    CUtlVector<int32_t> m_vecPhysicalReduction;       // +0x850 str "physical_reduction"
    CUtlVector<int32_t> m_vecPhysicalReductionExtra;  // +0x868 str "physical_reduction_extra"
    CUtlVector<int32_t> m_vecMagicalReduction;        // +0x880 str "magical_reduction"
    CUtlVector<int32_t> m_vecMagicalReductionExtra;   // +0x898 str "magical_reduction_extra"
    CUtlVector<int32_t> m_vecUnitIdForAlwaysAdjacent; // +0x8b0 str "unit_id_for_always_adjacent"
    CUtlVector<float> m_vecDuration;                  // +0x8c8 str "duration"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Knight, m_vecDuration) == 0x8c8, "m_vecDuration");

class CDAC_Modifier_Synergy_Void : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x3488b0 (502 B)
    // src: schema enum modifierfunction MODIFIER_EVENT_ON_ATTACK_LANDED
    CModifierFunctionResult OnAttackLanded(const CModifierParams& params); // server.dll:0x348ac0 (1313 B)

    CUtlVector<int32_t> m_vecPureDamagePercent; // +0x850 str "pure_damage_percent"
    CUtlVector<int32_t> m_vecProcChance;        // +0x868 str "proc_chance"
    CUtlVector<float> m_vecCooldown;            // +0x880 str "cooldown"
    CountdownTimer m_CooldownTimer;             // +0x898 guess: name; started with "cooldown"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Void, m_CooldownTimer) == 0x898, "m_CooldownTimer");

class CDAC_Modifier_Synergy_Assassin : public CDAC_Modifier_Synergy {
public:
    void OnCreated(KeyValues* pKV) override; // server.dll:0x33aa50 (520 B)

    CUtlVector<int32_t> m_vecCritChance;        // +0x850 str "crit_chance"
    CUtlVector<int32_t> m_vecCritBonus;         // +0x868 str "crit_bonus"
    CUtlVector<int32_t> m_vecBlindDuration;     // +0x880 str "blind_duration"
    CUtlVector<int32_t> m_vecBlindChance;       // +0x898 str "blind_chance"
    CUtlVector<int32_t> m_vecManaGainReduction; // +0x8b0 str "mana_gain_reduction"
    CUtlVector<int32_t> m_vecHealDamp;          // +0x8c8 str "heal_damp"
    CUtlVector<float> m_vecDuration;            // +0x8e0 str "duration"
};
static_assert(offsetof(CDAC_Modifier_Synergy_Assassin, m_vecDuration) == 0x8e0, "m_vecDuration");
