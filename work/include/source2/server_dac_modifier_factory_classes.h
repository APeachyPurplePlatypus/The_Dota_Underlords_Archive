#pragma once
// The modifier classes that the factories of server.dll create (CModifierFactory<T>::CreateNewModifier, server.dll:0x1de570, 0x3676e0).
// src: names and bases from RTTI; sizes from the allocation in each factory; member names from the KeyValues strings that the methods read
//      (the sources of these methods name the string and the offset). A class with a header of its own is not repeated here.
//      A class whose named members do not reach the allocated size is left out, and its factory with it.
#include "server_dac_modifier_bloodbound_hat.h"
#include "server_dac_modifier_brute_hat.h"
#include "server_dac_modifier_dazzle_3star.h"
#include "server_dac_modifier_demon_hat.h"
#include "server_dac_modifier_demon_silence.h"
#include "server_dac_modifier_dwarf_hat.h"
#include "server_dac_modifier_elves_start_invisible.h"
#include "server_dac_modifier_generic_force_attack.h"
#include "server_dac_modifier_druid_death_explosion.h"
#include "server_dac_modifier_healing_aura.h"
#include "server_dac_modifier_assassins_blind.h"
#include "server_dac_modifier_naga_skin.h"
#include "server_dac_modifier_puzzle_no_other_killer.h"
#include "server_dac_modifier_vengefulspirit_3star.h"
#include "server_dac_modifier_viper_corrosive_skin.h"
#include "server_dac_modifier_meepo_poof.h"
#include "server_dac_modifier_nyx_assassin.h"
#include "server_dac_modifier_octarine_essence.h"
#include "server_dac_modifier_pudge_hooked_target.h"
#include "server_dac_modifier_refraction.h"
#include "server_dac_modifier_shadow_demon_purge.h"
#include "server_dac_modifier_assassin_vanish.h"
#include "server_dac_modifier_storm_ball_lightning.h"
#include "server_dac_modifier_swordsman_hat.h"
#include "server_dac_modifier_targetdummy_healing.h"
#include "server_dac_modifier_templar_assassin.h"
#include "../../src/server.dll/include/gm1_dac_spirit_brother.h"
#include "dac_modifier.h"
#include "../../src/server.dll/include/i2_dac_modifier_synergy.h"
#include "server_dac_modifier_lifecycle.h"
#include "server_dac_modifier_barriers.h"
#include "server_dac_modifier_caustic_finale_orb.h"

class CDAC_Modifier_Talent : public CDAC_Modifier {}; // src: RTTI
class CDAC_Modifier_Talent_Anessix : public CDAC_Modifier_Talent {}; // src: RTTI

static_assert(sizeof(CDAC_Modifier_Assassin_Faceless_Void_Chronocube_Ejection) == 0x850, "CDAC_Modifier_Assassin_Faceless_Void_Chronocube_Ejection size");

class CDAC_Modifier_Assassin_Morphling : public CDAC_Modifier_Assassin_SimpleVanish {};
static_assert(sizeof(CDAC_Modifier_Assassin_Morphling) == 0x850, "CDAC_Modifier_Assassin_Morphling size");

static_assert(sizeof(CDAC_Modifier_Assassin_AntiMage) == 0x850, "CDAC_Modifier_Assassin_AntiMage size");

class CDAC_Modifier_Assassin_BountyHunter : public CDAC_Modifier_Assassin_SimpleVanish {};
static_assert(sizeof(CDAC_Modifier_Assassin_BountyHunter) == 0x850, "CDAC_Modifier_Assassin_BountyHunter size");

class CDAC_Modifier_Assassin_QueenOfPain : public CDAC_Modifier_Assassin_SimpleVanish {};
static_assert(sizeof(CDAC_Modifier_Assassin_QueenOfPain) == 0x850, "CDAC_Modifier_Assassin_QueenOfPain size");

static_assert(sizeof(CDAC_Modifier_Assassin_EmberSpirit) == 0x850, "CDAC_Modifier_Assassin_EmberSpirit size");

class CDAC_Modifier_Assassin_PhantomAssassin : public CDAC_Modifier_Assassin_SimpleVanish {};
static_assert(sizeof(CDAC_Modifier_Assassin_PhantomAssassin) == 0x850, "CDAC_Modifier_Assassin_PhantomAssassin size");

class CDAC_Modifier_Lifestealer_Rage : public CDAC_Modifier {
public:
    uint64_t m_nModifierState; // +0x840
};
static_assert(sizeof(CDAC_Modifier_Lifestealer_Rage) == 0x848, "CDAC_Modifier_Lifestealer_Rage size");

class CDAC_Modifier_StormSpirit_Overload_Slow : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeedLoss; // +0x840 "attack_speed_loss"
};
static_assert(sizeof(CDAC_Modifier_StormSpirit_Overload_Slow) == 0x848, "CDAC_Modifier_StormSpirit_Overload_Slow size");

class CDAC_Modifier_StormSpirit_Overload : public CDAC_Modifier {
public:
    int32_t m_nDamage; // +0x840 "damage" (0x17d1e0)
    int32_t m_nCharges; // +0x844 "charges" (0x17d1e0)
    int32_t m_nAttackSpeedLoss; // +0x848 "attack_speed_loss" (0x17d1e0)
    float m_flSlowDuration; // +0x84c "slow_duration" (0x17d1e0)
};
static_assert(sizeof(CDAC_Modifier_StormSpirit_Overload) == 0x850, "CDAC_Modifier_StormSpirit_Overload size");

class CDAC_Modifier_StormSpirit_3star : public CDAC_Modifier {
public:
    int32_t m_nDamage; // +0x840 "damage"
    int32_t m_nAttackSpeedLoss; // +0x844 "attack_speed_loss"
    float m_flSlowDuration; // +0x848 "slow_duration"
    int32_t m_nCharges; // +0x84c "charges"
};
static_assert(sizeof(CDAC_Modifier_StormSpirit_3star) == 0x850, "CDAC_Modifier_StormSpirit_3star size");

class CDAC_Modifier_Shadow_Fiend_3star_Debuff : public CDAC_Modifier {
public:
    int32_t m_nArmorReduction; // +0x840 "armor_reduction" (0xecac0)
};
static_assert(sizeof(CDAC_Modifier_Shadow_Fiend_3star_Debuff) == 0x848, "CDAC_Modifier_Shadow_Fiend_3star_Debuff size");

class CDAC_Modifier_Shadow_Fiend_3star : public CDAC_Modifier {
public:
    int32_t m_iArmorReduction; // +0x840
    int32_t m_iRadius; // +0x844
};
static_assert(sizeof(CDAC_Modifier_Shadow_Fiend_3star) == 0x848, "CDAC_Modifier_Shadow_Fiend_3star size");

class CDAC_Modifier_DrowRanger_FrostArrows_Slow : public CDAC_Modifier {
public:
    int32_t m_nMoveSpeedLoss; // +0x840
    int32_t m_nAttackSpeedLoss; // +0x844
};
static_assert(sizeof(CDAC_Modifier_DrowRanger_FrostArrows_Slow) == 0x848, "CDAC_Modifier_DrowRanger_FrostArrows_Slow size");

class CDAC_Modifier_DrowRanger_FrostArrow : public CDAC_Modifier {
public:
    int32_t m_nMoveSpeedLoss; // +0x840 "move_speed_loss"
    int32_t m_nAttackSpeedLoss; // +0x844 "attack_speed_loss"
    float m_flSlowDuration; // +0x848 "slow_duration"
};
static_assert(sizeof(CDAC_Modifier_DrowRanger_FrostArrow) == 0x850, "CDAC_Modifier_DrowRanger_FrostArrow size");

class CDAC_Modifier_QueenofPain_3star : public CDAC_Modifier {
public:
    int32_t m_nEvasion; // +0x840 "evasion"
    int32_t m_nRadius; // +0x844 "radius"
};
static_assert(sizeof(CDAC_Modifier_QueenofPain_3star) == 0x848, "CDAC_Modifier_QueenofPain_3star size");

class CDAC_Modifier_Juggernaut_3star_Buff : public CDAC_Modifier {
public:
    int32_t m_nBonusHp; // +0x840 "bonus_hp"
};
static_assert(sizeof(CDAC_Modifier_Juggernaut_3star_Buff) == 0x848, "CDAC_Modifier_Juggernaut_3star_Buff size");

class CDAC_Modifier_Juggernaut_3star : public CDAC_Modifier {
public:
    int32_t m_nBonusHealthPct; // +0x840 "bonus_health_pct"
};
static_assert(sizeof(CDAC_Modifier_Juggernaut_3star) == 0x848, "CDAC_Modifier_Juggernaut_3star size");

class CDAC_Modifier_Beastmaster_3star : public CDAC_Modifier {
public:
    int32_t m_nDamageReduction; // +0x840 "damage_reduction"
};
static_assert(sizeof(CDAC_Modifier_Beastmaster_3star) == 0x848, "CDAC_Modifier_Beastmaster_3star size");

class CDAC_Modifier_PudgeGrow : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_PudgeGrow) == 0x840, "CDAC_Modifier_PudgeGrow size");

class CDAC_Modifier_Pudge_3star : public CDAC_Modifier {
public:
    int32_t m_nBonusHealthPerDeath; // +0x840 "bonus_health_per_death"
    int32_t m_nMagicalResistance; // +0x844 "magical_resistance"
    int32_t m_nRadius; // +0x848 "radius"
};
static_assert(sizeof(CDAC_Modifier_Pudge_3star) == 0x850, "CDAC_Modifier_Pudge_3star size");

class CDAC_Modifier_Broodmother_3star_Buff : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Broodmother_3star_Buff) == 0x840, "CDAC_Modifier_Broodmother_3star_Buff size");

class CDAC_Modifier_Broodmother_3star : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Broodmother_3star) == 0x840, "CDAC_Modifier_Broodmother_3star size");

class CDAC_Modifier_Dazzle_3star_Dying : public CDAC_Modifier {
public:
    float m_flNeverDieDuration; // +0x840 "never_die_duration"
};
static_assert(sizeof(CDAC_Modifier_Dazzle_3star_Dying) == 0x848, "CDAC_Modifier_Dazzle_3star_Dying size");

class CDAC_Modifier_TinyGrow : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_TinyGrow) == 0x840, "CDAC_Modifier_TinyGrow size");

class CDAC_Modifier_Tiny_3star : public CDAC_Modifier {
public:
    int32_t m_nBonusDamage; // +0x840 "bonus_damage"
    int32_t m_nBonusArmor; // +0x844 "bonus_armor"
    int32_t m_nAspdLoss; // +0x848 "aspd_loss"
    int32_t m_nMaxStacks; // +0x84c "max_stacks"
};
static_assert(sizeof(CDAC_Modifier_Tiny_3star) == 0x850, "CDAC_Modifier_Tiny_3star size");

class CDAC_Modifier_Terrorblade_3star : public CDAC_Modifier {
public:
    int32_t m_nDamageBonusPct; // +0x840 "damage_bonus_pct"
};
static_assert(sizeof(CDAC_Modifier_Terrorblade_3star) == 0x848, "CDAC_Modifier_Terrorblade_3star size");

class CDAC_Modifier_Crystal_Maiden_3star_Buff : public CDAC_Modifier {
public:
    int32_t m_nCooldownReduction; // +0x840 "cooldown_reduction"
};
static_assert(sizeof(CDAC_Modifier_Crystal_Maiden_3star_Buff) == 0x848, "CDAC_Modifier_Crystal_Maiden_3star_Buff size");

class CDAC_Modifier_Crystal_Maiden_3star_Aura : public CDAC_Modifier {
public:
    int32_t m_nCooldownReduction; // +0x840 "cooldown_reduction"
};
static_assert(sizeof(CDAC_Modifier_Crystal_Maiden_3star_Aura) == 0x848, "CDAC_Modifier_Crystal_Maiden_3star_Aura size");

class CDAC_Modifier_Razor_StaticLinkDeBuff : public CDAC_Modifier {
public:
    int32_t m_nStolenDmg; // +0x840 "stolen_dmg"
    int32_t m_nMaxStacks; // +0x844 "max_stacks"
};
static_assert(sizeof(CDAC_Modifier_Razor_StaticLinkDeBuff) == 0x848, "CDAC_Modifier_Razor_StaticLinkDeBuff size");

class CDAC_Modifier_Razor_StaticLinkBuff : public CDAC_Modifier {
public:
    int32_t m_nStolenDmg; // +0x840 "stolen_dmg"
};
static_assert(sizeof(CDAC_Modifier_Razor_StaticLinkBuff) == 0x848, "CDAC_Modifier_Razor_StaticLinkBuff size");

class CDAC_Modifier_MassSerpentWard_CellReservationEffect : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_MassSerpentWard_CellReservationEffect) == 0x840, "CDAC_Modifier_MassSerpentWard_CellReservationEffect size");

class CDAC_Modifier_Axe_CounterHelix : public CDAC_Modifier {
public:
    int32_t m_nSpinChance; // +0x840 "spin_chance"
    int32_t m_nSpinDamage; // +0x844 "spin_damage"
};
static_assert(sizeof(CDAC_Modifier_Axe_CounterHelix) == 0x848, "CDAC_Modifier_Axe_CounterHelix size");

class CDAC_Modifier_Snapfire_Magma_Burn_Slow : public CDAC_Modifier {
public:
    int32_t m_nAttackSlow; // +0x840
};
static_assert(sizeof(CDAC_Modifier_Snapfire_Magma_Burn_Slow) == 0x848, "CDAC_Modifier_Snapfire_Magma_Burn_Slow size");

class CDAC_Modifier_GrannyLizard_Shotgun_Counter : public CDAC_Modifier {
public:
    int32_t m_nConst; // +0x840 "const"
    int32_t m_nShotgunFrequency; // +0x844 "shotgun_frequency"
};
static_assert(sizeof(CDAC_Modifier_GrannyLizard_Shotgun_Counter) == 0x848, "CDAC_Modifier_GrannyLizard_Shotgun_Counter size");

class CDAC_Modifier_VoidSpirit_Dissimilate_Debuff : public CDAC_Modifier {
public:
    int32_t m_nArmorReduction; // +0x840 "armor_reduction" (0xf0070)
};
static_assert(sizeof(CDAC_Modifier_VoidSpirit_Dissimilate_Debuff) == 0x848, "CDAC_Modifier_VoidSpirit_Dissimilate_Debuff size");

class CDAC_Modifier_Silence : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Silence) == 0x840, "CDAC_Modifier_Silence size");

class CDAC_Modifier_EarthSpirit_Geogmagnetic_Grip_Debuff : public CDAC_Modifier_Silence {};
static_assert(sizeof(CDAC_Modifier_EarthSpirit_Geogmagnetic_Grip_Debuff) == 0x840, "CDAC_Modifier_EarthSpirit_Geogmagnetic_Grip_Debuff size");

class CDAC_Modifier_EmberSpirit_SleightOfFist_Caster_Invulnerability : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_EmberSpirit_SleightOfFist_Caster_Invulnerability) == 0x840, "CDAC_Modifier_EmberSpirit_SleightOfFist_Caster_Invulnerability size");

class CDAC_Modifier_EmberSpirit_SleightOfFist_Caster : public CDAC_Modifier {
public:
    int32_t m_nBonusDamage; // +0x840 "bonus_damage"
    float m_flAttackInterval; // +0x844 "attack_interval"
};
static_assert(sizeof(CDAC_Modifier_EmberSpirit_SleightOfFist_Caster) == 0x848, "CDAC_Modifier_EmberSpirit_SleightOfFist_Caster size");

class CDAC_Modifier_EmberSpirit_SleightOfFist_InProgress : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_EmberSpirit_SleightOfFist_InProgress) == 0x840, "CDAC_Modifier_EmberSpirit_SleightOfFist_InProgress size");

class CDAC_Modifier_EmberSpirit_SleightOfFist_Marker : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_EmberSpirit_SleightOfFist_Marker) == 0x840, "CDAC_Modifier_EmberSpirit_SleightOfFist_Marker size");

class CDAC_Modifier_Shadow_Demon_Soul_Catcher : public CDAC_Modifier {
public:
    int32_t m_nHealthPct; // +0x840 "health_pct" (0x158c90)
    int32_t m_nHealth; // +0x844 guess: name; from "health_pct" (0x158c90), read by 0x158e50
};
static_assert(sizeof(CDAC_Modifier_Shadow_Demon_Soul_Catcher) == 0x848, "CDAC_Modifier_Shadow_Demon_Soul_Catcher size");

class CDAC_Modifier_Magnus_Empower : public CDAC_Modifier {
public:
    int32_t m_nBonusDamagePct; // +0x840
    float m_flCleaveDamagePct; // +0x844
};
static_assert(sizeof(CDAC_Modifier_Magnus_Empower) == 0x848, "CDAC_Modifier_Magnus_Empower size");

class CDAC_Modifier_Wisp_Relocate_Resurrect : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Wisp_Relocate_Resurrect) == 0x840, "CDAC_Modifier_Wisp_Relocate_Resurrect size");

class CDAC_Modifier_Wisp_Relocate_Channel : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Wisp_Relocate_Channel) == 0x840, "CDAC_Modifier_Wisp_Relocate_Channel size");

class CDAC_Modifier_Wisp_Overcharge : public CDAC_Modifier {
public:
    int32_t m_nBonusAttackSpeed; // +0x840 "bonus_attack_speed" (0x152e60)
    int32_t m_nDamageReduction; // +0x844 "damage_reduction" (0x152e60)
};
static_assert(sizeof(CDAC_Modifier_Wisp_Overcharge) == 0x848, "CDAC_Modifier_Wisp_Overcharge size");

class CDAC_Modifier_Wisp_Tether_Haste : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Wisp_Tether_Haste) == 0x840, "CDAC_Modifier_Wisp_Tether_Haste size");

class CDAC_Modifier_Hobgen_Firebomb : public CDAC_Modifier {
public:
    int32_t m_nDamage; // +0x840 "damage" (0x150020)
    int32_t m_nRadius; // +0x844 "radius" (0x150020)
    float m_flFireDuration; // +0x848 "fire_duration" (0x150020)
    Vector m_vecPosition; // +0x84c "position" (0x150020)
};
static_assert(sizeof(CDAC_Modifier_Hobgen_Firebomb) == 0x858, "CDAC_Modifier_Hobgen_Firebomb size");

class CDAC_Modifier_Spiderlings_MissChance : public CDAC_Modifier {
public:
    int32_t m_nMissChance; // +0x840 "miss_chance"
};
static_assert(sizeof(CDAC_Modifier_Spiderlings_MissChance) == 0x848, "CDAC_Modifier_Spiderlings_MissChance size");

class CDAC_Modifier_Knight_Bonus_Marker : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Knight_Bonus_Marker) == 0x840, "CDAC_Modifier_Knight_Bonus_Marker size");

class CDAC_Modifier_KnightBonusDamageOnGodsStrength : public CDAC_Modifier {
public:
    int32_t m_nBonusDamage; // +0x840 "bonus_damage" (0x14e5a0)
};
static_assert(sizeof(CDAC_Modifier_KnightBonusDamageOnGodsStrength) == 0x848, "CDAC_Modifier_KnightBonusDamageOnGodsStrength size");

class CDAC_Modifier_Techies_Chain_Reaction : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Techies_Chain_Reaction) == 0x840, "CDAC_Modifier_Techies_Chain_Reaction size");

class CDAC_Modifier_VoidSpirit_Spirit_DeltaSlam_Ex : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_VoidSpirit_Spirit_DeltaSlam_Ex) == 0x840, "CDAC_Modifier_VoidSpirit_Spirit_DeltaSlam_Ex size");

class CDAC_Modifier_HuntersBand : public CDAC_Modifier {
public:
    int32_t m_nAttackBonusPct; // +0x840 "attack_bonus_pct"
};
static_assert(sizeof(CDAC_Modifier_HuntersBand) == 0x848, "CDAC_Modifier_HuntersBand size");

class CDAC_Lich_Mana_Increase : public CDAC_Modifier {
public:
    int32_t m_nBonusManaPercent; // +0x840 "bonus_mana_percent" (0x14c8e0)
};
static_assert(sizeof(CDAC_Lich_Mana_Increase) == 0x848, "CDAC_Lich_Mana_Increase size");

class CDAC_Modifier_FacelessVoid_Assassin_Dodge_Chance : public CDAC_Modifier {
public:
    int32_t m_nDodgeChancePct; // +0x840 "dodge_chance_pct"
};
static_assert(sizeof(CDAC_Modifier_FacelessVoid_Assassin_Dodge_Chance) == 0x848, "CDAC_Modifier_FacelessVoid_Assassin_Dodge_Chance size");

class CDAC_Modifier_Deadeye_Bonus : public CDAC_Modifier {
public:
    int32_t m_nPierceDamagePct; // +0x840 "pierce_damage_pct"
};
static_assert(sizeof(CDAC_Modifier_Deadeye_Bonus) == 0x848, "CDAC_Modifier_Deadeye_Bonus size");

class CDAC_Modifier_Primordial_Bonus : public CDAC_Modifier {
public:
    int32_t m_nDamage; // +0x840 "damage" (0xd00c0)
    float m_flMaleficeDuration; // +0x844 "malefice_duration" (0xd00c0)
    float m_flTickRate; // +0x848 "tick_rate" (0xd00c0)
    float m_flStunDuration; // +0x84c "stun_duration" (0xd00c0)
};
static_assert(sizeof(CDAC_Modifier_Primordial_Bonus) == 0x850, "CDAC_Modifier_Primordial_Bonus size");

class CDAC_Modifier_Spawn_Anim : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Spawn_Anim) == 0x840, "CDAC_Modifier_Spawn_Anim size");

class CDAC_Modifier_Broodmother_Spawn_Spiderlings : public CDAC_Modifier {
public:
    int32_t m_nNumSpiderlings; // +0x840 "num_spiderlings"
    int32_t m_nSpiderlingUnitId; // +0x844 "spiderling_unit_id"
    int32_t m_nSpiderSpawnRadius; // +0x848 "spider_spawn_radius"
};
static_assert(sizeof(CDAC_Modifier_Broodmother_Spawn_Spiderlings) == 0x850, "CDAC_Modifier_Broodmother_Spawn_Spiderlings size");

class CDAC_Modifier_Broodmother_Spin_Web_Modifier : public CDAC_Modifier {
public:
    int32_t m_nSpeed; // +0x840 "speed"
    int32_t m_nAttackSpeed; // +0x844 "attack_speed"
    int32_t m_nCastingSpeed; // +0x848 "casting_speed"
};
static_assert(sizeof(CDAC_Modifier_Broodmother_Spin_Web_Modifier) == 0x850, "CDAC_Modifier_Broodmother_Spin_Web_Modifier size");

class CDAC_Modifier_Broodmother_Spin_Web_Thinker : public CDAC_Modifier {
public:
    int32_t m_nRadius; // +0x840 "radius" (0x148bc0)
    Vector m_vecPosition; // +0x844 "position" (0x148bc0), returned by slot 51
    int32_t m_nDebuffSpeed; // +0x850 "debuff_speed" (0x148bc0)
    int32_t m_nDebuffAttackSpeed; // +0x854 "debuff_attack_speed" (0x148bc0)
    int32_t m_nDebuffCastingSpeed; // +0x858 "debuff_casting_speed" (0x148bc0)
};
static_assert(sizeof(CDAC_Modifier_Broodmother_Spin_Web_Thinker) == 0x860, "CDAC_Modifier_Broodmother_Spin_Web_Thinker size");

class CDAC_Modifier_Weaver_ManaBreak : public CDAC_Modifier {
public:
    float m_flDamagePerBurn; // +0x840 "damage_per_burn" (0x147ca0)
    int32_t m_nManaPerHit; // +0x844 "mana_per_hit" (0x147ca0)
};
static_assert(sizeof(CDAC_Modifier_Weaver_ManaBreak) == 0x848, "CDAC_Modifier_Weaver_ManaBreak size");

class CDAC_Modifier_Weaver_Alertness : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Weaver_Alertness) == 0x840, "CDAC_Modifier_Weaver_Alertness size");

class CDAC_Modifier_Legion_Commander_Duel_EnemyStopTarget : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Legion_Commander_Duel_EnemyStopTarget) == 0x840, "CDAC_Modifier_Legion_Commander_Duel_EnemyStopTarget size");

class CDAC_Modifier_Legion_Commander_Duel_HealingDisable : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Legion_Commander_Duel_HealingDisable) == 0x840, "CDAC_Modifier_Legion_Commander_Duel_HealingDisable size");

class CDAC_Modifier_Legion_Commander_Duel_DamageBoost : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Legion_Commander_Duel_DamageBoost) == 0x840, "CDAC_Modifier_Legion_Commander_Duel_DamageBoost size");

class CDAC_Modifier_Legion_Commander_Will_Of_The_Bullsnake : public CDAC_Modifier {
public:
    int32_t m_nHealPercentage; // +0x840 "heal_percentage"
};
static_assert(sizeof(CDAC_Modifier_Legion_Commander_Will_Of_The_Bullsnake) == 0x848, "CDAC_Modifier_Legion_Commander_Will_Of_The_Bullsnake size");

class CDAC_Modifier_FacelessVoid_Chronocube_Speed : public CDAC_Modifier {
public:
    int32_t m_nBonusAttackSpeed; // +0x840 "bonus_attack_speed"
};
static_assert(sizeof(CDAC_Modifier_FacelessVoid_Chronocube_Speed) == 0x848, "CDAC_Modifier_FacelessVoid_Chronocube_Speed size");

class CDAC_Modifier_FacelessVoid_Chronocube_Freeze : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_FacelessVoid_Chronocube_Freeze) == 0x840, "CDAC_Modifier_FacelessVoid_Chronocube_Freeze size");

class CDAC_Modifier_Thunder_Lizard_Bloodlust : public CDAC_Modifier {
public:
    int32_t m_nBonusAttackSpeed; // +0x840 "bonus_attack_speed" (0x108f20)
    int32_t m_nBonusMovementSpeed; // +0x844 "bonus_movement_speed" (0x108f20)
    int32_t m_nSelfBonus; // +0x848 "self_bonus" (0x108f20)
    int32_t m_nModelscale; // +0x84c "modelscale" (0x108f20)
};
static_assert(sizeof(CDAC_Modifier_Thunder_Lizard_Bloodlust) == 0x850, "CDAC_Modifier_Thunder_Lizard_Bloodlust size");

class CDAC_Modifier_BlackDragon_SplashAttack : public CDAC_Modifier {
public:
    int32_t m_nSplashRadius; // +0x840 "splash_radius" (0x138a50)
    int32_t m_nSplashDamagePercent; // +0x844 "splash_damage_percent" (0x138a50)
};
static_assert(sizeof(CDAC_Modifier_BlackDragon_SplashAttack) == 0x848, "CDAC_Modifier_BlackDragon_SplashAttack size");

class CDOTA_Modifier_SandKing_CausticFinale_Slow : public CDAC_Modifier {
public:
    int32_t m_nAttackSlow; // +0x840 "attack_slow" (0x137850)
};
static_assert(sizeof(CDOTA_Modifier_SandKing_CausticFinale_Slow) == 0x848, "CDOTA_Modifier_SandKing_CausticFinale_Slow size");

class CDAC_Modifier_ArcWarden_Clone_Tag : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_ArcWarden_Clone_Tag) == 0x840, "CDAC_Modifier_ArcWarden_Clone_Tag size");

class CDAC_Modifier_ArcWarden_Clone : public CDAC_Modifier {
public:
    int32_t m_nCloneDmgReduction; // +0x840 "clone_dmg_reduction" (0x134810)
    int32_t m_nCloneManaPctLossPer; // +0x844 "clone_mana_pct_loss_per" (0x134810)
};
static_assert(sizeof(CDAC_Modifier_ArcWarden_Clone) == 0x848, "CDAC_Modifier_ArcWarden_Clone size");

class CDAC_Modifier_ArcWarden_MagneticFieldInside : public CDAC_Modifier {
public:
    int32_t m_nBonusAttackSpeed; // +0x840 "bonus_attack_speed" (0x133120)
    int32_t m_nEvasionChance; // +0x844 "evasion_chance" (0x133120)
};
static_assert(sizeof(CDAC_Modifier_ArcWarden_MagneticFieldInside) == 0x848, "CDAC_Modifier_ArcWarden_MagneticFieldInside size");

class CDAC_Modifier_ArcWarden_MagneticFieldAura : public CDAC_Modifier {
public:
    int32_t m_nBonusAttackSpeed; // +0x840 "bonus_attack_speed" (0x132d80)
    int32_t m_nEvasionChance; // +0x844 "evasion_chance" (0x132d80)
    Vector m_vecAuraOrigin; // +0x848 guess: name; written by 0x132d80, returned by slot 51 (0x132d60)
};
static_assert(sizeof(CDAC_Modifier_ArcWarden_MagneticFieldAura) == 0x858, "CDAC_Modifier_ArcWarden_MagneticFieldAura size");

class CDAC_Modifier_BloodSeeker_BloodRage : public CDAC_Modifier {
public:
    int32_t m_nSelfDmgPct; // +0x840 "self_dmg_pct" (0x131200)
    int32_t m_nHealPct; // +0x844 "heal_pct" (0x131200)
    int32_t m_nAttackSpeedBonusMax; // +0x848 "attack_speed_bonus_max" (0x131200)
    int32_t m_nMinHealthPct; // +0x84c "min_health_pct" (0x131200)
    int32_t m_nRadius; // +0x850 "radius" (0x131200)
    bool m_bTriggered; // +0x854 guess: name; cleared by 0x131200, set by the handler 0x1312d0
};
static_assert(sizeof(CDAC_Modifier_BloodSeeker_BloodRage) == 0x858, "CDAC_Modifier_BloodSeeker_BloodRage size");

class CDAC_Modifier_Sven_Great_Cleave : public CDAC_Modifier {
public:
    int32_t m_nCleaveStartingWidth; // +0x840 "cleave_starting_width"
    int32_t m_nCleaveEndingWidth; // +0x844 "cleave_ending_width"
    int32_t m_nCleaveDistance; // +0x848 "cleave_distance"
    int32_t m_nGreatCleaveDamage; // +0x84c "great_cleave_damage"
};
static_assert(sizeof(CDAC_Modifier_Sven_Great_Cleave) == 0x850, "CDAC_Modifier_Sven_Great_Cleave size");

class CDAC_Modifier_Lifestealer_Feast : public CDAC_Modifier {
public:
    float m_flLifestealPercentage; // +0x840 "lifesteal_percentage"
};
static_assert(sizeof(CDAC_Modifier_Lifestealer_Feast) == 0x848, "CDAC_Modifier_Lifestealer_Feast size");

class CDAC_Modifier_Sven_Cleave : public CDAC_Modifier {
public:
    int32_t m_nCleaveDamagePct; // +0x840 "cleave_damage_pct"
};
static_assert(sizeof(CDAC_Modifier_Sven_Cleave) == 0x848, "CDAC_Modifier_Sven_Cleave size");

class CDAC_Modifier_Sven_GodsStrength : public CDAC_Modifier {
public:
    int32_t m_nBonusDamageFromCast; // +0x840 "bonus_damage_from_cast"
    int32_t m_nBonusDamageFromAce; // +0x844 "bonus_damage_from_ace"
};
static_assert(sizeof(CDAC_Modifier_Sven_GodsStrength) == 0x848, "CDAC_Modifier_Sven_GodsStrength size");

class CDAC_Modifier_CrystalMaiden_BrillianceAura : public CDAC_Modifier {
public:
    int32_t m_nManaRegen; // +0x840 "mana_regen"
    float m_flInterval; // +0x844 "interval"
};
static_assert(sizeof(CDAC_Modifier_CrystalMaiden_BrillianceAura) == 0x848, "CDAC_Modifier_CrystalMaiden_BrillianceAura size");

class CDAC_Modifier_ShadowShaman_Voodoo : public CDAC_Modifier {
public:
    int32_t m_nMovespeed; // +0x840 "movespeed"
};
static_assert(sizeof(CDAC_Modifier_ShadowShaman_Voodoo) == 0x848, "CDAC_Modifier_ShadowShaman_Voodoo size");

class CDAC_Modifier_Kunkka_GhostShip_DamageDelay : public CDAC_Modifier {
public:
    int32_t m_iDamage; // +0x840
    float m_flDuration; // +0x844
};
static_assert(sizeof(CDAC_Modifier_Kunkka_GhostShip_DamageDelay) == 0x848, "CDAC_Modifier_Kunkka_GhostShip_DamageDelay size");

class CDAC_Modifier_Kunkka_GhostShip_DamageAbsorb : public CDAC_Modifier {
public:
    int32_t m_nConst; // +0x840 "const"
    int32_t m_nMovespeedBonus; // +0x844 "movespeed_bonus"
    float m_flGhostshipAbsorb; // +0x848 "ghostship_absorb"
    float m_flDuration; // +0x84c "duration"
};
static_assert(sizeof(CDAC_Modifier_Kunkka_GhostShip_DamageAbsorb) == 0x850, "CDAC_Modifier_Kunkka_GhostShip_DamageAbsorb size");

class CDAC_Modifier_Abaddon_AphoticShield : public CDAC_Modifier {
public:
    int32_t m_nRadius; // +0x840 "radius" (0x1275d0)
    float m_flDamageAbsorb; // +0x844 "damage_absorb" (0x1275d0)
    int32_t m_nAbsorbedDamage; // +0x848 guess: name; cleared by 0x127830, counted by the handler 0x127b90
};
static_assert(sizeof(CDAC_Modifier_Abaddon_AphoticShield) == 0x850, "CDAC_Modifier_Abaddon_AphoticShield size");

class CDAC_Modifier_Lina_LagunaBlade : public CDAC_Modifier {
public:
    int32_t m_nDamage; // +0x840
    float m_flFireDuration; // +0x844
};
static_assert(sizeof(CDAC_Modifier_Lina_LagunaBlade) == 0x848, "CDAC_Modifier_Lina_LagunaBlade size");

class CDAC_Modifier_Windrunner_3star : public CDAC_Modifier {
public:
    int32_t m_nEvasion; // +0x840 "evasion"
};
static_assert(sizeof(CDAC_Modifier_Windrunner_3star) == 0x848, "CDAC_Modifier_Windrunner_3star size");

class CDAC_Modifier_TechiesBomb : public CDAC_Modifier {
public:
    int32_t m_nDamage; // +0x840 "damage"
    int32_t m_nRange; // +0x844 "range"
};
static_assert(sizeof(CDAC_Modifier_TechiesBomb) == 0x848, "CDAC_Modifier_TechiesBomb size");

class CDAC_Modifier_LycanShift : public CDAC_Modifier {
public:
    int32_t m_nHpPercent; // +0x840 "hp_percent"
    int32_t m_nSpeed; // +0x844 "speed"
    int32_t m_nCritChance; // +0x848 "crit_chance"
    int32_t m_nCritBonus; // +0x84c "crit_bonus"
};
static_assert(sizeof(CDAC_Modifier_LycanShift) == 0x850, "CDAC_Modifier_LycanShift size");

class CDAC_Modifier_MagicImmune : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_MagicImmune) == 0x840, "CDAC_Modifier_MagicImmune size");

class CDAC_Modifier_Kill : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Kill) == 0x840, "CDAC_Modifier_Kill size");

class CDAC_Modifier_Venomancer_PoisonSting : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Venomancer_PoisonSting) == 0x840, "CDAC_Modifier_Venomancer_PoisonSting size");

class CDAC_Modifier_PlagueWard_MagicResist : public CDAC_Modifier {
public:
    int32_t m_nMagicalReduction; // +0x840 "magical_reduction"
};
static_assert(sizeof(CDAC_Modifier_PlagueWard_MagicResist) == 0x848, "CDAC_Modifier_PlagueWard_MagicResist size");

class CDAC_Modifier_DoomBringer_Doom : public CDAC_Modifier {
public:
    int32_t m_nDamage; // +0x840 "damage"
};
static_assert(sizeof(CDAC_Modifier_DoomBringer_Doom) == 0x848, "CDAC_Modifier_DoomBringer_Doom size");

class CDAC_Modifier_LoneDruid_SpiritBear_Entangle_Effect : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_LoneDruid_SpiritBear_Entangle_Effect) == 0x840, "CDAC_Modifier_LoneDruid_SpiritBear_Entangle_Effect size");

class CDAC_Modifier_LoneDruid_SpiritBear_Entangle : public CDAC_Modifier {
public:
    int32_t m_nChance; // +0x840 "chance" (0x119950)
    float m_flStunDuration; // +0x844 "stun_duration" (0x119950)
};
static_assert(sizeof(CDAC_Modifier_LoneDruid_SpiritBear_Entangle) == 0x848, "CDAC_Modifier_LoneDruid_SpiritBear_Entangle size");

class CDAC_Modifier_Tusk_WalrusPunch_Slow : public CDAC_Modifier {
public:
    int32_t m_nMoveSlow; // +0x840 "move_slow" (0x117580)
    int32_t m_nAttackSlow; // +0x844 "attack_slow" (0x117580)
};
static_assert(sizeof(CDAC_Modifier_Tusk_WalrusPunch_Slow) == 0x848, "CDAC_Modifier_Tusk_WalrusPunch_Slow size");

class CDAC_Modifier_Leech_Seed_Armor : public CDAC_Modifier {
public:
    int32_t m_nBonusArmor; // +0x840 "bonus_armor" (0x115950)
};
static_assert(sizeof(CDAC_Modifier_Leech_Seed_Armor) == 0x848, "CDAC_Modifier_Leech_Seed_Armor size");

class CDAC_Modifier_Treant_LeechSeed : public CDAC_Modifier {
public:
    int32_t m_nLeechDamage; // +0x840 "leech_damage"
    float m_flDamageInterval; // +0x844 "damage_interval"
    int32_t m_nRadius; // +0x848 "radius"
    int32_t m_nProjectileSpeed; // +0x84c "projectile_speed"
    int32_t m_nMovementSlow; // +0x850 "movement_slow"
};
static_assert(sizeof(CDAC_Modifier_Treant_LeechSeed) == 0x858, "CDAC_Modifier_Treant_LeechSeed size");

class CDAC_Modifier_Medusa_StoneGaze_Stone : public CDAC_Modifier {
public:
    int32_t m_nBonusPhysicalDamage; // +0x840 "bonus_physical_damage" (0x113170)
};
static_assert(sizeof(CDAC_Modifier_Medusa_StoneGaze_Stone) == 0x848, "CDAC_Modifier_Medusa_StoneGaze_Stone size");

class CDAC_Modifier_Medusa_StoneGaze_Slow : public CDAC_Modifier {
public:
    int32_t m_nSlow; // +0x840 "slow" (0x111a60)
};
static_assert(sizeof(CDAC_Modifier_Medusa_StoneGaze_Slow) == 0x848, "CDAC_Modifier_Medusa_StoneGaze_Slow size");

class CDAC_Modifier_Enigma_Malefice : public CDAC_Modifier {
public:
    float m_flTickRate; // +0x840 "tick_rate"
    float m_flStunDuration; // +0x844 "stun_duration"
    int32_t m_nDamage; // +0x848 "damage"
};
static_assert(sizeof(CDAC_Modifier_Enigma_Malefice) == 0x850, "CDAC_Modifier_Enigma_Malefice size");

class CDAC_Modifier_Enigma_MidnightPulse_Slow : public CDAC_Modifier {
public:
    int32_t m_nSlowPercent; // +0x840 "slow_percent"
};
static_assert(sizeof(CDAC_Modifier_Enigma_MidnightPulse_Slow) == 0x848, "CDAC_Modifier_Enigma_MidnightPulse_Slow size");

class CDAC_Modifier_Clockwerk_BatteryAssault : public CDAC_Modifier {
public:
    float m_flDamageTick; // +0x840 "damage_tick"
    int32_t m_nDamage; // +0x844 "damage"
    int32_t m_nRadiusCells; // +0x848 "radius_in_cells"
    float m_flStunDuration; // +0x84c "stun"
};
static_assert(sizeof(CDAC_Modifier_Clockwerk_BatteryAssault) == 0x850, "CDAC_Modifier_Clockwerk_BatteryAssault size");

class CDAC_Modifier_Pudge_MeatHook_Reel : public CDAC_Modifier {
public:
    int32_t m_nTargetindex; // +0x840 "targetindex"
};
static_assert(sizeof(CDAC_Modifier_Pudge_MeatHook_Reel) == 0x848, "CDAC_Modifier_Pudge_MeatHook_Reel size");

class CDAC_Modifier_Ogre_Magi_Bloodlust : public CDAC_Modifier {
public:
    int32_t m_nBonusAttackSpeed; // +0x840 "bonus_attack_speed" (0x108f20)
    int32_t m_nBonusMovementSpeed; // +0x844 "bonus_movement_speed" (0x108f20)
    int32_t m_nSelfBonus; // +0x848 "self_bonus" (0x108f20)
    int32_t m_nModelscale; // +0x84c "modelscale" (0x108f20)
};
static_assert(sizeof(CDAC_Modifier_Ogre_Magi_Bloodlust) == 0x850, "CDAC_Modifier_Ogre_Magi_Bloodlust size");

class CDAC_Modifier_Juggernaut_BladeFury_DamageWatcher : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Juggernaut_BladeFury_DamageWatcher) == 0x840, "CDAC_Modifier_Juggernaut_BladeFury_DamageWatcher size");

class CDAC_Modifier_Sand_King_BurrowStrike : public CDAC_Modifier {
public:
    float m_flX; // +0x840 "x"
    float m_flY; // +0x844 "y"
    float m_flZ; // +0x848 "z"
    bool m_bStarted; // +0x84c
};
static_assert(sizeof(CDAC_Modifier_Sand_King_BurrowStrike) == 0x850, "CDAC_Modifier_Sand_King_BurrowStrike size");

class CDAC_Modifier_Lich_ChainFrost_Slow : public CDAC_Modifier {
public:
    int32_t m_nSlowValue; // +0x840 "slow_value"
};
static_assert(sizeof(CDAC_Modifier_Lich_ChainFrost_Slow) == 0x848, "CDAC_Modifier_Lich_ChainFrost_Slow size");

class CDAC_Modifier_AntiMage_ManaBreak : public CDAC_Modifier {
public:
    float m_flDamagePerBurn; // +0x840 "damage_per_burn"
    int32_t m_nManaPerHit; // +0x844 "mana_per_hit"
    int32_t m_nHypePerHit; // +0x848 "hype_per_hit"
    int32_t m_nBonus3starDamage; // +0x84c "bonus_3star_damage"
};
static_assert(sizeof(CDAC_Modifier_AntiMage_ManaBreak) == 0x850, "CDAC_Modifier_AntiMage_ManaBreak size");

class CDAC_Modifier_Viper_Corrosive_Skin_Debuff : public CDAC_Modifier {
public:
    int32_t m_nAttackSlow; // +0x840 "attack_slow"
};
static_assert(sizeof(CDAC_Modifier_Viper_Corrosive_Skin_Debuff) == 0x848, "CDAC_Modifier_Viper_Corrosive_Skin_Debuff size");

class CDAC_Modifier_Puck_PhaseShift_Shifted : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Puck_PhaseShift_Shifted) == 0x840, "CDAC_Modifier_Puck_PhaseShift_Shifted size");

class CDAC_Modifier_Drow_Trueshot : public CDAC_Modifier {
public:
    int32_t m_nBonus; // +0x840 "bonus"
};
static_assert(sizeof(CDAC_Modifier_Drow_Trueshot) == 0x848, "CDAC_Modifier_Drow_Trueshot size");

class CDAC_Modifier_Drow_Trueshot_Aura : public CDAC_Modifier {
public:
    int32_t m_nBonus; // +0x840 "bonus" (0xf91f0)
    int32_t m_nRange; // +0x844 "range" (0xf91f0)
};
static_assert(sizeof(CDAC_Modifier_Drow_Trueshot_Aura) == 0x848, "CDAC_Modifier_Drow_Trueshot_Aura size");

class CDAC_Modifier_Tidehunter_Ravage : public CDAC_Modifier {
public:
    float m_flStartHeight; // +0x840
    float m_flElapsedTime; // +0x844
    bool m_bDamageApplied; // +0x848
    float m_flOriginalPitch; // +0x84c
    QAngle m_angRotation; // +0x850
    int32_t m_nDamage; // +0x85c
};
static_assert(sizeof(CDAC_Modifier_Tidehunter_Ravage) == 0x860, "CDAC_Modifier_Tidehunter_Ravage size");

class CDAC_Modifier_Axe_BerserkersCall : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Axe_BerserkersCall) == 0x840, "CDAC_Modifier_Axe_BerserkersCall size");

class CDAC_Modifier_Axe_BerserkersCallArmor : public CDAC_Modifier {
public:
    int32_t m_nBonusArmor; // +0x840 "bonus_armor"
};
static_assert(sizeof(CDAC_Modifier_Axe_BerserkersCallArmor) == 0x848, "CDAC_Modifier_Axe_BerserkersCallArmor size");

class CDAC_Modifier_Alchemist_AcidSpray : public CDAC_Modifier {
public:
    int32_t m_nArmorReduction; // +0x840 "armor_reduction"
};
static_assert(sizeof(CDAC_Modifier_Alchemist_AcidSpray) == 0x848, "CDAC_Modifier_Alchemist_AcidSpray size");

class CDAC_Modifier_Slardar_Amplify_Damage : public CDAC_Modifier {
public:
    int32_t m_nArmorReduction; // +0x840 "armor_reduction" (0xec6c0)
};
static_assert(sizeof(CDAC_Modifier_Slardar_Amplify_Damage) == 0x848, "CDAC_Modifier_Slardar_Amplify_Damage size");

class CDAC_Modifier_Sniper_Assassinate : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Sniper_Assassinate) == 0x840, "CDAC_Modifier_Sniper_Assassinate size");

class CDAC_Modifier_Slark_DarkPact_Pulses : public CDAC_Modifier {
public:
    int32_t m_nPulseCount; // +0x840 guess: name; counted by OnIntervalThink 0xe8aa0
    int32_t m_nRadius; // +0x844 "radius" (0xe8280)
    int32_t m_nTotalDamage; // +0x848 "total_damage" (0xe8280)
    int32_t m_nTotalPulses; // +0x84c "total_pulses" (0xe8280)
    int32_t m_nSelfHarmPct; // +0x850 "self_harm_pct" (0xe8280)
    float m_flPulseInterval; // +0x854 "pulse_interval" (0xe8280)
};
static_assert(sizeof(CDAC_Modifier_Slark_DarkPact_Pulses) == 0x858, "CDAC_Modifier_Slark_DarkPact_Pulses size");

class CDAC_Modifier_Slark_DarkPact : public CDAC_Modifier {
public:
    int32_t m_nRadius; // +0x840 "radius"
    int32_t m_nTotalDamage; // +0x844 "total_damage"
    int32_t m_nTotalPulses; // +0x848 "total_pulses"
    int32_t m_nSelfHarmPct; // +0x84c "self_harm_pct"
    float m_flPulseInterval; // +0x850 "pulse_interval"
};
static_assert(sizeof(CDAC_Modifier_Slark_DarkPact) == 0x858, "CDAC_Modifier_Slark_DarkPact size");

class CDAC_Modifier_Terrorblade_Metamorph : public CDAC_Modifier {
public:
    int32_t m_nBonusAttackSpeed; // +0x840 "bonus_attack_speed" (0xe6f30)
    int32_t m_nBonusAttackDamage; // +0x844 "bonus_attack_damage" (0xe6f30)
    int32_t m_nBonusAttackRange; // +0x848 "bonus_attack_range" (0xe6f30)
    int32_t m_nLevel; // +0x84c "iLevel" (0xe6f30)
};
static_assert(sizeof(CDAC_Modifier_Terrorblade_Metamorph) == 0x850, "CDAC_Modifier_Terrorblade_Metamorph size");

class CDAC_Modifier_Tiny_Toss_StunDamage : public CDAC_Modifier {
public:
    int32_t m_nDamage; // +0x840 "damage" (0xe4de0)
    int32_t m_nDamageRadius; // +0x844 "damage_radius" (0xe4de0)
};
static_assert(sizeof(CDAC_Modifier_Tiny_Toss_StunDamage) == 0x848, "CDAC_Modifier_Tiny_Toss_StunDamage size");

class CDAC_Modifier_Morphling_Waveform : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Morphling_Waveform) == 0x840, "CDAC_Modifier_Morphling_Waveform size");

class CDAC_Modifier_DragonKnight_FrostBreath_Slow : public CDAC_Modifier {
public:
    int32_t m_nFrostBonusMovementSpeed; // +0x840 "frost_bonus_movement_speed"
    int32_t m_nFrostBonusAttackSpeed; // +0x844 "frost_bonus_attack_speed"
};
static_assert(sizeof(CDAC_Modifier_DragonKnight_FrostBreath_Slow) == 0x848, "CDAC_Modifier_DragonKnight_FrostBreath_Slow size");

class CDAC_Modifier_DragonKnight_FrostBreath : public CDAC_Modifier {
public:
    float m_flFrostDuration; // +0x840 "frost_duration"
    float m_flFrostAoe; // +0x844 "frost_aoe"
    int32_t m_nFrostBonusMovementSpeed; // +0x848 "frost_bonus_movement_speed"
    int32_t m_nFrostBonusAttackSpeed; // +0x84c "frost_bonus_attack_speed"
};
static_assert(sizeof(CDAC_Modifier_DragonKnight_FrostBreath) == 0x850, "CDAC_Modifier_DragonKnight_FrostBreath size");

class CDAC_Modifier_DragonKnight_SplashAttack : public CDAC_Modifier {
public:
    int32_t m_nSplashRadius; // +0x840 "splash_radius"
    int32_t m_nSplashDamagePercent; // +0x844 "splash_damage_percent"
    float m_flCorrosiveBreathDuration; // +0x848 "corrosive_breath_duration"
    int32_t m_nCorrosiveBreathDamage; // +0x84c "corrosive_breath_damage"
};
static_assert(sizeof(CDAC_Modifier_DragonKnight_SplashAttack) == 0x850, "CDAC_Modifier_DragonKnight_SplashAttack size");

class CDAC_Modifier_DragonKnight_CorrosiveBreathDoT : public CDAC_Modifier {
public:
    int32_t m_nCorrosiveBreathDamage; // +0x840 "corrosive_breath_damage"
};
static_assert(sizeof(CDAC_Modifier_DragonKnight_CorrosiveBreathDoT) == 0x848, "CDAC_Modifier_DragonKnight_CorrosiveBreathDoT size");

class CDAC_Modifier_DragonKnight_CorrosiveBreath : public CDAC_Modifier {
public:
    float m_flCorrosiveBreathDuration; // +0x840
    int32_t m_iCorrosiveBreathDamage; // +0x844
};
static_assert(sizeof(CDAC_Modifier_DragonKnight_CorrosiveBreath) == 0x848, "CDAC_Modifier_DragonKnight_CorrosiveBreath size");

class CDAC_Modifier_DragonKnight_BreatheFire_Reduction : public CDAC_Modifier {
public:
    int32_t m_nAttackReduction; // +0x840 "attack_reduction"
};
static_assert(sizeof(CDAC_Modifier_DragonKnight_BreatheFire_Reduction) == 0x848, "CDAC_Modifier_DragonKnight_BreatheFire_Reduction size");

class CDAC_Modifier_PhantomAssassin_CoupdeGrace : public CDAC_Modifier {
public:
    int32_t m_nCritBonus; // +0x840 "crit_bonus" (0xdd490)
    int32_t m_nCritChance; // +0x844 "crit_chance" (0xdd490)
    bool m_bCrit; // +0x848 guess: name; cleared by 0xdd490, set by the handler 0xdda20
};
static_assert(sizeof(CDAC_Modifier_PhantomAssassin_CoupdeGrace) == 0x850, "CDAC_Modifier_PhantomAssassin_CoupdeGrace size");

class CDAC_Modifier_Viper_ViperStrike_Slow : public CDAC_Modifier {
public:
    int32_t m_nBonusMovementSpeed; // +0x840 "bonus_movement_speed"
    int32_t m_nBonusAttackSpeed; // +0x844 "bonus_attack_speed"
    int32_t m_nDamage; // +0x848 "damage"
};
static_assert(sizeof(CDAC_Modifier_Viper_ViperStrike_Slow) == 0x850, "CDAC_Modifier_Viper_ViperStrike_Slow size");

class CDAC_Modifier_Viper_NetherToxinRoot : public CDAC_Modifier {
public:
    int32_t m_nRadius; // +0x840 "radius" (0xdb0d0)
    Vector m_vecPosition; // +0x844 "position" (0xdb0d0), returned by slot 51
};
static_assert(sizeof(CDAC_Modifier_Viper_NetherToxinRoot) == 0x850, "CDAC_Modifier_Viper_NetherToxinRoot size");

class CDAC_Modifier_Gyrocopter_Call_Down_Slow : public CDAC_Modifier {
public:
    int32_t m_nMovespeed; // +0x840 "movespeed" (0xd84b0)
};
static_assert(sizeof(CDAC_Modifier_Gyrocopter_Call_Down_Slow) == 0x848, "CDAC_Modifier_Gyrocopter_Call_Down_Slow size");

class CDAC_Modifier_TemplarAssassin_Meld_Debuff : public CDAC_Modifier {
public:
    int32_t m_nArmorDebuff; // +0x840 "armor_debuff" (0xd48d0)
};
static_assert(sizeof(CDAC_Modifier_TemplarAssassin_Meld_Debuff) == 0x848, "CDAC_Modifier_TemplarAssassin_Meld_Debuff size");

class CDAC_Modifier_TemplarAssassin_Meld : public CDAC_Modifier {
public:
    float m_flArmorDebuffDuration; // +0x840 "armor_debuff_duration"
    int32_t m_nArmorDebuff; // +0x844 "armor_debuff"
};
static_assert(sizeof(CDAC_Modifier_TemplarAssassin_Meld) == 0x848, "CDAC_Modifier_TemplarAssassin_Meld size");

class CDAC_Modifier_TemplarAssassin_RefractionDamage : public CDAC_Modifier {
public:
    int32_t m_nBonusDamage; // +0x840 "bonus_damage" (0xd2ef0)
};
static_assert(sizeof(CDAC_Modifier_TemplarAssassin_RefractionDamage) == 0x848, "CDAC_Modifier_TemplarAssassin_RefractionDamage size");

class CDAC_Modifier_Slark_EssenceShiftDeBuff : public CDAC_Modifier {
public:
    float m_flStolenAspd; // +0x840 "stolen_aspd"
    int32_t m_nStolenDmg; // +0x844 "stolen_dmg"
};
static_assert(sizeof(CDAC_Modifier_Slark_EssenceShiftDeBuff) == 0x848, "CDAC_Modifier_Slark_EssenceShiftDeBuff size");

class CDAC_Modifier_Slark_EssenceShiftBuff : public CDAC_Modifier {
public:
    float m_flStolenAspd; // +0x840 "stolen_aspd"
    int32_t m_nStolenDmg; // +0x844 "stolen_dmg"
};
static_assert(sizeof(CDAC_Modifier_Slark_EssenceShiftBuff) == 0x848, "CDAC_Modifier_Slark_EssenceShiftBuff size");

class CDAC_Modifier_Slark_EssenceShift : public CDAC_Modifier {
public:
    float m_flStolenAspd; // +0x840 "stolen_aspd"
    int32_t m_nStolenDmg; // +0x844 "stolen_dmg"
};
static_assert(sizeof(CDAC_Modifier_Slark_EssenceShift) == 0x848, "CDAC_Modifier_Slark_EssenceShift size");

class CDAC_Modifier_Slark_Pounce_Disable : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Slark_Pounce_Disable) == 0x840, "CDAC_Modifier_Slark_Pounce_Disable size");

class CDAC_Modifier_IgnoreMaxMS : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_IgnoreMaxMS) == 0x840, "CDAC_Modifier_IgnoreMaxMS size");

class CDAC_Modifier_BlackKingBar_Immune : public CDAC_Modifier {
public:
    int32_t m_nOffensiveAttackDamage; // +0x840 "offensive_attack_damage"
};
static_assert(sizeof(CDAC_Modifier_BlackKingBar_Immune) == 0x848, "CDAC_Modifier_BlackKingBar_Immune size");

class CDAC_Modifier_BigTimeContract : public CDAC_Modifier {
public:
    int32_t m_nDefensiveHealthBonus; // +0x840 "defensive_health_bonus"
    int32_t m_nOffensiveDamage; // +0x844 "offensive_damage"
    int32_t m_nSynergyPriority; // +0x848 "synergy_priority"
    EUnitKeyword m_eAddSynergyOnEquip; // +0x84c "add_synergy_on_equip"
};
static_assert(sizeof(CDAC_Modifier_BigTimeContract) == 0x850, "CDAC_Modifier_BigTimeContract size");

class CDAC_Modifier_BattleFury : public CDAC_Modifier {
public:
    int32_t m_nCleaveDamagePct; // +0x840 "cleave_damage_pct"
    int32_t m_nAttackDamage; // +0x844 "attack_damage"
    int32_t m_nOffensiveAttackDamage; // +0x848 "offensive_attack_damage"
    int32_t m_nDefensiveHealthRegen; // +0x84c "defensive_health_regen"
    int32_t m_nSupportBonusRadius; // +0x850 "support_bonus_radius"
};
static_assert(sizeof(CDAC_Modifier_BattleFury) == 0x858, "CDAC_Modifier_BattleFury size");

class CDAC_Modifier_BasherWeaken : public CDAC_Modifier {
public:
    int32_t m_nDefensiveDamageReduction; // +0x840 "defensive_damage_reduction"
};
static_assert(sizeof(CDAC_Modifier_BasherWeaken) == 0x848, "CDAC_Modifier_BasherWeaken size");

class CDAC_Modifier_Barricade_Buff_Rot1 : public CDAC_Modifier {
public:
    int32_t m_nRange; // +0x840 "range" (0x227540)
    int32_t m_nBlockPct; // +0x844 "block_pct" (0x227540)
};
static_assert(sizeof(CDAC_Modifier_Barricade_Buff_Rot1) == 0x848, "CDAC_Modifier_Barricade_Buff_Rot1 size");

class CDAC_Modifier_Barricade_Aura_Rot1 : public CDAC_Modifier {
public:
    int32_t m_nRange; // +0x840 "range"
    int32_t m_nBlockPct; // +0x844 "block_pct"
};
static_assert(sizeof(CDAC_Modifier_Barricade_Aura_Rot1) == 0x848, "CDAC_Modifier_Barricade_Aura_Rot1 size");

class CDAC_Modifier_Barricade_Buff : public CDAC_Modifier {
public:
    int32_t m_nRange; // +0x840 "range"
    int32_t m_nOffensiveReturn; // +0x844 "offensive_return"
};
static_assert(sizeof(CDAC_Modifier_Barricade_Buff) == 0x848, "CDAC_Modifier_Barricade_Buff size");

class CDAC_Modifier_Barricade_Aura : public CDAC_Modifier {
public:
    int32_t m_nRange; // +0x840 "range"
    int32_t m_nDefensiveHp; // +0x844 "defensive_hp"
    int32_t m_nOffensiveReturn; // +0x848 "offensive_return"
};
static_assert(sizeof(CDAC_Modifier_Barricade_Aura) == 0x850, "CDAC_Modifier_Barricade_Aura size");

class CDAC_Modifier_ArcaneBoots_Armor_Buff : public CDAC_Modifier {
public:
    int32_t m_nDefensiveArmor; // +0x840 "defensive_armor"
};
static_assert(sizeof(CDAC_Modifier_ArcaneBoots_Armor_Buff) == 0x848, "CDAC_Modifier_ArcaneBoots_Armor_Buff size");

class CDAC_Modifier_ArcaneBoots_SpellAmp_Buff : public CDAC_Modifier {
public:
    int32_t m_nOffensiveSpellAmp; // +0x840 "offensive_spell_amp"
};
static_assert(sizeof(CDAC_Modifier_ArcaneBoots_SpellAmp_Buff) == 0x848, "CDAC_Modifier_ArcaneBoots_SpellAmp_Buff size");

class CDAC_Modifier_Aegis_Limbo : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Aegis_Limbo) == 0x840, "CDAC_Modifier_Aegis_Limbo size");

class CDAC_Modifier_EulSlow : public CDAC_Modifier {
public:
    int32_t m_nSupportAspdSlow; // +0x840 "support_aspd_slow"
};
static_assert(sizeof(CDAC_Modifier_EulSlow) == 0x848, "CDAC_Modifier_EulSlow size");

class CDAC_Modifier_Eul : public CDAC_Modifier {
public:
    float m_flEulDuration; // +0x840 "eul_duration"
    int32_t m_nManaPerSecond; // +0x844 "mana_per_second"
    float m_flSupportDuration; // +0x848 "support_duration"
    int32_t m_nOffensiveDamage; // +0x84c "offensive_damage"
    int32_t m_nSupportAspdSlow; // +0x850 "support_aspd_slow"
};
static_assert(sizeof(CDAC_Modifier_Eul) == 0x858, "CDAC_Modifier_Eul size");

class CDAC_Modifier_DragonLance : public CDAC_Modifier {
public:
    int32_t m_nAttackDamage; // +0x840 "attack_damage"
    int32_t m_nAttackRange; // +0x844 "attack_range"
};
static_assert(sizeof(CDAC_Modifier_DragonLance) == 0x848, "CDAC_Modifier_DragonLance size");

class CDAC_Modifier_DivineRapier : public CDAC_Modifier {
public:
    int32_t m_nAttackDamage; // +0x840 "attack_damage"
    int32_t m_nBonusDamage; // +0x844 "bonus_damage"
    float m_flDefensiveUnstoppableDuration; // +0x848 "defensive_unstoppable_duration"
};
static_assert(sizeof(CDAC_Modifier_DivineRapier) == 0x850, "CDAC_Modifier_DivineRapier size");

class CDAC_Modifier_ManaBurnImmune : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_ManaBurnImmune) == 0x840, "CDAC_Modifier_ManaBurnImmune size");

class CDAC_Modifier_DiffusalBlade : public CDAC_Modifier {
public:
    int32_t m_nDamagePerBurn; // +0x840 "damage_per_burn"
    int32_t m_nManaPerHit; // +0x844 "mana_per_hit"
    int32_t m_nOffensiveBonusBurn; // +0x848 "offensive_bonus_burn"
    float m_flDefensiveBurnAmp; // +0x84c "defensive_burn_amp"
};
static_assert(sizeof(CDAC_Modifier_DiffusalBlade) == 0x850, "CDAC_Modifier_DiffusalBlade size");

class CDAC_Modifier_Desolator_Debuff : public CDAC_Modifier {
public:
    int32_t m_nTargetArmor; // +0x840 "target_armor"
};
static_assert(sizeof(CDAC_Modifier_Desolator_Debuff) == 0x848, "CDAC_Modifier_Desolator_Debuff size");

class CDAC_Modifier_Desolator : public CDAC_Modifier {
public:
    int32_t m_nDebuffDuration; // +0x840 "debuff_duration"
    int32_t m_nTargetArmor; // +0x844 "target_armor"
    int32_t m_nOffensiveTargetArmor; // +0x848 "offensive_target_armor"
    int32_t m_nDefensiveArmor; // +0x84c "defensive_armor"
    int32_t m_nSupportArmorPerHit; // +0x850 "support_armor_per_hit"
    int32_t m_nSupportOffensiveArmorPerHit; // +0x854 "support_offensive_armor_per_hit"
};
static_assert(sizeof(CDAC_Modifier_Desolator) == 0x858, "CDAC_Modifier_Desolator size");

class CDAC_Modifier_CraggyCoat : public CDAC_Modifier {
public:
    int32_t m_nBonusArmor; // +0x840 "bonus_armor"
    int32_t m_nAttackSpeed; // +0x844 "attack_speed"
};
static_assert(sizeof(CDAC_Modifier_CraggyCoat) == 0x848, "CDAC_Modifier_CraggyCoat size");

class CDAC_Modifier_Claymore : public CDAC_Modifier {
public:
    int32_t m_nAttackDamage; // +0x840 "attack_damage"
    int32_t m_nOffensiveAttackDamage; // +0x844 "offensive_attack_damage"
    int32_t m_nDefensiveParryPercent; // +0x848 "defensive_parry_percent"
};
static_assert(sizeof(CDAC_Modifier_Claymore) == 0x850, "CDAC_Modifier_Claymore size");

class CDAC_Modifier_DisableMovement : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_DisableMovement) == 0x840, "CDAC_Modifier_DisableMovement size");

class CDAC_Modifier_HypeHarvester : public CDAC_Modifier {
public:
    int32_t m_nHypePerKill; // +0x840 "hype_per_kill"
};
static_assert(sizeof(CDAC_Modifier_HypeHarvester) == 0x848, "CDAC_Modifier_HypeHarvester size");

class CDAC_Modifier_HypeBreaker : public CDAC_Modifier {
public:
    int32_t m_nHypeBurn; // +0x840 "hype_burn"
    bool m_bCanBurnHype; // +0x844 guess: name; refreshed by OnIntervalThink (server.dll:0x2531a0) from FUN_2535f0
};
static_assert(sizeof(CDAC_Modifier_HypeBreaker) == 0x848, "CDAC_Modifier_HypeBreaker size");

class CDAC_Modifier_HealingAura_PFX_Old : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_HealingAura_PFX_Old) == 0x840, "CDAC_Modifier_HealingAura_PFX_Old size");

class CDAC_Modifier_TargetDummy_DisableHealingOld : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_TargetDummy_DisableHealingOld) == 0x840, "CDAC_Modifier_TargetDummy_DisableHealingOld size");

class CDAC_Modifier_TargetDummyTauntOld : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_TargetDummyTauntOld) == 0x840, "CDAC_Modifier_TargetDummyTauntOld size");

class CDAC_Modifier_Barricade_Buff_Old : public CDAC_Modifier {
public:
    int32_t m_nRange; // +0x840 "range" (0x24f870)
};
static_assert(sizeof(CDAC_Modifier_Barricade_Buff_Old) == 0x848, "CDAC_Modifier_Barricade_Buff_Old size");

class CDAC_Modifier_Barricade_Aura_Old : public CDAC_Modifier {
public:
    int32_t m_nRange; // +0x840 "range"
};
static_assert(sizeof(CDAC_Modifier_Barricade_Aura_Old) == 0x848, "CDAC_Modifier_Barricade_Aura_Old size");

class CDAC_Modifier_RaiseZombiesAuraOld : public CDAC_Modifier {
public:
    int32_t m_nRange; // +0x840 "range" (0x24f870)
};
static_assert(sizeof(CDAC_Modifier_RaiseZombiesAuraOld) == 0x848, "CDAC_Modifier_RaiseZombiesAuraOld size");

class CDAC_Modifier_ReplaceSynergy : public CDAC_Modifier {
public:
    int32_t m_nSynergyPriority; // +0x840 "synergy_priority"
    EUnitKeyword m_nKeywordToAdd; // +0x844 "keyword_to_add"
    EUnitKeyword m_nKeywordToRemove; // +0x848 "keyword_to_remove"
};
static_assert(sizeof(CDAC_Modifier_ReplaceSynergy) == 0x850, "CDAC_Modifier_ReplaceSynergy size");

class CDAC_Modifier_SheepStick_DebuffOLD : public CDAC_Modifier {
public:
    int32_t m_nMovespeed; // +0x840 "movespeed" (0xd84b0)
};
static_assert(sizeof(CDAC_Modifier_SheepStick_DebuffOLD) == 0x848, "CDAC_Modifier_SheepStick_DebuffOLD size");

class CDAC_Modifier_SheepstickOLD : public CDAC_Modifier {
public:
    float m_flSheepDuration; // +0x840 "sheep_duration"
    int32_t m_nSheepMovementSpeed; // +0x844 "sheep_movement_speed"
};
static_assert(sizeof(CDAC_Modifier_SheepstickOLD) == 0x848, "CDAC_Modifier_SheepstickOLD size");

class CDAC_Modifier_PipeOLD : public CDAC_Modifier {
public:
    int32_t m_nBonusMagicalResistance; // +0x840 "bonus_magical_resistance" (0x237bc0)
};
static_assert(sizeof(CDAC_Modifier_PipeOLD) == 0x848, "CDAC_Modifier_PipeOLD size");

class CDOTA_Modifier_Item_BloodthornOld : public CDAC_Modifier {
public:
    int32_t m_nBonusDamage; // +0x840 "bonus_damage" (0x233d70)
};
static_assert(sizeof(CDOTA_Modifier_Item_BloodthornOld) == 0x848, "CDOTA_Modifier_Item_BloodthornOld size");

class CDAC_Modifier_CraniumBasherOld : public CDAC_Modifier {
public:
    int32_t m_nBashChance; // +0x840 "bash_chance"
    float m_flBashDuration; // +0x844 "bash_duration"
    int32_t m_nBonusChanceDamage; // +0x848 "bonus_chance_damage"
    int32_t m_nBonusDamage; // +0x84c "bonus_damage"
};
static_assert(sizeof(CDAC_Modifier_CraniumBasherOld) == 0x850, "CDAC_Modifier_CraniumBasherOld size");

class CDAC_Modifier_Vanguard_Old : public CDAC_Modifier {
public:
    int32_t m_nBonusHealth; // +0x840 "bonus_health"
    int32_t m_nBlockDamage; // +0x844 "block_damage"
    int32_t m_nBlockChance; // +0x848 "block_chance"
};
static_assert(sizeof(CDAC_Modifier_Vanguard_Old) == 0x850, "CDAC_Modifier_Vanguard_Old size");

class CDAC_Modifier_Hood_Of_DefianceOld : public CDAC_Modifier {
public:
    int32_t m_nBonusMagicalResistance; // +0x840 "bonus_magical_resistance"
    int32_t m_nHealthRegen; // +0x844 "health_regen"
};
static_assert(sizeof(CDAC_Modifier_Hood_Of_DefianceOld) == 0x848, "CDAC_Modifier_Hood_Of_DefianceOld size");

class CDAC_Modifier_Item_Shivas_Guard_Old_Blast_Debuff : public CDAC_Modifier {
public:
    int32_t m_nBlastMovementSpeed; // +0x840 "blast_movement_speed"
    int32_t m_nBlastAttackSpeed; // +0x844 "blast_attack_speed"
};
static_assert(sizeof(CDAC_Modifier_Item_Shivas_Guard_Old_Blast_Debuff) == 0x848, "CDAC_Modifier_Item_Shivas_Guard_Old_Blast_Debuff size");

class CDAC_Modifier_Shivas_Guard_Old : public CDAC_Modifier {
public:
    int32_t m_nBonusArmor; // +0x840 "bonus_armor" (0x115bf0)
};
static_assert(sizeof(CDAC_Modifier_Shivas_Guard_Old) == 0x848, "CDAC_Modifier_Shivas_Guard_Old size");

class CDAC_Modifier_BlightStone_Debuff : public CDAC_Modifier {
public:
    int32_t m_nTargetArmor; // +0x840 "target_armor"
};
static_assert(sizeof(CDAC_Modifier_BlightStone_Debuff) == 0x848, "CDAC_Modifier_BlightStone_Debuff size");

class CDAC_Modifier_BlightStone : public CDAC_Modifier {
public:
    int32_t m_nDebuffDuration; // +0x840 "debuff_duration"
    int32_t m_nTargetArmor; // +0x844 "target_armor"
};
static_assert(sizeof(CDAC_Modifier_BlightStone) == 0x848, "CDAC_Modifier_BlightStone size");

class CDAC_Modifier_MoonShardOLD : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeed; // +0x840 "attack_speed" (0x249470)
};
static_assert(sizeof(CDAC_Modifier_MoonShardOLD) == 0x848, "CDAC_Modifier_MoonShardOLD size");

class CDAC_Modifier_GlovesOfHasteOld : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeed; // +0x840 "attack_speed"
};
static_assert(sizeof(CDAC_Modifier_GlovesOfHasteOld) == 0x848, "CDAC_Modifier_GlovesOfHasteOld size");

class CDAC_Modifier_ChainMail_Old : public CDAC_Modifier {
public:
    int32_t m_nBonusArmor; // +0x840 "bonus_armor"
};
static_assert(sizeof(CDAC_Modifier_ChainMail_Old) == 0x848, "CDAC_Modifier_ChainMail_Old size");

class CDAC_Modifier_FinalFlashHat_Debuff : public CDAC_Modifier {
public:
    int32_t m_nTargetMagicResistance; // +0x840 "target_magic_resistance"
};
static_assert(sizeof(CDAC_Modifier_FinalFlashHat_Debuff) == 0x848, "CDAC_Modifier_FinalFlashHat_Debuff size");

class CDAC_Modifier_Naga_Skin_Debuff : public CDAC_Modifier {
public:
    int32_t m_nDotDamage; // +0x840 "dot_damage"
};
static_assert(sizeof(CDAC_Modifier_Naga_Skin_Debuff) == 0x848, "CDAC_Modifier_Naga_Skin_Debuff size");

class CDAC_Modifier_Dragons_Hoard : public CDAC_Modifier {
public:
    float m_flDamagePct; // +0x840 "damage_pct" (0x247660)
};
static_assert(sizeof(CDAC_Modifier_Dragons_Hoard) == 0x848, "CDAC_Modifier_Dragons_Hoard size");

class CDAC_Modifier_Goblin_Gold : public CDAC_Modifier {
public:
    int32_t m_nPercentChance; // +0x840 "percent_chance"
    int32_t m_nGold; // +0x844 "gold"
};
static_assert(sizeof(CDAC_Modifier_Goblin_Gold) == 0x848, "CDAC_Modifier_Goblin_Gold size");

class CDAC_Modifier_GoldOnLastHitHat : public CDAC_Modifier {
public:
    int32_t m_nPercentChance; // +0x840 "percent_chance"
    int32_t m_nGold; // +0x844 "gold"
    int32_t m_nTargetHealthPercent; // +0x848 "target_health_percent"
    int32_t m_nTargetCritMultiplier; // +0x84c "target_crit_multiplier"
};
static_assert(sizeof(CDAC_Modifier_GoldOnLastHitHat) == 0x850, "CDAC_Modifier_GoldOnLastHitHat size");

class CDAC_Modifier_Druid_Death_Heal_Over_Time : public CDAC_Modifier {
public:
    int32_t m_nHealTick; // +0x840 "heal_tick"
};
static_assert(sizeof(CDAC_Modifier_Druid_Death_Heal_Over_Time) == 0x848, "CDAC_Modifier_Druid_Death_Heal_Over_Time size");

class CDAC_Modifier_Mech_Explosion : public CDAC_Modifier {
public:
    int32_t m_nRangeInCells; // +0x840 "range_in_cells"
    int32_t m_nDamageHpPct; // +0x844 "damage_hp_pct"
};
static_assert(sizeof(CDAC_Modifier_Mech_Explosion) == 0x848, "CDAC_Modifier_Mech_Explosion size");

class CDAC_Modifier_SummoningStone : public CDAC_Modifier {
public:
    int32_t m_nHealthBonus; // +0x840 "health_bonus"
    int32_t m_nAttackSpeedBonus; // +0x844 "attack_speed_bonus"
};
static_assert(sizeof(CDAC_Modifier_SummoningStone) == 0x848, "CDAC_Modifier_SummoningStone size");

class CDAC_Modifier_TrollASPDBuff : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeedBuff; // +0x840 "attack_speed_buff"
};
static_assert(sizeof(CDAC_Modifier_TrollASPDBuff) == 0x848, "CDAC_Modifier_TrollASPDBuff size");

class CDAC_Modifier_TrollASPDAura : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeedBuff; // +0x840 "attack_speed_buff"
    int32_t m_nRangeInCells; // +0x844 "range_in_cells"
};
static_assert(sizeof(CDAC_Modifier_TrollASPDAura) == 0x848, "CDAC_Modifier_TrollASPDAura size");

class CDAC_Modifier_TrollASPD : public CDAC_Modifier {
public:
    CDAC_Modifier* m_pAuraModifier; // +0x840
};
static_assert(sizeof(CDAC_Modifier_TrollASPD) == 0x848, "CDAC_Modifier_TrollASPD size");

class CDAC_Modifier_BeastBleed_Debuff : public CDAC_Modifier {
public:
    int32_t m_nDotDamage; // +0x840 "dot_damage"
};
static_assert(sizeof(CDAC_Modifier_BeastBleed_Debuff) == 0x848, "CDAC_Modifier_BeastBleed_Debuff size");

class CDAC_Modifier_BeastBleed : public CDAC_Modifier {
public:
    int32_t m_nDotDamage; // +0x840 "dot_damage"
    float m_flDotDuration; // +0x844 "dot_duration"
};
static_assert(sizeof(CDAC_Modifier_BeastBleed) == 0x848, "CDAC_Modifier_BeastBleed size");

class CDAC_Modifier_AssassinsBlind_Debuff : public CDAC_Modifier {
public:
    int32_t m_nBlindChance; // +0x840 "blind_chance"
    int32_t m_nManaGainReduction; // +0x844 "mana_gain_reduction"
};
static_assert(sizeof(CDAC_Modifier_AssassinsBlind_Debuff) == 0x848, "CDAC_Modifier_AssassinsBlind_Debuff size");

class CDAC_Modifier_UndeadsStopHealing : public CDAC_Modifier {
public:
    int32_t m_nHealingPrevented; // +0x840 "healing_prevented" (0x243b80)
};
static_assert(sizeof(CDAC_Modifier_UndeadsStopHealing) == 0x848, "CDAC_Modifier_UndeadsStopHealing size");

class CDAC_Modifier_Humans_DebuffResist : public CDAC_Modifier {
public:
    float m_flDebuffResist; // +0x840 "debuff_resist"
};
static_assert(sizeof(CDAC_Modifier_Humans_DebuffResist) == 0x848, "CDAC_Modifier_Humans_DebuffResist size");

class CDAC_Modifier_Shaman_Hex : public CDAC_Modifier {
public:
    int32_t m_nMovespeed; // +0x840 "movespeed"
    int32_t m_nHops; // +0x844 "hops"
};
static_assert(sizeof(CDAC_Modifier_Shaman_Hex) == 0x848, "CDAC_Modifier_Shaman_Hex size");

class CDAC_Modifier_WarlockLifestealBuff : public CDAC_Modifier {
public:
    float m_flSpellLifesteal; // +0x840 "spell_lifesteal"
};
static_assert(sizeof(CDAC_Modifier_WarlockLifestealBuff) == 0x848, "CDAC_Modifier_WarlockLifestealBuff size");

class CDAC_Modifier_WarlockLifestealAura : public CDAC_Modifier {
public:
    float m_flSpellLifesteal; // +0x840 "spell_lifesteal"
    int32_t m_nRangeInCells; // +0x844 "range_in_cells"
};
static_assert(sizeof(CDAC_Modifier_WarlockLifestealAura) == 0x848, "CDAC_Modifier_WarlockLifestealAura size");

class CDAC_Modifier_WarlockLifesteal : public CDAC_Modifier {
public:
    CDAC_Modifier* m_pLifestealAura; // +0x840
};
static_assert(sizeof(CDAC_Modifier_WarlockLifesteal) == 0x848, "CDAC_Modifier_WarlockLifesteal size");

class CDAC_Modifier_NagaSponge : public CDAC_Modifier {
public:
    int32_t m_nDamageTakenManaGain; // +0x840 "damage_taken_mana_gain"
};
static_assert(sizeof(CDAC_Modifier_NagaSponge) == 0x848, "CDAC_Modifier_NagaSponge size");

class CDAC_Modifier_Skadi_SlowOLD : public CDAC_Modifier {
public:
    int32_t m_nColdMovementSpeed; // +0x840 "cold_movement_speed"
    int32_t m_nColdAttackSpeed; // +0x844 "cold_attack_speed"
};
static_assert(sizeof(CDAC_Modifier_Skadi_SlowOLD) == 0x848, "CDAC_Modifier_Skadi_SlowOLD size");

class CDAC_Modifier_RadianceOld_Debuff : public CDAC_Modifier {
public:
    int32_t m_nAuraDamage; // +0x840 "aura_damage"
};
static_assert(sizeof(CDAC_Modifier_RadianceOld_Debuff) == 0x848, "CDAC_Modifier_RadianceOld_Debuff size");

class CDAC_Modifier_Daedalus : public CDAC_Modifier {
public:
    int32_t m_nAttackDamage; // +0x840 "attack_damage"
    int32_t m_nBonusDamageChance; // +0x844 "bonus_damage_chance"
    int32_t m_nBonusDamageMultiplier; // +0x848 "bonus_damage_multiplier"
};
static_assert(sizeof(CDAC_Modifier_Daedalus) == 0x850, "CDAC_Modifier_Daedalus size");

class CDAC_Modifier_BlackKingBar_ImmuneOLD : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_BlackKingBar_ImmuneOLD) == 0x840, "CDAC_Modifier_BlackKingBar_ImmuneOLD size");

class CDAC_Modifier_AssaultCuirassDebuff : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeedDebuff; // +0x840 "attack_speed_debuff"
    int32_t m_nArmorDebuff; // +0x844 "armor_debuff"
};
static_assert(sizeof(CDAC_Modifier_AssaultCuirassDebuff) == 0x848, "CDAC_Modifier_AssaultCuirassDebuff size");

class CDAC_Modifier_AssaultCuirassDebuffAura : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeedDebuff; // +0x840 "attack_speed_debuff"
    int32_t m_nArmorDebuff; // +0x844 "armor_debuff"
    int32_t m_nRadius; // +0x848 "radius"
};
static_assert(sizeof(CDAC_Modifier_AssaultCuirassDebuffAura) == 0x850, "CDAC_Modifier_AssaultCuirassDebuffAura size");

class CDAC_Modifier_AssaultCuirassBuff : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeedBuff; // +0x840 "attack_speed_buff"
    int32_t m_nArmorBuff; // +0x844 "armor_buff"
};
static_assert(sizeof(CDAC_Modifier_AssaultCuirassBuff) == 0x848, "CDAC_Modifier_AssaultCuirassBuff size");

class CDAC_Modifier_AssaultCuirassBuffAura : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeedBuff; // +0x840 "attack_speed_buff"
    int32_t m_nArmorBuff; // +0x844 "armor_buff"
    int32_t m_nRadius; // +0x848 "radius"
};
static_assert(sizeof(CDAC_Modifier_AssaultCuirassBuffAura) == 0x850, "CDAC_Modifier_AssaultCuirassBuffAura size");

class CDAC_Modifier_AssaultCuirass : public CDAC_Modifier {
public:
    CDAC_Modifier* m_pBuffAura; // +0x840 "modifier_assault_cuirass_buff_aura" (0x23c950, 0x23cd40)
    CDAC_Modifier* m_pDebuffAura; // +0x848 "modifier_assault_cuirass_debuff_aura" (0x23c950, 0x23cd40)
};
static_assert(sizeof(CDAC_Modifier_AssaultCuirass) == 0x850, "CDAC_Modifier_AssaultCuirass size");

class CDAC_Modifier_DivineRapierOld : public CDAC_Modifier {
public:
    int32_t m_nAttackDamage; // +0x840 "attack_damage" (0x236920)
};
static_assert(sizeof(CDAC_Modifier_DivineRapierOld) == 0x848, "CDAC_Modifier_DivineRapierOld size");

class CDAC_Modifier_HeartOfTarrasqueOld : public CDAC_Modifier {
public:
    int32_t m_nHealthBonus; // +0x840 "health_bonus"
    float m_flBonusHpRegen; // +0x844 "bonus_hp_regen"
};
static_assert(sizeof(CDAC_Modifier_HeartOfTarrasqueOld) == 0x848, "CDAC_Modifier_HeartOfTarrasqueOld size");

class CDAC_Modifier_RefresherOrbOLD : public CDAC_Modifier {
public:
    int32_t m_nManaRestored; // +0x840 "mana_restored"
    int32_t m_nRefreshRadius; // +0x844 "refresh_radius"
    int32_t m_nAllyCooldownMultiplier; // +0x848 "ally_cooldown_multiplier"
    int32_t m_nAllyManaRestored; // +0x84c "ally_mana_restored"
};
static_assert(sizeof(CDAC_Modifier_RefresherOrbOLD) == 0x850, "CDAC_Modifier_RefresherOrbOLD size");

class CDAC_Modifier_SacredRelic : public CDAC_Modifier {
public:
    int32_t m_nAttackDamage; // +0x840 "attack_damage" (0x236920)
};
static_assert(sizeof(CDAC_Modifier_SacredRelic) == 0x848, "CDAC_Modifier_SacredRelic size");

class CDAC_Modifier_BattleFuryOLD : public CDAC_Modifier {
public:
    int32_t m_nCleaveDamagePct; // +0x840 "cleave_damage_pct"
    int32_t m_nAttackDamage; // +0x844 "attack_damage"
};
static_assert(sizeof(CDAC_Modifier_BattleFuryOLD) == 0x848, "CDAC_Modifier_BattleFuryOLD size");

class CDAC_Modifier_BladeMailOld : public CDAC_Modifier {
public:
    int32_t m_nDamageTakenReflectPercentage; // +0x840 "damage_taken_reflect_percentage"
};
static_assert(sizeof(CDAC_Modifier_BladeMailOld) == 0x848, "CDAC_Modifier_BladeMailOld size");

class CDAC_Modifier_MaskOfMadnessOld : public CDAC_Modifier {
public:
    int32_t m_nLifestealPercentage; // +0x840 "lifesteal_percentage"
    int32_t m_nAttackSpeed; // +0x844 "attack_speed"
};
static_assert(sizeof(CDAC_Modifier_MaskOfMadnessOld) == 0x848, "CDAC_Modifier_MaskOfMadnessOld size");

class CDAC_Modifier_Cloak : public CDAC_Modifier {
public:
    int32_t m_nBonusMagicalResistance; // +0x840 "bonus_magical_resistance"
};
static_assert(sizeof(CDAC_Modifier_Cloak) == 0x848, "CDAC_Modifier_Cloak size");

class CDAC_Modifier_VitalityBoosterOld : public CDAC_Modifier {
public:
    int32_t m_nHealthBonus; // +0x840 "health_bonus"
};
static_assert(sizeof(CDAC_Modifier_VitalityBoosterOld) == 0x848, "CDAC_Modifier_VitalityBoosterOld size");

class CDAC_Modifier_OctarineFragment : public CDAC_Modifier {
public:
    int32_t m_nCooldownPercentage; // +0x840 "cooldown_percentage"
};
static_assert(sizeof(CDAC_Modifier_OctarineFragment) == 0x848, "CDAC_Modifier_OctarineFragment size");

class CDAC_Modifier_TranquilBoots : public CDAC_Modifier {
public:
    int32_t m_nMovementSpeed; // +0x840 "movement_speed"
    int32_t m_nHealthRegen; // +0x844 "health_regen"
};
static_assert(sizeof(CDAC_Modifier_TranquilBoots) == 0x848, "CDAC_Modifier_TranquilBoots size");

class CDAC_Modifier_ManaSponge : public CDAC_Modifier {
public:
    int32_t m_nDamageTakenManaGain; // +0x840 "damage_taken_mana_gain"
    float m_flDebuffResist; // +0x844 "debuff_resist"
};
static_assert(sizeof(CDAC_Modifier_ManaSponge) == 0x848, "CDAC_Modifier_ManaSponge size");

class CDAC_Modifier_VoidStoneOld : public CDAC_Modifier {
public:
    int32_t m_nManaGain; // +0x840 "mana_gain"
};
static_assert(sizeof(CDAC_Modifier_VoidStoneOld) == 0x848, "CDAC_Modifier_VoidStoneOld size");

class CDAC_Modifier_ClaymoreOld : public CDAC_Modifier {
public:
    int32_t m_nAttackDamage; // +0x840 "attack_damage"
};
static_assert(sizeof(CDAC_Modifier_ClaymoreOld) == 0x848, "CDAC_Modifier_ClaymoreOld size");

class CDAC_Modifier_ChainmailBuff : public CDAC_Modifier {
public:
    int32_t m_nSupportAoeArmor; // +0x840 "support_aoe_armor"
};
static_assert(sizeof(CDAC_Modifier_ChainmailBuff) == 0x848, "CDAC_Modifier_ChainmailBuff size");

class CDAC_Modifier_ChainmailBuffAura : public CDAC_Modifier {
public:
    int32_t m_nSupportAoeArmor; // +0x840 "support_aoe_armor"
    int32_t m_nSupportAoeRadius; // +0x844 "support_aoe_radius"
};
static_assert(sizeof(CDAC_Modifier_ChainmailBuffAura) == 0x848, "CDAC_Modifier_ChainmailBuffAura size");

class CDAC_Modifier_ChainMail : public CDAC_Modifier {
public:
    int32_t m_nBonusArmor; // +0x840 "bonus_armor"
    int32_t m_nDefensiveBonusArmor; // +0x844 "defensive_bonus_armor"
    int32_t m_nOffensiveDamageReturn; // +0x848 "offensive_damage_return"
    int32_t m_nSupportAoeArmor; // +0x84c "support_aoe_armor"
    int32_t m_nSupportAoeRadius; // +0x850 "support_aoe_radius"
    CDAC_Modifier* m_pAuraModifier; // +0x858 guess: name; the modifier OnCreated adds to the parent (0x235c8f)
};
static_assert(sizeof(CDAC_Modifier_ChainMail) == 0x860, "CDAC_Modifier_ChainMail size");

class CDAC_Modifier_Butterfly : public CDAC_Modifier {
public:
    int32_t m_nAttackDamage; // +0x840 "attack_damage"
    int32_t m_nAttackSpeed; // +0x844 "attack_speed"
    int32_t m_nEvasion; // +0x848 "evasion"
    int32_t m_nOffensiveAttackDamage; // +0x84c "offensive_attack_damage"
    int32_t m_nOffensiveAttackSpeed; // +0x850 "offensive_attack_speed"
    int32_t m_nDefensiveEvasion; // +0x854 "defensive_evasion"
    int32_t m_nSupportManaGainOnEvade; // +0x858 "support_mana_gain_on_evade"
};
static_assert(sizeof(CDAC_Modifier_Butterfly) == 0x860, "CDAC_Modifier_Butterfly size");

class CDOTA_Modifier_Bloodthorn : public CDAC_Modifier {
public:
    int32_t m_nBonusDamage; // +0x840 "bonus_damage" (0x233d70)
};
static_assert(sizeof(CDOTA_Modifier_Bloodthorn) == 0x848, "CDOTA_Modifier_Bloodthorn size");

class CDAC_Modifier_BlinkDaggerCrit : public CDAC_Modifier {
public:
    int32_t m_nOffensiveCritDmg; // +0x840 "offensive_crit_dmg"
};
static_assert(sizeof(CDAC_Modifier_BlinkDaggerCrit) == 0x848, "CDAC_Modifier_BlinkDaggerCrit size");

class CDAC_Modifier_BladeMail : public CDAC_Modifier {
public:
    int32_t m_nArmor; // +0x840 "armor"
    int32_t m_nDamageTakenReflectPercentage; // +0x844 "damage_taken_reflect_percentage"
    int32_t m_nOffensiveDamageTakenReflectPercentage; // +0x848 "offensive_damage_taken_reflect_percentage"
    int32_t m_nSupportPercentageReflectedAoe; // +0x84c "support_percentage_reflected_aoe"
};
static_assert(sizeof(CDAC_Modifier_BladeMail) == 0x850, "CDAC_Modifier_BladeMail size");

class CDAC_Modifier_OrbOfVenom_Dot : public CDAC_Modifier {
public:
    int32_t m_nDotDamage; // +0x840 "dot_damage"
    int32_t m_nDefensiveWound; // +0x844 "defensive_wound"
    int32_t m_nDefensiveAspdslow; // +0x848 "defensive_aspdslow"
};
static_assert(sizeof(CDAC_Modifier_OrbOfVenom_Dot) == 0x850, "CDAC_Modifier_OrbOfVenom_Dot size");

class CDAC_Modifier_OrbOfVenom : public CDAC_Modifier {
public:
    int32_t m_nDps; // +0x840 "dps"
    float m_flVenomDuration; // +0x844 "venom_duration"
    float m_flSupportMultiplier; // +0x848 "support_multiplier"
    int32_t m_nDefensiveWound; // +0x84c "defensive_wound"
    int32_t m_nDefensiveAspdslow; // +0x850 "defensive_aspdslow"
    int32_t m_nOffensiveDps; // +0x854 "offensive_dps"
};
static_assert(sizeof(CDAC_Modifier_OrbOfVenom) == 0x858, "CDAC_Modifier_OrbOfVenom size");

class CDAC_Modifier_MonkeyKingBar : public CDAC_Modifier {
public:
    int32_t m_nAttackDamage; // +0x840 "attack_damage" (0x236920)
};
static_assert(sizeof(CDAC_Modifier_MonkeyKingBar) == 0x848, "CDAC_Modifier_MonkeyKingBar size");

class CDAC_Modifier_Mekansm_Aspd_Buff : public CDAC_Modifier {
public:
    int32_t m_nOffensiveAspd; // +0x840 "offensive_aspd"
};
static_assert(sizeof(CDAC_Modifier_Mekansm_Aspd_Buff) == 0x848, "CDAC_Modifier_Mekansm_Aspd_Buff size");

class CDAC_Modifier_MaskOfMadness : public CDAC_Modifier {
public:
    int32_t m_nLifestealPercentage; // +0x840 "lifesteal_percentage"
    int32_t m_nAttackSpeed; // +0x844 "attack_speed"
    int32_t m_nOffensiveAspd; // +0x848 "offensive_aspd"
    int32_t m_nDefensiveLifesteal; // +0x84c "defensive_lifesteal"
};
static_assert(sizeof(CDAC_Modifier_MaskOfMadness) == 0x850, "CDAC_Modifier_MaskOfMadness size");

class CDAC_Modifier_MaskOfDeath : public CDAC_Modifier {
public:
    int32_t m_nLifestealPercentage; // +0x840 "lifesteal_percentage"
    int32_t m_nDefensiveSpellLifestealPercentage; // +0x844 "defensive_spell_lifesteal_percentage"
    int32_t m_nSupportExtraLifestealPerAttack; // +0x848 "support_extra_lifesteal_per_attack"
    float m_flOffensiveAspdPerMissingHealth; // +0x84c "offensive_aspd_per_missing_health"
};
static_assert(sizeof(CDAC_Modifier_MaskOfDeath) == 0x850, "CDAC_Modifier_MaskOfDeath size");

class CDAC_Modifier_MangoTree_DisableHealing : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_MangoTree_DisableHealing) == 0x840, "CDAC_Modifier_MangoTree_DisableHealing size");

class CDAC_Modifier_HuntingHat : public CDAC_Modifier {
public:
    int32_t m_nSynergyPriority; // +0x840 "synergy_priority" (0x2715c0)
    int32_t m_nAddSynergyOnEquip; // +0x844 "add_synergy_on_equip" (0x2715c0)
    int32_t m_nAttackSpeed; // +0x848 "attack_speed" (0x2715c0)
    int32_t m_nGold; // +0x84c "gold" (0x2715c0)
    int32_t m_nPercentGold; // +0x850 "percent_gold" (0x2715c0)
};
static_assert(sizeof(CDAC_Modifier_HuntingHat) == 0x858, "CDAC_Modifier_HuntingHat size");

class CDAC_Modifier_HornOfTheAlpha_Summon : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_HornOfTheAlpha_Summon) == 0x840, "CDAC_Modifier_HornOfTheAlpha_Summon size");

class CDAC_Modifier_Hood_Of_Defiance_Rot1 : public CDAC_Modifier {
public:
    int32_t m_nBonusMagicalResistance; // +0x840 "bonus_magical_resistance"
    int32_t m_nRowRadius; // +0x844 "row_radius"
};
static_assert(sizeof(CDAC_Modifier_Hood_Of_Defiance_Rot1) == 0x848, "CDAC_Modifier_Hood_Of_Defiance_Rot1 size");

class CDAC_Modifier_HoodOfDefianceDebuff : public CDAC_Modifier {
public:
    int32_t m_nOffensiveMagicresDebuff; // +0x840 "offensive_magicres_debuff"
};
static_assert(sizeof(CDAC_Modifier_HoodOfDefianceDebuff) == 0x848, "CDAC_Modifier_HoodOfDefianceDebuff size");

class CDAC_Modifier_HoodOfDefianceDebuffAura : public CDAC_Modifier {
public:
    int32_t m_nOffensiveMagicresDebuff; // +0x840 "offensive_magicres_debuff"
    int32_t m_nOffensiveAuraAoe; // +0x844 "offensive_aura_aoe"
};
static_assert(sizeof(CDAC_Modifier_HoodOfDefianceDebuffAura) == 0x848, "CDAC_Modifier_HoodOfDefianceDebuffAura size");

class CDAC_Modifier_Hood_Of_Defiance : public CDAC_Modifier {
public:
    int32_t m_nBonusMagicalResistance; // +0x840 "bonus_magical_resistance"
    int32_t m_nDefensiveHealthRegen; // +0x844 "defensive_health_regen"
    int32_t m_nHealthRegen; // +0x848 "health_regen"
    int32_t m_nDefensiveBonusMagicalResistance; // +0x84c "defensive_bonus_magical_resistance"
    int32_t m_nOffensiveMagicresDebuff; // +0x850 "offensive_magicres_debuff"
    int32_t m_nOffensiveAuraAoe; // +0x854 "offensive_aura_aoe"
    CDAC_Modifier* m_pAuraModifier; // +0x858 "modifier_hood_of_defiance_debuff_aura"
};
static_assert(sizeof(CDAC_Modifier_Hood_Of_Defiance) == 0x860, "CDAC_Modifier_Hood_Of_Defiance size");

class CDAC_Modifier_HeavensHalberd_Debuff : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_HeavensHalberd_Debuff) == 0x840, "CDAC_Modifier_HeavensHalberd_Debuff size");

class CDAC_Modifier_HeavensHalberd : public CDAC_Modifier {
public:
    int32_t m_nEvasionPct; // +0x840 "evasion_pct"
};
static_assert(sizeof(CDAC_Modifier_HeavensHalberd) == 0x848, "CDAC_Modifier_HeavensHalberd size");

class CDAC_Modifier_HeartOfTarrasque : public CDAC_Modifier {
public:
    int32_t m_nHealthBonus; // +0x840 "health_bonus"
    float m_flBonusHpRegen; // +0x844 "bonus_hp_regen"
    int32_t m_nBonusDamageMultiplier; // +0x848 "bonus_damage_multiplier"
    int32_t m_nBonusDamageDivisor; // +0x84c "bonus_damage_divisor"
    int32_t m_nDeathHealthBonus; // +0x850 "death_health_bonus"
    int32_t m_nDeathHeathAoe; // +0x854 "death_heath_aoe"
    int32_t m_nConst; // +0x858 "const"
};
static_assert(sizeof(CDAC_Modifier_HeartOfTarrasque) == 0x860, "CDAC_Modifier_HeartOfTarrasque size");

class CDAC_Modifier_HealingAura_Buff : public CDAC_Modifier {
public:
    float m_flOffensiveAspd; // +0x840 "offensive_aspd"
};
static_assert(sizeof(CDAC_Modifier_HealingAura_Buff) == 0x848, "CDAC_Modifier_HealingAura_Buff size");

class CDAC_Modifier_HealingAura_PFX : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_HealingAura_PFX) == 0x840, "CDAC_Modifier_HealingAura_PFX size");

class CDAC_Modifier_Headdress_Rot1 : public CDAC_Modifier {
public:
    int32_t m_nHealthRegen; // +0x840 "health_regen"
    int32_t m_nRowRadius; // +0x844 "row_radius"
};
static_assert(sizeof(CDAC_Modifier_Headdress_Rot1) == 0x848, "CDAC_Modifier_Headdress_Rot1 size");

class CDAC_Modifier_HeaddressBuff : public CDAC_Modifier {
public:
    int32_t m_nHealthRegen; // +0x840 "health_regen"
    int32_t m_nDefensiveHealthRegen; // +0x844 "defensive_health_regen"
};
static_assert(sizeof(CDAC_Modifier_HeaddressBuff) == 0x848, "CDAC_Modifier_HeaddressBuff size");

class CDAC_Modifier_HeaddressBuffAura : public CDAC_Modifier {
public:
    int32_t m_nHealthRegen; // +0x840 "health_regen"
    int32_t m_nDefensiveHealthRegen; // +0x844 "defensive_health_regen"
    int32_t m_nSupportAuraAoe; // +0x848 "support_aura_aoe"
};
static_assert(sizeof(CDAC_Modifier_HeaddressBuffAura) == 0x850, "CDAC_Modifier_HeaddressBuffAura size");

class CDAC_Modifier_Hand_Of_Midas : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeed; // +0x840 "attack_speed"
    int32_t m_nGold; // +0x844 "gold"
    int32_t m_nPercentGold; // +0x848 "percent_gold"
    int32_t m_nSupportSummonPercentGold; // +0x84c "support_summon_percent_gold"
    int32_t m_nOffensiveTargetHealthPercent; // +0x850 "offensive_target_health_percent"
    int32_t m_nOffensivePercentCrit; // +0x854 "offensive_percent_crit"
    int32_t m_nDefensiveHealAmount; // +0x858 "defensive_heal_amount"
};
static_assert(sizeof(CDAC_Modifier_Hand_Of_Midas) == 0x860, "CDAC_Modifier_Hand_Of_Midas size");

class CDAC_Modifier_Zombie_Tag : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Zombie_Tag) == 0x840, "CDAC_Modifier_Zombie_Tag size");

class CDAC_Modifier_Tombstone_PFX : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Tombstone_PFX) == 0x840, "CDAC_Modifier_Tombstone_PFX size");

class CDAC_Modifier_RaiseZombiesBuff : public CDAC_Modifier {
public:
    int32_t m_nOffensiveDamage; // +0x840 "offensive_damage"
    int32_t m_nDefensiveHp; // +0x844 "defensive_hp"
};
static_assert(sizeof(CDAC_Modifier_RaiseZombiesBuff) == 0x848, "CDAC_Modifier_RaiseZombiesBuff size");

class CDAC_Modifier_TargetDummyTaunt : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_TargetDummyTaunt) == 0x840, "CDAC_Modifier_TargetDummyTaunt size");

class CDAC_Modifier_TankBuster : public CDAC_Modifier {
public:
    float m_flMaxHealthPercentAsDamage; // +0x840 "max_health_percent_as_damage"
};
static_assert(sizeof(CDAC_Modifier_TankBuster) == 0x848, "CDAC_Modifier_TankBuster size");

class CDAC_Modifier_Talisman_of_Evasion : public CDAC_Modifier {
public:
    int32_t m_nEvasionPct; // +0x840 "evasion_pct"
    int32_t m_nDefensiveEvasionPct; // +0x844 "defensive_evasion_pct"
    int32_t m_nOffensiveChanceToCounter; // +0x848 "offensive_chance_to_counter"
    int32_t m_nSupportBonusMana; // +0x84c "support_bonus_mana"
};
static_assert(sizeof(CDAC_Modifier_Talisman_of_Evasion) == 0x850, "CDAC_Modifier_Talisman_of_Evasion size");

class CDAC_Modifier_StonehallPike : public CDAC_Modifier {
public:
    int32_t m_nDamagePerKill; // +0x840 "damage_per_kill"
    int32_t m_nAttackDamage; // +0x844 "attack_damage"
    int32_t m_nMaxDamage; // +0x848 "max_damage"
    int32_t m_nOffensiveDamagePerKill; // +0x84c "offensive_damage_per_kill"
    int32_t m_nDefensiveHealEachKill; // +0x850 "defensive_heal_each_kill"
    int32_t m_nSupportKillThreshold; // +0x854 "support_kill_threshold"
    int32_t m_nSupportBonusAspd; // +0x858 "support_bonus_aspd"
};
static_assert(sizeof(CDAC_Modifier_StonehallPike) == 0x860, "CDAC_Modifier_StonehallPike size");

class CDAC_Modifier_Skadi_Disarm : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Skadi_Disarm) == 0x840, "CDAC_Modifier_Skadi_Disarm size");

class CDAC_Modifier_Skadi_Slow : public CDAC_Modifier {
public:
    int32_t m_nColdMovementSpeed; // +0x840 "cold_movement_speed"
    int32_t m_nColdAttackSpeed; // +0x844 "cold_attack_speed"
};
static_assert(sizeof(CDAC_Modifier_Skadi_Slow) == 0x848, "CDAC_Modifier_Skadi_Slow size");

class CDOTA_Modifier_CantTargetCaster : public CDAC_Modifier {};
static_assert(sizeof(CDOTA_Modifier_CantTargetCaster) == 0x840, "CDOTA_Modifier_CantTargetCaster size");

class CDAC_Modifier_SilverEdge : public CDAC_Modifier {
public:
    float m_flBreakDuration; // +0x840 "break_duration"
    int32_t m_nOffensiveDamage; // +0x844 "offensive_damage"
    int32_t m_nAttackSpeed; // +0x848 "attack_speed"
    int32_t m_nBonusHealth; // +0x84c "bonus_health"
};
static_assert(sizeof(CDAC_Modifier_SilverEdge) == 0x850, "CDAC_Modifier_SilverEdge size");

class CDAC_Modifier_Item_ShivasGuard_Armor_Buff : public CDAC_Modifier {
public:
    int32_t m_nBonusArmor; // +0x840 "bonus_armor" (0x115bf0)
};
static_assert(sizeof(CDAC_Modifier_Item_ShivasGuard_Armor_Buff) == 0x848, "CDAC_Modifier_Item_ShivasGuard_Armor_Buff size");

class CDAC_Modifier_Item_ShivasGuard_Blast_Debuff : public CDAC_Modifier {
public:
    int32_t m_nBlastMovementSpeed; // +0x840 "blast_movement_speed"
    int32_t m_nBlastAttackSpeed; // +0x844 "blast_attack_speed"
};
static_assert(sizeof(CDAC_Modifier_Item_ShivasGuard_Blast_Debuff) == 0x848, "CDAC_Modifier_Item_ShivasGuard_Blast_Debuff size");

class CDAC_Modifier_ShivasGuard : public CDAC_Modifier {
public:
    int32_t m_nBonusArmor; // +0x840 "bonus_armor" (0x115bf0)
};
static_assert(sizeof(CDAC_Modifier_ShivasGuard) == 0x848, "CDAC_Modifier_ShivasGuard size");

class CDAC_Modifier_SheepStick_Taunt : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_SheepStick_Taunt) == 0x840, "CDAC_Modifier_SheepStick_Taunt size");

class CDAC_Modifier_SheepStick_Debuff : public CDAC_Modifier {
public:
    int32_t m_nMovespeed; // +0x840 "movespeed"
    int32_t m_nOffensiveBonusDamage; // +0x844 "offensive_bonus_damage"
};
static_assert(sizeof(CDAC_Modifier_SheepStick_Debuff) == 0x848, "CDAC_Modifier_SheepStick_Debuff size");

class CDAC_Modifier_Sheepstick : public CDAC_Modifier {
public:
    float m_flSheepDuration; // +0x840 "sheep_duration"
    int32_t m_nSheepMovementSpeed; // +0x844 "sheep_movement_speed"
    int32_t m_nManaPerSecond; // +0x848 "mana_per_second"
    int32_t m_nOffensiveBonusDamage; // +0x84c "offensive_bonus_damage"
    float m_flDefensiveSheepDuration; // +0x850 "defensive_sheep_duration"
};
static_assert(sizeof(CDAC_Modifier_Sheepstick) == 0x858, "CDAC_Modifier_Sheepstick size");

class CDAC_Modifier_Satanic_LifeSteal : public CDAC_Modifier {
public:
    int32_t m_nLifeStealPercent; // +0x840 "life_steal_percent"
    int32_t m_nAttackDamage; // +0x844 "attack_damage"
};
static_assert(sizeof(CDAC_Modifier_Satanic_LifeSteal) == 0x848, "CDAC_Modifier_Satanic_LifeSteal size");

class CDAC_Modifier_Radiance_Debuff : public CDAC_Modifier {
public:
    int32_t m_nAuraRadius; // +0x840 "aura_radius"
    int32_t m_nAuraHealing; // +0x844 "aura_healing"
    int32_t m_nAuraDamage; // +0x848 "aura_damage"
    int32_t m_nMissPercent; // +0x84c "miss_percent"
};
static_assert(sizeof(CDAC_Modifier_Radiance_Debuff) == 0x850, "CDAC_Modifier_Radiance_Debuff size");

class CDAC_Modifier_Radiance : public CDAC_Modifier {
public:
    int32_t m_nAttackDamageOverTime; // +0x840 "attack_damage_over_time"
    int32_t m_nAttackDamageAoe; // +0x844 "attack_damage_aoe"
    int32_t m_nOffensiveBonusDamage; // +0x848 "offensive_bonus_damage"
    int32_t m_nDefensiveMissPercent; // +0x84c "defensive_miss_percent"
    int32_t m_nSupportHealOverTime; // +0x850 "support_heal_over_time"
    int32_t m_nMissPercent; // +0x854 "miss_percent"
};
static_assert(sizeof(CDAC_Modifier_Radiance) == 0x858, "CDAC_Modifier_Radiance size");

class CDAC_Modifier_PoisonerHat : public CDAC_Modifier {
public:
    int32_t m_nSynergyPriority; // +0x840 "synergy_priority" (0x283650)
    int32_t m_nAddSynergyOnEquip; // +0x844 "add_synergy_on_equip" (0x283650)
};
static_assert(sizeof(CDAC_Modifier_PoisonerHat) == 0x848, "CDAC_Modifier_PoisonerHat size");

class CDAC_Modifier_Pipe : public CDAC_Modifier {
public:
    int32_t m_nBonusMagicalResistance; // +0x840 "bonus_magical_resistance" (0x237bc0)
};
static_assert(sizeof(CDAC_Modifier_Pipe) == 0x848, "CDAC_Modifier_Pipe size");

class CDAC_Modifier_PaladinSword_HealingAmp : public CDAC_Modifier {
public:
    int32_t m_nHealingAmplifyPct; // +0x840 "healing_amplify_pct"
};
static_assert(sizeof(CDAC_Modifier_PaladinSword_HealingAmp) == 0x848, "CDAC_Modifier_PaladinSword_HealingAmp size");

class CDAC_Modifier_PaladinSword : public CDAC_Modifier {
public:
    int32_t m_nAttackDamage; // +0x840 "attack_damage"
    int32_t m_nHealingAmplifyPct; // +0x844 "healing_amplify_pct"
};
static_assert(sizeof(CDAC_Modifier_PaladinSword) == 0x848, "CDAC_Modifier_PaladinSword size");

class CDAC_Modifier_SpiderlingDeath : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_SpiderlingDeath) == 0x840, "CDAC_Modifier_SpiderlingDeath size");

class CDAC_Modifier_WispDeath : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_WispDeath) == 0x840, "CDAC_Modifier_WispDeath size");

class CDAC_Modifier_MangoTreeDeath : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_MangoTreeDeath) == 0x840, "CDAC_Modifier_MangoTreeDeath size");

class CDAC_Modifier_SerpentWardDeath : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_SerpentWardDeath) == 0x840, "CDAC_Modifier_SerpentWardDeath size");

class CDAC_Modifier_LinaDeath : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_LinaDeath) == 0x840, "CDAC_Modifier_LinaDeath size");

class CDAC_Modifier_CrystalMaidenDeath : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_CrystalMaidenDeath) == 0x840, "CDAC_Modifier_CrystalMaidenDeath size");

class CDAC_Modifier_GenericInvisibility : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_GenericInvisibility) == 0x840, "CDAC_Modifier_GenericInvisibility size");

class CDAC_Modifier_Phased_Movement : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Phased_Movement) == 0x840, "CDAC_Modifier_Phased_Movement size");

class CDAC_Modifier_UnderlordExtraHype : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_UnderlordExtraHype) == 0x840, "CDAC_Modifier_UnderlordExtraHype size");

class CDAC_Modifier_UnderlordEmpowerAnimation : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_UnderlordEmpowerAnimation) == 0x840, "CDAC_Modifier_UnderlordEmpowerAnimation size");

class CDAC_Modifier_UnderlordPassive : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_UnderlordPassive) == 0x840, "CDAC_Modifier_UnderlordPassive size");

class CDAC_Modifier_WillBeMotionControlled : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_WillBeMotionControlled) == 0x840, "CDAC_Modifier_WillBeMotionControlled size");

class CDAC_Modifier_BonusHP : public CDAC_Modifier {
public:
    int32_t m_nBonusHp; // +0x840 "bonus_hp"
};
static_assert(sizeof(CDAC_Modifier_BonusHP) == 0x848, "CDAC_Modifier_BonusHP size");

class CDAC_Modifier_Weaken : public CDAC_Modifier {
public:
    int32_t m_nDamageReduction; // +0x840 "damage_reduction" (0x1790f0)
};
static_assert(sizeof(CDAC_Modifier_Weaken) == 0x848, "CDAC_Modifier_Weaken size");

class CDAC_Modifier_Break : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Break) == 0x840, "CDAC_Modifier_Break size");

class CDAC_Modifier_Root : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Root) == 0x840, "CDAC_Modifier_Root size");

class CDAC_Modifier_NeutralBuff : public CDAC_Modifier {
public:
    float m_flBuffPercentage; // +0x840 "buff_percentage"
};
static_assert(sizeof(CDAC_Modifier_NeutralBuff) == 0x848, "CDAC_Modifier_NeutralBuff size");

class CDAC_Modifier_Untargettable : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Untargettable) == 0x840, "CDAC_Modifier_Untargettable size");

class CDAC_Modifier__BonusManaPerHit : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier__BonusManaPerHit) == 0x840, "CDAC_Modifier__BonusManaPerHit size");

class CDAC_Modifier_UpgradedRank : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_UpgradedRank) == 0x840, "CDAC_Modifier_UpgradedRank size");

class CDAC_Modifier_VigilantTarget : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_VigilantTarget) == 0x840, "CDAC_Modifier_VigilantTarget size");

class CDAC_Modifier_DwarfTarget : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_DwarfTarget) == 0x840, "CDAC_Modifier_DwarfTarget size");

class CDAC_Modifier_Tutorial_Buff : public CDAC_Modifier {
public:
    int32_t m_nIncomingDamagePercentage; // +0x840
};
static_assert(sizeof(CDAC_Modifier_Tutorial_Buff) == 0x848, "CDAC_Modifier_Tutorial_Buff size");

class CDAC_Modifier_Add_ManaPerDamage : public CDAC_Modifier {
public:
    float m_flManaPct; // +0x840 "mana_pct"
};
static_assert(sizeof(CDAC_Modifier_Add_ManaPerDamage) == 0x848, "CDAC_Modifier_Add_ManaPerDamage size");

class CDAC_Modifier_Add_AttackDamage : public CDAC_Modifier {
public:
    float m_flDamagePct; // +0x840 "damage_pct"
};
static_assert(sizeof(CDAC_Modifier_Add_AttackDamage) == 0x848, "CDAC_Modifier_Add_AttackDamage size");

class CDAC_Modifier_Disarmed : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Disarmed) == 0x840, "CDAC_Modifier_Disarmed size");

class CDAC_Modifier_WitlessShako : public CDAC_Modifier {
public:
    int32_t m_nHealthBonus; // +0x840 "health_bonus"
    int32_t m_nManaGainPctDecrease; // +0x844 "mana_gain_pct_decrease"
};
static_assert(sizeof(CDAC_Modifier_WitlessShako) == 0x848, "CDAC_Modifier_WitlessShako size");

class CDAC_Modifier_VoidStone : public CDAC_Modifier {
public:
    int32_t m_nManaPerSecond; // +0x840 "mana_per_second"
    int32_t m_nOffensiveBonusDamageFullMana; // +0x844 "offensive_bonus_damage_full_mana"
    int32_t m_nDefensiveBonusMresFullMana; // +0x848 "defensive_bonus_mres_full_mana"
    int32_t m_nSupportHpRegenFullMana; // +0x84c "support_hp_regen_full_mana"
};
static_assert(sizeof(CDAC_Modifier_VoidStone) == 0x850, "CDAC_Modifier_VoidStone size");

class CDAC_Modifier_VladmirsOffering_Buff : public CDAC_Modifier {
public:
    int32_t m_nDefensiveArmor; // +0x840 "defensive_armor"
    int32_t m_nOffensiveDamage; // +0x844 "offensive_damage"
    int32_t m_nSupportLifesteal; // +0x848 "support_lifesteal"
    int32_t m_nDamage; // +0x84c "damage"
    int32_t m_nArmor; // +0x850 "armor"
};
static_assert(sizeof(CDAC_Modifier_VladmirsOffering_Buff) == 0x858, "CDAC_Modifier_VladmirsOffering_Buff size");

class CDAC_Modifier_VladmirsOffering : public CDAC_Modifier {
public:
    int32_t m_nDefensiveArmor; // +0x840
    int32_t m_nOffensiveDamage; // +0x844
    int32_t m_nSupportLifesteal; // +0x848
    int32_t m_nDamage; // +0x84c
    int32_t m_nArmor; // +0x850
    int32_t m_nLifesteal; // +0x854
};
static_assert(sizeof(CDAC_Modifier_VladmirsOffering) == 0x858, "CDAC_Modifier_VladmirsOffering size");

class CDAC_Modifier_VitalityBooster_Rot1 : public CDAC_Modifier {
public:
    int32_t m_nHealthBonus; // +0x840 "health_bonus"
    int32_t m_nRowRadius; // +0x844 "row_radius"
};
static_assert(sizeof(CDAC_Modifier_VitalityBooster_Rot1) == 0x848, "CDAC_Modifier_VitalityBooster_Rot1 size");

class CDAC_Modifier_VestureZombieNeverDie : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_VestureZombieNeverDie) == 0x840, "CDAC_Modifier_VestureZombieNeverDie size");

class CDAC_Modifier_VestureOfTheTyrant_Ally : public CDAC_Modifier {
public:
    int32_t m_nAllyZombieRange; // +0x840 "ally_zombie_range"
    float m_flAllyZombieDuration; // +0x844 "ally_zombie_duration"
};
static_assert(sizeof(CDAC_Modifier_VestureOfTheTyrant_Ally) == 0x848, "CDAC_Modifier_VestureOfTheTyrant_Ally size");

class CDAC_Modifier_VestureOfTheTyrant : public CDAC_Modifier {
public:
    int32_t m_nAllyZombieRange; // +0x840 "ally_zombie_range"
    float m_flAllyZombieDuration; // +0x844 "ally_zombie_duration"
};
static_assert(sizeof(CDAC_Modifier_VestureOfTheTyrant) == 0x848, "CDAC_Modifier_VestureOfTheTyrant size");

class CDAC_Modifier_Anessix_AbsoluteUnit : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Anessix_AbsoluteUnit) == 0x840, "CDAC_Modifier_Anessix_AbsoluteUnit size");

class CDAC_Modifier_Anessix_HellInACell : public CDAC_Modifier {
public:
    float m_flStunDuration; // +0x840 "stun_duration"
    int32_t m_nRange; // +0x844 "range"
};
static_assert(sizeof(CDAC_Modifier_Anessix_HellInACell) == 0x848, "CDAC_Modifier_Anessix_HellInACell size");

class CDAC_Modifier_Anessix_EnthrallSpawn : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Anessix_EnthrallSpawn) == 0x840, "CDAC_Modifier_Anessix_EnthrallSpawn size");

class CDAC_Modifier_Anessix_DemonicRage : public CDAC_Modifier {
public:
    int32_t m_nEnrageBonusPct; // +0x840 "enrage_bonus_pct"
};
static_assert(sizeof(CDAC_Modifier_Anessix_DemonicRage) == 0x848, "CDAC_Modifier_Anessix_DemonicRage size");

class CDAC_Modifier_Anessix_DemonicBreakAttack : public CDAC_Modifier {
public:
    float m_flBreakDuration; // +0x840 "break_duration"
    int32_t m_nChance; // +0x844 "chance"
};
static_assert(sizeof(CDAC_Modifier_Anessix_DemonicBreakAttack) == 0x848, "CDAC_Modifier_Anessix_DemonicBreakAttack size");

class CDAC_Modifier_Anessix_Revenge : public CDAC_Modifier {
public:
    int32_t m_nDamage; // +0x840 "damage"
    float m_flBreakDuration; // +0x844 "break_duration"
};
static_assert(sizeof(CDAC_Modifier_Anessix_Revenge) == 0x848, "CDAC_Modifier_Anessix_Revenge size");

class CDAC_Modifier_Anessix_DemonicBoost : public CDAC_Modifier {
public:
    int32_t m_nChance; // +0x840 "chance"
    int32_t m_nNumAttacks; // +0x844 "num_attacks"
    int32_t m_nBonusAttackSpeed; // +0x848 "bonus_attack_speed"
    int32_t m_nConst; // +0x84c "const"
};
static_assert(sizeof(CDAC_Modifier_Anessix_DemonicBoost) == 0x850, "CDAC_Modifier_Anessix_DemonicBoost size");

class CDAC_Modifier_Anessix_ArcherPassive : public CDAC_Modifier {
public:
    int32_t m_nBonus; // +0x840 "bonus" (0x358a30)
    int32_t m_nChance; // +0x844 "chance" (0x358a30)
    bool m_bProc; // +0x848 guess: name; cleared by 0x358a30
};
static_assert(sizeof(CDAC_Modifier_Anessix_ArcherPassive) == 0x850, "CDAC_Modifier_Anessix_ArcherPassive size");

class CDAC_Modifier_DemonWarriorBash : public CDAC_Modifier {
public:
    int32_t m_nBashChance; // +0x840 "bash_chance"
    float m_flBashDuration; // +0x844 "bash_duration"
    int32_t m_nBonusChanceDamage; // +0x848 "bonus_chance_damage"
};
static_assert(sizeof(CDAC_Modifier_DemonWarriorBash) == 0x850, "CDAC_Modifier_DemonWarriorBash size");

class CDAC_Modifier_DemonWarriorProtect_Buff : public CDAC_Modifier {
public:
    int32_t m_nRange; // +0x840 "range" (0x24f870)
};
static_assert(sizeof(CDAC_Modifier_DemonWarriorProtect_Buff) == 0x848, "CDAC_Modifier_DemonWarriorProtect_Buff size");

class CDAC_Modifier_DemonWarriorProtect_Aura : public CDAC_Modifier {
public:
    int32_t m_nRange; // +0x840
};
static_assert(sizeof(CDAC_Modifier_DemonWarriorProtect_Aura) == 0x848, "CDAC_Modifier_DemonWarriorProtect_Aura size");

class CDAC_Modifier_Anessix_CompanionPassive : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Anessix_CompanionPassive) == 0x840, "CDAC_Modifier_Anessix_CompanionPassive size");

class CDAC_Modifier_TeamHealsFromEnemyBurn : public CDAC_Modifier_Talent {};
static_assert(sizeof(CDAC_Modifier_TeamHealsFromEnemyBurn) == 0x840, "CDAC_Modifier_TeamHealsFromEnemyBurn size");

class CDAC_Modifier_Cinderwall_Aura : public CDAC_Modifier_Talent {
public:
    int32_t m_nRange; // +0x840 "range"
    float m_flFireDuration; // +0x844 "fire_duration"
};
static_assert(sizeof(CDAC_Modifier_Cinderwall_Aura) == 0x848, "CDAC_Modifier_Cinderwall_Aura size");

class CDAC_Modifier_EnemyOnFireMySide : public CDAC_Modifier_Talent {
public:
    float m_flFireDuration; // +0x840 "fire_duration"
};
static_assert(sizeof(CDAC_Modifier_EnemyOnFireMySide) == 0x848, "CDAC_Modifier_EnemyOnFireMySide size");

class CDAC_Modifier_FastCastTime : public CDAC_Modifier_Talent {
public:
    int32_t m_nBonus; // +0x840 "bonus" (0xf92e0)
};
static_assert(sizeof(CDAC_Modifier_FastCastTime) == 0x848, "CDAC_Modifier_FastCastTime size");

class CDAC_Modifier_RapidFire : public CDAC_Modifier_Talent {
public:
    int32_t m_nAbilityMpGain; // +0x840 "ability_mp_gain"
    int32_t m_nBonusMaxMpFromAttack; // +0x844 "bonus_max_mp_from_attack"
};
static_assert(sizeof(CDAC_Modifier_RapidFire) == 0x848, "CDAC_Modifier_RapidFire size");

class CDAC_Modifier_AwayTeam : public CDAC_Modifier_Talent {
public:
    int32_t m_nCooldownRateMultiplier; // +0x840 "cooldown_rate_multiplier"
};
static_assert(sizeof(CDAC_Modifier_AwayTeam) == 0x848, "CDAC_Modifier_AwayTeam size");

class CDAC_Modifier_OnFireSilencedTalent : public CDAC_Modifier_Talent {};
static_assert(sizeof(CDAC_Modifier_OnFireSilencedTalent) == 0x840, "CDAC_Modifier_OnFireSilencedTalent size");

class CDAC_Modifier_SuperChargedTalent : public CDAC_Modifier_Talent {
public:
    int32_t m_nAttackspeed; // +0x840 "attackspeed"
    int32_t m_nRange; // +0x844 "range"
    float m_flDmgPct; // +0x848 "dmg_pct"
    float m_flFireDuration; // +0x84c "fire_duration"
};
static_assert(sizeof(CDAC_Modifier_SuperChargedTalent) == 0x850, "CDAC_Modifier_SuperChargedTalent size");

class CDAC_Modifier_CriticalResponse_Buff : public CDAC_Modifier_Talent {
public:
    int32_t m_nCritChance; // +0x840 "crit_chance"
    int32_t m_nCritAmount; // +0x844 "crit_amount"
};
static_assert(sizeof(CDAC_Modifier_CriticalResponse_Buff) == 0x848, "CDAC_Modifier_CriticalResponse_Buff size");

class CDAC_Modifier_CriticalResponse : public CDAC_Modifier_Talent {
public:
    int32_t m_nCritChance; // +0x840 "crit_chance"
    int32_t m_nCritAmount; // +0x844 "crit_amount"
    float m_flCritModifierDuration; // +0x848 "crit_modifier_duration"
};
static_assert(sizeof(CDAC_Modifier_CriticalResponse) == 0x850, "CDAC_Modifier_CriticalResponse size");

class CDAC_Modifier_LightningRound : public CDAC_Modifier_Talent {
public:
    int32_t m_nBonusMagicResist; // +0x840 "bonus_magic_resist" (0x351ca0)
    int32_t m_nBonusArmor; // +0x844 "bonus_armor" (0x351ca0)
    int32_t m_nBonusAspd; // +0x848 "bonus_aspd" (0x351ca0)
    int32_t m_nBonusMana; // +0x84c "bonus_mana" (0x351ca0)
    int32_t m_nLostHealthPct; // +0x850 "lost_health_pct" (0x351ca0)
};
static_assert(sizeof(CDAC_Modifier_LightningRound) == 0x858, "CDAC_Modifier_LightningRound size");

class CDAC_Modifier_IgniteOnCrit : public CDAC_Modifier_Talent {
public:
    float m_flFireDuration; // +0x840 "fire_duration" (0x351800)
};
static_assert(sizeof(CDAC_Modifier_IgniteOnCrit) == 0x848, "CDAC_Modifier_IgniteOnCrit size");

class CDAC_Modifier_AttackSpeedSilenceBonus : public CDAC_Modifier_Talent {
public:
    int32_t m_nAttackspeed; // +0x840 "attackspeed"
};
static_assert(sizeof(CDAC_Modifier_AttackSpeedSilenceBonus) == 0x848, "CDAC_Modifier_AttackSpeedSilenceBonus size");

class CDAC_Modifier_CorrosiveRain : public CDAC_Modifier_Talent {
public:
    float m_flTickRate; // +0x840 "tick_rate"
    float m_flArmorLoss; // +0x844 "armor_loss"
    int32_t m_nConst; // +0x848 "const"
};
static_assert(sizeof(CDAC_Modifier_CorrosiveRain) == 0x850, "CDAC_Modifier_CorrosiveRain size");

class CDAC_Modifier_InfernalImmunity : public CDAC_Modifier_Talent {};
static_assert(sizeof(CDAC_Modifier_InfernalImmunity) == 0x840, "CDAC_Modifier_InfernalImmunity size");

class CDAC_Modifier_SpookyScary_Break : public CDAC_Modifier_Talent {};
static_assert(sizeof(CDAC_Modifier_SpookyScary_Break) == 0x840, "CDAC_Modifier_SpookyScary_Break size");

class CDAC_Modifier_SpookyScary : public CDAC_Modifier_Talent {};
static_assert(sizeof(CDAC_Modifier_SpookyScary) == 0x840, "CDAC_Modifier_SpookyScary size");

class CDAC_Modifier_Talent_BegBorrowHeal : public CDAC_Modifier_Talent {};
static_assert(sizeof(CDAC_Modifier_Talent_BegBorrowHeal) == 0x840, "CDAC_Modifier_Talent_BegBorrowHeal size");

class CDAC_Modifier_EnthrallTrigger : public CDAC_Modifier_Talent_Anessix {
public:
    int32_t m_nBonusPureDamagePct; // +0x840 "bonus_pure_damage_pct"
};
static_assert(sizeof(CDAC_Modifier_EnthrallTrigger) == 0x848, "CDAC_Modifier_EnthrallTrigger size");

class CDAC_Modifier_AsAboveSoBelow : public CDAC_Modifier_Talent {
public:
    int32_t m_nDamageAmount; // +0x840 "damage_amount"
};
static_assert(sizeof(CDAC_Modifier_AsAboveSoBelow) == 0x848, "CDAC_Modifier_AsAboveSoBelow size");

class CDAC_Modifier_MartyrsBoon : public CDAC_Modifier_Talent_Anessix {
public:
    int32_t m_nHpRegen; // +0x840 "hpRegen"
    int32_t m_nAttackDamage; // +0x844 "attackDamage"
};
static_assert(sizeof(CDAC_Modifier_MartyrsBoon) == 0x848, "CDAC_Modifier_MartyrsBoon size");

class CDAC_Modifier_AnessixsGift : public CDAC_Modifier_Talent {
public:
    int32_t m_nKeywordToAdd; // +0x840 "keyword_to_add"
};
static_assert(sizeof(CDAC_Modifier_AnessixsGift) == 0x848, "CDAC_Modifier_AnessixsGift size");

class CDAC_Modifier_TalentDawningRistul : public CDAC_Modifier_Talent {
public:
    int32_t m_nHealingPrevented; // +0x840 "healing_prevented"
};
static_assert(sizeof(CDAC_Modifier_TalentDawningRistul) == 0x848, "CDAC_Modifier_TalentDawningRistul size");

class CDAC_Modifier_TalentSpeedyBlueBar : public CDAC_Modifier_Talent {
public:
    int32_t m_nManaRegen; // +0x840
};
static_assert(sizeof(CDAC_Modifier_TalentSpeedyBlueBar) == 0x848, "CDAC_Modifier_TalentSpeedyBlueBar size");

class CDAC_Modifier_TalentFrontlineArmor : public CDAC_Modifier_Talent {
public:
    int32_t m_nArmorBonus; // +0x840 "armor_bonus"
};
static_assert(sizeof(CDAC_Modifier_TalentFrontlineArmor) == 0x848, "CDAC_Modifier_TalentFrontlineArmor size");

class CDAC_Modifier_Synergy_Poisoner : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_Poisoner) == 0x868, "CDAC_Modifier_Synergy_Poisoner size");

class CDAC_Modifier_Synergy_Summoner_Buff : public CDAC_Modifier {
public:
    int32_t m_nDamagePercent; // +0x840 "damage_percent"
};
static_assert(sizeof(CDAC_Modifier_Synergy_Summoner_Buff) == 0x848, "CDAC_Modifier_Synergy_Summoner_Buff size");

class CDAC_Modifier_Synergy_Summoner : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_Summoner) == 0x868, "CDAC_Modifier_Synergy_Summoner size");

class CDAC_Modifier_Synergy_Healer : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_Healer) == 0x868, "CDAC_Modifier_Synergy_Healer size");

class CDAC_Modifier_Synergy_Dwarf : public CDAC_Modifier_Synergy {};
static_assert(sizeof(CDAC_Modifier_Synergy_Dwarf) == 0x850, "CDAC_Modifier_Synergy_Dwarf size");

class CDAC_Modifier_Synergy_Warrior : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_Warrior) == 0x868, "CDAC_Modifier_Synergy_Warrior size");

class CDAC_Modifier_Synergy_Shaman_Old : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_Shaman_Old) == 0x868, "CDAC_Modifier_Synergy_Shaman_Old size");

class CDAC_Modifier_Synergy_Shaman_Voodoo : public CDAC_Modifier {
public:
    int32_t m_nMovespeed; // +0x840 "movespeed" (0xd84b0)
};
static_assert(sizeof(CDAC_Modifier_Synergy_Shaman_Voodoo) == 0x848, "CDAC_Modifier_Synergy_Shaman_Voodoo size");

class CDAC_Modifier_Synergy_Mech : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_Mech) == 0x868, "CDAC_Modifier_Synergy_Mech size");

class CDAC_Modifier_Synergy_Mage_Debuff : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_Mage_Debuff) == 0x868, "CDAC_Modifier_Synergy_Mage_Debuff size");

class CDAC_Modifier_Synergy_Knight_Buff : public CDAC_Modifier_Synergy {
public:
    int32_t m_nPhysicalReduction; // +0x850 "physical_reduction" (0x2f3ee0)
    int32_t m_nMagicalReduction; // +0x854 "magical_reduction" (0x2f3ee0)
};
static_assert(sizeof(CDAC_Modifier_Synergy_Knight_Buff) == 0x858, "CDAC_Modifier_Synergy_Knight_Buff size");

class CDAC_Modifier_Synergy_Druid : public CDAC_Modifier_Synergy {};
static_assert(sizeof(CDAC_Modifier_Synergy_Druid) == 0x850, "CDAC_Modifier_Synergy_Druid size");

class CDAC_Modifier_Demon_Hunter_Demon_Self_Buff : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Demon_Hunter_Demon_Self_Buff) == 0x868, "CDAC_Modifier_Demon_Hunter_Demon_Self_Buff size");

class CDAC_Modifier_Synergy_DemonHunter_DisableDemons : public CDAC_Modifier_Synergy {};
static_assert(sizeof(CDAC_Modifier_Synergy_DemonHunter_DisableDemons) == 0x850, "CDAC_Modifier_Synergy_DemonHunter_DisableDemons size");

class CDAC_Modifier_Synergy_DemonHunter_DemonBuff : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_DemonHunter_DemonBuff) == 0x868, "CDAC_Modifier_Synergy_DemonHunter_DemonBuff size");

class CDAC_Modifier_Synergy_Satyr : public CDAC_Modifier_Synergy {};
static_assert(sizeof(CDAC_Modifier_Synergy_Satyr) == 0x850, "CDAC_Modifier_Synergy_Satyr size");

class CDAC_Modifier_Synergy_Undead_Debuff : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_Undead_Debuff) == 0x868, "CDAC_Modifier_Synergy_Undead_Debuff size");

class CDAC_Modifier_Synergy_Orc : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_Orc) == 0x868, "CDAC_Modifier_Synergy_Orc size");

class CDAC_Modifier_Synergy_Ogre : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_Ogre) == 0x868, "CDAC_Modifier_Synergy_Ogre size");

class CDAC_Modifier_Synergy_Naga : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_Naga) == 0x868, "CDAC_Modifier_Synergy_Naga size");

class CDAC_Modifier_Synergy_Human_Silence : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Synergy_Human_Silence) == 0x840, "CDAC_Modifier_Synergy_Human_Silence size");

class CDAC_Modifier_Synergy_Human : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_Human) == 0x868, "CDAC_Modifier_Synergy_Human size");

class CDAC_Modifier_Synergy_Elf_Buff : public CDAC_Modifier {
public:
    int32_t m_nEvasionBonus; // +0x840 "evasion_bonus"
    int32_t m_nAttackSpeed; // +0x844 "attack_speed"
};
static_assert(sizeof(CDAC_Modifier_Synergy_Elf_Buff) == 0x848, "CDAC_Modifier_Synergy_Elf_Buff size");

class CDAC_Modifier_Synergy_Dragon : public CDAC_Modifier_Synergy {};
static_assert(sizeof(CDAC_Modifier_Synergy_Dragon) == 0x850, "CDAC_Modifier_Synergy_Dragon size");

class CDAC_Modifier_Synergy_MegaDemon : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_MegaDemon) == 0x868, "CDAC_Modifier_Synergy_MegaDemon size");

class CDAC_Modifier_Synergy_Savage : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_Savage) == 0x868, "CDAC_Modifier_Synergy_Savage size");

class CDAC_Modifier_Synergy_Beast : public CDAC_Modifier_Synergy {
public:
    CUtlVector<int32_t> m_vecUnnamed850; // +0x850 guess: element type; the allocation function clears it
};
static_assert(sizeof(CDAC_Modifier_Synergy_Beast) == 0x868, "CDAC_Modifier_Synergy_Beast size");

class CDAC_Modifier_WildSummon : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_WildSummon) == 0x840, "CDAC_Modifier_WildSummon size");

class CDAC_Modifier_Synergy_Fallen_DamageBuff : public CDAC_Modifier {
public:
    int32_t m_nBonusDamagePct; // +0x840 "bonus_damage_pct"
};
static_assert(sizeof(CDAC_Modifier_Synergy_Fallen_DamageBuff) == 0x848, "CDAC_Modifier_Synergy_Fallen_DamageBuff size");

class CDAC_Modifier_Synergy_Fallen_FX : public CDAC_Modifier {
public:
    int32_t m_nRadius; // +0x840 "radius" (0x34a5e0)
    int32_t m_nIsRevive; // +0x844 "is_revive" (0x34a5e0)
};
static_assert(sizeof(CDAC_Modifier_Synergy_Fallen_FX) == 0x848, "CDAC_Modifier_Synergy_Fallen_FX size");

class CDAC_Modifier_SpiritBrother_OutsideTheTriangleSlow : public CDAC_Modifier {
public:
    int32_t m_nMovementSpeed; // +0x840 "movement_speed"
    int32_t m_nAttackSpeed; // +0x844 "attack_speed"
};
static_assert(sizeof(CDAC_Modifier_SpiritBrother_OutsideTheTriangleSlow) == 0x848, "CDAC_Modifier_SpiritBrother_OutsideTheTriangleSlow size");

class CDAC_Modifier_Brutalized : public CDAC_Modifier {
public:
    int32_t m_nDamageReduction; // +0x840 "damage_reduction" (0x341810)
    int32_t m_nInitialDamage; // +0x844 "initial_damage" (0x341810)
};
static_assert(sizeof(CDAC_Modifier_Brutalized) == 0x848, "CDAC_Modifier_Brutalized size");

class CDAC_Modifier_Inventor_Delayed_Explosion : public CDAC_Modifier {
public:
    int32_t m_nDamageHpPct; // +0x840 "damage_hp_pct" (0x33e380)
    float m_flMinDelay; // +0x844 "min_delay" (0x33e380)
    float m_flMaxDelay; // +0x848 "max_delay" (0x33e380)
};
static_assert(sizeof(CDAC_Modifier_Inventor_Delayed_Explosion) == 0x850, "CDAC_Modifier_Inventor_Delayed_Explosion size");

class CDAC_Modifier_Primordial_Slow : public CDAC_Modifier {
public:
    int32_t m_nSlowAttackSpeed; // +0x840 "slow_attack_speed" (0x33d780)
};
static_assert(sizeof(CDAC_Modifier_Primordial_Slow) == 0x848, "CDAC_Modifier_Primordial_Slow size");

class CDAC_Modifier_Primordial_Malefice_Killer : public CDAC_Modifier {
public:
    int32_t m_nDamage; // +0x840 "damage"
    float m_flMaleficeDuration; // +0x844 "malefice_duration"
    float m_flTickRate; // +0x848 "tick_rate"
    float m_flStunDuration; // +0x84c "stun_duration"
};
static_assert(sizeof(CDAC_Modifier_Primordial_Malefice_Killer) == 0x850, "CDAC_Modifier_Primordial_Malefice_Killer size");

class CDAC_Modifier_AssassinWound : public CDAC_Modifier {
public:
    int32_t m_nHealDamp; // +0x840 "heal_damp"
};
static_assert(sizeof(CDAC_Modifier_AssassinWound) == 0x848, "CDAC_Modifier_AssassinWound size");

class CDAC_Modifier_OgreEnrage : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_OgreEnrage) == 0x840, "CDAC_Modifier_OgreEnrage size");

class CDAC_Modifier_WildAlliance_Wrath : public CDAC_Modifier {
public:
    int32_t m_nWrathId; // +0x840 "wrath_id" (0x314410)
};
static_assert(sizeof(CDAC_Modifier_WildAlliance_Wrath) == 0x848, "CDAC_Modifier_WildAlliance_Wrath size");

class CDAC_Modifier_WildAlliance_Roar_Buff : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeed; // +0x840 "attack_speed" (0x2494a0)
};
static_assert(sizeof(CDAC_Modifier_WildAlliance_Roar_Buff) == 0x848, "CDAC_Modifier_WildAlliance_Roar_Buff size");

class CDAC_Modifier_WildAlliance_Roar : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeed; // +0x840 "attack_speed"
    float m_flBuffDuration; // +0x844 "buff_duration"
};
static_assert(sizeof(CDAC_Modifier_WildAlliance_Roar) == 0x848, "CDAC_Modifier_WildAlliance_Roar size");

class CDAC_Modifier_WildAlliance_Inspire_Buff : public CDAC_Modifier {
public:
    int32_t m_nArmor; // +0x840 "armor"
    int32_t m_nHpRegen; // +0x844 "hp_regen"
};
static_assert(sizeof(CDAC_Modifier_WildAlliance_Inspire_Buff) == 0x848, "CDAC_Modifier_WildAlliance_Inspire_Buff size");

class CDAC_Modifier_WildAlliance_Inspire : public CDAC_Modifier {
public:
    int32_t m_nRadius; // +0x840 "radius"
    int32_t m_nArmor; // +0x844 "armor"
    int32_t m_nHpRegen; // +0x848 "hp_regen"
};
static_assert(sizeof(CDAC_Modifier_WildAlliance_Inspire) == 0x850, "CDAC_Modifier_WildAlliance_Inspire size");

class CDAC_Modifier_WildAlliance_Push : public CDAC_Modifier {
public:
    int32_t m_nChance; // +0x840 "chance"
    int32_t m_nSpeed; // +0x844 "speed"
    int32_t m_nLength; // +0x848 "length"
};
static_assert(sizeof(CDAC_Modifier_WildAlliance_Push) == 0x850, "CDAC_Modifier_WildAlliance_Push size");

class CDAC_Modifier_Enchantress_3star : public CDAC_Modifier {
public:
    int32_t m_nSlow; // +0x840 "slow"
    int32_t m_nChance; // +0x844 "chance"
};
static_assert(sizeof(CDAC_Modifier_Enchantress_3star) == 0x848, "CDAC_Modifier_Enchantress_3star size");

class CDAC_Modifier_WildAlliance_Untouchable : public CDAC_Modifier_Enchantress_3star {};
static_assert(sizeof(CDAC_Modifier_WildAlliance_Untouchable) == 0x848, "CDAC_Modifier_WildAlliance_Untouchable size");

class CDAC_Modifier_Evasion : public CDAC_Modifier {
public:
    int32_t m_nEvasionPct; // +0x840 "evasion_pct"
};
static_assert(sizeof(CDAC_Modifier_Evasion) == 0x848, "CDAC_Modifier_Evasion size");

class CDAC_Modifier_CriticalStrike : public CDAC_Modifier {
public:
    int32_t m_nCritChance; // +0x840 "crit_chance"
    int32_t m_nCritBonus; // +0x844 "crit_bonus"
};
static_assert(sizeof(CDAC_Modifier_CriticalStrike) == 0x848, "CDAC_Modifier_CriticalStrike size");

class CDAC_Modifier_Alchemist_ChemicalRage : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeed; // +0x840 "attack_speed" (0x310400)
};
static_assert(sizeof(CDAC_Modifier_Alchemist_ChemicalRage) == 0x848, "CDAC_Modifier_Alchemist_ChemicalRage size");

class CDAC_Modifier_Alchemist_ChemicalRageTransform : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeed; // +0x840 "attack_speed"
    float m_flRageDuration; // +0x844 "rage_duration"
};
static_assert(sizeof(CDAC_Modifier_Alchemist_ChemicalRageTransform) == 0x848, "CDAC_Modifier_Alchemist_ChemicalRageTransform size");

class CDAC_Modifier_Alchemist_3star : public CDAC_Modifier {
public:
    int32_t m_nAttackSpeed; // +0x840 "attack_speed"
    float m_flRageDuration; // +0x844 "rage_duration"
    float m_flTransformTime; // +0x848 "transform_time"
};
static_assert(sizeof(CDAC_Modifier_Alchemist_3star) == 0x850, "CDAC_Modifier_Alchemist_3star size");

class CDAC_Modifier_BountyHunter_3star : public CDAC_Modifier {
public:
    int32_t m_nChance; // +0x840 "chance"
};
static_assert(sizeof(CDAC_Modifier_BountyHunter_3star) == 0x848, "CDAC_Modifier_BountyHunter_3star size");

class CDAC_Modifier_Enchantress_Untouchable_Slow : public CDAC_Modifier {
public:
    int32_t m_nSlowAttackSpeed; // +0x840 "slow_attack_speed"
};
static_assert(sizeof(CDAC_Modifier_Enchantress_Untouchable_Slow) == 0x848, "CDAC_Modifier_Enchantress_Untouchable_Slow size");

class CDAC_Modifier_Spectre_3star_Trigger : public CDAC_Modifier {
public:
    float m_flDelay; // +0x840 "delay"
};
static_assert(sizeof(CDAC_Modifier_Spectre_3star_Trigger) == 0x848, "CDAC_Modifier_Spectre_3star_Trigger size");

class CDAC_Modifier_Spectre_3star : public CDAC_Modifier {
public:
    float m_flDelayMin; // +0x840 "delay_min"
    float m_flDelayMax; // +0x844 "delay_max"
};
static_assert(sizeof(CDAC_Modifier_Spectre_3star) == 0x848, "CDAC_Modifier_Spectre_3star size");

class CDAC_Modifier_Spectre_SpectralDagger_Slow : public CDAC_Modifier {
public:
    int32_t m_nMoveSlowPct; // +0x840 "move_slow_pct"
    int32_t m_nAttackSlow; // +0x844 "attack_slow"
};
static_assert(sizeof(CDAC_Modifier_Spectre_SpectralDagger_Slow) == 0x848, "CDAC_Modifier_Spectre_SpectralDagger_Slow size");

class CDAC_Modifier_Spectre_SpectralDagger : public CDAC_Modifier {
public:
    float m_flTickInterval; // +0x840 "tick_interval"
};
static_assert(sizeof(CDAC_Modifier_Spectre_SpectralDagger) == 0x848, "CDAC_Modifier_Spectre_SpectralDagger size");

class CDAC_Modifier_Lich_FrostShield_Slow : public CDAC_Modifier {
public:
    float m_flTickInterval; // +0x840 "tick_interval"
    int32_t m_nMoveSlowPct; // +0x844 "move_slow_pct"
    int32_t m_nAttackSlow; // +0x848 "attack_slow"
    int32_t m_nDamagePerSecond; // +0x84c "damage_per_second"
};
static_assert(sizeof(CDAC_Modifier_Lich_FrostShield_Slow) == 0x850, "CDAC_Modifier_Lich_FrostShield_Slow size");

class CDAC_Modifier_Rubick_FadeBolt_Debuff : public CDAC_Modifier {
public:
    int32_t m_nDamageReductionPct; // +0x840 "damage_reduction_pct"
};
static_assert(sizeof(CDAC_Modifier_Rubick_FadeBolt_Debuff) == 0x848, "CDAC_Modifier_Rubick_FadeBolt_Debuff size");

class CDAC_Modifier_WraithKing_WraithBlast : public CDAC_Modifier {
public:
    int32_t m_nDamage; // +0x840 "damage"
    float m_flTickInterval; // +0x844 "tick_interval"
};
static_assert(sizeof(CDAC_Modifier_WraithKing_WraithBlast) == 0x848, "CDAC_Modifier_WraithKing_WraithBlast size");

class CDAC_Modifier_Meepo_Clone : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Meepo_Clone) == 0x840, "CDAC_Modifier_Meepo_Clone size");

class CDAC_Modifier_Meepo_DividedWeStand : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Meepo_DividedWeStand) == 0x840, "CDAC_Modifier_Meepo_DividedWeStand size");

class CDAC_Modifier_Meepo_Poof_Channel : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Meepo_Poof_Channel) == 0x840, "CDAC_Modifier_Meepo_Poof_Channel size");

class CDAC_Modifier_SpiritBreaker_3star : public CDAC_Modifier {
public:
    int32_t m_nBashChance; // +0x840 "bash_chance"
    float m_flBashDuration; // +0x844 "bash_duration"
    int32_t m_nDamage; // +0x848 "damage"
};
static_assert(sizeof(CDAC_Modifier_SpiritBreaker_3star) == 0x850, "CDAC_Modifier_SpiritBreaker_3star size");

class CDAC_Modifier_Death_Prophet_Exorcism_Spirit_Death : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Death_Prophet_Exorcism_Spirit_Death) == 0x840, "CDAC_Modifier_Death_Prophet_Exorcism_Spirit_Death size");

class CDAC_Modifier_Death_Prophet_Exorcism_Spirit : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Death_Prophet_Exorcism_Spirit) == 0x840, "CDAC_Modifier_Death_Prophet_Exorcism_Spirit size");

class CDAC_Modifier_VengefulSpirit_WaveOfTerror : public CDAC_Modifier {
public:
    int32_t m_nArmorReduction; // +0x840 "armor_reduction" (0xecac0)
};
static_assert(sizeof(CDAC_Modifier_VengefulSpirit_WaveOfTerror) == 0x848, "CDAC_Modifier_VengefulSpirit_WaveOfTerror size");

class CDAC_Modifier_Puzzle_KillXUnitsWinCondition : public CDAC_Modifier {
public:
    int32_t m_nKills; // +0x840 "kills"
};
static_assert(sizeof(CDAC_Modifier_Puzzle_KillXUnitsWinCondition) == 0x848, "CDAC_Modifier_Puzzle_KillXUnitsWinCondition size");

class CDAC_Modifier_Puzzle_KillUnitWinConditionAny : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Puzzle_KillUnitWinConditionAny) == 0x840, "CDAC_Modifier_Puzzle_KillUnitWinConditionAny size");

class CDAC_Modifier_Puzzle_Axezilla : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Puzzle_Axezilla) == 0x840, "CDAC_Modifier_Puzzle_Axezilla size");

class CDAC_Modifier_PuzzleInvulnerable : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_PuzzleInvulnerable) == 0x840, "CDAC_Modifier_PuzzleInvulnerable size");

class CDAC_Modifier_Puzzle_ForceKillCount : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Puzzle_ForceKillCount) == 0x840, "CDAC_Modifier_Puzzle_ForceKillCount size");

class CDAC_Modifier_Puzzle_KillUnitWinCondition : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Puzzle_KillUnitWinCondition) == 0x840, "CDAC_Modifier_Puzzle_KillUnitWinCondition size");

class CDAC_Modifier_Underlord_HPDrain : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Underlord_HPDrain) == 0x840, "CDAC_Modifier_Underlord_HPDrain size");

class CDAC_Modifier_Jull_BeeftronMiss : public CDAC_Modifier {
public:
    int32_t m_nNumAttacks; // +0x840 "num_attacks"
};
static_assert(sizeof(CDAC_Modifier_Jull_BeeftronMiss) == 0x848, "CDAC_Modifier_Jull_BeeftronMiss size");

class CDAC_Modifier_Jull_BeeftronDot : public CDAC_Modifier {
public:
    float m_flDotDuration; // +0x840 "dot_duration"
    float m_flDps; // +0x844 "dps"
    float m_flTickInterval; // +0x848 "tick_interval"
    float m_flDamagePerTick; // +0x84c
    int32_t m_nTicks; // +0x850
};
static_assert(sizeof(CDAC_Modifier_Jull_BeeftronDot) == 0x858, "CDAC_Modifier_Jull_BeeftronDot size");

class CDAC_Modifier_Jull_BeeftronDamageReduction : public CDAC_Modifier {
public:
    int32_t m_nDamageReductionPct; // +0x840 "damage_reduction_pct"
    int32_t m_nHealPct; // +0x844 "heal_pct"
    int32_t m_nAttackSpeed; // +0x848 "attack_speed"
    int32_t m_nLifeStealPct; // +0x84c "life_steal_pct"
};
static_assert(sizeof(CDAC_Modifier_Jull_BeeftronDamageReduction) == 0x850, "CDAC_Modifier_Jull_BeeftronDamageReduction size");

class CDAC_Modifier_Jull_RowArmor : public CDAC_Modifier {
public:
    int32_t m_nArmorPct; // +0x840 "armor_pct"
};
static_assert(sizeof(CDAC_Modifier_Jull_RowArmor) == 0x848, "CDAC_Modifier_Jull_RowArmor size");

class CDAC_Modifier_Hobgen_MeltingPoint : public CDAC_Modifier {
public:
    float m_flArmorLossPerSecond; // +0x840
    int32_t m_nArmorLost; // +0x844
};
static_assert(sizeof(CDAC_Modifier_Hobgen_MeltingPoint) == 0x848, "CDAC_Modifier_Hobgen_MeltingPoint size");

class CDAC_Modifier_Hobgen_FireSuppression : public CDAC_Modifier {
public:
    int32_t m_nHealingReductionPct; // +0x840 "healing_reduction_pct"
};
static_assert(sizeof(CDAC_Modifier_Hobgen_FireSuppression) == 0x848, "CDAC_Modifier_Hobgen_FireSuppression size");

class CDAC_Modifier_Hobgen_AirStrike_DoT : public CDAC_Modifier {
public:
    int32_t m_nMaxHealthPct; // +0x840 (guess name)
};
static_assert(sizeof(CDAC_Modifier_Hobgen_AirStrike_DoT) == 0x848, "CDAC_Modifier_Hobgen_AirStrike_DoT size");

class CDAC_Modifier_Hobgen_BurningDownTheHouse : public CDAC_Modifier {
public:
    int32_t m_nChance; // +0x840 "chance" (0x30e350)
};
static_assert(sizeof(CDAC_Modifier_Hobgen_BurningDownTheHouse) == 0x848, "CDAC_Modifier_Hobgen_BurningDownTheHouse size");

class CDAC_Modifier_Hobgen_Pyrotechnics : public CDAC_Modifier {
public:
    int32_t m_nLifestealPct; // +0x840 "lifesteal_pct"
};
static_assert(sizeof(CDAC_Modifier_Hobgen_Pyrotechnics) == 0x848, "CDAC_Modifier_Hobgen_Pyrotechnics size");

class CDAC_Modifier_Hobgen_LetsGoCrazy_Aura : public CDAC_Modifier {
public:
    int32_t m_nBonusAspd; // +0x840 "bonus_aspd"
    int32_t m_nModelScale; // +0x844 "model_scale"
};
static_assert(sizeof(CDAC_Modifier_Hobgen_LetsGoCrazy_Aura) == 0x848, "CDAC_Modifier_Hobgen_LetsGoCrazy_Aura size");

class CDAC_Modifier_HobgenLetsGoCrazyCast : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_HobgenLetsGoCrazyCast) == 0x840, "CDAC_Modifier_HobgenLetsGoCrazyCast size");

class CDAC_Modifier_Hobgen_Supercharge_AbilityMana : public CDAC_Modifier {
public:
    int32_t m_nAbilityMpGain; // +0x840 "ability_mp_gain"
    int32_t m_nBonusMaxMpFromAttack; // +0x844 "bonus_max_mp_from_attack"
    float m_flManaToDamage; // +0x848 "mana_to_damage"
};
static_assert(sizeof(CDAC_Modifier_Hobgen_Supercharge_AbilityMana) == 0x850, "CDAC_Modifier_Hobgen_Supercharge_AbilityMana size");

class CDAC_Modifier_Hobgen_Supercharge_Explode : public CDAC_Modifier {
public:
    int32_t m_nExplodeDamagePct; // +0x840 "explode_damage_pct"
    float m_flFireDuration; // +0x844 "fire_duration"
    int32_t m_nRange; // +0x848 "range"
};
static_assert(sizeof(CDAC_Modifier_Hobgen_Supercharge_Explode) == 0x850, "CDAC_Modifier_Hobgen_Supercharge_Explode size");

class CDAC_Modifier_Hobgen_Supercharge_DamageReduce : public CDAC_Modifier {
public:
    int32_t m_nDamageReduction; // +0x840 "damage_reduction" (0x38ea60)
};
static_assert(sizeof(CDAC_Modifier_Hobgen_Supercharge_DamageReduce) == 0x848, "CDAC_Modifier_Hobgen_Supercharge_DamageReduce size");

class CDAC_Modifier_Hobgen_Supercharge_TargetFire : public CDAC_Modifier {
public:
    int32_t m_nStunChance; // +0x840 "stun_chance"
    float m_flStunDuration; // +0x844 "stun_duration"
};
static_assert(sizeof(CDAC_Modifier_Hobgen_Supercharge_TargetFire) == 0x848, "CDAC_Modifier_Hobgen_Supercharge_TargetFire size");

class CDAC_Modifier_Hobgen_Supercharge : public CDAC_Modifier {
public:
    int32_t m_nBonusAspd; // +0x840 "bonus_aspd" (0x38db10)
    int32_t m_nModelScale; // +0x844 "model_scale" (0x38db10)
};
static_assert(sizeof(CDAC_Modifier_Hobgen_Supercharge) == 0x848, "CDAC_Modifier_Hobgen_Supercharge size");

class CDAC_Modifier_Hobgen_Frustrated_Cast : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_Hobgen_Frustrated_Cast) == 0x840, "CDAC_Modifier_Hobgen_Frustrated_Cast size");

class CDAC_Modifier_Hobgen_Afterburn : public CDAC_Modifier {
public:
    float m_flDamage; // +0x840 guess: name; written by 0x38c9e0, read by OnIntervalThink 0x38cc40
    int32_t m_nCellRow; // +0x844 "cell_row" (0x38c9e0)
    int32_t m_nCellColumn; // +0x848 "cell_column" (0x38c9e0)
};
static_assert(sizeof(CDAC_Modifier_Hobgen_Afterburn) == 0x850, "CDAC_Modifier_Hobgen_Afterburn size");

class CDAC_Modifier_EnnoCrewCheer : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_EnnoCrewCheer) == 0x840, "CDAC_Modifier_EnnoCrewCheer size");

class CDAC_Modifier_EnnoStealAnimation : public CDAC_Modifier {};
static_assert(sizeof(CDAC_Modifier_EnnoStealAnimation) == 0x840, "CDAC_Modifier_EnnoStealAnimation size");
