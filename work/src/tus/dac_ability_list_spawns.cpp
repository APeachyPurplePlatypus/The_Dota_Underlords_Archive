// src: RTTI of each class (vtable slot 7 = the address below); keys, member offsets and element types (int or float loader) from the
//      code of each address. Base Spawn: CDAC_Ability server.dll:0xc9570, CDAC_Item 0x2208a0; five overrides call it last.
// Unproven references: 7 of 13 with two keys, 10 of 19 with three, 13 of 25 with four, 16 of 31 with five, 19 of 37 with six, 22 of 43 with seven. They match, but no
//      record confirms the called names: MurmurHash2, g_bTrackStringTokens, the base Spawn, LoadKV3IntVector and LoadKV3FloatVector.
// Recipe: game area, 14.29.30148 valve /Ob3 /d2OptimizeMagicStatics- /fp:fast.
#define SOURCE2_ENTITY_MATH_TYPES_DEFINED
#include "source2/dac_ability_lists.h"
#include "source2/dac_item_lists.h"
#include "source2/server_dac_ability_abaddon_aphotic_shield.h"
#include "source2/server_dac_ability_doom_bringer_doom.h"
#include "source2/server_dac_ability_magnus_empower.h"
#include "source2/server_dac_ability_shadow_shaman_voodoo.h"
#include "source2/server_dac_ability_terrorblade_3star.h"
#include "source2/dac_ability_special_loads.h"

// server.dll:0xda700 (418 B)
void CDAC_Viper_NetherToxin::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
}

// server.dll:0xe42e0 (418 B)
void CDAC_Ability_Tiny_Toss::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "damage_radius", m_vecDamageRadius);
    LoadAbilitySpecial(*this, "stun_duration", m_vecStunDuration);
}

// server.dll:0xe9310 (418 B)
void CDAC_Ability_Tinker_HeatSeekingMissile::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "targets", m_vecTargets);
    LoadAbilitySpecial(*this, "damage_per_missile", m_vecDamagePerMissile);
    LoadAbilitySpecial(*this, "projectile_speed", m_vecProjectileSpeed);
}

// server.dll:0xf1be0 (418 B)
void CDAC_Axe_BerserkersCall::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "bonus_armor", m_vecBonusArmor);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
}

// server.dll:0xfec10 (638 B) also in the vtable of CDAC_Ability_Lich_ChainFrost_3star
void CDAC_Ability_Lich_ChainFrost::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "jump_range", m_vecJumpRange);
    LoadAbilitySpecial(*this, "jumps", m_vecJumps);
    LoadAbilitySpecial(*this, "slow_duration", m_vecSlowDuration);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "slow_value", m_vecSlowValue);
}

// server.dll:0x102670 (418 B)
void CDAC_Ability_BountyHunter_ShurikenToss::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "speed", m_vecSpeed);
    LoadAbilitySpecial(*this, "stun_duration", m_vecStunDuration);
}

// server.dll:0x107380 (418 B)
void CDAC_QueenOfPain_ScreamOfPain::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
    LoadAbilitySpecial(*this, "projectile_speed", m_vecProjectileSpeed);
}

// server.dll:0x107e90 (756 B)
void CDAC_Ogre_Magi_Bloodlust::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "modelscale", m_vecModelscale);
    LoadAbilitySpecial(*this, "bonus_movement_speed", m_vecBonusMovementSpeed);
    LoadAbilitySpecial(*this, "bonus_attack_speed", m_vecBonusAttackSpeed);
    LoadAbilitySpecial(*this, "self_bonus", m_vecSelfBonus);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
    LoadAbilitySpecial(*this, "multicast_chance", m_vecMulticastChance);
}

// server.dll:0x109ba0 (295 B)
void CDAC_Pudge_MeatHook::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "hook_speed", m_vecHookSpeed);
}

// server.dll:0x10c350 (295 B)
void CDAC_Timbersaw_WhirlingDeath::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
}

// server.dll:0x113750 (874 B)
void CDAC_Ability_Treant_LeechSeed::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "damage_interval", m_vecDamageInterval);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
    LoadAbilitySpecial(*this, "leech_damage", m_vecLeechDamage);
    LoadAbilitySpecial(*this, "movement_slow", m_vecMovementSlow);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
    LoadAbilitySpecial(*this, "projectile_speed", m_vecProjectileSpeed);
    LoadAbilitySpecial(*this, "bonus_armor", m_vecBonusArmor);
}

// server.dll:0x1188a0 (295 B)
void CDAC_Ability_Omniknight_Purification::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "heal", m_vecHeal);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
}

// server.dll:0x11aae0 (295 B) also in the vtable of CDAC_Ability_CrystalMaiden_Frostbite
void CDAC_DoomBringer_Doom::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
}

// server.dll:0x11b740 (419 B)
void CDAC_Venomancer_PlagueWard::Spawn(const CEntityKeyValues* pKeyValues)
{
    LoadAbilitySpecial(*this, "summonID", m_vecSummonID);
    LoadAbilitySpecial(*this, "num_wards", m_vecNumWards);
    LoadAbilitySpecial(*this, "ward_magic_resist", m_vecWardMagicResist);
    CDAC_Ability::Spawn(pKeyValues);
}

// server.dll:0x11e670 (296 B)
void CDAC_NaturesProphet_Summon::Spawn(const CEntityKeyValues* pKeyValues)
{
    LoadAbilitySpecial(*this, "summonID", m_vecSummonID);
    LoadAbilitySpecial(*this, "summon_in_backline", m_vecSummonInBackline);
    CDAC_Ability::Spawn(pKeyValues);
}

// server.dll:0x125aa0 (418 B)
void CDAC_Ability_Lina_LagunaBlade::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "damage_delay", m_vecDamageDelay);
    LoadAbilitySpecial(*this, "fire_duration", m_vecFireDuration);
}

// server.dll:0x126c10 (418 B)
void CDAC_Ability_Abaddon_AphoticShield::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
    LoadAbilitySpecial(*this, "damage_absorb", m_vecDamageAbsorb);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
}

// server.dll:0x12a1d0 (295 B)
void CDAC_Ability_ShadowShamanVoodoo::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "movespeed", m_vecMoveSpeed);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
}

// server.dll:0x131ff0 (418 B)
void CDAC_ArcWarden_MagneticField::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "evasion_chance", m_vecEvasionChance);
    LoadAbilitySpecial(*this, "bonus_attack_speed", m_vecBonusAttackSpeed);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
}

// server.dll:0x135360 (296 B)
void CDAC_ArcWarden_TempestDouble_NoItems::Spawn(const CEntityKeyValues* pKeyValues)
{
    LoadAbilitySpecial(*this, "clone_dmg_reduction", m_vecCloneDmgReduction);
    LoadAbilitySpecial(*this, "clone_mana_pct_loss_per", m_vecCloneManaPctLossPer);
    CDAC_Ability::Spawn(pKeyValues);
}

// server.dll:0x139100 (295 B)
void CDAC_Ability_Roshan_SpellImmune::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "cooldown", m_vecCooldown);
    LoadAbilitySpecial(*this, "magic_immune_duration", m_vecMagicImmuneDuration);
}

// server.dll:0x13eee0 (295 B)
void CDAC_Ability_Legion_Commander_Duel::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "winner_bonus_damage_kill_mult", m_vecWinnerBonusDamageKillMult);
    LoadAbilitySpecial(*this, "stun_duration", m_vecStunDuration);
}

// server.dll:0x142c80 (418 B)
void CDAC_Ability_Nyx_Assassin_SpikedCarapace::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "reflect_duration", m_vecReflectDuration);
    LoadAbilitySpecial(*this, "stun_duration", m_vecStunDuration);
    LoadAbilitySpecial(*this, "damage_taken_reflect_percentage", m_vecDamageTakenReflectPercentage);
}

// server.dll:0x149200 (756 B)
void CDAC_Ability_Broodmother_Spawn_Spiderlings::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "debuff_duration", m_vecDebuffDuration);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "num_spiderlings", m_vecNumSpiderlings);
    LoadAbilitySpecial(*this, "spiderling_unit_id", m_vecSpiderlingUnitId);
    LoadAbilitySpecial(*this, "projectile_speed", m_vecProjectileSpeed);
    LoadAbilitySpecial(*this, "spider_spawn_radius", m_vecSpiderSpawnRadius);
}

// server.dll:0x14f770 (418 B)
void CDAC_Ability_Hobgen_Firebomb::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "fire_duration", m_vecFireDuration);
}

// server.dll:0x156640 (418 B)
void CDAC_Ability_Magnus_Empower::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "bonus_damage_pct", m_vecBonusDamagePct);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
    LoadAbilitySpecial(*this, "cleave_damage_pct", m_vecCleaveDamagePct);
}

// server.dll:0x15f800 (418 B)
void CDAC_Ability_EmberSpirit_SleightOfFist::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "bonus_damage", m_vecBonusDamage);
    LoadAbilitySpecial(*this, "cells", m_vecCells);
    LoadAbilitySpecial(*this, "attack_interval", m_vecAttackInterval);
}

// server.dll:0x172820 (295 B)
void CDAC_Ability_Terrorblade_3star::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
    LoadAbilitySpecial(*this, "damage_bonus_pct", m_vecDamageBonusPct);
}

// server.dll:0x17bef0 (418 B)
void CDAC_Ability_Magnus_3star::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
}

// server.dll:0x17dfd0 (418 B)
void CDAC_Ability_Lifestealer_Rage::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "bonus_movement_speed_pct", m_vecBonusMovementSpeedPct);
    LoadAbilitySpecial(*this, "bonus_attack_speed", m_vecBonusAttackSpeed);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
}

// server.dll:0x237470 (295 B)
void CDAC_Item_TranquilBoots::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "movement_speed", m_vecMovementSpeed);
    LoadAbilitySpecial(*this, "health_regen", m_vecHealthRegen);
}

// server.dll:0x238160 (295 B)
void CDAC_Item_MaskOfMadnessOld::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "lifesteal_percentage", m_vecLifestealPercentage);
    LoadAbilitySpecial(*this, "attack_speed", m_vecAttackSpeed);
}

// server.dll:0x23c200 (295 B)
void CDAC_Item_HeartOfTarrasqueOld::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "health_bonus", m_vecHealthBonus);
    LoadAbilitySpecial(*this, "bonus_hp_regen", m_vecBonusHpRegen);
}

// server.dll:0x241440 (295 B)
void CDAC_Item_Never_Die_Hat::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "invulnerability_duration", m_vecInvulnerabilityDuration);
    LoadAbilitySpecial(*this, "bonus_armor", m_vecBonusArmor);
}

// server.dll:0x246740 (541 B)
void CDAC_Item_GoldOnLastHitHat::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "percent_chance", m_vecPercentChance);
    LoadAbilitySpecial(*this, "gold", m_vecGold);
    LoadAbilitySpecial(*this, "target_health_percent", m_vecTargetHealthPercent);
    LoadAbilitySpecial(*this, "target_crit_multiplier", m_vecTargetCritMultiplier);
}

// server.dll:0x249500 (295 B)
void CDAC_Item_BlightStone::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
    LoadAbilitySpecial(*this, "target_armor", m_vecTargetArmor);
}

// server.dll:0x24b350 (295 B)
void CDAC_Item_Hood_Of_DefianceOld::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "bonus_magical_resistance", m_vecBonusMagicalResistance);
    LoadAbilitySpecial(*this, "health_regen", m_vecHealthRegen);
}

// server.dll:0x2512f0 (295 B)
void CDAC_TargetDummyTauntOld::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
}

// server.dll:0x251d00 (296 B)
void CDAC_Ability_HealingWard_HealingAura_Old::Spawn(const CEntityKeyValues* pKeyValues)
{
    LoadAbilitySpecial(*this, "health_regen", m_vecHealthRegen);
    LoadAbilitySpecial(*this, "heal_range", m_vecHealRange);
    CDAC_Ability::Spawn(pKeyValues);
}

// server.dll:0x25cda0 (295 B)
void CDAC_Item_DragonLance::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "attack_damage", m_vecAttackDamage);
    LoadAbilitySpecial(*this, "attack_range", m_vecAttackRange);
}

// server.dll:0x272000 (541 B)
void CDAC_Item_Kaya::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "bonus_spell_damage", m_vecBonusSpellDamage);
    LoadAbilitySpecial(*this, "offensive_bonus_spell_damage", m_vecOffensiveBonusSpellDamage);
    LoadAbilitySpecial(*this, "defensive_outgoing_damage_into_shell", m_vecDefensiveOutgoingDamageIntoShell);
    LoadAbilitySpecial(*this, "support_bonus_debuff_duration", m_vecSupportBonusDebuffDuration);
}

// server.dll:0x276e10 (541 B)
void CDAC_Item_MaskOfDeath::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "lifesteal_percentage", m_vecLifestealPercentage);
    LoadAbilitySpecial(*this, "defensive_spell_lifesteal_percentage", m_vecDefensiveSpellLifestealPercentage);
    LoadAbilitySpecial(*this, "support_extra_lifesteal_per_attack", m_vecSupportExtraLifestealPerAttack);
    LoadAbilitySpecial(*this, "offensive_aspd_per_missing_health", m_vecOffensiveAspdPerMissingHealth);
}

// server.dll:0x284a70 (874 B)
void CDAC_Item_RefresherOrb::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "cooldown", m_vecCooldown);
    LoadAbilitySpecial(*this, "mana_restored", m_vecManaRestored);
    LoadAbilitySpecial(*this, "refresh_radius", m_vecRefreshRadius);
    LoadAbilitySpecial(*this, "ally_cooldown_multiplier", m_vecAllyCooldownMultiplier);
    LoadAbilitySpecial(*this, "ally_mana_restored", m_vecAllyManaRestored);
    LoadAbilitySpecial(*this, "offensive_next_spell_amp", m_vecOffensiveNextSpellAmp);
    LoadAbilitySpecial(*this, "defensive_health_percentage_trigger", m_vecDefensiveHealthPercentageTrigger);
}

// server.dll:0x28edb0 (541 B)
void CDAC_Item_Talisman_of_Evasion::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "evasion_pct", m_vecEvasionPct);
    LoadAbilitySpecial(*this, "defensive_evasion_pct", m_vecDefensiveEvasionPct);
    LoadAbilitySpecial(*this, "offensive_chance_to_counter", m_vecOffensiveChanceToCounter);
    LoadAbilitySpecial(*this, "support_bonus_mana", m_vecSupportBonusMana);
}

// server.dll:0x290d40 (418 B)
void CDAC_TargetDummyTaunt::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
    LoadAbilitySpecial(*this, "support_radius", m_vecSupportRadius);
}

// server.dll:0x29bcb0 (541 B)
void CDAC_Item_VoidStone::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Item::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "mana_per_second", m_vecManaPerSecond);
    LoadAbilitySpecial(*this, "offensive_bonus_damage_full_mana", m_vecOffensiveBonusDamageFullMana);
    LoadAbilitySpecial(*this, "defensive_bonus_mres_full_mana", m_vecDefensiveBonusMresFullMana);
    LoadAbilitySpecial(*this, "support_hp_regen_full_mana", m_vecSupportHpRegenFullMana);
}

// server.dll:0x2f4b20 (756 B)
void CDAC_Ability_VengefulSpirit_WaveOfTerror::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "projectile_damage", m_vecProjectileDamage);
    LoadAbilitySpecial(*this, "duration", m_vecDuration);
    LoadAbilitySpecial(*this, "armor_loss", m_vecArmorLoss);
    LoadAbilitySpecial(*this, "ability_range", m_vecAbilityRange);
    LoadAbilitySpecial(*this, "projectile_width", m_vecProjectileWidth);
    LoadAbilitySpecial(*this, "projectile_speed", m_vecProjectileSpeed);
}

// server.dll:0x2f92b0 (874 B)
void CDAC_Ability_SpiritBreaker_ChargeOfDarkness::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "speed", m_vecSpeed);
    LoadAbilitySpecial(*this, "radius", m_vecRadius);
    LoadAbilitySpecial(*this, "cell_radius", m_vecCellRadius);
    LoadAbilitySpecial(*this, "use_cell_radius", m_vecUseCellRadius);
    LoadAbilitySpecial(*this, "stun_duration", m_vecStunDuration);
    LoadAbilitySpecial(*this, "bash_bounce_duration", m_vecBashBounceDuration);
}

// server.dll:0x2fe740 (295 B)
void CDAC_Ability_Meepo_Poof::Spawn(const CEntityKeyValues* pKeyValues)
{
    CDAC_Ability::Spawn(pKeyValues);
    LoadAbilitySpecial(*this, "damage", m_vecDamage);
    LoadAbilitySpecial(*this, "damage_radius", m_vecDamageRadius);
}

// server.dll:0x3541b0 (296 B)
void CDAC_Ability_Cinderwall_Aura::Spawn(const CEntityKeyValues* pKeyValues)
{
    LoadAbilitySpecial(*this, "range", m_vecRange);
    LoadAbilitySpecial(*this, "fire_duration", m_vecFireDuration);
    CDAC_Ability::Spawn(pKeyValues);
}
