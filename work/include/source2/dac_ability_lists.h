#pragma once
// 71 abilities of the server whose own members are per-level value lists only.
// src: RTTI and schema (server.dll.json: size, base) of each class; the keys, offsets and element types (int or float loader) are
//      those of the class's own Spawn (vtable slot 7, address at the declaration). Members are named after their keys.
#include "dac_item_dtors.h" // CDAC_Ability
#include "particle_index.h"

class CDAC_Ability_Slark_Pounce : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xd19a0

    CUtlVector<float> m_vecDisarmDuration; // +0x538
};
static_assert(sizeof(CDAC_Ability_Slark_Pounce) == 0x550, "CDAC_Ability_Slark_Pounce size");

class CDAC_TemplarAssassin_Refraction : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xd2670

    CUtlVector<int32_t> m_vecInstances; // +0x538
    CUtlVector<int32_t> m_vecBonusDamage; // +0x550
    CUtlVector<int32_t> m_vecDamageThreshold; // +0x568
    CUtlVector<float> m_vecDuration; // +0x580
};
static_assert(sizeof(CDAC_TemplarAssassin_Refraction) == 0x598, "CDAC_TemplarAssassin_Refraction size");

class CDAC_Ability_Enchantress_NaturesAttendants : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xd4eb0

    CUtlVector<float> m_vecHealInterval; // +0x538
    CUtlVector<float> m_vecHeal; // +0x550
    CUtlVector<int32_t> m_vecRadius; // +0x568
    CUtlVector<float> m_vecDuration; // +0x580
    CUtlVector<int32_t> m_vecWispCount; // +0x598
};
static_assert(sizeof(CDAC_Ability_Enchantress_NaturesAttendants) == 0x5b0, "CDAC_Ability_Enchantress_NaturesAttendants size");

class CDAC_Ability_Gyrocopter_Call_Down : public CDAC_Ability {
public:
    CDAC_Ability_Gyrocopter_Call_Down(); // server.dll:0x17f8a0
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xd6500
    void OnSpellStart() override; // slot 245: server.dll:0xd6960

    CUtlVector<int32_t> m_vecSlowDurationFirst; // +0x538
    CUtlVector<int32_t> m_vecSlowDurationSecond; // +0x550
    CUtlVector<int32_t> m_vecDamageFirst; // +0x568
    CUtlVector<int32_t> m_vecDamageSecond; // +0x580
    CUtlVector<float> m_vecSlowFirst; // +0x598
    CUtlVector<float> m_vecSlowSecond; // +0x5b0
    CUtlVector<int32_t> m_vecRadius; // +0x5c8
    CUtlVector<int32_t> m_vecRangeScepter; // +0x5e0
    CUtlVector<int32_t> m_vecDamageSecondScepter; // +0x5f8
};
static_assert(sizeof(CDAC_Ability_Gyrocopter_Call_Down) == 0x610, "CDAC_Ability_Gyrocopter_Call_Down size");

class CDAC_Viper_NetherToxin : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xda700

    CUtlVector<float> m_vecDuration; // +0x538
    CUtlVector<float> m_vecDamage; // +0x550
    CUtlVector<int32_t> m_vecRadius; // +0x568
};
static_assert(sizeof(CDAC_Viper_NetherToxin) == 0x580, "CDAC_Viper_NetherToxin size");

class CDAC_Ability_Terrorblade_Metamorph : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xe5bf0

    CUtlVector<int32_t> m_vecDuration; // +0x538
    CUtlVector<int32_t> m_vecBonusAttackDamage; // +0x550
    CUtlVector<int32_t> m_vecBonusAttackRange; // +0x568
    CUtlVector<int32_t> m_vecBonusAttackSpeed; // +0x580
};
static_assert(sizeof(CDAC_Ability_Terrorblade_Metamorph) == 0x598, "CDAC_Ability_Terrorblade_Metamorph size");

class CDAC_Ability_Tinker_HeatSeekingMissile : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xe9310

    CUtlVector<int32_t> m_vecTargets; // +0x538
    CUtlVector<int32_t> m_vecDamagePerMissile; // +0x550
    CUtlVector<int32_t> m_vecProjectileSpeed; // +0x568
};
static_assert(sizeof(CDAC_Ability_Tinker_HeatSeekingMissile) == 0x580, "CDAC_Ability_Tinker_HeatSeekingMissile size");

class CDAC_Ability_Slardar_Amplify_Damage : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xebec0

    CUtlVector<int32_t> m_vecArmorReduction; // +0x538
    CUtlVector<float> m_vecDuration; // +0x550
    CUtlVector<int32_t> m_vecBashDamage; // +0x568
    CUtlVector<float> m_vecBashDuration; // +0x580
};
static_assert(sizeof(CDAC_Ability_Slardar_Amplify_Damage) == 0x598, "CDAC_Ability_Slardar_Amplify_Damage size");

class CDAC_Ability_ChaosKnight_Chaos_Bolt : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xecdf0

    CUtlVector<int32_t> m_vecDamageMin; // +0x538
    CUtlVector<int32_t> m_vecDamageMax; // +0x550
    CUtlVector<int32_t> m_vecStunMin; // +0x568
    CUtlVector<int32_t> m_vecStunMax; // +0x580
    CUtlVector<int32_t> m_vecChaosBoltSpeed; // +0x598
};
static_assert(sizeof(CDAC_Ability_ChaosKnight_Chaos_Bolt) == 0x5b0, "CDAC_Ability_ChaosKnight_Chaos_Bolt size");

class CDAC_Ability_Alchemist_AcidSpray : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xef060
    void OnSpellStart() override; // slot 245: server.dll:0x0ef2e0

    CUtlVector<int32_t> m_vecRadius; // +0x538
    CUtlVector<float> m_vecDuration; // +0x550
    CUtlVector<int32_t> m_vecDamage; // +0x568
    CUtlVector<int32_t> m_vecArmorReduction; // +0x580
    CUtlVector<float> m_vecTickRate; // +0x598
};
static_assert(sizeof(CDAC_Ability_Alchemist_AcidSpray) == 0x5b0, "CDAC_Ability_Alchemist_AcidSpray size");

class CDAC_Axe_BerserkersCall : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xf1be0
    void OnSpellStart() override; // slot 245: server.dll:0x0f1d90

    CUtlVector<int32_t> m_vecBonusArmor; // +0x538
    CUtlVector<float> m_vecDuration; // +0x550
    CUtlVector<int32_t> m_vecRadius; // +0x568
};
static_assert(sizeof(CDAC_Axe_BerserkersCall) == 0x580, "CDAC_Axe_BerserkersCall size");

class CDAC_Ability_Tidehunter_Ravage : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xf45d0

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<int32_t> m_vecProjectileSpeed; // +0x550
    CUtlVector<int32_t> m_vecCells; // +0x568
    CUtlVector<float> m_vecDuration; // +0x580
};
static_assert(sizeof(CDAC_Ability_Tidehunter_Ravage) == 0x598, "CDAC_Ability_Tidehunter_Ravage size");

class CDAC_Ability_Viper_Corrosive_Skin : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecSpecial0; // +0x538 guess: element type; its Spawn loads no key into it
    CUtlVector<int32_t> m_vecSpecial1; // +0x550 guess: element type; its Spawn loads no key into it
    CUtlVector<int32_t> m_vecSpecial2; // +0x568 guess: element type; its Spawn loads no key into it
    CUtlVector<int32_t> m_vecSpecial3; // +0x580 guess: element type; its Spawn loads no key into it
};
static_assert(sizeof(CDAC_Ability_Viper_Corrosive_Skin) == 0x598, "CDAC_Ability_Viper_Corrosive_Skin size");

class CDAC_Ability_BountyHunter_ShurikenToss : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x102670

    CUtlVector<int32_t> m_vecSpeed; // +0x538
    CUtlVector<int32_t> m_vecDamage; // +0x550
    CUtlVector<float> m_vecStunDuration; // +0x568
};
static_assert(sizeof(CDAC_Ability_BountyHunter_ShurikenToss) == 0x580, "CDAC_Ability_BountyHunter_ShurikenToss size");

class CDAC_Juggernaut_BladeFury : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x105e50

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<int32_t> m_vecRadius; // +0x550
    CUtlVector<float> m_vecDuration; // +0x568
    CUtlVector<float> m_vecDamageTick; // +0x580
};
static_assert(sizeof(CDAC_Juggernaut_BladeFury) == 0x598, "CDAC_Juggernaut_BladeFury size");

class CDAC_QueenOfPain_ScreamOfPain : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x107380
    void OnSpellStart() override; // slot 245: server.dll:0x107530

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<int32_t> m_vecRadius; // +0x550
    CUtlVector<int32_t> m_vecProjectileSpeed; // +0x568
};
static_assert(sizeof(CDAC_QueenOfPain_ScreamOfPain) == 0x580, "CDAC_QueenOfPain_ScreamOfPain size");

class CDAC_Pudge_MeatHook : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x109ba0

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<int32_t> m_vecHookSpeed; // +0x550
};
static_assert(sizeof(CDAC_Pudge_MeatHook) == 0x568, "CDAC_Pudge_MeatHook size");

class CDAC_Timbersaw_WhirlingDeath : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x10c350
    void OnSpellStart() override; // slot 245: server.dll:0x10c480

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<int32_t> m_vecRadius; // +0x550
};
static_assert(sizeof(CDAC_Timbersaw_WhirlingDeath) == 0x568, "CDAC_Timbersaw_WhirlingDeath size");

class CDAC_Necrophos_DeathPulse : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x10cd90
    void OnSpellStart() override; // slot 245: server.dll:0x10d190

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<int32_t> m_vecHeal; // +0x550
    CUtlVector<int32_t> m_vecRadius; // +0x568
    CUtlVector<int32_t> m_vecProjectileSpeed; // +0x580
};
static_assert(sizeof(CDAC_Necrophos_DeathPulse) == 0x598, "CDAC_Necrophos_DeathPulse size");

class CDAC_Clockwerk_BatteryAssault : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x10dba0

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<int32_t> m_vecRadiusInCells; // +0x550
    CUtlVector<float> m_vecDuration; // +0x568
    CUtlVector<float> m_vecDamageTick; // +0x580
    CUtlVector<float> m_vecStun; // +0x598
};
static_assert(sizeof(CDAC_Clockwerk_BatteryAssault) == 0x5b0, "CDAC_Clockwerk_BatteryAssault size");

class CDAC_Enigma_MidnightPulse : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x10ef70

    CUtlVector<float> m_vecDuration; // +0x538
    CUtlVector<float> m_vecDamagePercent; // +0x550
    CUtlVector<int32_t> m_vecRadius; // +0x568
    CUtlVector<int32_t> m_vecSlowPercent; // +0x580
};
static_assert(sizeof(CDAC_Enigma_MidnightPulse) == 0x598, "CDAC_Enigma_MidnightPulse size");

class CDAC_Ability_Omniknight_Purification : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x1188a0
    void* FindBestTarget() override; // slot 218: server.dll:0x118a80
    void OnSpellStart() override; // slot 245: server.dll:0x118e30

    CUtlVector<int32_t> m_vecRadius; // +0x538
    CUtlVector<int32_t> m_vecHeal; // +0x550
};
static_assert(sizeof(CDAC_Ability_Omniknight_Purification) == 0x568, "CDAC_Ability_Omniknight_Purification size");

class CDAC_Venomancer_PlagueWard : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x11b740

    CUtlVector<int32_t> m_vecSummonID; // +0x538
    CUtlVector<int32_t> m_vecNumWards; // +0x550
    CUtlVector<int32_t> m_vecWardMagicResist; // +0x568
};
static_assert(sizeof(CDAC_Venomancer_PlagueWard) == 0x580, "CDAC_Venomancer_PlagueWard size");

class CDAC_NaturesProphet_Summon : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x11e670

    CUtlVector<int32_t> m_vecSummonID; // +0x538
    CUtlVector<int32_t> m_vecSummonInBackline; // +0x550
};
static_assert(sizeof(CDAC_NaturesProphet_Summon) == 0x568, "CDAC_NaturesProphet_Summon size");

class CDAC_LoneDruid_SummonBear : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x11f490

    CUtlVector<int32_t> m_vecSummonID; // +0x538
};
static_assert(sizeof(CDAC_LoneDruid_SummonBear) == 0x550, "CDAC_LoneDruid_SummonBear size");

class CDAC_TechiesBomb : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x1217c0

    CUtlVector<float> m_vecExplodeTime; // +0x538
    CUtlVector<int32_t> m_vecDamage; // +0x550
    CUtlVector<int32_t> m_vecRange; // +0x568
    CUtlVector<int32_t> m_vecSummonID; // +0x580
};
static_assert(sizeof(CDAC_TechiesBomb) == 0x598, "CDAC_TechiesBomb size");

class CDAC_Ability_Disruptor_StaticStorm : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x1249c0

    CUtlVector<int32_t> m_vecRadius; // +0x538
    CUtlVector<int32_t> m_vecPulses; // +0x550
    CUtlVector<int32_t> m_vecDamageTotal; // +0x568
    CUtlVector<float> m_vecDuration; // +0x580
};
static_assert(sizeof(CDAC_Ability_Disruptor_StaticStorm) == 0x598, "CDAC_Ability_Disruptor_StaticStorm size");

class CDAC_Ability_Lina_LagunaBlade : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x125aa0

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<float> m_vecDamageDelay; // +0x550
    CUtlVector<float> m_vecFireDuration; // +0x568
};
static_assert(sizeof(CDAC_Ability_Lina_LagunaBlade) == 0x580, "CDAC_Ability_Lina_LagunaBlade size");

class CDAC_Ability_Sven_GodsStrength : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x12d460

    CUtlVector<int32_t> m_vecBonusDamageFromCast; // +0x538
};
static_assert(sizeof(CDAC_Ability_Sven_GodsStrength) == 0x550, "CDAC_Ability_Sven_GodsStrength size");

class CDAC_Ability_Warlock_Shadow_Word : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x12f850

    CUtlVector<int32_t> m_vecDamageTick; // +0x538
    CUtlVector<int32_t> m_vecHealTick; // +0x550
    CUtlVector<float> m_vecDuration; // +0x568
    CUtlVector<float> m_vecBurstPct; // +0x580
    CUtlVector<int32_t> m_vecAllyHealthPct; // +0x598
};
static_assert(sizeof(CDAC_Ability_Warlock_Shadow_Word) == 0x5b0, "CDAC_Ability_Warlock_Shadow_Word size");

class CDAC_ArcWarden_MagneticField : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x131ff0

    CUtlVector<int32_t> m_vecEvasionChance; // +0x538
    CUtlVector<int32_t> m_vecBonusAttackSpeed; // +0x550
    CUtlVector<float> m_vecDuration; // +0x568
};
static_assert(sizeof(CDAC_ArcWarden_MagneticField) == 0x580, "CDAC_ArcWarden_MagneticField size");

class CDAC_ArcWarden_TempestDouble_NoItems : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x135360

    CUtlVector<int32_t> m_vecCloneDmgReduction; // +0x538
    CUtlVector<int32_t> m_vecCloneManaPctLossPer; // +0x550
};
static_assert(sizeof(CDAC_ArcWarden_TempestDouble_NoItems) == 0x568, "CDAC_ArcWarden_TempestDouble_NoItems size");

class CDAC_Ability_Roshan_SpellImmune : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x139100

    CUtlVector<float> m_vecMagicImmuneDuration; // +0x538
    CUtlVector<float> m_vecCooldown; // +0x550
};
static_assert(sizeof(CDAC_Ability_Roshan_SpellImmune) == 0x568, "CDAC_Ability_Roshan_SpellImmune size");

class CDAC_Thunder_Lizard_Bloodlust : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x139830

    CUtlVector<int32_t> m_vecModelscale; // +0x538
    CUtlVector<int32_t> m_vecBonusMovementSpeed; // +0x550
    CUtlVector<int32_t> m_vecBonusAttackSpeed; // +0x568
    CUtlVector<int32_t> m_vecSelfBonus; // +0x580
    CUtlVector<float> m_vecDuration; // +0x598
};
static_assert(sizeof(CDAC_Thunder_Lizard_Bloodlust) == 0x5b0, "CDAC_Thunder_Lizard_Bloodlust size");

class CDAC_Ability_Legion_Commander_Duel : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x13eee0

    CUtlVector<float> m_vecStunDuration; // +0x538
    CUtlVector<int32_t> m_vecWinnerBonusDamageKillMult; // +0x550
};
static_assert(sizeof(CDAC_Ability_Legion_Commander_Duel) == 0x568, "CDAC_Ability_Legion_Commander_Duel size");

class CDAC_Ability_Nyx_Assassin_SpikedCarapace : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x142c80

    CUtlVector<float> m_vecReflectDuration; // +0x538
    CUtlVector<float> m_vecStunDuration; // +0x550
    CUtlVector<int32_t> m_vecDamageTakenReflectPercentage; // +0x568
};
static_assert(sizeof(CDAC_Ability_Nyx_Assassin_SpikedCarapace) == 0x580, "CDAC_Ability_Nyx_Assassin_SpikedCarapace size");

class CDAC_Ability_Broodmother_Spin_Web : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x148400

    CUtlVector<float> m_vecDuration; // +0x538
    CUtlVector<int32_t> m_vecRadius; // +0x550
    CUtlVector<int32_t> m_vecDebuffSpeed; // +0x568
    CUtlVector<int32_t> m_vecDebuffAttackSpeed; // +0x580
    CUtlVector<int32_t> m_vecDebuffCastingSpeed; // +0x598
};
static_assert(sizeof(CDAC_Ability_Broodmother_Spin_Web) == 0x5b0, "CDAC_Ability_Broodmother_Spin_Web size");

class CDAC_Ability_Hobgen_Firebomb : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x14f770

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<int32_t> m_vecRadius; // +0x550
    CUtlVector<float> m_vecFireDuration; // +0x568
};
static_assert(sizeof(CDAC_Ability_Hobgen_Firebomb) == 0x580, "CDAC_Ability_Hobgen_Firebomb size");

class CDAC_Ability_Bristleback_QuillSpray : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x1592c0

    CUtlVector<int32_t> m_vecRadius; // +0x538
    CUtlVector<float> m_vecQuillBaseDamage; // +0x550
    CUtlVector<float> m_vecQuillStackDamage; // +0x568
    CUtlVector<int32_t> m_vecMaxStacks; // +0x580
};
static_assert(sizeof(CDAC_Ability_Bristleback_QuillSpray) == 0x598, "CDAC_Ability_Bristleback_QuillSpray size");

class CDAC_Ability_CrystalMaiden_Frostbite : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x11aae0

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<float> m_vecDuration; // +0x550
};
static_assert(sizeof(CDAC_Ability_CrystalMaiden_Frostbite) == 0x568, "CDAC_Ability_CrystalMaiden_Frostbite size");

class CDAC_Ability_VoidSpirit_Dissimilate : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x1640f0

    CUtlVector<int32_t> m_vecBonusDamage; // +0x538
    CUtlVector<float> m_vecDisappearDuration; // +0x550
    CUtlVector<int32_t> m_vecDamageDistance; // +0x568
    CUtlVector<int32_t> m_vecArmorReduction; // +0x580
    CUtlVector<float> m_vecArmorReductionDuration; // +0x598
};
static_assert(sizeof(CDAC_Ability_VoidSpirit_Dissimilate) == 0x5b0, "CDAC_Ability_VoidSpirit_Dissimilate size");

class CDAC_Ability_GrannyLizard_Bazooka : public CDAC_Ability {
public:
    CDAC_Ability_GrannyLizard_Bazooka(); // server.dll:0x18b690
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x1690f0

    CUtlVector<int32_t> m_vecImpactRadius; // +0x538
    CUtlVector<float> m_vecBurnDuration; // +0x550
    CUtlVector<int32_t> m_vecProjectileCount; // +0x568
    CUtlVector<float> m_vecProjectileFireRate; // +0x580
    CUtlVector<int32_t> m_vecProjectileMinDistance; // +0x598
    CUtlVector<int32_t> m_vecAttackSlow; // +0x5b0
    CUtlVector<float> m_vecAttackSlowDuration; // +0x5c8
    CUtlVector<float> m_vecMagmaDuration; // +0x5e0
    CUtlVector<int32_t> m_vecDamage; // +0x5f8
};
static_assert(sizeof(CDAC_Ability_GrannyLizard_Bazooka) == 0x610, "CDAC_Ability_GrannyLizard_Bazooka size");

class CDAC_Ability_Axe_Culling_Blade : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x16d1f0

    CUtlVector<int32_t> m_vecTargetPercentHealthThreshold; // +0x538
};
static_assert(sizeof(CDAC_Ability_Axe_Culling_Blade) == 0x550, "CDAC_Ability_Axe_Culling_Blade size");

class CDAC_ShadowShaman_MassSerpentWard : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x16e6c0

    CUtlVector<int32_t> m_vecSummonID; // +0x538
    CUtlVector<int32_t> m_vecWardMagicResist; // +0x550
    CUtlVector<int32_t> m_vecMovespeed; // +0x568
    CUtlVector<float> m_vecDuration; // +0x580
};
static_assert(sizeof(CDAC_ShadowShaman_MassSerpentWard) == 0x598, "CDAC_ShadowShaman_MassSerpentWard size");

class CDAC_Ability_Lifestealer_Rage : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x17dfd0

    CUtlVector<int32_t> m_vecBonusMovementSpeedPct; // +0x538
    CUtlVector<int32_t> m_vecBonusAttackSpeed; // +0x550
    CUtlVector<float> m_vecDuration; // +0x568
};
static_assert(sizeof(CDAC_Ability_Lifestealer_Rage) == 0x580, "CDAC_Ability_Lifestealer_Rage size");

class CDAC_Ability_Tombstone_Raise_Zombies_Old : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x24f750

    CUtlVector<int32_t> m_vecRange; // +0x538
};
static_assert(sizeof(CDAC_Ability_Tombstone_Raise_Zombies_Old) == 0x550, "CDAC_Ability_Tombstone_Raise_Zombies_Old size");

class CDAC_Ability_Barricade_Aura_Old : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x24f750

    CUtlVector<int32_t> m_vecRange; // +0x538
};
static_assert(sizeof(CDAC_Ability_Barricade_Aura_Old) == 0x550, "CDAC_Ability_Barricade_Aura_Old size");

class CDAC_TargetDummyTauntOld : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x2512f0
    void OnSpellStart() override; // slot 245: server.dll:0x251420

    CUtlVector<float> m_vecDuration; // +0x538
    CUtlVector<int32_t> m_vecRadius; // +0x550
};
static_assert(sizeof(CDAC_TargetDummyTauntOld) == 0x568, "CDAC_TargetDummyTauntOld size");

class CDAC_Ability_HealingWard_HealingAura_Old : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x251d00

    CUtlVector<int32_t> m_vecHealthRegen; // +0x538
    CUtlVector<int32_t> m_vecHealRange; // +0x550
};
static_assert(sizeof(CDAC_Ability_HealingWard_HealingAura_Old) == 0x568, "CDAC_Ability_HealingWard_HealingAura_Old size");

class CDAC_TargetDummyTaunt : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x290d40

    CUtlVector<float> m_vecDuration; // +0x538
    CUtlVector<int32_t> m_vecRadius; // +0x550
    CUtlVector<int32_t> m_vecSupportRadius; // +0x568
};
static_assert(sizeof(CDAC_TargetDummyTaunt) == 0x580, "CDAC_TargetDummyTaunt size");

class CDAC_Ability_Tombstone_Raise_Zombies : public CDAC_Ability {
public:
    CUtlVector<int32_t> m_vecSpecial0; // +0x538 guess: element type; its Spawn loads no key into it
};
static_assert(sizeof(CDAC_Ability_Tombstone_Raise_Zombies) == 0x550, "CDAC_Ability_Tombstone_Raise_Zombies size");

class CDAC_Ability_Rubick_FadeBolt : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x303270

    CUtlVector<int32_t> m_vecJumpRange; // +0x538
    CUtlVector<int32_t> m_vecJumps; // +0x550
    CUtlVector<float> m_vecDuration; // +0x568
    CUtlVector<int32_t> m_vecDamage; // +0x580
    CUtlVector<int32_t> m_vecDamageReductionPct; // +0x598
};
static_assert(sizeof(CDAC_Ability_Rubick_FadeBolt) == 0x5b0, "CDAC_Ability_Rubick_FadeBolt size");

class CDAC_Ability_Cinderwall_Aura : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x3541b0

    CUtlVector<int32_t> m_vecRange; // +0x538
    CUtlVector<float> m_vecFireDuration; // +0x550
};
static_assert(sizeof(CDAC_Ability_Cinderwall_Aura) == 0x568, "CDAC_Ability_Cinderwall_Aura size");

class CDAC_Ability_Anessix_PurePain : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x35a1b0

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<float> m_vecDuration; // +0x550
};
static_assert(sizeof(CDAC_Ability_Anessix_PurePain) == 0x568, "CDAC_Ability_Anessix_PurePain size");

class CDAC_Ability_Anessix_Enthrall : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x35de40

    CUtlVector<float> m_vecTargetDuration; // +0x538
    CUtlVector<float> m_vecEnthrallDuration; // +0x550
    CUtlVector<float> m_vecManaPct; // +0x568
    CUtlVector<int32_t> m_vecArmorReduction; // +0x580
};
static_assert(sizeof(CDAC_Ability_Anessix_Enthrall) == 0x598, "CDAC_Ability_Anessix_Enthrall size");

class CDAC_Ability_Hobgen_Supercharged : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x38cfc0

    CUtlVector<int32_t> m_vecSpecial0; // +0x538 guess: element type; its Spawn loads no key into it
    CUtlVector<int32_t> m_vecAspd; // +0x550
    CUtlVector<int32_t> m_vecModelScale; // +0x568
};
static_assert(sizeof(CDAC_Ability_Hobgen_Supercharged) == 0x580, "CDAC_Ability_Hobgen_Supercharged size");

class CDAC_Ability_Hobgen_LetsGoCrazy : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x38f940

    CUtlVector<int32_t> m_vecAspd; // +0x538
    CUtlVector<int32_t> m_vecModelScale; // +0x550
};
static_assert(sizeof(CDAC_Ability_Hobgen_LetsGoCrazy) == 0x568, "CDAC_Ability_Hobgen_LetsGoCrazy size");

class CDAC_Ability_Hobgen_AirStrike : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x3921a0

    CUtlVector<float> m_vecDelay; // +0x538
    CUtlVector<float> m_vecFireDuration; // +0x550
    CUtlVector<int32_t> m_vecDamage; // +0x568
    CUtlVector<int32_t> m_vecStrikes; // +0x580
    CUtlVector<int32_t> m_vecRange; // +0x598
};
static_assert(sizeof(CDAC_Ability_Hobgen_AirStrike) == 0x5b0, "CDAC_Ability_Hobgen_AirStrike size");

class CDAC_Ability_Jull_Beeftron : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x396410
    bool CheckCastCondition() override; // slot 236: server.dll:0x3966e0

    CUtlVector<int32_t> m_vecDamageReductionPct; // +0x538
    CUtlVector<int32_t> m_vecHealPct; // +0x550
    CUtlVector<int32_t> m_vecAttackSpeed; // +0x568
    CUtlVector<int32_t> m_vecLifeStealPct; // +0x580
    CUtlVector<float> m_vecBuffDuration; // +0x598
};
static_assert(sizeof(CDAC_Ability_Jull_Beeftron) == 0x5b0, "CDAC_Ability_Jull_Beeftron size");

class CDAC_Ability_Jull_Punchtron : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x398290

    CUtlVector<int32_t> m_vecPunchDistance; // +0x538
    CUtlVector<int32_t> m_vecPunchDamage; // +0x550
    CUtlVector<float> m_vecStunDuration; // +0x568
};
static_assert(sizeof(CDAC_Ability_Jull_Punchtron) == 0x580, "CDAC_Ability_Jull_Punchtron size");

class CDAC_Ability_Jull_HappyHour : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x39ba60

    CUtlVector<int32_t> m_vecDamageDistributedPct; // +0x538
    CUtlVector<float> m_vecDamageDistributedDuration; // +0x550
    CUtlVector<float> m_vecDamageSuppressionDuration; // +0x568
    CUtlVector<int32_t> m_vecDamageDistributedTicks; // +0x580
    CUtlVector<int32_t> m_vecDamageIncreasePct; // +0x598
};
static_assert(sizeof(CDAC_Ability_Jull_HappyHour) == 0x5b0, "CDAC_Ability_Jull_HappyHour size");

class CDAC_Ability_Tiny_Toss : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xe42e0
    Vector GetCastTargetPosition() override; // slot 220: server.dll:0x0e39b0

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<int32_t> m_vecDamageRadius; // +0x550
    CUtlVector<float> m_vecStunDuration; // +0x568
    CDAC_NPC* m_pTarget; // +0x580 (schema)
};
static_assert(sizeof(CDAC_Ability_Tiny_Toss) == 0x588, "CDAC_Ability_Tiny_Toss size");

class CDAC_Ability_Lich_ChainFrost : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0xfec10

    int32_t m_SoundEventGuid; // +0x538 (schema) guess: type
    CUtlVector<int32_t> m_vecJumpRange; // +0x540
    CUtlVector<int32_t> m_vecJumps; // +0x558
    CUtlVector<float> m_vecSlowDuration; // +0x570
    CUtlVector<int32_t> m_vecDamage; // +0x588
    CUtlVector<int32_t> m_vecSlowValue; // +0x5a0
    int32_t m_iBounces; // +0x5b8 (schema)
};
static_assert(sizeof(CDAC_Ability_Lich_ChainFrost) == 0x5c0, "CDAC_Ability_Lich_ChainFrost size");

class CDAC_Ability_Treant_LeechSeed : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x113750

    CUtlVector<float> m_vecDamageInterval; // +0x538
    CUtlVector<float> m_vecDuration; // +0x550
    CUtlVector<int32_t> m_vecLeechDamage; // +0x568
    CUtlVector<int32_t> m_vecMovementSlow; // +0x580
    CUtlVector<int32_t> m_vecRadius; // +0x598
    CUtlVector<int32_t> m_vecProjectileSpeed; // +0x5b0
    CUtlVector<int32_t> m_vecBonusArmor; // +0x5c8
};
static_assert(sizeof(CDAC_Ability_Treant_LeechSeed) == 0x5e0, "CDAC_Ability_Treant_LeechSeed size");

class CDAC_Ability_Broodmother_Spawn_Spiderlings : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x149200

    CUtlVector<float> m_vecDebuffDuration; // +0x538
    CUtlVector<int32_t> m_vecDamage; // +0x550
    CUtlVector<int32_t> m_vecNumSpiderlings; // +0x568
    CUtlVector<int32_t> m_vecSpiderlingUnitId; // +0x580
    CUtlVector<int32_t> m_vecProjectileSpeed; // +0x598
    CUtlVector<int32_t> m_vecSpiderSpawnRadius; // +0x5b0
};
static_assert(sizeof(CDAC_Ability_Broodmother_Spawn_Spiderlings) == 0x5c8, "CDAC_Ability_Broodmother_Spawn_Spiderlings size");

class CDAC_Ability_EmberSpirit_SleightOfFist : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x15f800
    void StrikeNextTarget(); // server.dll:0x161810 guess: name

    ParticleIndex_t m_nFXMarkerIndex; // +0x538 (schema)
    CEntityHandle m_hHitHero; // +0x53c (schema)
    CUtlVector<int32_t> m_vecBonusDamage; // +0x540
    CUtlVector<int32_t> m_vecCells; // +0x558
    CUtlVector<float> m_vecAttackInterval; // +0x570
    CUtlVector<CEntityHandle> m_vecTargets; // +0x588 (schema) guess: element type
    Vector m_vCastLoc; // +0x5a0 (schema)
};
static_assert(sizeof(CDAC_Ability_EmberSpirit_SleightOfFist) == 0x5b0, "CDAC_Ability_EmberSpirit_SleightOfFist size");

class CDAC_Ability_Magnus_3star : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x17bef0
    void OnSpellStart() override; // slot 245: server.dll:0x17c3b0

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<float> m_vecDuration; // +0x550
    CUtlVector<int32_t> m_vecRadius; // +0x568
    ParticleIndex_t m_nFXIndex; // +0x580 (schema)
};
static_assert(sizeof(CDAC_Ability_Magnus_3star) == 0x588, "CDAC_Ability_Magnus_3star size");

class CDAC_Ability_VengefulSpirit_WaveOfTerror : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x2f4b20
    void* FindBestTarget() override; // slot 218: server.dll:0x2f4880

    CUtlVector<int32_t> m_vecProjectileDamage; // +0x538
    CUtlVector<float> m_vecDuration; // +0x550
    CUtlVector<int32_t> m_vecArmorLoss; // +0x568
    CUtlVector<int32_t> m_vecAbilityRange; // +0x580
    CUtlVector<int32_t> m_vecProjectileWidth; // +0x598
    CUtlVector<int32_t> m_vecProjectileSpeed; // +0x5b0
};
static_assert(sizeof(CDAC_Ability_VengefulSpirit_WaveOfTerror) == 0x5c8, "CDAC_Ability_VengefulSpirit_WaveOfTerror size");

class CDAC_Ability_SpiritBreaker_ChargeOfDarkness : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x2f92b0
    void* FindBestTarget() override; // slot 218: server.dll:0x2f9620
    bool OnProjectileHit(const DACProjectileHitInfo_t& info) override; // slot 255: server.dll:0x2faa40
    virtual void BashTarget(CDAC_NPC* pTarget, int32_t nDamage, float flStunDuration); // slot 271: server.dll:0x2fa330 guess: name
    virtual void FinishCharge(); // slot 272: server.dll:0x2fa860 guess: name (removes the charge modifier)

    Vector m_vProjectileLocation; // +0x538 (schema)
    CUtlVector<int32_t> m_vecDamage; // +0x548
    CUtlVector<int32_t> m_vecRadius; // +0x560
    CUtlVector<int32_t> m_vecCellRadius; // +0x578
    CUtlVector<int32_t> m_vecUseCellRadius; // +0x590
    CUtlVector<int32_t> m_vecSpeed; // +0x5a8
    CUtlVector<float> m_vecStunDuration; // +0x5c0
    CUtlVector<float> m_vecBashBounceDuration; // +0x5d8
    CDAC_NPC* m_pTarget; // +0x5f0 (schema)
    CUtlVector<CEntityHandle> m_vecTrackingProjectileHits; // +0x5f8 (schema) guess: element type
    int32_t m_iCurProjectileIndex; // +0x610 (schema)
    Vector m_vTargetLocation; // +0x614 (schema)
    Vector m_vChargeStartPos; // +0x620 (schema)
    bool m_bFinished; // +0x62c (schema)
};
static_assert(sizeof(CDAC_Ability_SpiritBreaker_ChargeOfDarkness) == 0x630, "CDAC_Ability_SpiritBreaker_ChargeOfDarkness size");

class CDAC_Ability_Meepo_Poof : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x2fe740
    void OnSpellStart() override; // slot 245: server.dll:0x2fedb0
    void OnChannelFinish(float flChannelTime) override; // server.dll:0x2fe870

    CUtlVector<int32_t> m_vecDamage; // +0x538
    CUtlVector<int32_t> m_vecDamageRadius; // +0x550
    ParticleIndex_t m_nFXIndex; // +0x568 (schema)
};
static_assert(sizeof(CDAC_Ability_Meepo_Poof) == 0x570, "CDAC_Ability_Meepo_Poof size");

class CDAC_Ogre_Magi_Bloodlust : public CDAC_Ability {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x107e90

    CUtlVector<int32_t> m_vecModelscale; // +0x538
    CUtlVector<int32_t> m_vecBonusMovementSpeed; // +0x550
    CUtlVector<int32_t> m_vecBonusAttackSpeed; // +0x568
    CUtlVector<int32_t> m_vecSelfBonus; // +0x580
    CUtlVector<float> m_vecDuration; // +0x598
    CUtlVector<int32_t> m_vecMulticastChance; // +0x5b0
};
static_assert(sizeof(CDAC_Ogre_Magi_Bloodlust) == 0x5c8, "CDAC_Ogre_Magi_Bloodlust size");
