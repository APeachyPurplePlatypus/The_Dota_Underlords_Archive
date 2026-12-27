#pragma once
// 82 items of the server whose own members are per-level value lists only.
// src: RTTI and schema (server.dll.json: size, base) of each class; the keys, offsets and element types (int or float loader) are
//      those of the class's own Spawn (vtable slot 7, address at the declaration). Members are named after their keys.
#include "dac_item_dtors.h" // CDAC_Item
#include "particle_index.h"

class CDAC_Item_AeonDisk : public CDAC_Item {
public:
    CDAC_Item_AeonDisk(); // server.dll:0x223990
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x2225b0

    CUtlVector<int32_t> m_vecHealthTriggerPercentage; // +0x578
    CUtlVector<int32_t> m_vecHealthBonus; // +0x590
    CUtlVector<float> m_vecInvulnDuration; // +0x5a8
    CUtlVector<float> m_vecDefensiveInvulnDuration; // +0x5c0
    CUtlVector<int32_t> m_vecSupportExplosiveRadius; // +0x5d8
    CUtlVector<int32_t> m_vecMaxDamage; // +0x5f0
};
static_assert(sizeof(CDAC_Item_AeonDisk) == 0x608, "CDAC_Item_AeonDisk size");

class CDAC_Item_Armlet : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x2251f0

    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecArmor; // +0x590
    CUtlVector<int32_t> m_vecHealthLossPerSecond; // +0x5a8
};
static_assert(sizeof(CDAC_Item_Armlet) == 0x5c0, "CDAC_Item_Armlet size");

class CDAC_Item_CraniumBasher : public CDAC_Item {
public:
    CDAC_Item_CraniumBasher(); // server.dll:0x229520
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x2281e0

    CUtlVector<int32_t> m_vecBashChance; // +0x578
    CUtlVector<float> m_vecBashDuration; // +0x590
    CUtlVector<int32_t> m_vecAttackDamage; // +0x5a8
    CUtlVector<int32_t> m_vecBonusChanceDamage; // +0x5c0
    CUtlVector<int32_t> m_vecOffensiveDamage; // +0x5d8
    CUtlVector<int32_t> m_vecDefensiveDamageReduction; // +0x5f0
    CUtlVector<float> m_vecDefensiveDuration; // +0x608
};
static_assert(sizeof(CDAC_Item_CraniumBasher) == 0x620, "CDAC_Item_CraniumBasher size");

class CDAC_Item_BattleFury : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_BattleFury) == 0x578, "CDAC_Item_BattleFury size");

class CDAC_Item_BigTimeContract : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_BigTimeContract) == 0x578, "CDAC_Item_BigTimeContract size");

class CDAC_Item_BladeMail : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x230a10

    CUtlVector<int32_t> m_vecBonusArmor; // +0x578
    CUtlVector<int32_t> m_vecDamageTakenReflectPercentage; // +0x590
    CUtlVector<int32_t> m_vecOffensiveDamageTakenReflectPercentage; // +0x5a8
    CUtlVector<int32_t> m_vecSupportPercentageReflectedAoe; // +0x5c0
};
static_assert(sizeof(CDAC_Item_BladeMail) == 0x5d8, "CDAC_Item_BladeMail size");

class CDAC_Item_BlinkDagger : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x231a00
    void OnSpellStart() override; // slot 245: server.dll:0x231f80

    CUtlVector<int32_t> m_vecManaGain; // +0x578
    CUtlVector<float> m_vecSupportUntargetabilityDuration; // +0x590
    CUtlVector<float> m_vecDefensiveDuration; // +0x5a8
    CUtlVector<int32_t> m_vecOffensiveCritDmg; // +0x5c0
};
static_assert(sizeof(CDAC_Item_BlinkDagger) == 0x5d8, "CDAC_Item_BlinkDagger size");

class CDAC_Item_BruteHat : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_BruteHat) == 0x578, "CDAC_Item_BruteHat size");

class CDAC_Item_Butterfly : public CDAC_Item {
public:
    CDAC_Item_Butterfly(); // server.dll:0x2354e0
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x234760

    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecAttackSpeed; // +0x590
    CUtlVector<int32_t> m_vecEvasion; // +0x5a8
    CUtlVector<int32_t> m_vecOffensiveAttackDamage; // +0x5c0
    CUtlVector<int32_t> m_vecOffensiveAttackSpeed; // +0x5d8
    CUtlVector<int32_t> m_vecDefensiveEvasion; // +0x5f0
    CUtlVector<int32_t> m_vecSupportManaGainOnEvade; // +0x608
};
static_assert(sizeof(CDAC_Item_Butterfly) == 0x620, "CDAC_Item_Butterfly size");

class CDAC_Item_ClaymoreOld : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x2367f0

    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
};
static_assert(sizeof(CDAC_Item_ClaymoreOld) == 0x590, "CDAC_Item_ClaymoreOld size");

class CDAC_Item_VoidStoneOld : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x236d50

    CUtlVector<int32_t> m_vecManaGain; // +0x578
};
static_assert(sizeof(CDAC_Item_VoidStoneOld) == 0x590, "CDAC_Item_VoidStoneOld size");

class CDAC_Item_OctarineFragment : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x237740

    CUtlVector<int32_t> m_vecCooldownPercentage; // +0x578
};
static_assert(sizeof(CDAC_Item_OctarineFragment) == 0x590, "CDAC_Item_OctarineFragment size");

class CDAC_Item_VitalityBoosterOld : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x2378f0

    CUtlVector<int32_t> m_vecHealthBonus; // +0x578
};
static_assert(sizeof(CDAC_Item_VitalityBoosterOld) == 0x590, "CDAC_Item_VitalityBoosterOld size");

class CDAC_Item_Cloak : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x237a90

    CUtlVector<int32_t> m_vecBonusMagicalResistance; // +0x578
};
static_assert(sizeof(CDAC_Item_Cloak) == 0x590, "CDAC_Item_Cloak size");

class CDAC_Item_BlinkDaggerOld : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x237c40

    CUtlVector<int32_t> m_vecManaGain; // +0x578
};
static_assert(sizeof(CDAC_Item_BlinkDaggerOld) == 0x590, "CDAC_Item_BlinkDaggerOld size");

class CDAC_Item_BladeMailOld : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x238920

    CUtlVector<int32_t> m_vecDamageTakenReflectPercentage; // +0x578
};
static_assert(sizeof(CDAC_Item_BladeMailOld) == 0x590, "CDAC_Item_BladeMailOld size");

class CDAC_Item_BattleFuryOLD : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x238db0

    CUtlVector<int32_t> m_vecCleaveDamagePct; // +0x578
    CUtlVector<int32_t> m_vecSpecial1; // +0x590 guess: element type; its Spawn loads no key into it
    CUtlVector<int32_t> m_vecAttackDamage; // +0x5a8
};
static_assert(sizeof(CDAC_Item_BattleFuryOLD) == 0x5c0, "CDAC_Item_BattleFuryOLD size");

class CDAC_Item_SacredRelic : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x2367f0

    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
};
static_assert(sizeof(CDAC_Item_SacredRelic) == 0x590, "CDAC_Item_SacredRelic size");

class CDAC_Item_MaelstromOld : public CDAC_Item {
public:
    CDAC_Item_MaelstromOld(); // server.dll:0x255360
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x239bd0

    CUtlVector<int32_t> m_vecBoltChancePercentage; // +0x578
    CUtlVector<int32_t> m_vecBoltDamage; // +0x590
    CUtlVector<int32_t> m_vecBoltTargets; // +0x5a8
    CUtlVector<int32_t> m_vecBoltSearchRadius; // +0x5c0
    CUtlVector<float> m_vecChainDelayTime; // +0x5d8
    CUtlVector<float> m_vecChainCooldown; // +0x5f0
};
static_assert(sizeof(CDAC_Item_MaelstromOld) == 0x608, "CDAC_Item_MaelstromOld size");

class CDAC_Item_RefresherOrbOLD : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x23b360

    CUtlVector<int32_t> m_vecManaRestored; // +0x578
    CUtlVector<int32_t> m_vecRefreshRadius; // +0x590
    CUtlVector<int32_t> m_vecAllyCooldownMultiplier; // +0x5a8
    CUtlVector<int32_t> m_vecAllyManaRestored; // +0x5c0
};
static_assert(sizeof(CDAC_Item_RefresherOrbOLD) == 0x5d8, "CDAC_Item_RefresherOrbOLD size");

class CDAC_Item_DivineRapierOld : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x2367f0

    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
};
static_assert(sizeof(CDAC_Item_DivineRapierOld) == 0x590, "CDAC_Item_DivineRapierOld size");

class CDAC_Item_ArcaneBootsOld : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x23e530

    CUtlVector<int32_t> m_vecReplenishRadius; // +0x578
    CUtlVector<int32_t> m_vecReplenishAmount; // +0x590
    CUtlVector<int32_t> m_vecManaTriggerPercentage; // +0x5a8
};
static_assert(sizeof(CDAC_Item_ArcaneBootsOld) == 0x5c0, "CDAC_Item_ArcaneBootsOld size");

class CDAC_Item_Daedalus : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x23ed50

    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecBonusDamageChance; // +0x590
    CUtlVector<int32_t> m_vecBonusDamageMultiplier; // +0x5a8
};
static_assert(sizeof(CDAC_Item_Daedalus) == 0x5c0, "CDAC_Item_Daedalus size");

class CDAC_Item_RadianceOld : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x23f480

    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecRadius; // +0x590
    CUtlVector<int32_t> m_vecAuraDamage; // +0x5a8
};
static_assert(sizeof(CDAC_Item_RadianceOld) == 0x5c0, "CDAC_Item_RadianceOld size");

class CDAC_Item_GoldOnLastHitHat : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x246740

    CUtlVector<int32_t> m_vecPercentChance; // +0x578
    CUtlVector<int32_t> m_vecGold; // +0x590
    CUtlVector<int32_t> m_vecTargetHealthPercent; // +0x5a8
    CUtlVector<int32_t> m_vecTargetCritMultiplier; // +0x5c0
};
static_assert(sizeof(CDAC_Item_GoldOnLastHitHat) == 0x5d8, "CDAC_Item_GoldOnLastHitHat size");

class CDAC_Item_Final_Flash_Hat : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x247e40

    CUtlVector<int32_t> m_vecHealthPercentTrigger; // +0x578
    CUtlVector<int32_t> m_vecTargetMagicResistance; // +0x590
    CUtlVector<float> m_vecDebuffDuration; // +0x5a8
};
static_assert(sizeof(CDAC_Item_Final_Flash_Hat) == 0x5c0, "CDAC_Item_Final_Flash_Hat size");

class CDAC_Item_ChainMail_Old : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x249210

    CUtlVector<int32_t> m_vecBonusArmor; // +0x578
};
static_assert(sizeof(CDAC_Item_ChainMail_Old) == 0x590, "CDAC_Item_ChainMail_Old size");

class CDAC_Item_GlovesOfHasteOld : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x249340

    CUtlVector<int32_t> m_vecAttackSpeed; // +0x578
};
static_assert(sizeof(CDAC_Item_GlovesOfHasteOld) == 0x590, "CDAC_Item_GlovesOfHasteOld size");

class CDAC_Item_MoonShardOLD : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x249340

    CUtlVector<int32_t> m_vecAttackSpeed; // +0x578
};
static_assert(sizeof(CDAC_Item_MoonShardOLD) == 0x590, "CDAC_Item_MoonShardOLD size");

class CDAC_Item_Shivas_Guard_Old : public CDAC_Item {
public:
    CDAC_Item_Shivas_Guard_Old(); // server.dll:0x256a10
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x249f90

    CUtlVector<int32_t> m_vecBonusArmor; // +0x578
    CUtlVector<int32_t> m_vecBlastSpeed; // +0x590
    CUtlVector<int32_t> m_vecBlastRadius; // +0x5a8
    CUtlVector<int32_t> m_vecBlastDamage; // +0x5c0
    CUtlVector<int32_t> m_vecBlastDebuffMoveSpeed; // +0x5d8
    CUtlVector<int32_t> m_vecBlastDebuffAttackSpeed; // +0x5f0
    CUtlVector<float> m_vecBlastDebuffDuration; // +0x608
};
static_assert(sizeof(CDAC_Item_Shivas_Guard_Old) == 0x620, "CDAC_Item_Shivas_Guard_Old size");

class CDAC_Item_Vanguard_Old : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x24b620

    CUtlVector<int32_t> m_vecHealthBonus; // +0x578
    CUtlVector<int32_t> m_vecBlockDamage; // +0x590
    CUtlVector<int32_t> m_vecBlockChance; // +0x5a8
};
static_assert(sizeof(CDAC_Item_Vanguard_Old) == 0x5c0, "CDAC_Item_Vanguard_Old size");

class CDAC_Item_CraniumBasherOld : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x24bc50

    CUtlVector<int32_t> m_vecBashChance; // +0x578
    CUtlVector<float> m_vecBashDuration; // +0x590
    CUtlVector<int32_t> m_vecAttackDamage; // +0x5a8
    CUtlVector<int32_t> m_vecBonusChanceDamage; // +0x5c0
};
static_assert(sizeof(CDAC_Item_CraniumBasherOld) == 0x5d8, "CDAC_Item_CraniumBasherOld size");

class CDAC_Item_BloodthornOld : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x24c7a0
    void OnSpellStart() override;                            // slot 245: server.dll:0x24ca30

    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecManaTriggerPercentage; // +0x590
    CUtlVector<float> m_vecSilenceDuration; // +0x5a8
    CUtlVector<int32_t> m_vecTargetCritMultiplier; // +0x5c0
};
static_assert(sizeof(CDAC_Item_BloodthornOld) == 0x5d8, "CDAC_Item_BloodthornOld size");

class CDAC_Item_HypeBreaker : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x252f40

    CUtlVector<int32_t> m_vecHypeBurn; // +0x578
};
static_assert(sizeof(CDAC_Item_HypeBreaker) == 0x590, "CDAC_Item_HypeBreaker size");

class CDAC_Item_HypeHarvester : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x2538f0

    CUtlVector<int32_t> m_vecHypePerKill; // +0x578
};
static_assert(sizeof(CDAC_Item_HypeHarvester) == 0x590, "CDAC_Item_HypeHarvester size");

class CDAC_Item_Claymore : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x257c30

    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecOffensiveAttackDamage; // +0x590
    CUtlVector<int32_t> m_vecDefensiveParryPercent; // +0x5a8
};
static_assert(sizeof(CDAC_Item_Claymore) == 0x5c0, "CDAC_Item_Claymore size");

class CDAC_Item_CraggyCoat : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_CraggyCoat) == 0x578, "CDAC_Item_CraggyCoat size");

class CDAC_Item_Dagon : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x259bb0
    void* FindBestTarget() override; // slot 218: server.dll:0x25a7d0
    void OnSpellStart() override; // slot 245: server.dll:0x259df0

    CUtlVector<int32_t> m_vecAbilityDamage; // +0x578
    CUtlVector<int32_t> m_vecHealthTriggerPercentage; // +0x590
    CUtlVector<int32_t> m_vecOffensiveBonusDamage; // +0x5a8
};
static_assert(sizeof(CDAC_Item_Dagon) == 0x5c0, "CDAC_Item_Dagon size");

class CDAC_Item_DemonHat : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_DemonHat) == 0x578, "CDAC_Item_DemonHat size");

class CDAC_Item_Desolator : public CDAC_Item {
public:
    CDAC_Item_Desolator(); // server.dll:0x25bb40
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x25ad40

    CUtlVector<float> m_vecDuration; // +0x578
    CUtlVector<int32_t> m_vecTargetArmor; // +0x590
    CUtlVector<int32_t> m_vecOffensiveTargetArmor; // +0x5a8
    CUtlVector<int32_t> m_vecDefensiveArmor; // +0x5c0
    CUtlVector<int32_t> m_vecSupportArmorPerHit; // +0x5d8
    CUtlVector<int32_t> m_vecSupportOffensiveArmorPerHit; // +0x5f0
};
static_assert(sizeof(CDAC_Item_Desolator) == 0x608, "CDAC_Item_Desolator size");

class CDAC_Item_DiffusalBlade : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_DiffusalBlade) == 0x578, "CDAC_Item_DiffusalBlade size");

class CDAC_Item_DwarfHat : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_DwarfHat) == 0x578, "CDAC_Item_DwarfHat size");

class CDAC_Item_Eul : public CDAC_Item {
public:
    CDAC_Item_Eul(); // server.dll:0x25efe0
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x25d8b0

    CUtlVector<float> m_vecEulDuration; // +0x578
    CUtlVector<int32_t> m_vecManaPerSecond; // +0x590
    CUtlVector<float> m_vecDefensiveDuration; // +0x5a8
    CUtlVector<float> m_vecSupportDuration; // +0x5c0
    CUtlVector<int32_t> m_vecOffensiveDamage; // +0x5d8
    CUtlVector<int32_t> m_vecSupportAspdSlow; // +0x5f0
};
static_assert(sizeof(CDAC_Item_Eul) == 0x608, "CDAC_Item_Eul size");

class CDAC_Item_Hand_Of_Midas : public CDAC_Item {
public:
    CDAC_Item_Hand_Of_Midas(); // server.dll:0x26bd30
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x26ad70

    CUtlVector<int32_t> m_vecAttackSpeed; // +0x578
    CUtlVector<int32_t> m_vecGold; // +0x590
    CUtlVector<int32_t> m_vecPercentGold; // +0x5a8
    CUtlVector<int32_t> m_vecSupportSummonPercentGold; // +0x5c0
    CUtlVector<int32_t> m_vecOffensiveTargetHealthPercent; // +0x5d8
    CUtlVector<int32_t> m_vecOffensivePercentCrit; // +0x5f0
    CUtlVector<int32_t> m_vecDefensiveHealAmount; // +0x608
};
static_assert(sizeof(CDAC_Item_Hand_Of_Midas) == 0x620, "CDAC_Item_Hand_Of_Midas size");

class CDAC_Item_Headdress : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_Headdress) == 0x578, "CDAC_Item_Headdress size");

class CDAC_Item_Headdress_Rot1 : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_Headdress_Rot1) == 0x578, "CDAC_Item_Headdress_Rot1 size");

class CDAC_Item_Hood_Of_Defiance : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_Hood_Of_Defiance) == 0x578, "CDAC_Item_Hood_Of_Defiance size");

class CDAC_Item_Hood_Of_Defiance_Rot1 : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_Hood_Of_Defiance_Rot1) == 0x578, "CDAC_Item_Hood_Of_Defiance_Rot1 size");

class CDAC_Item_HuntingHat : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_HuntingHat) == 0x578, "CDAC_Item_HuntingHat size");

class CDAC_Item_Kaya : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x272000

    CUtlVector<int32_t> m_vecBonusSpellDamage; // +0x578
    CUtlVector<int32_t> m_vecOffensiveBonusSpellDamage; // +0x590
    CUtlVector<int32_t> m_vecDefensiveOutgoingDamageIntoShell; // +0x5a8
    CUtlVector<int32_t> m_vecSupportBonusDebuffDuration; // +0x5c0
};
static_assert(sizeof(CDAC_Item_Kaya) == 0x5d8, "CDAC_Item_Kaya size");

class CDAC_Item_Maelstrom : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_Maelstrom) == 0x578, "CDAC_Item_Maelstrom size");

class CDAC_Item_Maelstrom_Rot1 : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_Maelstrom_Rot1) == 0x578, "CDAC_Item_Maelstrom_Rot1 size");

class CDAC_Item_MaskOfDeath : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x276e10

    CUtlVector<int32_t> m_vecLifestealPercentage; // +0x578
    CUtlVector<int32_t> m_vecDefensiveSpellLifestealPercentage; // +0x590
    CUtlVector<int32_t> m_vecSupportExtraLifestealPerAttack; // +0x5a8
    CUtlVector<float> m_vecOffensiveAspdPerMissingHealth; // +0x5c0
};
static_assert(sizeof(CDAC_Item_MaskOfDeath) == 0x5d8, "CDAC_Item_MaskOfDeath size");

class CDAC_Item_MaskOfMadness : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x277e30

    CUtlVector<int32_t> m_vecLifestealPercentage; // +0x578
    CUtlVector<int32_t> m_vecAttackSpeed; // +0x590
    CUtlVector<int32_t> m_vecDefensiveLifesteal; // +0x5a8
    CUtlVector<int32_t> m_vecOffensiveAspd; // +0x5c0
};
static_assert(sizeof(CDAC_Item_MaskOfMadness) == 0x5d8, "CDAC_Item_MaskOfMadness size");

class CDAC_Item_MonkeyKingBar : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_MonkeyKingBar) == 0x578, "CDAC_Item_MonkeyKingBar size");

class CDAC_Item_Necronomicon : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_Necronomicon) == 0x578, "CDAC_Item_Necronomicon size");

class CDAC_Item_OctarineEssence : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x27c3f0

    CUtlVector<int32_t> m_vecCooldownPercentage; // +0x578
    CUtlVector<int32_t> m_vecSupportSpellLifestealPercentage; // +0x590
    CUtlVector<int32_t> m_vecDefensiveShieldAmount; // +0x5a8
    CUtlVector<int32_t> m_vecOffensiveCooldownReductionOnAttack; // +0x5c0
};
static_assert(sizeof(CDAC_Item_OctarineEssence) == 0x5d8, "CDAC_Item_OctarineEssence size");

class CDAC_Item_OrbOfVenom : public CDAC_Item {
public:
    CDAC_Item_OrbOfVenom(); // server.dll:0x27e660
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x27d890

    CUtlVector<int32_t> m_vecDps; // +0x578
    CUtlVector<float> m_vecVenomDuration; // +0x590
    CUtlVector<float> m_vecSupportMultiplier; // +0x5a8
    CUtlVector<int32_t> m_vecDefensiveWound; // +0x5c0
    CUtlVector<int32_t> m_vecDefensiveAspdslow; // +0x5d8
    CUtlVector<int32_t> m_vecOffensiveDps; // +0x5f0
};
static_assert(sizeof(CDAC_Item_OrbOfVenom) == 0x608, "CDAC_Item_OrbOfVenom size");

class CDAC_Item_PaladinSword : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_PaladinSword) == 0x578, "CDAC_Item_PaladinSword size");

class CDAC_Item_PoisonerHat : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_PoisonerHat) == 0x578, "CDAC_Item_PoisonerHat size");

class CDAC_Item_QuellingBlade : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_QuellingBlade) == 0x578, "CDAC_Item_QuellingBlade size");

class CDAC_Item_Radiance : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_Radiance) == 0x578, "CDAC_Item_Radiance size");

class CDAC_Item_RefresherOrb : public CDAC_Item {
public:
    CDAC_Item_RefresherOrb(); // server.dll:0x285c40
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x284a70

    CUtlVector<int32_t> m_vecManaRestored; // +0x578
    CUtlVector<int32_t> m_vecRefreshRadius; // +0x590
    CUtlVector<int32_t> m_vecAllyCooldownMultiplier; // +0x5a8
    CUtlVector<int32_t> m_vecAllyManaRestored; // +0x5c0
    CUtlVector<int32_t> m_vecOffensiveNextSpellAmp; // +0x5d8
    CUtlVector<int32_t> m_vecDefensiveHealthPercentageTrigger; // +0x5f0
};
static_assert(sizeof(CDAC_Item_RefresherOrb) == 0x608, "CDAC_Item_RefresherOrb size");

class CDAC_Item_SilverEdge : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x28a6f0

    CUtlVector<float> m_vecBreakDuration; // +0x578
    CUtlVector<int32_t> m_vecOffensiveDamage; // +0x590
    CUtlVector<int32_t> m_vecAttackSpeed; // +0x5a8
    CUtlVector<int32_t> m_vecBonusHealth; // +0x5c0
};
static_assert(sizeof(CDAC_Item_SilverEdge) == 0x5d8, "CDAC_Item_SilverEdge size");

class CDAC_Item_StonehallPike : public CDAC_Item {
public:
    CDAC_Item_StonehallPike(); // server.dll:0x28eba0
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x28de40

    CUtlVector<int32_t> m_vecDamagePerKillKillMult; // +0x578
    CUtlVector<int32_t> m_vecMaxDamage; // +0x590
    CUtlVector<int32_t> m_vecOffensiveDamagePerKill; // +0x5a8
    CUtlVector<int32_t> m_vecDefensiveHealEachKill; // +0x5c0
    CUtlVector<int32_t> m_vecSupportKillThreshold; // +0x5d8
    CUtlVector<int32_t> m_vecSupportBonusAspd; // +0x5f0
    CUtlVector<int32_t> m_vecAttackDamage; // +0x608
};
static_assert(sizeof(CDAC_Item_StonehallPike) == 0x620, "CDAC_Item_StonehallPike size");

class CDAC_Item_SwordsmanHat : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_SwordsmanHat) == 0x578, "CDAC_Item_SwordsmanHat size");

class CDAC_Item_Talisman_of_Evasion : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x28edb0

    CUtlVector<int32_t> m_vecEvasionPct; // +0x578
    CUtlVector<int32_t> m_vecDefensiveEvasionPct; // +0x590
    CUtlVector<int32_t> m_vecOffensiveChanceToCounter; // +0x5a8
    CUtlVector<int32_t> m_vecSupportBonusMana; // +0x5c0
};
static_assert(sizeof(CDAC_Item_Talisman_of_Evasion) == 0x5d8, "CDAC_Item_Talisman_of_Evasion size");

class CDAC_Item_TankBuster : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x2902c0

    CUtlVector<float> m_vecMaxHealthPercentAsDamage; // +0x578
};
static_assert(sizeof(CDAC_Item_TankBuster) == 0x590, "CDAC_Item_TankBuster size");

class CDAC_Item_Vanguard : public CDAC_Item {
public:
    CDAC_Item_Vanguard(); // server.dll:0x299e60
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x299130

    CUtlVector<int32_t> m_vecHealthBonus; // +0x578
    CUtlVector<int32_t> m_vecBlockDamage; // +0x590
    CUtlVector<int32_t> m_vecBlockChance; // +0x5a8
    CUtlVector<int32_t> m_vecDefensiveHealthBonus; // +0x5c0
    CUtlVector<int32_t> m_vecOffensiveBlockDamageDealt; // +0x5d8
    CUtlVector<int32_t> m_vecSupportGuaranteedBlockAttacks; // +0x5f0
};
static_assert(sizeof(CDAC_Item_Vanguard) == 0x608, "CDAC_Item_Vanguard size");

class CDAC_Item_VestureOfTheTyrant : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_VestureOfTheTyrant) == 0x578, "CDAC_Item_VestureOfTheTyrant size");

class CDAC_Item_VitalityBooster : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x29a900

    CUtlVector<int32_t> m_vecHealthBonus; // +0x578
    CUtlVector<int32_t> m_vecDefensiveHealthBonus; // +0x590
    CUtlVector<int32_t> m_vecOffensiveBonusDamage; // +0x5a8
    CUtlVector<int32_t> m_vecSupportExtraLives; // +0x5c0
};
static_assert(sizeof(CDAC_Item_VitalityBooster) == 0x5d8, "CDAC_Item_VitalityBooster size");

class CDAC_Item_VitalityBooster_Rot1 : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_VitalityBooster_Rot1) == 0x578, "CDAC_Item_VitalityBooster_Rot1 size");

class CDAC_Item_VladmirsOffering : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_VladmirsOffering) == 0x578, "CDAC_Item_VladmirsOffering size");

class CDAC_Item_VoidStone : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x29bcb0

    CUtlVector<int32_t> m_vecManaPerSecond; // +0x578
    CUtlVector<int32_t> m_vecOffensiveBonusDamageFullMana; // +0x590
    CUtlVector<int32_t> m_vecDefensiveBonusMresFullMana; // +0x5a8
    CUtlVector<int32_t> m_vecSupportHpRegenFullMana; // +0x5c0
};
static_assert(sizeof(CDAC_Item_VoidStone) == 0x5d8, "CDAC_Item_VoidStone size");

class CDAC_Item_WitlessShako : public CDAC_Item {
public:
};
static_assert(sizeof(CDAC_Item_WitlessShako) == 0x578, "CDAC_Item_WitlessShako size");

class CDAC_Item_TranquilBoots : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x237470

    CUtlVector<int32_t> m_vecMovementSpeed; // +0x578
    CUtlVector<int32_t> m_vecHealthRegen; // +0x590
};
static_assert(sizeof(CDAC_Item_TranquilBoots) == 0x5a8, "CDAC_Item_TranquilBoots size");

class CDAC_Item_MaskOfMadnessOld : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x238160

    CUtlVector<int32_t> m_vecLifestealPercentage; // +0x578
    CUtlVector<int32_t> m_vecAttackSpeed; // +0x590
};
static_assert(sizeof(CDAC_Item_MaskOfMadnessOld) == 0x5a8, "CDAC_Item_MaskOfMadnessOld size");

class CDAC_Item_HeartOfTarrasqueOld : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x23c200

    CUtlVector<int32_t> m_vecHealthBonus; // +0x578
    CUtlVector<float> m_vecBonusHpRegen; // +0x590
};
static_assert(sizeof(CDAC_Item_HeartOfTarrasqueOld) == 0x5a8, "CDAC_Item_HeartOfTarrasqueOld size");

class CDAC_Item_Never_Die_Hat : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x241440

    CUtlVector<float> m_vecInvulnerabilityDuration; // +0x578
    CUtlVector<int32_t> m_vecBonusArmor; // +0x590
};
static_assert(sizeof(CDAC_Item_Never_Die_Hat) == 0x5a8, "CDAC_Item_Never_Die_Hat size");

class CDAC_Item_BlightStone : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x249500

    CUtlVector<float> m_vecDuration; // +0x578
    CUtlVector<int32_t> m_vecTargetArmor; // +0x590
};
static_assert(sizeof(CDAC_Item_BlightStone) == 0x5a8, "CDAC_Item_BlightStone size");

class CDAC_Item_Hood_Of_DefianceOld : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x24b350

    CUtlVector<int32_t> m_vecBonusMagicalResistance; // +0x578
    CUtlVector<int32_t> m_vecHealthRegen; // +0x590
};
static_assert(sizeof(CDAC_Item_Hood_Of_DefianceOld) == 0x5a8, "CDAC_Item_Hood_Of_DefianceOld size");

class CDAC_Item_DragonLance : public CDAC_Item {
public:
    void Spawn(const CEntityKeyValues* pKeyValues) override; // slot 7: server.dll:0x25cda0

    CUtlVector<int32_t> m_vecAttackDamage; // +0x578
    CUtlVector<int32_t> m_vecAttackRange; // +0x590
};
static_assert(sizeof(CDAC_Item_DragonLance) == 0x5a8, "CDAC_Item_DragonLance size");
