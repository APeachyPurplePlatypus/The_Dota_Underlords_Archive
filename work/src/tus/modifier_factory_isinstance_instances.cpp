// src: RTTI (all 688 unbound 70 B CModifierFactory<T>::IsModifier instances in server.dll,
//      0x1dd9e0..0x3f2ec0 = 48,160 B; imp:server.dll!__RTDynamicCast).
// Canonical recipe: area=game (14.29.30037, --profile valve, /Iwork/include, zero /d2).

#include "source2/modifier_factory_isinstance.h"

class CDAC_Modifier_Assassin_Faceless_Void_Chronocube_Ejection : public CDAC_Modifier {}; // src: server.dll:0x1dd9e0
class CDAC_Modifier_Assassin_Morphling : public CDAC_Modifier {}; // src: server.dll:0x1ddb20
class CDAC_Modifier_Assassin_TemplarAssassin : public CDAC_Modifier {}; // src: server.dll:0x1ddc60
class CDAC_Modifier_Assassin_AntiMage : public CDAC_Modifier {}; // src: server.dll:0x1ddda0
class CDAC_Modifier_Assassin_BountyHunter : public CDAC_Modifier {}; // src: server.dll:0x1ddee0
class CDAC_Modifier_Assassin_QueenOfPain : public CDAC_Modifier {}; // src: server.dll:0x1de020
class CDAC_Modifier_Assassin_EmberSpirit : public CDAC_Modifier {}; // src: server.dll:0x1de160
class CDAC_Modifier_Assassin_PhantomAssassin : public CDAC_Modifier {}; // src: server.dll:0x1de2a0
class CDAC_Modifier_Assassin_SimpleVanish : public CDAC_Modifier {}; // src: server.dll:0x1de3e0
class CDAC_Modifier_StormSpirit_Overload_Slow : public CDAC_Modifier {}; // src: server.dll:0x1de660
class CDAC_Modifier_StormSpirit_Overload : public CDAC_Modifier {}; // src: server.dll:0x1de7a0
class CDAC_Modifier_StormSpirit_3star : public CDAC_Modifier {}; // src: server.dll:0x1de8e0
class CDAC_Modifier_Shadow_Fiend_3star_Debuff : public CDAC_Modifier {}; // src: server.dll:0x1dea20
class CDAC_Modifier_Shadow_Fiend_3star : public CDAC_Modifier {}; // src: server.dll:0x1deb60
class CDAC_Modifier_Morphling_Champion : public CDAC_Modifier {}; // src: server.dll:0x1deca0
class CDAC_Modifier_Abaddon_Frostmourne : public CDAC_Modifier {}; // src: server.dll:0x1dedf0
class CDAC_Modifier_DrowRanger_FrostArrows_Slow : public CDAC_Modifier {}; // src: server.dll:0x1def40
class CDAC_Modifier_DrowRanger_FrostArrow : public CDAC_Modifier {}; // src: server.dll:0x1df080
class CDAC_Modifier_QueenofPain_3star : public CDAC_Modifier {}; // src: server.dll:0x1df1c0
class CDAC_Modifier_Juggernaut_3star_Buff : public CDAC_Modifier {}; // src: server.dll:0x1df300
class CDAC_Modifier_Juggernaut_3star : public CDAC_Modifier {}; // src: server.dll:0x1df440
class CDAC_Modifier_Beastmaster_3star : public CDAC_Modifier {}; // src: server.dll:0x1df580
class CDAC_Modifier_Viper_3star_Buff : public CDAC_Modifier {}; // src: server.dll:0x1df6c0
class CDAC_Modifier_PudgeGrow : public CDAC_Modifier {}; // src: server.dll:0x1df810
class CDAC_Modifier_Pudge_3star : public CDAC_Modifier {}; // src: server.dll:0x1df950
class CDAC_Modifier_Broodmother_3star_Buff : public CDAC_Modifier {}; // src: server.dll:0x1dfa90
class CDAC_Modifier_Broodmother_3star : public CDAC_Modifier {}; // src: server.dll:0x1dfbd0
class CDAC_Modifier_Dazzle_3star_Dying : public CDAC_Modifier {}; // src: server.dll:0x1dfd10
class CDAC_Modifier_Dazzle_3star_Buff : public CDAC_Modifier {}; // src: server.dll:0x1dfe50
class CDAC_Modifier_Dazzle_3star : public CDAC_Modifier {}; // src: server.dll:0x1dffa0
class CDAC_Modifier_Luna_Eclipse : public CDAC_Modifier {}; // src: server.dll:0x1e00e0
class CDAC_Modifier_TinyGrow : public CDAC_Modifier {}; // src: server.dll:0x1e0250
class CDAC_Modifier_Tiny_3star : public CDAC_Modifier {}; // src: server.dll:0x1e0390
class CDAC_Modifier_Terrorblade_3star : public CDAC_Modifier {}; // src: server.dll:0x1e04d0
class CDAC_Modifier_Crystal_Maiden_3star_Buff : public CDAC_Modifier {}; // src: server.dll:0x1e0610
class CDAC_Modifier_Crystal_Maiden_3star_Aura : public CDAC_Modifier {}; // src: server.dll:0x1e0750
class CDAC_Modifier_Razor_StaticLinkDeBuff : public CDAC_Modifier {}; // src: server.dll:0x1e0890
class CDAC_Modifier_Razor_StaticLinkBuff : public CDAC_Modifier {}; // src: server.dll:0x1e09d0
class CDAC_Modifier_Razor_StaticLink : public CDAC_Modifier {}; // src: server.dll:0x1e0b10
class CDOTA_Modifier_Windrunner_ShackleShot : public CDAC_Modifier {}; // src: server.dll:0x1e0c60
class CDAC_Modifier_MassSerpentWard_CellReservationEffect : public CDAC_Modifier {}; // src: server.dll:0x1e0db0
class CDAC_Modifier_Axe_CounterHelix : public CDAC_Modifier {}; // src: server.dll:0x1e0ef0
class CDAC_Modifier_Snapfire_Magma_Burn_Slow : public CDAC_Modifier {}; // src: server.dll:0x1e1030
class CDAC_Modifier_Snapfire_Magma_Thinker : public CDAC_Modifier {}; // src: server.dll:0x1e1170
class CDAC_Modifier_Granny_Lizard_Bazooka : public CDAC_Modifier {}; // src: server.dll:0x1e12c0
class CDAC_Modifier_GrannyLizard_Shotgun_Slow : public CDAC_Modifier {}; // src: server.dll:0x1e1440
class CDAC_Modifier_GrannyLizard_Shotgun_Counter : public CDAC_Modifier {}; // src: server.dll:0x1e1580
class CDAC_Modifier_VoidSpirit_Dissimilate_Debuff : public CDAC_Modifier {}; // src: server.dll:0x1e16c0
class CDAC_Modifier_VoidSpirit_Dissimilate : public CDAC_Modifier {}; // src: server.dll:0x1e1800
class CDAC_Modifier_EarthSpirit_Geogmagnetic_Grip_Debuff : public CDAC_Modifier {}; // src: server.dll:0x1e19a0
class CDAC_Modifier_EmberSpirit_SleightOfFist_Caster_Invulnerability : public CDAC_Modifier {}; // src: server.dll:0x1e1ae0
class CDAC_Modifier_EmberSpirit_SleightOfFist_Caster : public CDAC_Modifier {}; // src: server.dll:0x1e1c20
class CDAC_Modifier_EmberSpirit_SleightOfFist_InProgress : public CDAC_Modifier {}; // src: server.dll:0x1e1d60
class CDAC_Modifier_EmberSpirit_SleightOfFist_Marker : public CDAC_Modifier {}; // src: server.dll:0x1e1ea0
class CDAC_Modifier_Storm_Spirit_Ball_Lightning : public CDAC_Modifier {}; // src: server.dll:0x1e1fe0
class CDAC_Modifier_CrystalMaiden_Frostbite : public CDAC_Modifier {}; // src: server.dll:0x1e2120
class CDAC_Modifier_Bristleback_QuillSpray : public CDAC_Modifier {}; // src: server.dll:0x1e2270
class CDAC_Modifier_Shadow_Demon_Soul_Catcher : public CDAC_Modifier {}; // src: server.dll:0x1e23c0
class CDAC_Modifier_Shadow_Demon_Purge_Slow : public CDAC_Modifier {}; // src: server.dll:0x1e2500
class CDAC_Modifier_Magnus_Empower : public CDAC_Modifier {}; // src: server.dll:0x1e2640
class CDAC_Modifier_Wisp_Relocate_Return : public CDAC_Modifier {}; // src: server.dll:0x1e2780
class CDAC_Modifier_Wisp_Relocate : public CDAC_Modifier {}; // src: server.dll:0x1e28d0
class CDAC_Modifier_Wisp_Relocate_Resurrect : public CDAC_Modifier {}; // src: server.dll:0x1e2a20
class CDAC_Modifier_Wisp_Relocate_Channel : public CDAC_Modifier {}; // src: server.dll:0x1e2b60
class CDAC_Modifier_Wisp_Overcharge : public CDAC_Modifier {}; // src: server.dll:0x1e2ca0
class CDAC_Modifier_Wisp_Tether_Pull : public CDAC_Modifier {}; // src: server.dll:0x1e2de0
class CDAC_Modifier_Wisp_Tether_Haste : public CDAC_Modifier {}; // src: server.dll:0x1e2f30
class CDAC_Modifier_Wisp_Tether : public CDAC_Modifier {}; // src: server.dll:0x1e3070
class CDAC_Modifier_Hobgen_Firebomb : public CDAC_Modifier {}; // src: server.dll:0x1e31d0
class CDAC_Modifier_Spiderlings_MissChance : public CDAC_Modifier {}; // src: server.dll:0x1e3310
class CDAC_Modifier_Spiderling_Passive : public CDAC_Modifier {}; // src: server.dll:0x1e3450
class CDAC_Modifier_Knight_Bonus_Marker : public CDAC_Modifier {}; // src: server.dll:0x1e35a0
class CDAC_Modifier_KnightBonusDamageOnGodsStrength : public CDAC_Modifier {}; // src: server.dll:0x1e36e0
class CDAC_Modifier_Sven_Knight_Bonus : public CDAC_Modifier {}; // src: server.dll:0x1e3820
class CDAC_Modifier_Disruptor_Warlock_Bonus : public CDAC_Modifier {}; // src: server.dll:0x1e3a90
class CDAC_Modifier_TrollBonusBash : public CDAC_Modifier {}; // src: server.dll:0x1e3bf0
class CDAC_Modifier_Warlord_Troll_Bonus : public CDAC_Modifier {}; // src: server.dll:0x1e3d90
class CDAC_Modifier_Techies_Chain_Reaction : public CDAC_Modifier {}; // src: server.dll:0x1e3ef0
class CDAC_Modifier_VoidSpirit_Spirit_DeltaSlam_Ex : public CDAC_Modifier {}; // src: server.dll:0x1e4030
class CDAC_Modifier_VoidSpirit_Spirit_Bonus : public CDAC_Modifier {}; // src: server.dll:0x1e4170
class CDAC_Modifier_Techies_Inventor_Bonus : public CDAC_Modifier {}; // src: server.dll:0x1e42d0
class CDAC_Modifier_HuntersBand : public CDAC_Modifier {}; // src: server.dll:0x1e4430
class CDAC_Modifier_Medusa_Hunter_Bonus : public CDAC_Modifier {}; // src: server.dll:0x1e4570
class CDAC_Lich_Mana_Increase : public CDAC_Modifier {}; // src: server.dll:0x1e46d0
class CDAC_Modifier_Lich_Mage_Bonus : public CDAC_Modifier {}; // src: server.dll:0x1e4810
class CDAC_Modifier_FacelessVoid_Assassin_Dodge_Chance : public CDAC_Modifier {}; // src: server.dll:0x1e4970
class CDAC_Modifier_FacelessVoid_Assassin_Bonus : public CDAC_Modifier {}; // src: server.dll:0x1e4ab0
class CDAC_Modifier_Deadeye_Bonus : public CDAC_Modifier {}; // src: server.dll:0x1e4c10
class CDAC_Modifier_Gyrocopter_Deadeye_Bonus : public CDAC_Modifier {}; // src: server.dll:0x1e4d50
class CDAC_Modifier_Primordial_Bonus : public CDAC_Modifier {}; // src: server.dll:0x1e4eb0
class CDAC_Modifier_Enigma_Primordial_Bonus : public CDAC_Modifier {}; // src: server.dll:0x1e4ff0
class CDAC_Modifier_Spawn_Anim : public CDAC_Modifier {}; // src: server.dll:0x1e5150
class CDAC_Modifier_Broodmother_Spawn_Spiderlings : public CDAC_Modifier {}; // src: server.dll:0x1e5290
class CDAC_Modifier_Broodmother_Spin_Web_Modifier : public CDAC_Modifier {}; // src: server.dll:0x1e53d0
class CDAC_Modifier_Broodmother_Spin_Web_Thinker : public CDAC_Modifier {}; // src: server.dll:0x1e5510
class CDAC_Modifier_Weaver_ManaBreak : public CDAC_Modifier {}; // src: server.dll:0x1e5650
class CDAC_Modifier_Weaver_Shukuchi : public CDAC_Modifier {}; // src: server.dll:0x1e5790
class CDAC_Modifier_Weaver_Alertness : public CDAC_Modifier {}; // src: server.dll:0x1e5930
class CDAC_Modifier_Assassin_NyxAssassin : public CDAC_Modifier {}; // src: server.dll:0x1e5a70
class CDAC_Modifier_Nyx_Assassin_Vendetta : public CDAC_Modifier {}; // src: server.dll:0x1e5bb0
class CDAC_Modifier_Nyx_Assassin_SpikedCarapace : public CDAC_Modifier {}; // src: server.dll:0x1e5d00
class CDAC_Modifier_Legion_Commander_Duel_EnemyStopTarget : public CDAC_Modifier {}; // src: server.dll:0x1e5e60
class CDAC_Modifier_Legion_Commander_Duel_AllyForceAttack : public CDAC_Modifier {}; // src: server.dll:0x1e5fa0
class CDAC_Modifier_Legion_Commander_Duel : public CDAC_Modifier {}; // src: server.dll:0x1e60f0
class CDAC_Modifier_Legion_Commander_Duel_HealingDisable : public CDAC_Modifier {}; // src: server.dll:0x1e6240
class CDAC_Modifier_Legion_Commander_Duel_DamageBoost : public CDAC_Modifier {}; // src: server.dll:0x1e6380
class CDAC_Modifier_Legion_Commander_Will_Of_The_Bullsnake : public CDAC_Modifier {}; // src: server.dll:0x1e64c0
class CDAC_Modifier_FacelessVoid_Chronocube_Speed : public CDAC_Modifier {}; // src: server.dll:0x1e6600
class CDAC_Modifier_FacelessVoid_Chronocube_Freeze : public CDAC_Modifier {}; // src: server.dll:0x1e6740
class CDAC_Modifier_FacelessVoid_Chronocube : public CDAC_Modifier {}; // src: server.dll:0x1e6880
class CDAC_Modifier_Assassin_Faceless_Void : public CDAC_Modifier {}; // src: server.dll:0x1e69e0
class CDAC_Modifier_FacelessVoid_TimeWalk_Tracker : public CDAC_Modifier {}; // src: server.dll:0x1e6b30
class CDAC_Modifier_Thunder_Lizard_Bloodlust : public CDAC_Modifier {}; // src: server.dll:0x1e6c90
class CDAC_Modifier_BlackDragon_SplashAttack : public CDAC_Modifier {}; // src: server.dll:0x1e6dd0
class CDOTA_Modifier_Medusa_SplitShot : public CDAC_Modifier {}; // src: server.dll:0x1e6f10
class CDOTA_Modifier_SandKing_CausticFinale_Slow : public CDAC_Modifier {}; // src: server.dll:0x1e7090
class CDOTA_Modifier_SandKing_CausticFinaleOrb : public CDAC_Modifier {}; // src: server.dll:0x1e71d0
class CDAC_Modifier_SandKing_CausticFinale_Self : public CDAC_Modifier {}; // src: server.dll:0x1e7230
class CDAC_Modifier_ArcWarden_Clone_Tag : public CDAC_Modifier {}; // src: server.dll:0x1e7390
class CDAC_Modifier_ArcWarden_Clone : public CDAC_Modifier {}; // src: server.dll:0x1e74d0
class CDAC_Modifier_ArcWarden_MagneticFieldInside : public CDAC_Modifier {}; // src: server.dll:0x1e7610
class CDAC_Modifier_ArcWarden_MagneticFieldAura : public CDAC_Modifier {}; // src: server.dll:0x1e7750
class CDAC_Modifier_BloodSeeker_BloodRage : public CDAC_Modifier {}; // src: server.dll:0x1e7890
class CDAC_Modifier_Warlock_Shadow_Word : public CDAC_Modifier {}; // src: server.dll:0x1e79d0
class CDAC_Modifier_Sven_Great_Cleave : public CDAC_Modifier {}; // src: server.dll:0x1e7b30
class CDAC_Modifier_Lifestealer_Feast : public CDAC_Modifier {}; // src: server.dll:0x1e7c70
class CDAC_Modifier_Sven_Cleave : public CDAC_Modifier {}; // src: server.dll:0x1e7db0
class CDAC_Modifier_Sven_GodsStrength : public CDAC_Modifier {}; // src: server.dll:0x1e7ef0
class CDAC_Modifier_Beastmaster_Axe_Stack_Counter : public CDAC_Modifier {}; // src: server.dll:0x1e8030
class CDAC_Modifier_Beastmaster_WildAxes : public CDAC_Modifier {}; // src: server.dll:0x1e8170
class CDAC_Modifier_CrystalMaiden_BrillianceAura : public CDAC_Modifier {}; // src: server.dll:0x1e82f0
class CDAC_Modifier_ShadowShaman_Voodoo : public CDAC_Modifier {}; // src: server.dll:0x1e8430
class CDAC_Modifier_Kunkka_GhostShip_DamageDelay : public CDAC_Modifier {}; // src: server.dll:0x1e8570
class CDAC_Modifier_Kunkka_GhostShip_DamageAbsorb : public CDAC_Modifier {}; // src: server.dll:0x1e86b0
class CDAC_Modifier_Abaddon_AphoticShield : public CDAC_Modifier {}; // src: server.dll:0x1e87f0
class CDAC_Modifier_Lina_LagunaBlade : public CDAC_Modifier {}; // src: server.dll:0x1e8930
class CDAC_Modifier_Disruptor_StaticStorm : public CDAC_Modifier {}; // src: server.dll:0x1e8a70
class CDAC_Modifier_Disruptor_StaticStormThinker : public CDAC_Modifier {}; // src: server.dll:0x1e8bb0
class CDAC_Modifier_Windrunner_3star : public CDAC_Modifier {}; // src: server.dll:0x1e8cf0
class CDAC_Modifier_TechiesBomb : public CDAC_Modifier {}; // src: server.dll:0x1e8e30
class CDAC_Modifier_LycanShift : public CDAC_Modifier {}; // src: server.dll:0x1e8f70
class CDAC_Modifier_MagicImmune : public CDAC_Modifier {}; // src: server.dll:0x1e90b0
class CDAC_Modifier_Kill : public CDAC_Modifier {}; // src: server.dll:0x1e91f0
class CDAC_Modifier_Venomancer_PoisonSting : public CDAC_Modifier {}; // src: server.dll:0x1e9330
class CDAC_Modifier_Venomancer_VenomousGale : public CDAC_Modifier {}; // src: server.dll:0x1e9470
class CDAC_Modifier_PlagueWard_MagicResist : public CDAC_Modifier {}; // src: server.dll:0x1e95b0
class CDAC_Modifier_DoomBringer_Doom : public CDAC_Modifier {}; // src: server.dll:0x1e96f0
class CDAC_Modifier_LoneDruid_SpiritBear_Entangle_Effect : public CDAC_Modifier {}; // src: server.dll:0x1e9830
class CDAC_Modifier_LoneDruid_SpiritBear_Entangle : public CDAC_Modifier {}; // src: server.dll:0x1e9970
class CDAC_Modifier_Tusk_WalrusPunch_AirTime : public CDAC_Modifier {}; // src: server.dll:0x1e9ab0
class CDAC_Modifier_Tusk_WalrusPunch_Slow : public CDAC_Modifier {}; // src: server.dll:0x1e9bf0
class CDAC_Modifier_Tusk_WalrusPunch : public CDAC_Modifier {}; // src: server.dll:0x1e9d30
class CDAC_Modifier_Leech_Seed_Armor : public CDAC_Modifier {}; // src: server.dll:0x1e9ea0
class CDAC_Modifier_Treant_LeechSeed : public CDAC_Modifier {}; // src: server.dll:0x1e9fe0
class CDAC_Modifier_Medusa_StoneGaze_Stone : public CDAC_Modifier {}; // src: server.dll:0x1ea120
class CDAC_Modifier_Medusa_StoneGaze_Facing : public CDAC_Modifier {}; // src: server.dll:0x1ea260
class CDAC_Modifier_Medusa_StoneGaze_Slow : public CDAC_Modifier {}; // src: server.dll:0x1ea400
class CDAC_Modifier_Medusa_StoneGaze : public CDAC_Modifier {}; // src: server.dll:0x1ea540
class CDAC_Modifier_Enigma_Malefice : public CDAC_Modifier {}; // src: server.dll:0x1ea6a0
class CDAC_Modifier_Enigma_MidnightPulse_Slow : public CDAC_Modifier {}; // src: server.dll:0x1ea7e0
class CDAC_Modifier_Enigma_MidnightPulse : public CDAC_Modifier {}; // src: server.dll:0x1ea920
class CDAC_Modifier_Clockwerk_BatteryAssault : public CDAC_Modifier {}; // src: server.dll:0x1eaa70
class CDAC_Modifier_Pudge_MeatHook_HookAndPull : public CDAC_Modifier {}; // src: server.dll:0x1eabb0
class CDAC_Modifier_Pudge_MeatHook_Reel : public CDAC_Modifier {}; // src: server.dll:0x1ead00
class CDAC_Modifier_PudgeForceAttackHookedTarget : public CDAC_Modifier {}; // src: server.dll:0x1eae40
class CDAC_Modifier_Ogre_Magi_Bloodlust : public CDAC_Modifier {}; // src: server.dll:0x1eaf80
class CDAC_Modifier_Juggernaut_BladeFury : public CDAC_Modifier {}; // src: server.dll:0x1eb0c0
class CDAC_Modifier_Juggernaut_BladeFury_DamageWatcher : public CDAC_Modifier {}; // src: server.dll:0x1eb200
class CDAC_Modifier_Sand_King_BurrowStrike : public CDAC_Modifier {}; // src: server.dll:0x1eb340
class CDAC_Modifier_SandKing_Impale_Leap : public CDAC_Modifier {}; // src: server.dll:0x1eb480
class CDAC_Modifier_SandKing_Impale : public CDAC_Modifier {}; // src: server.dll:0x1eb5d0
class CDAC_Modifier_WitchDoctor_Cask : public CDAC_Modifier {}; // src: server.dll:0x1eb720
class CDAC_Modifier_WitchDoctor_Cask_3star : public CDAC_Modifier {}; // src: server.dll:0x1eb870
class CDAC_Modifier_Lich_ChainFrost_Slow : public CDAC_Modifier {}; // src: server.dll:0x1eb9c0
class CDAC_Modifier_Lich_Chain_Frost : public CDAC_Modifier {}; // src: server.dll:0x1ebb00
class CDAC_Modifier_NaturesProphet_WrathOfNature : public CDAC_Modifier {}; // src: server.dll:0x1ebc50
class CDAC_Modifier_Luna_MoonGlaive : public CDAC_Modifier {}; // src: server.dll:0x1ebdb0
class CDAC_Modifier_AntiMage_ManaBreak : public CDAC_Modifier {}; // src: server.dll:0x1ebef0
class CDAC_Modifier_Viper_Corrosive_Skin_Debuff : public CDAC_Modifier {}; // src: server.dll:0x1ec030
class CDAC_Modifier_Viper_Corrosive_Skin : public CDAC_Modifier {}; // src: server.dll:0x1ec170
class CDAC_Modifier_Puck_PhaseShift_Shifted : public CDAC_Modifier {}; // src: server.dll:0x1ec2b0
class CDAC_Modifier_Puck_PhaseShift : public CDAC_Modifier {}; // src: server.dll:0x1ec3f0
class CDAC_Modifier_Drow_Trueshot : public CDAC_Modifier {}; // src: server.dll:0x1ec540
class CDAC_Modifier_Drow_Trueshot_Aura : public CDAC_Modifier {}; // src: server.dll:0x1ec680
class CDAC_Modifier_Razor_PlasmaField : public CDAC_Modifier {}; // src: server.dll:0x1ec7c0
class CDAC_Modifier_Tidehunter_Ravage : public CDAC_Modifier {}; // src: server.dll:0x1ec920
class CDAC_Modifier_Tidehunter_RavageThinker : public CDAC_Modifier {}; // src: server.dll:0x1eca60
class CDAC_Modifier_Mirana_Arrow_Hop : public CDAC_Modifier {}; // src: server.dll:0x1ecbc0
class CDAC_Modifier_Axe_BerserkersCall : public CDAC_Modifier {}; // src: server.dll:0x1ecd10
class CDAC_Modifier_Axe_BerserkersCallArmor : public CDAC_Modifier {}; // src: server.dll:0x1ece50
class CDAC_Modifier_Alchemist_AcidSpray : public CDAC_Modifier {}; // src: server.dll:0x1ecf90
class CDAC_Modifier_Alchemist_AcidSpray_Thinker : public CDAC_Modifier {}; // src: server.dll:0x1ed0d0
class CDAC_Modifier_Slardar_Amplify_Damage : public CDAC_Modifier {}; // src: server.dll:0x1ed220
class CDAC_Modifier_Sniper_Assassinate : public CDAC_Modifier {}; // src: server.dll:0x1ed360
class CDAC_Modifier_Slark_DarkPact_Pulses : public CDAC_Modifier {}; // src: server.dll:0x1ed4a0
class CDAC_Modifier_Slark_DarkPact : public CDAC_Modifier {}; // src: server.dll:0x1ed5e0
class CDAC_Modifier_Terrorblade_Metamorph : public CDAC_Modifier {}; // src: server.dll:0x1ed720
class CDAC_Modifier_TrollWarlord_Fervor : public CDAC_Modifier {}; // src: server.dll:0x1ed860
class CDAC_Modifier_Tiny_Toss_StunDamage : public CDAC_Modifier {}; // src: server.dll:0x1ed9b0
class CDAC_Modifier_Tiny_Toss : public CDAC_Modifier {}; // src: server.dll:0x1edaf0
class CDAC_Modifier_Morphling_Waveform : public CDAC_Modifier {}; // src: server.dll:0x1edc40
class CDAC_Modifier_DragonKnight_FrostBreath_Slow : public CDAC_Modifier {}; // src: server.dll:0x1edd80
class CDAC_Modifier_DragonKnight_FrostBreath : public CDAC_Modifier {}; // src: server.dll:0x1edec0
class CDAC_Modifier_DragonKnight_SplashAttack : public CDAC_Modifier {}; // src: server.dll:0x1ee000
class CDAC_Modifier_DragonKnight_CorrosiveBreathDoT : public CDAC_Modifier {}; // src: server.dll:0x1ee140
class CDAC_Modifier_DragonKnight_CorrosiveBreath : public CDAC_Modifier {}; // src: server.dll:0x1ee280
class CDAC_Modifier_DragonKnight_DragonForm : public CDAC_Modifier {}; // src: server.dll:0x1ee3c0
class CDAC_Modifier_DragonKnight_BreatheFire_Reduction : public CDAC_Modifier {}; // src: server.dll:0x1ee510
class CDAC_Modifier_PhantomAssassin_CoupdeGrace : public CDAC_Modifier {}; // src: server.dll:0x1ee650
class CDAC_Modifier_Viper_ViperStrike_Slow : public CDAC_Modifier {}; // src: server.dll:0x1ee790
class CDAC_Modifier_Viper_NetherToxin : public CDAC_Modifier {}; // src: server.dll:0x1ee8d0
class CDAC_Modifier_Viper_NetherToxinRoot : public CDAC_Modifier {}; // src: server.dll:0x1eea20
class CDAC_Modifier_Batrider_StickyNapalm : public CDAC_Modifier {}; // src: server.dll:0x1eeb60
class CDAC_Modifier_Gyrocopter_Call_Down_Slow : public CDAC_Modifier {}; // src: server.dll:0x1eecc0
class CDAC_Modifier_Gyrocopter_Call_Down : public CDAC_Modifier {}; // src: server.dll:0x1eee00
class CDAC_Modifier_Enchantress_NaturesAttendants : public CDAC_Modifier {}; // src: server.dll:0x1eef60
class CDAC_Modifier_TemplarAssassin_Meld_Debuff : public CDAC_Modifier {}; // src: server.dll:0x1ef0b0
class CDAC_Modifier_TemplarAssassin_Meld : public CDAC_Modifier {}; // src: server.dll:0x1ef1f0
class CDAC_Modifier_TemplarAssassin_RefractionAbsorb : public CDAC_Modifier {}; // src: server.dll:0x1ef330
class CDAC_Modifier_TemplarAssassin_RefractionDamage : public CDAC_Modifier {}; // src: server.dll:0x1ef470
class CDAC_Modifier_Slark_EssenceShiftDeBuff : public CDAC_Modifier {}; // src: server.dll:0x1ef5b0
class CDAC_Modifier_Slark_EssenceShiftBuff : public CDAC_Modifier {}; // src: server.dll:0x1ef6f0
class CDAC_Modifier_Slark_EssenceShift : public CDAC_Modifier {}; // src: server.dll:0x1ef830
class CDAC_Modifier_Slark_Pounce_Disable : public CDAC_Modifier {}; // src: server.dll:0x1ef970
class CDAC_Modifier_Assassin_Slark : public CDAC_Modifier {}; // src: server.dll:0x1efab0
class CDAC_Modifier_Assassin_Leap : public CDAC_Modifier {}; // src: server.dll:0x1efc00
class CDAC_Modifier_IgnoreMaxMS : public CDAC_Modifier {}; // src: server.dll:0x1efd50
class CDAC_Modifier_BlackKingBar_Immune : public CDAC_Modifier {}; // src: server.dll:0x22b490
class CDAC_Modifier_BlackKingBar : public CDAC_Modifier {}; // src: server.dll:0x22b5d0
class CDAC_Modifier_BigTimeContract : public CDAC_Modifier {}; // src: server.dll:0x22b720
class CDAC_Modifier_BattleFury : public CDAC_Modifier {}; // src: server.dll:0x22b860
class CDAC_Modifier_BasherWeaken : public CDAC_Modifier {}; // src: server.dll:0x22b9a0
class CDAC_Modifier_CraniumBasher : public CDAC_Modifier {}; // src: server.dll:0x22bae0
class CDAC_Modifier_Barricade_Buff_Rot1 : public CDAC_Modifier {}; // src: server.dll:0x22bc40
class CDAC_Modifier_Barricade_Aura_Rot1 : public CDAC_Modifier {}; // src: server.dll:0x22bd80
class CDAC_Modifier_Barricade_Buff : public CDAC_Modifier {}; // src: server.dll:0x22bec0
class CDAC_Modifier_Barricade_Aura : public CDAC_Modifier {}; // src: server.dll:0x22c000
class CDAC_Modifier_Armlet : public CDAC_Modifier {}; // src: server.dll:0x22c140
class CDAC_Modifier_ArcaneBoots_Armor_Buff : public CDAC_Modifier {}; // src: server.dll:0x22c290
class CDAC_Modifier_ArcaneBoots_SpellAmp_Buff : public CDAC_Modifier {}; // src: server.dll:0x22c3d0
class CDAC_Modifier_AeonDiskBuff : public CDAC_Modifier {}; // src: server.dll:0x22c510
class CDAC_Modifier_AeonDisk : public CDAC_Modifier {}; // src: server.dll:0x22c660
class CDAC_Modifier_Aegis_Limbo : public CDAC_Modifier {}; // src: server.dll:0x22c7b0
class CDAC_Modifier_Aegis : public CDAC_Modifier {}; // src: server.dll:0x22c8f0
class CDAC_Modifier_GlovesOfHaste : public CDAC_Modifier {}; // src: server.dll:0x261560
class CDAC_Modifier_Charges : public CDAC_Modifier {}; // src: server.dll:0x2616b0
class CDAC_Modifier_ForceStaff_Push : public CDAC_Modifier {}; // src: server.dll:0x261810
class CDAC_Modifier_ForceStaff_AI : public CDAC_Modifier {}; // src: server.dll:0x261980
class CDAC_Modifier_EulSlow : public CDAC_Modifier {}; // src: server.dll:0x261ac0
class CDAC_Modifier_Eul_Debuff : public CDAC_Modifier {}; // src: server.dll:0x261c00
class CDAC_Modifier_Eul : public CDAC_Modifier {}; // src: server.dll:0x261d40
class CDAC_Modifier_DwarfHat : public CDAC_Modifier {}; // src: server.dll:0x261e80
class CDAC_Modifier_DragonLance : public CDAC_Modifier {}; // src: server.dll:0x261fc0
class CDAC_Modifier_DivineRapier : public CDAC_Modifier {}; // src: server.dll:0x262100
class CDAC_Modifier_ManaBurnImmune : public CDAC_Modifier {}; // src: server.dll:0x262240
class CDAC_Modifier_DiffusalBlade : public CDAC_Modifier {}; // src: server.dll:0x262380
class CDAC_Modifier_Desolator_Debuff : public CDAC_Modifier {}; // src: server.dll:0x2624c0
class CDAC_Modifier_Desolator : public CDAC_Modifier {}; // src: server.dll:0x262600
class CDAC_Modifier_DemonHat : public CDAC_Modifier {}; // src: server.dll:0x262740
class CDAC_Modifier_Crystalis : public CDAC_Modifier {}; // src: server.dll:0x262880
class CDAC_Modifier_CraggyCoat : public CDAC_Modifier {}; // src: server.dll:0x2629d0
class CDAC_Modifier_Claymore : public CDAC_Modifier {}; // src: server.dll:0x262b10
class CDAC_Modifier_DisableMovement : public CDAC_Modifier {}; // src: server.dll:0x262c50
class CDAC_Modifier_HypeHarvester : public CDAC_Modifier {}; // src: server.dll:0x262d90
class CDAC_Modifier_HypeBreaker : public CDAC_Modifier {}; // src: server.dll:0x262ed0
class CDAC_Modifier_HealingAura_PFX_Old : public CDAC_Modifier {}; // src: server.dll:0x263010
class CDAC_Modifier_HealingAura_Old : public CDAC_Modifier {}; // src: server.dll:0x263150
class CDAC_Modifier_TargetDummy_DisableHealingOld : public CDAC_Modifier {}; // src: server.dll:0x263290
class CDAC_Modifier_TargetDummyTauntOld : public CDAC_Modifier {}; // src: server.dll:0x2633d0
class CDAC_Modifier_Barricade_Buff_Old : public CDAC_Modifier {}; // src: server.dll:0x263510
class CDAC_Modifier_Barricade_Aura_Old : public CDAC_Modifier {}; // src: server.dll:0x263650
class CDAC_Modifier_RaiseZombiesAuraOld : public CDAC_Modifier {}; // src: server.dll:0x263790
class CDAC_Modifier_ReplaceSynergy : public CDAC_Modifier {}; // src: server.dll:0x2638d0
class CDAC_Modifier_ForceStaff_Push_Old : public CDAC_Modifier {}; // src: server.dll:0x263a10
class CDAC_Modifier_ForceStaff_AIOld : public CDAC_Modifier {}; // src: server.dll:0x263b60
class CDAC_Modifier_SheepStick_DebuffOLD : public CDAC_Modifier {}; // src: server.dll:0x263ca0
class CDAC_Modifier_SheepstickOLD : public CDAC_Modifier {}; // src: server.dll:0x263de0
class CDAC_Modifier_Pipe_BarrierOLD : public CDAC_Modifier {}; // src: server.dll:0x263f20
class CDAC_Modifier_PipeOLD : public CDAC_Modifier {}; // src: server.dll:0x264060
class CDAC_Modifier_BloodthornOld_Debuff : public CDAC_Modifier {}; // src: server.dll:0x2641a0
class CDOTA_Modifier_Item_BloodthornOld : public CDAC_Modifier {}; // src: server.dll:0x264300
class CDAC_Modifier_CraniumBasherOld : public CDAC_Modifier {}; // src: server.dll:0x264440
class CDAC_Modifier_Vanguard_Old : public CDAC_Modifier {}; // src: server.dll:0x264580
class CDAC_Modifier_Hood_Of_DefianceOld : public CDAC_Modifier {}; // src: server.dll:0x2646c0
class CDAC_Modifier_Item_Shivas_Guard_Old_Blast_Debuff : public CDAC_Modifier {}; // src: server.dll:0x264800
class CDAC_Modifier_Shivas_Guard_Old_Blast : public CDAC_Modifier {}; // src: server.dll:0x264940
class CDAC_Modifier_Shivas_Guard_Old : public CDAC_Modifier {}; // src: server.dll:0x264aa0
class CDAC_Modifier_BlightStone_Debuff : public CDAC_Modifier {}; // src: server.dll:0x264be0
class CDAC_Modifier_BlightStone : public CDAC_Modifier {}; // src: server.dll:0x264d20
class CDAC_Modifier_MoonShardOLD : public CDAC_Modifier {}; // src: server.dll:0x264e60
class CDAC_Modifier_GlovesOfHasteOld : public CDAC_Modifier {}; // src: server.dll:0x264fa0
class CDAC_Modifier_ChainMail_Old : public CDAC_Modifier {}; // src: server.dll:0x2650e0
class CDAC_Modifier_MagesGhostWhenLowHealth : public CDAC_Modifier {}; // src: server.dll:0x265220
class CDAC_Modifier_FinalFlashHat_Debuff : public CDAC_Modifier {}; // src: server.dll:0x265370
class CDAC_Modifier_FinalFlashHat : public CDAC_Modifier {}; // src: server.dll:0x2654b0
class CDAC_Modifier_Naga_Skin_Debuff : public CDAC_Modifier {}; // src: server.dll:0x265600
class CDAC_Modifier_Naga_Skin : public CDAC_Modifier {}; // src: server.dll:0x265740
class CDAC_Modifier_Dragons_Hoard : public CDAC_Modifier {}; // src: server.dll:0x265880
class CDAC_Modifier_Goblin_Gold : public CDAC_Modifier {}; // src: server.dll:0x2659c0
class CDAC_Modifier_GoldOnLastHitHat : public CDAC_Modifier {}; // src: server.dll:0x265b00
class CDAC_Modifier_Druid_Death_Heal_Over_Time : public CDAC_Modifier {}; // src: server.dll:0x265c40
class CDAC_Modifier_Druid_Death_Explosion : public CDAC_Modifier {}; // src: server.dll:0x265d80
class CDAC_Modifier_ElementalsMakeEidolons : public CDAC_Modifier {}; // src: server.dll:0x265ec0
class CDAC_Modifier_Mech_Explosion : public CDAC_Modifier {}; // src: server.dll:0x266000
class CDAC_Modifier_SummoningStone : public CDAC_Modifier {}; // src: server.dll:0x266140
class CDAC_Modifier_TrollASPDBuff : public CDAC_Modifier {}; // src: server.dll:0x266280
class CDAC_Modifier_TrollASPDAura : public CDAC_Modifier {}; // src: server.dll:0x2663c0
class CDAC_Modifier_TrollASPD : public CDAC_Modifier {}; // src: server.dll:0x266500
class CDAC_Modifier_BeastBleed_Debuff : public CDAC_Modifier {}; // src: server.dll:0x266640
class CDAC_Modifier_BeastBleed : public CDAC_Modifier {}; // src: server.dll:0x266780
class CDAC_Modifier_AssassinsBlind_Debuff : public CDAC_Modifier {}; // src: server.dll:0x2668c0
class CDAC_Modifier_AssassinsBlind : public CDAC_Modifier {}; // src: server.dll:0x266a00
class CDAC_Modifier_UndeadsStopHealing : public CDAC_Modifier {}; // src: server.dll:0x266b40
class CDAC_Modifier_Elves_StartInvisible : public CDAC_Modifier {}; // src: server.dll:0x266c80
class CDAC_Modifier_Humans_DebuffResist : public CDAC_Modifier {}; // src: server.dll:0x266dc0
class CDAC_Modifier_Shaman_Hop : public CDAC_Modifier {}; // src: server.dll:0x266f00
class CDAC_Modifier_Shaman_Hex : public CDAC_Modifier {}; // src: server.dll:0x267050
class CDAC_Modifier_Shaman_Conversion : public CDAC_Modifier {}; // src: server.dll:0x267190
class CDAC_Modifier_WarlockLifestealBuff : public CDAC_Modifier {}; // src: server.dll:0x2672f0
class CDAC_Modifier_WarlockLifestealAura : public CDAC_Modifier {}; // src: server.dll:0x267430
class CDAC_Modifier_WarlockLifesteal : public CDAC_Modifier {}; // src: server.dll:0x267570
class CDAC_Modifier_WarriorsNeverDie_Hat : public CDAC_Modifier {}; // src: server.dll:0x2676b0
class CDAC_Modifier_WarriorsNeverDie : public CDAC_Modifier {}; // src: server.dll:0x267800
class CDAC_Modifier_NagaSponge : public CDAC_Modifier {}; // src: server.dll:0x267950
class CDAC_Modifier_Skadi_SlowOLD : public CDAC_Modifier {}; // src: server.dll:0x267a90
class CDAC_Modifier_SkadiOLD : public CDAC_Modifier {}; // src: server.dll:0x267bd0
class CDAC_Modifier_RadianceOld_Debuff : public CDAC_Modifier {}; // src: server.dll:0x267d30
class CDAC_Modifier_RadianceOld : public CDAC_Modifier {}; // src: server.dll:0x267e70
class CDAC_Modifier_Daedalus : public CDAC_Modifier {}; // src: server.dll:0x267fb0
class CDAC_Modifier_BlackKingBar_ImmuneOLD : public CDAC_Modifier {}; // src: server.dll:0x2680f0
class CDAC_Modifier_AssaultCuirassDebuff : public CDAC_Modifier {}; // src: server.dll:0x268230
class CDAC_Modifier_AssaultCuirassDebuffAura : public CDAC_Modifier {}; // src: server.dll:0x268370
class CDAC_Modifier_AssaultCuirassBuff : public CDAC_Modifier {}; // src: server.dll:0x2684b0
class CDAC_Modifier_AssaultCuirassBuffAura : public CDAC_Modifier {}; // src: server.dll:0x2685f0
class CDAC_Modifier_AssaultCuirass : public CDAC_Modifier {}; // src: server.dll:0x268730
class CDAC_Modifier_DivineRapierOld : public CDAC_Modifier {}; // src: server.dll:0x268870
class CDAC_Modifier_HeartOfTarrasqueOld : public CDAC_Modifier {}; // src: server.dll:0x2689b0
class CDAC_Modifier_RefresherOrbOLD : public CDAC_Modifier {}; // src: server.dll:0x268af0
class DAC_Modifier_MaelstromChainOld : public CDAC_Modifier {}; // src: server.dll:0x268c30
class CDAC_Modifier_MaelstromOld : public CDAC_Modifier {}; // src: server.dll:0x268d90
class CDAC_Modifier_SacredRelic : public CDAC_Modifier {}; // src: server.dll:0x268f30
class CDAC_Modifier_BattleFuryOLD : public CDAC_Modifier {}; // src: server.dll:0x269070
class CDAC_Modifier_BladeMailOld : public CDAC_Modifier {}; // src: server.dll:0x2691b0
class CDAC_Modifier_MaskOfMadnessOld : public CDAC_Modifier {}; // src: server.dll:0x2692f0
class CDAC_Modifier_Cloak : public CDAC_Modifier {}; // src: server.dll:0x269430
class CDAC_Modifier_VitalityBoosterOld : public CDAC_Modifier {}; // src: server.dll:0x269570
class CDAC_Modifier_OctarineFragment : public CDAC_Modifier {}; // src: server.dll:0x2696b0
class CDAC_Modifier_TranquilBoots : public CDAC_Modifier {}; // src: server.dll:0x2697f0
class CDAC_Modifier_ManaSponge : public CDAC_Modifier {}; // src: server.dll:0x269930
class CDAC_Modifier_VoidStoneOld : public CDAC_Modifier {}; // src: server.dll:0x269a70
class CDAC_Modifier_BloodboundHat : public CDAC_Modifier {}; // src: server.dll:0x269bb0
class CDAC_Modifier_ClaymoreOld : public CDAC_Modifier {}; // src: server.dll:0x269cf0
class CDAC_Modifier_ChainmailBuff : public CDAC_Modifier {}; // src: server.dll:0x269e30
class CDAC_Modifier_ChainmailBuffAura : public CDAC_Modifier {}; // src: server.dll:0x269f70
class CDAC_Modifier_ChainMail : public CDAC_Modifier {}; // src: server.dll:0x26a0b0
class CDAC_Modifier_Butterfly : public CDAC_Modifier {}; // src: server.dll:0x26a1f0
class CDAC_Modifier_BruteHat : public CDAC_Modifier {}; // src: server.dll:0x26a330
class CDAC_Modifier_Bloodthorn_Debuff : public CDAC_Modifier {}; // src: server.dll:0x26a470
class CDOTA_Modifier_Bloodthorn : public CDAC_Modifier {}; // src: server.dll:0x26a5d0
class CDAC_Modifier_BlinkDaggerCrit : public CDAC_Modifier {}; // src: server.dll:0x26a710
class CDAC_Modifier_BladeMail : public CDAC_Modifier {}; // src: server.dll:0x26a850
class CDAC_Modifier_OrbOfVenom_Dot : public CDAC_Modifier {}; // src: server.dll:0x27e740
class CDAC_Modifier_OrbOfVenom : public CDAC_Modifier {}; // src: server.dll:0x27e880
class CDAC_Modifier_OctarineEssence_Shield : public CDAC_Modifier {}; // src: server.dll:0x27e9c0
class CDAC_Modifier_OctarineEssence : public CDAC_Modifier {}; // src: server.dll:0x27eb00
class CDAC_Modifier_NecronomiconSummon : public CDAC_Modifier {}; // src: server.dll:0x27ec40
class CDAC_Modifier_Necronomicon : public CDAC_Modifier {}; // src: server.dll:0x27ede0
class CDAC_Modifier_MoonShard : public CDAC_Modifier {}; // src: server.dll:0x27ef40
class CDAC_Modifier_MonkeyKingBar : public CDAC_Modifier {}; // src: server.dll:0x27f090
class CDAC_Modifier_Mekansm_Shield_Buff : public CDAC_Modifier {}; // src: server.dll:0x27f1d0
class CDAC_Modifier_Mekansm_Aspd_Buff : public CDAC_Modifier {}; // src: server.dll:0x27f320
class CDAC_Modifier_MaskOfMadness : public CDAC_Modifier {}; // src: server.dll:0x27f460
class CDAC_Modifier_MaskOfDeathBuff : public CDAC_Modifier {}; // src: server.dll:0x27f5a0
class CDAC_Modifier_MaskOfDeath : public CDAC_Modifier {}; // src: server.dll:0x27f6f0
class CDAC_Modifier_MangoTree_DisableHealing : public CDAC_Modifier {}; // src: server.dll:0x27f830
class CDAC_Modifier_Mango : public CDAC_Modifier {}; // src: server.dll:0x27f970
class CDAC_Modifier_Maelstrom_Rot1 : public CDAC_Modifier {}; // src: server.dll:0x27fad0
class DAC_Modifier_MaelstromChain : public CDAC_Modifier {}; // src: server.dll:0x27fc70
class CDAC_Modifier_Maelstrom : public CDAC_Modifier {}; // src: server.dll:0x27fe00
class CDAC_Modifier_Kaya : public CDAC_Modifier {}; // src: server.dll:0x27ffa0
class CDAC_Modifier_HuntingHat : public CDAC_Modifier {}; // src: server.dll:0x2800f0
class CDAC_Modifier_HornOfTheAlpha_Summon : public CDAC_Modifier {}; // src: server.dll:0x280230
class CDAC_Modifier_HornOfTheAlpha : public CDAC_Modifier {}; // src: server.dll:0x280370
class CDAC_Modifier_Hood_Of_Defiance_Rot1 : public CDAC_Modifier {}; // src: server.dll:0x2804c0
class CDAC_Modifier_HoodOfDefianceDebuff : public CDAC_Modifier {}; // src: server.dll:0x280600
class CDAC_Modifier_HoodOfDefianceDebuffAura : public CDAC_Modifier {}; // src: server.dll:0x280740
class CDAC_Modifier_Hood_Of_Defiance : public CDAC_Modifier {}; // src: server.dll:0x280880
class CDAC_Modifier_HeavensHalberd_Debuff : public CDAC_Modifier {}; // src: server.dll:0x2809c0
class CDAC_Modifier_HeavensHalberd : public CDAC_Modifier {}; // src: server.dll:0x280b00
class CDAC_Modifier_HeartOfTarrasque : public CDAC_Modifier {}; // src: server.dll:0x280c40
class CDAC_Modifier_HealingAura_Buff : public CDAC_Modifier {}; // src: server.dll:0x280d80
class CDAC_Modifier_HealingAura_PFX : public CDAC_Modifier {}; // src: server.dll:0x280ec0
class CDAC_Modifier_HealingAura : public CDAC_Modifier {}; // src: server.dll:0x281000
class CDAC_Modifier_Headdress_Rot1 : public CDAC_Modifier {}; // src: server.dll:0x281140
class CDAC_Modifier_HeaddressBuff : public CDAC_Modifier {}; // src: server.dll:0x281280
class CDAC_Modifier_HeaddressBuffAura : public CDAC_Modifier {}; // src: server.dll:0x2813c0
class CDAC_Modifier_Headdress : public CDAC_Modifier {}; // src: server.dll:0x281500
class CDAC_Modifier_Hand_Of_Midas : public CDAC_Modifier {}; // src: server.dll:0x281650
class CDAC_Modifier_Zombie_Tag : public CDAC_Modifier {}; // src: server.dll:0x293d10
class CDAC_Modifier_Tombstone_PFX : public CDAC_Modifier {}; // src: server.dll:0x293e50
class CDAC_Modifier_RaiseZombiesBuff : public CDAC_Modifier {}; // src: server.dll:0x293f90
class CDAC_Modifier_RaiseZombiesAura : public CDAC_Modifier {}; // src: server.dll:0x2940d0
class CDAC_Modifier_TargetDummy_DisableHealing : public CDAC_Modifier {}; // src: server.dll:0x294210
class CDAC_Modifier_TargetDummyTaunt : public CDAC_Modifier {}; // src: server.dll:0x294350
class CDAC_Modifier_TankBuster : public CDAC_Modifier {}; // src: server.dll:0x294490
class CDAC_Modifier_SuperAttackSpeed : public CDAC_Modifier {}; // src: server.dll:0x2945d0
class CDAC_Modifier_Talisman_of_Evasion : public CDAC_Modifier {}; // src: server.dll:0x294710
class CDAC_Modifier_SwordsmanHat : public CDAC_Modifier {}; // src: server.dll:0x294850
class CDAC_Modifier_StonehallPike : public CDAC_Modifier {}; // src: server.dll:0x294990
class CDAC_Modifier_StonehallCloak : public CDAC_Modifier {}; // src: server.dll:0x294ad0
class CDAC_Modifier_Skadi_Disarm : public CDAC_Modifier {}; // src: server.dll:0x294c20
class CDAC_Modifier_Skadi_Slow : public CDAC_Modifier {}; // src: server.dll:0x294d60
class CDAC_Modifier_Skadi : public CDAC_Modifier {}; // src: server.dll:0x294ea0
class CDOTA_Modifier_CantTargetCaster : public CDAC_Modifier {}; // src: server.dll:0x295000
class CDAC_Modifier_SilverEdge : public CDAC_Modifier {}; // src: server.dll:0x295140
class CDAC_Modifier_Item_ShivasGuard_Armor_Buff : public CDAC_Modifier {}; // src: server.dll:0x295280
class CDAC_Modifier_Item_ShivasGuard_Blast_Debuff : public CDAC_Modifier {}; // src: server.dll:0x2953c0
class CDAC_Modifier_ShivasGuard_Blast : public CDAC_Modifier {}; // src: server.dll:0x295500
class CDAC_Modifier_ShivasGuard : public CDAC_Modifier {}; // src: server.dll:0x295660
class CDAC_Modifier_SheepStick_Taunt : public CDAC_Modifier {}; // src: server.dll:0x2957a0
class CDAC_Modifier_SheepStick_Debuff : public CDAC_Modifier {}; // src: server.dll:0x2958e0
class CDAC_Modifier_Sheepstick : public CDAC_Modifier {}; // src: server.dll:0x295a20
class CDAC_Modifier_Satanic_LifeSteal : public CDAC_Modifier {}; // src: server.dll:0x295b60
class CDAC_Modifier_Satanic : public CDAC_Modifier {}; // src: server.dll:0x295ca0
class CDAC_Modifier_RefresherOrb : public CDAC_Modifier {}; // src: server.dll:0x295df0
class CDAC_Modifier_Radiance_Debuff : public CDAC_Modifier {}; // src: server.dll:0x295f40
class CDAC_Modifier_Radiance : public CDAC_Modifier {}; // src: server.dll:0x296080
class CDAC_Modifier_QuellingBlade : public CDAC_Modifier {}; // src: server.dll:0x2961c0
class CDAC_Modifier_PoisonerHat : public CDAC_Modifier {}; // src: server.dll:0x296310
class CDAC_Modifier_Pipe_Barrier : public CDAC_Modifier {}; // src: server.dll:0x296450
class CDAC_Modifier_Pipe : public CDAC_Modifier {}; // src: server.dll:0x296590
class CDAC_Modifier_PaladinSword_HealingAmp : public CDAC_Modifier {}; // src: server.dll:0x2966d0
class CDAC_Modifier_PaladinSword : public CDAC_Modifier {}; // src: server.dll:0x296810
class CDAC_Modifier_SpiderlingDeath : public CDAC_Modifier {}; // src: server.dll:0x2d38d0
class CDAC_Modifier_WispDeath : public CDAC_Modifier {}; // src: server.dll:0x2d3a10
class CDAC_Modifier_MangoTreeDeath : public CDAC_Modifier {}; // src: server.dll:0x2d3b50
class CDAC_Modifier_SerpentWardDeath : public CDAC_Modifier {}; // src: server.dll:0x2d3c90
class CDAC_Modifier_LinaDeath : public CDAC_Modifier {}; // src: server.dll:0x2d3dd0
class CDAC_Modifier_CrystalMaidenDeath : public CDAC_Modifier {}; // src: server.dll:0x2d3f10
class CDAC_Modifier_GenericInvisibility : public CDAC_Modifier {}; // src: server.dll:0x2d4050
class CDAC_Modifier_WalkBackTeleport : public CDAC_Modifier {}; // src: server.dll:0x2d4190
class CDAC_Modifier_BloodSeeker_Movement : public CDAC_Modifier {}; // src: server.dll:0x2d42e0
class CDAC_Modifier_Phased_Movement : public CDAC_Modifier {}; // src: server.dll:0x2d4430
class CDAC_Modifier_PrestigeDamage : public CDAC_Modifier {}; // src: server.dll:0x2d4570
class CDAC_Modifier_GlobalUnitChanges : public CDAC_Modifier {}; // src: server.dll:0x2d46b0
class CDAC_Modifier_UnderlordExtraHype : public CDAC_Modifier {}; // src: server.dll:0x2d4850
class CDAC_Modifier_UnderlordEmpowerAnimation : public CDAC_Modifier {}; // src: server.dll:0x2d4990
class CDAC_Modifier_UnderlordPassive : public CDAC_Modifier {}; // src: server.dll:0x2d4ad0
class CDAC_Modifier_WillBeMotionControlled : public CDAC_Modifier {}; // src: server.dll:0x2d4e20
class CDAC_Modifier_Poison : public CDAC_Modifier {}; // src: server.dll:0x2d4f60
class CDAC_Modifier_BonusHP : public CDAC_Modifier {}; // src: server.dll:0x2d50b0
class CDAC_Modifier_Weaken : public CDAC_Modifier {}; // src: server.dll:0x2d51f0
class CDAC_Modifier_Generic_ForceAttackTarget : public CDAC_Modifier {}; // src: server.dll:0x2d5330
class CDAC_Modifier_Break : public CDAC_Modifier {}; // src: server.dll:0x2d5470
class CDAC_Modifier_Root : public CDAC_Modifier {}; // src: server.dll:0x2d55b0
class CDAC_Modifier_OnFire : public CDAC_Modifier {}; // src: server.dll:0x2d56f0
class CDAC_Modifier_NeutralBuff : public CDAC_Modifier {}; // src: server.dll:0x2d5840
class CDAC_Modifier_Untargettable : public CDAC_Modifier {}; // src: server.dll:0x2d5980
class CDAC_Modifier__BonusManaPerHit : public CDAC_Modifier {}; // src: server.dll:0x2d5ac0
class CDAC_Modifier_UpgradedRank : public CDAC_Modifier {}; // src: server.dll:0x2d5c00
class CDAC_Modifier_VigilantTarget : public CDAC_Modifier {}; // src: server.dll:0x2d5d40
class CDAC_Modifier_DwarfTarget : public CDAC_Modifier {}; // src: server.dll:0x2d5e80
class CDAC_Modifier_Tutorial_Buff : public CDAC_Modifier {}; // src: server.dll:0x2d5fc0
class CDAC_Modifier_Add_ManaPerDamage : public CDAC_Modifier {}; // src: server.dll:0x2d6100
class CDAC_Modifier_Add_AttackDamage : public CDAC_Modifier {}; // src: server.dll:0x2d6240
class CDAC_Modifier_Disarmed : public CDAC_Modifier {}; // src: server.dll:0x2d6380
class CDAC_Modifier_Silence : public CDAC_Modifier {}; // src: server.dll:0x2d64c0
class CDAC_Modifier_Stunned : public CDAC_Modifier {}; // src: server.dll:0x2d6600
class CDAC_Modifier_WitlessShako : public CDAC_Modifier {}; // src: server.dll:0x2d6750
class CDAC_Modifier_VoidStone : public CDAC_Modifier {}; // src: server.dll:0x2d6890
class CDAC_Modifier_VladmirsOffering_Buff : public CDAC_Modifier {}; // src: server.dll:0x2d69d0
class CDAC_Modifier_VladmirsOffering : public CDAC_Modifier {}; // src: server.dll:0x2d6b10
class CDAC_Modifier_VitalityBooster_Rot1 : public CDAC_Modifier {}; // src: server.dll:0x2d6c50
class CDAC_Modifier_VitalityBooster : public CDAC_Modifier {}; // src: server.dll:0x2d6d90
class CDAC_Modifier_VestureZombieNeverDie : public CDAC_Modifier {}; // src: server.dll:0x2d6ee0
class CDAC_Modifier_VestureOfTheTyrant_Ally : public CDAC_Modifier {}; // src: server.dll:0x2d7020
class CDAC_Modifier_VestureOfTheTyrant : public CDAC_Modifier {}; // src: server.dll:0x2d7160
class CDAC_Modifier_Vanguard : public CDAC_Modifier {}; // src: server.dll:0x2d72a0
class CDAC_Modifier_Anessix_AbsoluteUnit : public CDAC_Modifier {}; // src: server.dll:0x362c30
class CDAC_Modifier_Anessix_HellInACell : public CDAC_Modifier {}; // src: server.dll:0x362d70
class CDAC_Modifier_Anessix_EnthrallSpawn : public CDAC_Modifier {}; // src: server.dll:0x362eb0
class CDAC_Modifier_Anessix_EnthrallTarget : public CDAC_Modifier {}; // src: server.dll:0x362ff0
class CDAC_Modifier_Anessix_EnthrallTargeting : public CDAC_Modifier {}; // src: server.dll:0x363140
class CDAC_Modifier_AnessixMartyrsBoon : public CDAC_Modifier {}; // src: server.dll:0x3632a0
class CDAC_Modifier_Anessix_PurePain_AttackSpeed : public CDAC_Modifier {}; // src: server.dll:0x3633f0
class CDAC_Modifier_PurePainExtraArmor : public CDAC_Modifier {}; // src: server.dll:0x363540
class CDAC_Modifier_Anessix_PurePain : public CDAC_Modifier {}; // src: server.dll:0x363690
class CDAC_Modifier_Anessix_DemonicRage : public CDAC_Modifier {}; // src: server.dll:0x3637f0
class CDAC_Modifier_Anessix_DemonicBreakAttack : public CDAC_Modifier {}; // src: server.dll:0x363930
class CDAC_Modifier_Anessix_Revenge : public CDAC_Modifier {}; // src: server.dll:0x363a70
class CDAC_Modifier_Anessix_DemonicBoost : public CDAC_Modifier {}; // src: server.dll:0x363bb0
class CDAC_Modifier_Anessix_ArcherPassive : public CDAC_Modifier {}; // src: server.dll:0x363cf0
class CDAC_Modifier_DemonSummon : public CDAC_Modifier {}; // src: server.dll:0x363e30
class CDAC_Modifier_DemonWarriorBash : public CDAC_Modifier {}; // src: server.dll:0x363fd0
class CDAC_Modifier_DemonWarriorProtect_Buff : public CDAC_Modifier {}; // src: server.dll:0x364110
class CDAC_Modifier_DemonWarriorProtect_Aura : public CDAC_Modifier {}; // src: server.dll:0x364250
class CDAC_Modifier_Anessix_CompanionPassive : public CDAC_Modifier {}; // src: server.dll:0x364390
class CDAC_Modifier_Anessix_Passive : public CDAC_Modifier {}; // src: server.dll:0x3644d0
class CDAC_Modifier_TeamHealsFromEnemyBurn : public CDAC_Modifier {}; // src: server.dll:0x364690
class CDAC_Modifier_Cinderwall_Aura : public CDAC_Modifier {}; // src: server.dll:0x3647d0
class CDAC_Modifier_EnemyOnFireMySide : public CDAC_Modifier {}; // src: server.dll:0x364910
class CDAC_Modifier_FastCastTime : public CDAC_Modifier {}; // src: server.dll:0x364a50
class CDAC_Modifier_RapidFire : public CDAC_Modifier {}; // src: server.dll:0x364b90
class CDAC_Modifier_AwayTeam : public CDAC_Modifier {}; // src: server.dll:0x364cd0
class CDAC_Modifier_OnFireSilencedTalent : public CDAC_Modifier {}; // src: server.dll:0x364e10
class CDAC_Modifier_SuperChargedTalent : public CDAC_Modifier {}; // src: server.dll:0x364f50
class CDAC_Modifier_ManaExplodeTalent : public CDAC_Modifier {}; // src: server.dll:0x365090
class CDAC_Modifier_CriticalResponse_Buff : public CDAC_Modifier {}; // src: server.dll:0x3651d0
class CDAC_Modifier_CriticalResponse : public CDAC_Modifier {}; // src: server.dll:0x365310
class CDAC_Modifier_PositiveFeedback : public CDAC_Modifier {}; // src: server.dll:0x365450
class CDAC_Modifier_LightningRound : public CDAC_Modifier {}; // src: server.dll:0x3655a0
class CDAC_Modifier_IgniteOnCrit : public CDAC_Modifier {}; // src: server.dll:0x365760
class CDAC_Modifier_AttackSpeedSilenceBonus : public CDAC_Modifier {}; // src: server.dll:0x365910
class CDAC_Modifier_DontSufferAlone : public CDAC_Modifier {}; // src: server.dll:0x365b40
class CDAC_Modifier_CorrosiveRain : public CDAC_Modifier {}; // src: server.dll:0x365c90
class CDAC_Modifier_InfernalImmunity : public CDAC_Modifier {}; // src: server.dll:0x365dd0
class CDAC_Modifier_SpookyScary_Break : public CDAC_Modifier {}; // src: server.dll:0x365f10
class CDAC_Modifier_SpookyScary : public CDAC_Modifier {}; // src: server.dll:0x366050
class CDAC_Modifier_WildRumpus : public CDAC_Modifier {}; // src: server.dll:0x366290
class CDAC_Modifier_Talent_BegBorrowHeal : public CDAC_Modifier {}; // src: server.dll:0x3663e0
class CDAC_Modifier_EnthrallVictim : public CDAC_Modifier {}; // src: server.dll:0x366520
class CDAC_Modifier_EnthrallTrigger : public CDAC_Modifier {}; // src: server.dll:0x366670
class CDAC_Modifier_AsAboveSoBelow : public CDAC_Modifier {}; // src: server.dll:0x366820
class CDAC_Modifier_MartyrsBoon : public CDAC_Modifier {}; // src: server.dll:0x366960
class CDAC_Modifier_AnessixsGift : public CDAC_Modifier {}; // src: server.dll:0x366b10
class CDAC_Modifier_TalentDawningRistul : public CDAC_Modifier {}; // src: server.dll:0x366cc0
class CDAC_Modifier_TalentSpeedyBlueBar : public CDAC_Modifier {}; // src: server.dll:0x366e00
class CDAC_Modifier_TalentFrontlineArmor : public CDAC_Modifier {}; // src: server.dll:0x366f40
class CDAC_Modifier_Synergy_Magus : public CDAC_Modifier {}; // src: server.dll:0x367520
class CDAC_Modifier_Synergy_Rogue : public CDAC_Modifier {}; // src: server.dll:0x3677f0
class CDAC_Modifier_Synergy_Swordsman : public CDAC_Modifier {}; // src: server.dll:0x367960
class CDAC_Modifier_Synergy_Wild : public CDAC_Modifier {}; // src: server.dll:0x367ac0
class CDAC_Modifier_Synergy_Fallen : public CDAC_Modifier {}; // src: server.dll:0x367c30
class CDAC_Modifier_Synergy_Void : public CDAC_Modifier {}; // src: server.dll:0x367cc0
class CDAC_Modifier_Synergy_Vigilant : public CDAC_Modifier {}; // src: server.dll:0x367d20
class CDAC_Modifier_Synergy_Summoner_Buff : public CDAC_Modifier {}; // src: server.dll:0x367e90
class CDAC_Modifier_Synergy_Summoner : public CDAC_Modifier {}; // src: server.dll:0x367fd0
class CDAC_Modifier_Synergy_Champion : public CDAC_Modifier {}; // src: server.dll:0x368130
class CDAC_Modifier_Synergy_SpiritBrother : public CDAC_Modifier {}; // src: server.dll:0x3682a0
class CDAC_Modifier_Synergy_Healer : public CDAC_Modifier {}; // src: server.dll:0x368460
class CDAC_Modifier_Synergy_Brutal : public CDAC_Modifier {}; // src: server.dll:0x3685c0
class CDAC_Modifier_Synergy_Insect : public CDAC_Modifier {}; // src: server.dll:0x368750
class CDAC_Modifier_Synergy_Dwarf : public CDAC_Modifier {}; // src: server.dll:0x3687b0
class CDAC_Modifier_Synergy_Warrior : public CDAC_Modifier {}; // src: server.dll:0x3688f0
class CDAC_Modifier_Synergy_Warlock : public CDAC_Modifier {}; // src: server.dll:0x368a50
class CDAC_Modifier_Synergy_Shaman_Old : public CDAC_Modifier {}; // src: server.dll:0x368bc0
class CDAC_Modifier_Synergy_Shaman_Voodoo : public CDAC_Modifier {}; // src: server.dll:0x368d20
class CDAC_Modifier_Synergy_Shaman : public CDAC_Modifier {}; // src: server.dll:0x368e60
class CDAC_Modifier_Synergy_Inventor : public CDAC_Modifier {}; // src: server.dll:0x368fe0
class CDAC_Modifier_Synergy_Mech : public CDAC_Modifier {}; // src: server.dll:0x369160
class CDAC_Modifier_Synergy_Mage_Debuff : public CDAC_Modifier {}; // src: server.dll:0x3692c0
class CDAC_Modifier_Synergy_Knight_Buff : public CDAC_Modifier {}; // src: server.dll:0x369420
class CDAC_Modifier_Synergy_Knight : public CDAC_Modifier {}; // src: server.dll:0x369560
class CDAC_Modifier_Synergy_Hunter : public CDAC_Modifier {}; // src: server.dll:0x3695c0
class CDAC_Modifier_Synergy_Druid : public CDAC_Modifier {}; // src: server.dll:0x369740
class CDAC_Modifier_Demon_Hunter_Demon_Self_Buff : public CDAC_Modifier {}; // src: server.dll:0x369880
class CDAC_Modifier_Synergy_DemonHunter_DisableDemons : public CDAC_Modifier {}; // src: server.dll:0x3699e0
class CDAC_Modifier_Synergy_DemonHunter_DemonBuff : public CDAC_Modifier {}; // src: server.dll:0x369b20
class CDAC_Modifier_Synergy_DemonHunter : public CDAC_Modifier {}; // src: server.dll:0x369c80
class CDAC_Modifier_Synergy_Assassin : public CDAC_Modifier {}; // src: server.dll:0x369df0
class CDAC_Modifier_Synergy_Satyr : public CDAC_Modifier {}; // src: server.dll:0x369e50
class CDAC_Modifier_Synergy_Undead_Debuff : public CDAC_Modifier {}; // src: server.dll:0x369f90
class CDAC_Modifier_Synergy_Troll : public CDAC_Modifier {}; // src: server.dll:0x36a0f0
class CDAC_Modifier_Synergy_Brawny : public CDAC_Modifier {}; // src: server.dll:0x36a260
class CDAC_Modifier_Synergy_Orc : public CDAC_Modifier {}; // src: server.dll:0x36a3d0
class CDAC_Modifier_Synergy_Ogre : public CDAC_Modifier {}; // src: server.dll:0x36a530
class CDAC_Modifier_Synergy_Naga : public CDAC_Modifier {}; // src: server.dll:0x36a690
class CDAC_Modifier_Synergy_Human_Silence : public CDAC_Modifier {}; // src: server.dll:0x36a7f0
class CDAC_Modifier_Synergy_Human : public CDAC_Modifier {}; // src: server.dll:0x36a930
class CDAC_Modifier_Synergy_Goblin : public CDAC_Modifier {}; // src: server.dll:0x36aa90
class CDAC_Modifier_Synergy_Elf_Buff : public CDAC_Modifier {}; // src: server.dll:0x36ac30
class CDAC_Modifier_Synergy_Elf : public CDAC_Modifier {}; // src: server.dll:0x36ad70
class CDAC_Modifier_Synergy_Primordial : public CDAC_Modifier {}; // src: server.dll:0x36af00
class CDAC_Modifier_Synergy_Element : public CDAC_Modifier {}; // src: server.dll:0x36b080
class CDAC_Modifier_Synergy_Dragon : public CDAC_Modifier {}; // src: server.dll:0x36b1f0
class CDAC_Modifier_Synergy_MegaDemon : public CDAC_Modifier {}; // src: server.dll:0x36b330
class CDAC_Modifier_Synergy_Demon : public CDAC_Modifier {}; // src: server.dll:0x36b490
class CDAC_Modifier_Synergy_Savage : public CDAC_Modifier {}; // src: server.dll:0x36b620
class CDAC_Modifier_Synergy_Beast : public CDAC_Modifier {}; // src: server.dll:0x36b780
class CDAC_Modifier_WildSummon : public CDAC_Modifier {}; // src: server.dll:0x36b8e0
class CDAC_Modifier_Synergy_Fallen_DamageBuff : public CDAC_Modifier {}; // src: server.dll:0x36ba20
class CDAC_Modifier_Synergy_Fallen_FX : public CDAC_Modifier {}; // src: server.dll:0x36bb60
class CDAC_Modifier_SpiritBrother_OutsideTheTriangleSlow : public CDAC_Modifier {}; // src: server.dll:0x36bca0
class CDAC_Modifier_SpiritBrother_TriangleAttack : public CDAC_Modifier {}; // src: server.dll:0x36bde0
class CDAC_Modifier_SpiritBrother_JumpForTriangleAttack : public CDAC_Modifier {}; // src: server.dll:0x36bf30
class CDAC_Modifier_Brutalized : public CDAC_Modifier {}; // src: server.dll:0x36c070
class CDAC_Modifier_Inventor_Delayed_Explosion : public CDAC_Modifier {}; // src: server.dll:0x36c1b0
class CDAC_Modifier_Primordial_Slow : public CDAC_Modifier {}; // src: server.dll:0x36c2f0
class CDAC_Modifier_Primordial_Malefice_Killer : public CDAC_Modifier {}; // src: server.dll:0x36c430
class CDAC_Modifier_AssassinWound : public CDAC_Modifier {}; // src: server.dll:0x36c570
class CDAC_Modifier_DemonSilence : public CDAC_Modifier {}; // src: server.dll:0x36c6b0
class CDAC_Modifier_OgreEnrage : public CDAC_Modifier {}; // src: server.dll:0x36c7f0
class CDAC_Modifier_WarlockSynergySpiritLink : public CDAC_Modifier {}; // src: server.dll:0x36c930
class CDAC_Modifier_WildAlliance_Wrath : public CDAC_Modifier {}; // src: server.dll:0x36e390
class CDAC_Modifier_WildAlliance_SpiritLink : public CDAC_Modifier {}; // src: server.dll:0x36e4d0
class CDAC_Modifier_WildAlliance_Roar_Buff : public CDAC_Modifier {}; // src: server.dll:0x36e630
class CDAC_Modifier_WildAlliance_Roar : public CDAC_Modifier {}; // src: server.dll:0x36e770
class CDAC_Modifier_WildAlliance_Inspire_Buff : public CDAC_Modifier {}; // src: server.dll:0x36e8b0
class CDAC_Modifier_WildAlliance_Inspire : public CDAC_Modifier {}; // src: server.dll:0x36e9f0
class CDAC_Modifier_WildAlliance_Push : public CDAC_Modifier {}; // src: server.dll:0x36eb30
class CDAC_Modifier_WildAlliance_Untouchable : public CDAC_Modifier {}; // src: server.dll:0x36ec70
class CDAC_Modifier_WildAlliance_Bonus : public CDAC_Modifier {}; // src: server.dll:0x36edb0
class CDAC_Modifier_Evasion : public CDAC_Modifier {}; // src: server.dll:0x36ef00
class CDAC_Modifier_CriticalStrike : public CDAC_Modifier {}; // src: server.dll:0x36f040
class CDAC_Modifier_Alchemist_ChemicalRage : public CDAC_Modifier {}; // src: server.dll:0x36f180
class CDAC_Modifier_Alchemist_ChemicalRageTransform : public CDAC_Modifier {}; // src: server.dll:0x36f2c0
class CDAC_Modifier_Alchemist_3star : public CDAC_Modifier {}; // src: server.dll:0x36f400
class CDAC_Modifier_Kunkka_Tidebringer : public CDAC_Modifier {}; // src: server.dll:0x36f540
class CDAC_Modifier_Kunkka_3star : public CDAC_Modifier {}; // src: server.dll:0x36f690
class CDAC_Modifier_BountyHunter_3star : public CDAC_Modifier {}; // src: server.dll:0x36f7e0
class CDAC_Modifier_Enchantress_Untouchable_Slow : public CDAC_Modifier {}; // src: server.dll:0x36f920
class CDAC_Modifier_Enchantress_3star : public CDAC_Modifier {}; // src: server.dll:0x36fa60
class CDAC_Modifier_Spectre_3star_Trigger : public CDAC_Modifier {}; // src: server.dll:0x36fba0
class CDAC_Modifier_Spectre_3star : public CDAC_Modifier {}; // src: server.dll:0x36fce0
class CDAC_Modifier_Spectre_SpectralDagger_Slow : public CDAC_Modifier {}; // src: server.dll:0x36fe20
class CDAC_Modifier_Spectre_SpectralDagger_Buff : public CDAC_Modifier {}; // src: server.dll:0x36ff60
class CDAC_Modifier_Spectre_SpectralDagger : public CDAC_Modifier {}; // src: server.dll:0x3700a0
class CDAC_Modifier_Pangolier_ShieldCrash_Targeting : public CDAC_Modifier {}; // src: server.dll:0x3701e0
class CDAC_Modifier_Pangolier_ShieldCrash_Buff : public CDAC_Modifier {}; // src: server.dll:0x370330
class CDAC_Modifier_Pangolier_ShieldCrashJump : public CDAC_Modifier {}; // src: server.dll:0x370480
class CDAC_Modifier_Lich_FrostShield_Slow : public CDAC_Modifier {}; // src: server.dll:0x3705d0
class CDAC_Modifier_Lich_FrostShield : public CDAC_Modifier {}; // src: server.dll:0x370710
class CDAC_Modifier_Rubick_SpellSteal : public CDAC_Modifier {}; // src: server.dll:0x370850
class CDAC_Modifier_Rubick_FadeBolt_Debuff : public CDAC_Modifier {}; // src: server.dll:0x370a00
class CDAC_Modifier_Rubick_FadeBolt : public CDAC_Modifier {}; // src: server.dll:0x370b40
class CDAC_Modifier_WraithKing_WraithBlast : public CDAC_Modifier {}; // src: server.dll:0x370ca0
class CDAC_Modifier_Meepo_Clone : public CDAC_Modifier {}; // src: server.dll:0x370de0
class CDAC_Modifier_Meepo_DividedWeStand : public CDAC_Modifier {}; // src: server.dll:0x370f20
class CDAC_Modifier_Meepo_Poof_Teleport : public CDAC_Modifier {}; // src: server.dll:0x371060
class CDAC_Modifier_Meepo_Poof_Channel : public CDAC_Modifier {}; // src: server.dll:0x3711a0
class CDAC_Modifier_SpiritBreaker_3star : public CDAC_Modifier {}; // src: server.dll:0x3712e0
class CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_TargetBounce : public CDAC_Modifier {}; // src: server.dll:0x371420
class CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_Bounce : public CDAC_Modifier {}; // src: server.dll:0x371570
class CDAC_Modifier_SpiritBreaker_ChargeOfDarkness : public CDAC_Modifier {}; // src: server.dll:0x3716c0
class CDAC_Modifier_Death_Prophet_Exorcism_Spirit_Death : public CDAC_Modifier {}; // src: server.dll:0x371810
class CDAC_Modifier_Death_Prophet_Exorcism_Spirit : public CDAC_Modifier {}; // src: server.dll:0x371950
class CDAC_Modifier_DeathProphet_Exorcism : public CDAC_Modifier {}; // src: server.dll:0x371a90
class CDAC_Modifier_VengefulSpirit_3star : public CDAC_Modifier {}; // src: server.dll:0x371c50
class CDAC_Modifier_VengefulSpirit_WaveOfTerror : public CDAC_Modifier {}; // src: server.dll:0x371d90
class CDAC_Modifier_Puzzle_KillXUnitsWinCondition : public CDAC_Modifier {}; // src: server.dll:0x371ed0
class CDAC_Modifier_Puzzle_KillUnitWinConditionAny : public CDAC_Modifier {}; // src: server.dll:0x372010
class CDAC_Modifier_Puzzle_NoOtherKillerWinCondition : public CDAC_Modifier {}; // src: server.dll:0x372150
class CDAC_Modifier_Puzzle_Axezilla : public CDAC_Modifier {}; // src: server.dll:0x372290
class CDAC_Modifier_PuzzleInvulnerable : public CDAC_Modifier {}; // src: server.dll:0x3723d0
class CDAC_Modifier_Puzzle_ForceKillCount : public CDAC_Modifier {}; // src: server.dll:0x372510
class CDAC_Modifier_PuzzleForceBigTimeContract : public CDAC_Modifier {}; // src: server.dll:0x372650
class CDAC_Modifier_Puzzle_KillUnitWinCondition : public CDAC_Modifier {}; // src: server.dll:0x3727a0
class CDAC_Modifier_Underlord_HPDrain : public CDAC_Modifier {}; // src: server.dll:0x39f700
class CDAC_Modifier_Jull_HappyHour : public CDAC_Modifier {}; // src: server.dll:0x39f840
class CDAC_Modifier_Jull_BarrelsOfFunDebuff : public CDAC_Modifier {}; // src: server.dll:0x39f9b0
class CDAC_Modifier_Jull_BarrelsOfFunBuff : public CDAC_Modifier {}; // src: server.dll:0x39fb00
class CDAC_Modifier_Jull_Punchtron_Knockback : public CDAC_Modifier {}; // src: server.dll:0x39fc50
class CDAC_Modifier_Jull_BeeftronMiss : public CDAC_Modifier {}; // src: server.dll:0x39fda0
class CDAC_Modifier_Jull_BeeftronDot : public CDAC_Modifier {}; // src: server.dll:0x39fee0
class CDAC_Modifier_Jull_BeeftronDamageReduction : public CDAC_Modifier {}; // src: server.dll:0x3a0020
class CDAC_Modifier_Jull_RowArmor : public CDAC_Modifier {}; // src: server.dll:0x3a0160
class CDAC_Modifier_JullPassive : public CDAC_Modifier {}; // src: server.dll:0x3a02a0
class CDAC_Modifier_Hobgen_MeltingPoint : public CDAC_Modifier {}; // src: server.dll:0x3a03f0
class CDAC_Modifier_Hobgen_FireSuppression : public CDAC_Modifier {}; // src: server.dll:0x3a0530
class CDAC_Modifier_Hobgen_AirStrike_DoT : public CDAC_Modifier {}; // src: server.dll:0x3a0670
class CDAC_Modifier_AirStrikeDamageDelay : public CDAC_Modifier {}; // src: server.dll:0x3a07b0
class CDAC_Modifier_Hobgen_AirStrike : public CDAC_Modifier {}; // src: server.dll:0x3a0900
class CDAC_Modifier_Hobgen_KeepItSecret : public CDAC_Modifier {}; // src: server.dll:0x3a0a60
class CDAC_Modifier_Hobgen_BurningDownTheHouse : public CDAC_Modifier {}; // src: server.dll:0x3a0bb0
class CDAC_Modifier_Hobgen_HotRod : public CDAC_Modifier {}; // src: server.dll:0x3a0cf0
class CDAC_Modifier_Hobgen_Pyrotechnics : public CDAC_Modifier {}; // src: server.dll:0x3a0e30
class CDAC_Modifier_Hobgen_MoltenArmor : public CDAC_Modifier {}; // src: server.dll:0x3a0f70
class CDAC_Modifier_Hobgen_LetsGoCrazy_Aura : public CDAC_Modifier {}; // src: server.dll:0x3a10b0
class CDAC_Modifier_Hobgen_LetsGoCrazy : public CDAC_Modifier {}; // src: server.dll:0x3a11f0
class CDAC_Modifier_HobgenLetsGoCrazyCast : public CDAC_Modifier {}; // src: server.dll:0x3a1340
class CDAC_Modifier_Hobgen_Supercharge_AbilityMana : public CDAC_Modifier {}; // src: server.dll:0x3a1480
class CDAC_Modifier_Hobgen_Supercharge_Explode : public CDAC_Modifier {}; // src: server.dll:0x3a15c0
class CDAC_Modifier_Hobgen_Supercharge_DamageReduce : public CDAC_Modifier {}; // src: server.dll:0x3a1700
class CDAC_Modifier_Hobgen_Supercharge_TargetFire : public CDAC_Modifier {}; // src: server.dll:0x3a1840
class CDAC_Modifier_Hobgen_Supercharge : public CDAC_Modifier {}; // src: server.dll:0x3a1980
class CDAC_Modifier_Hobgen_Frustrated_Cast : public CDAC_Modifier {}; // src: server.dll:0x3a1ac0
class CDAC_Modifier_Hobgen_Afterburn : public CDAC_Modifier {}; // src: server.dll:0x3a1c00
class CDAC_Modifier_Hobgen_Shockwave : public CDAC_Modifier {}; // src: server.dll:0x3a1d40
class CDAC_Modifier_HobgenPassive : public CDAC_Modifier {}; // src: server.dll:0x3a1e90
class CDAC_Modifier_EnnoCrewCheer : public CDAC_Modifier {}; // src: server.dll:0x3a1fe0
class CDAC_Modifier_EnnoAirBrawlTarget : public CDAC_Modifier {}; // src: server.dll:0x3a2120
class CDAC_Modifier_EnnoAirBrawlSelf : public CDAC_Modifier {}; // src: server.dll:0x3a2280
class CDAC_Modifier_EnnoAirBrawlPoison : public CDAC_Modifier {}; // src: server.dll:0x3a23d0
class CDAC_Modifier_Enno_Steal : public CDAC_Modifier {}; // src: server.dll:0x3a2560
class CDAC_Modifier_EnnoStealAnimation : public CDAC_Modifier {}; // src: server.dll:0x3a26b0
class CDAC_Modifier_EnnoGrappleOut : public CDAC_Modifier {}; // src: server.dll:0x3a27f0
class CDAC_Modifier_Enno_EscapeArtist : public CDAC_Modifier {}; // src: server.dll:0x3a2940
class CDAC_Modifier_EnnoPoisonSpinCast : public CDAC_Modifier {}; // src: server.dll:0x3a2ab0

template class CModifierFactory<CDAC_Modifier_Assassin_Faceless_Void_Chronocube_Ejection>;
template class CModifierFactory<CDAC_Modifier_Assassin_Morphling>;
template class CModifierFactory<CDAC_Modifier_Assassin_TemplarAssassin>;
template class CModifierFactory<CDAC_Modifier_Assassin_AntiMage>;
template class CModifierFactory<CDAC_Modifier_Assassin_BountyHunter>;
template class CModifierFactory<CDAC_Modifier_Assassin_QueenOfPain>;
template class CModifierFactory<CDAC_Modifier_Assassin_EmberSpirit>;
template class CModifierFactory<CDAC_Modifier_Assassin_PhantomAssassin>;
template class CModifierFactory<CDAC_Modifier_Assassin_SimpleVanish>;
template class CModifierFactory<CDAC_Modifier_StormSpirit_Overload_Slow>;
template class CModifierFactory<CDAC_Modifier_StormSpirit_Overload>;
template class CModifierFactory<CDAC_Modifier_StormSpirit_3star>;
template class CModifierFactory<CDAC_Modifier_Shadow_Fiend_3star_Debuff>;
template class CModifierFactory<CDAC_Modifier_Shadow_Fiend_3star>;
template class CModifierFactory<CDAC_Modifier_Morphling_Champion>;
template class CModifierFactory<CDAC_Modifier_Abaddon_Frostmourne>;
template class CModifierFactory<CDAC_Modifier_DrowRanger_FrostArrows_Slow>;
template class CModifierFactory<CDAC_Modifier_DrowRanger_FrostArrow>;
template class CModifierFactory<CDAC_Modifier_QueenofPain_3star>;
template class CModifierFactory<CDAC_Modifier_Juggernaut_3star_Buff>;
template class CModifierFactory<CDAC_Modifier_Juggernaut_3star>;
template class CModifierFactory<CDAC_Modifier_Beastmaster_3star>;
template class CModifierFactory<CDAC_Modifier_Viper_3star_Buff>;
template class CModifierFactory<CDAC_Modifier_PudgeGrow>;
template class CModifierFactory<CDAC_Modifier_Pudge_3star>;
template class CModifierFactory<CDAC_Modifier_Broodmother_3star_Buff>;
template class CModifierFactory<CDAC_Modifier_Broodmother_3star>;
template class CModifierFactory<CDAC_Modifier_Dazzle_3star_Dying>;
template class CModifierFactory<CDAC_Modifier_Dazzle_3star_Buff>;
template class CModifierFactory<CDAC_Modifier_Dazzle_3star>;
template class CModifierFactory<CDAC_Modifier_Luna_Eclipse>;
template class CModifierFactory<CDAC_Modifier_TinyGrow>;
template class CModifierFactory<CDAC_Modifier_Tiny_3star>;
template class CModifierFactory<CDAC_Modifier_Terrorblade_3star>;
template class CModifierFactory<CDAC_Modifier_Crystal_Maiden_3star_Buff>;
template class CModifierFactory<CDAC_Modifier_Crystal_Maiden_3star_Aura>;
template class CModifierFactory<CDAC_Modifier_Razor_StaticLinkDeBuff>;
template class CModifierFactory<CDAC_Modifier_Razor_StaticLinkBuff>;
template class CModifierFactory<CDAC_Modifier_Razor_StaticLink>;
template class CModifierFactory<CDOTA_Modifier_Windrunner_ShackleShot>;
template class CModifierFactory<CDAC_Modifier_MassSerpentWard_CellReservationEffect>;
template class CModifierFactory<CDAC_Modifier_Axe_CounterHelix>;
template class CModifierFactory<CDAC_Modifier_Snapfire_Magma_Burn_Slow>;
template class CModifierFactory<CDAC_Modifier_Snapfire_Magma_Thinker>;
template class CModifierFactory<CDAC_Modifier_Granny_Lizard_Bazooka>;
template class CModifierFactory<CDAC_Modifier_GrannyLizard_Shotgun_Slow>;
template class CModifierFactory<CDAC_Modifier_GrannyLizard_Shotgun_Counter>;
template class CModifierFactory<CDAC_Modifier_VoidSpirit_Dissimilate_Debuff>;
template class CModifierFactory<CDAC_Modifier_VoidSpirit_Dissimilate>;
template class CModifierFactory<CDAC_Modifier_EarthSpirit_Geogmagnetic_Grip_Debuff>;
template class CModifierFactory<CDAC_Modifier_EmberSpirit_SleightOfFist_Caster_Invulnerability>;
template class CModifierFactory<CDAC_Modifier_EmberSpirit_SleightOfFist_Caster>;
template class CModifierFactory<CDAC_Modifier_EmberSpirit_SleightOfFist_InProgress>;
template class CModifierFactory<CDAC_Modifier_EmberSpirit_SleightOfFist_Marker>;
template class CModifierFactory<CDAC_Modifier_Storm_Spirit_Ball_Lightning>;
template class CModifierFactory<CDAC_Modifier_CrystalMaiden_Frostbite>;
template class CModifierFactory<CDAC_Modifier_Bristleback_QuillSpray>;
template class CModifierFactory<CDAC_Modifier_Shadow_Demon_Soul_Catcher>;
template class CModifierFactory<CDAC_Modifier_Shadow_Demon_Purge_Slow>;
template class CModifierFactory<CDAC_Modifier_Magnus_Empower>;
template class CModifierFactory<CDAC_Modifier_Wisp_Relocate_Return>;
template class CModifierFactory<CDAC_Modifier_Wisp_Relocate>;
template class CModifierFactory<CDAC_Modifier_Wisp_Relocate_Resurrect>;
template class CModifierFactory<CDAC_Modifier_Wisp_Relocate_Channel>;
template class CModifierFactory<CDAC_Modifier_Wisp_Overcharge>;
template class CModifierFactory<CDAC_Modifier_Wisp_Tether_Pull>;
template class CModifierFactory<CDAC_Modifier_Wisp_Tether_Haste>;
template class CModifierFactory<CDAC_Modifier_Wisp_Tether>;
template class CModifierFactory<CDAC_Modifier_Hobgen_Firebomb>;
template class CModifierFactory<CDAC_Modifier_Spiderlings_MissChance>;
template class CModifierFactory<CDAC_Modifier_Spiderling_Passive>;
template class CModifierFactory<CDAC_Modifier_Knight_Bonus_Marker>;
template class CModifierFactory<CDAC_Modifier_KnightBonusDamageOnGodsStrength>;
template class CModifierFactory<CDAC_Modifier_Sven_Knight_Bonus>;
template class CModifierFactory<CDAC_Modifier_Disruptor_Warlock_Bonus>;
template class CModifierFactory<CDAC_Modifier_TrollBonusBash>;
template class CModifierFactory<CDAC_Modifier_Warlord_Troll_Bonus>;
template class CModifierFactory<CDAC_Modifier_Techies_Chain_Reaction>;
template class CModifierFactory<CDAC_Modifier_VoidSpirit_Spirit_DeltaSlam_Ex>;
template class CModifierFactory<CDAC_Modifier_VoidSpirit_Spirit_Bonus>;
template class CModifierFactory<CDAC_Modifier_Techies_Inventor_Bonus>;
template class CModifierFactory<CDAC_Modifier_HuntersBand>;
template class CModifierFactory<CDAC_Modifier_Medusa_Hunter_Bonus>;
template class CModifierFactory<CDAC_Lich_Mana_Increase>;
template class CModifierFactory<CDAC_Modifier_Lich_Mage_Bonus>;
template class CModifierFactory<CDAC_Modifier_FacelessVoid_Assassin_Dodge_Chance>;
template class CModifierFactory<CDAC_Modifier_FacelessVoid_Assassin_Bonus>;
template class CModifierFactory<CDAC_Modifier_Deadeye_Bonus>;
template class CModifierFactory<CDAC_Modifier_Gyrocopter_Deadeye_Bonus>;
template class CModifierFactory<CDAC_Modifier_Primordial_Bonus>;
template class CModifierFactory<CDAC_Modifier_Enigma_Primordial_Bonus>;
template class CModifierFactory<CDAC_Modifier_Spawn_Anim>;
template class CModifierFactory<CDAC_Modifier_Broodmother_Spawn_Spiderlings>;
template class CModifierFactory<CDAC_Modifier_Broodmother_Spin_Web_Modifier>;
template class CModifierFactory<CDAC_Modifier_Broodmother_Spin_Web_Thinker>;
template class CModifierFactory<CDAC_Modifier_Weaver_ManaBreak>;
template class CModifierFactory<CDAC_Modifier_Weaver_Shukuchi>;
template class CModifierFactory<CDAC_Modifier_Weaver_Alertness>;
template class CModifierFactory<CDAC_Modifier_Assassin_NyxAssassin>;
template class CModifierFactory<CDAC_Modifier_Nyx_Assassin_Vendetta>;
template class CModifierFactory<CDAC_Modifier_Nyx_Assassin_SpikedCarapace>;
template class CModifierFactory<CDAC_Modifier_Legion_Commander_Duel_EnemyStopTarget>;
template class CModifierFactory<CDAC_Modifier_Legion_Commander_Duel_AllyForceAttack>;
template class CModifierFactory<CDAC_Modifier_Legion_Commander_Duel>;
template class CModifierFactory<CDAC_Modifier_Legion_Commander_Duel_HealingDisable>;
template class CModifierFactory<CDAC_Modifier_Legion_Commander_Duel_DamageBoost>;
template class CModifierFactory<CDAC_Modifier_Legion_Commander_Will_Of_The_Bullsnake>;
template class CModifierFactory<CDAC_Modifier_FacelessVoid_Chronocube_Speed>;
template class CModifierFactory<CDAC_Modifier_FacelessVoid_Chronocube_Freeze>;
template class CModifierFactory<CDAC_Modifier_FacelessVoid_Chronocube>;
template class CModifierFactory<CDAC_Modifier_Assassin_Faceless_Void>;
template class CModifierFactory<CDAC_Modifier_FacelessVoid_TimeWalk_Tracker>;
template class CModifierFactory<CDAC_Modifier_Thunder_Lizard_Bloodlust>;
template class CModifierFactory<CDAC_Modifier_BlackDragon_SplashAttack>;
template class CModifierFactory<CDOTA_Modifier_Medusa_SplitShot>;
template class CModifierFactory<CDOTA_Modifier_SandKing_CausticFinale_Slow>;
template class CModifierFactory<CDOTA_Modifier_SandKing_CausticFinaleOrb>;
template class CModifierFactory<CDAC_Modifier_SandKing_CausticFinale_Self>;
template class CModifierFactory<CDAC_Modifier_ArcWarden_Clone_Tag>;
template class CModifierFactory<CDAC_Modifier_ArcWarden_Clone>;
template class CModifierFactory<CDAC_Modifier_ArcWarden_MagneticFieldInside>;
template class CModifierFactory<CDAC_Modifier_ArcWarden_MagneticFieldAura>;
template class CModifierFactory<CDAC_Modifier_BloodSeeker_BloodRage>;
template class CModifierFactory<CDAC_Modifier_Warlock_Shadow_Word>;
template class CModifierFactory<CDAC_Modifier_Sven_Great_Cleave>;
template class CModifierFactory<CDAC_Modifier_Lifestealer_Feast>;
template class CModifierFactory<CDAC_Modifier_Sven_Cleave>;
template class CModifierFactory<CDAC_Modifier_Sven_GodsStrength>;
template class CModifierFactory<CDAC_Modifier_Beastmaster_Axe_Stack_Counter>;
template class CModifierFactory<CDAC_Modifier_Beastmaster_WildAxes>;
template class CModifierFactory<CDAC_Modifier_CrystalMaiden_BrillianceAura>;
template class CModifierFactory<CDAC_Modifier_ShadowShaman_Voodoo>;
template class CModifierFactory<CDAC_Modifier_Kunkka_GhostShip_DamageDelay>;
template class CModifierFactory<CDAC_Modifier_Kunkka_GhostShip_DamageAbsorb>;
template class CModifierFactory<CDAC_Modifier_Abaddon_AphoticShield>;
template class CModifierFactory<CDAC_Modifier_Lina_LagunaBlade>;
template class CModifierFactory<CDAC_Modifier_Disruptor_StaticStorm>;
template class CModifierFactory<CDAC_Modifier_Disruptor_StaticStormThinker>;
template class CModifierFactory<CDAC_Modifier_Windrunner_3star>;
template class CModifierFactory<CDAC_Modifier_TechiesBomb>;
template class CModifierFactory<CDAC_Modifier_LycanShift>;
template class CModifierFactory<CDAC_Modifier_MagicImmune>;
template class CModifierFactory<CDAC_Modifier_Kill>;
template class CModifierFactory<CDAC_Modifier_Venomancer_PoisonSting>;
template class CModifierFactory<CDAC_Modifier_Venomancer_VenomousGale>;
template class CModifierFactory<CDAC_Modifier_PlagueWard_MagicResist>;
template class CModifierFactory<CDAC_Modifier_DoomBringer_Doom>;
template class CModifierFactory<CDAC_Modifier_LoneDruid_SpiritBear_Entangle_Effect>;
template class CModifierFactory<CDAC_Modifier_LoneDruid_SpiritBear_Entangle>;
template class CModifierFactory<CDAC_Modifier_Tusk_WalrusPunch_AirTime>;
template class CModifierFactory<CDAC_Modifier_Tusk_WalrusPunch_Slow>;
template class CModifierFactory<CDAC_Modifier_Tusk_WalrusPunch>;
template class CModifierFactory<CDAC_Modifier_Leech_Seed_Armor>;
template class CModifierFactory<CDAC_Modifier_Treant_LeechSeed>;
template class CModifierFactory<CDAC_Modifier_Medusa_StoneGaze_Stone>;
template class CModifierFactory<CDAC_Modifier_Medusa_StoneGaze_Facing>;
template class CModifierFactory<CDAC_Modifier_Medusa_StoneGaze_Slow>;
template class CModifierFactory<CDAC_Modifier_Medusa_StoneGaze>;
template class CModifierFactory<CDAC_Modifier_Enigma_Malefice>;
template class CModifierFactory<CDAC_Modifier_Enigma_MidnightPulse_Slow>;
template class CModifierFactory<CDAC_Modifier_Enigma_MidnightPulse>;
template class CModifierFactory<CDAC_Modifier_Clockwerk_BatteryAssault>;
template class CModifierFactory<CDAC_Modifier_Pudge_MeatHook_HookAndPull>;
template class CModifierFactory<CDAC_Modifier_Pudge_MeatHook_Reel>;
template class CModifierFactory<CDAC_Modifier_PudgeForceAttackHookedTarget>;
template class CModifierFactory<CDAC_Modifier_Ogre_Magi_Bloodlust>;
template class CModifierFactory<CDAC_Modifier_Juggernaut_BladeFury>;
template class CModifierFactory<CDAC_Modifier_Juggernaut_BladeFury_DamageWatcher>;
template class CModifierFactory<CDAC_Modifier_Sand_King_BurrowStrike>;
template class CModifierFactory<CDAC_Modifier_SandKing_Impale_Leap>;
template class CModifierFactory<CDAC_Modifier_SandKing_Impale>;
template class CModifierFactory<CDAC_Modifier_WitchDoctor_Cask>;
template class CModifierFactory<CDAC_Modifier_WitchDoctor_Cask_3star>;
template class CModifierFactory<CDAC_Modifier_Lich_ChainFrost_Slow>;
template class CModifierFactory<CDAC_Modifier_Lich_Chain_Frost>;
template class CModifierFactory<CDAC_Modifier_NaturesProphet_WrathOfNature>;
template class CModifierFactory<CDAC_Modifier_Luna_MoonGlaive>;
template class CModifierFactory<CDAC_Modifier_AntiMage_ManaBreak>;
template class CModifierFactory<CDAC_Modifier_Viper_Corrosive_Skin_Debuff>;
template class CModifierFactory<CDAC_Modifier_Viper_Corrosive_Skin>;
template class CModifierFactory<CDAC_Modifier_Puck_PhaseShift_Shifted>;
template class CModifierFactory<CDAC_Modifier_Puck_PhaseShift>;
template class CModifierFactory<CDAC_Modifier_Drow_Trueshot>;
template class CModifierFactory<CDAC_Modifier_Drow_Trueshot_Aura>;
template class CModifierFactory<CDAC_Modifier_Razor_PlasmaField>;
template class CModifierFactory<CDAC_Modifier_Tidehunter_Ravage>;
template class CModifierFactory<CDAC_Modifier_Tidehunter_RavageThinker>;
template class CModifierFactory<CDAC_Modifier_Mirana_Arrow_Hop>;
template class CModifierFactory<CDAC_Modifier_Axe_BerserkersCall>;
template class CModifierFactory<CDAC_Modifier_Axe_BerserkersCallArmor>;
template class CModifierFactory<CDAC_Modifier_Alchemist_AcidSpray>;
template class CModifierFactory<CDAC_Modifier_Alchemist_AcidSpray_Thinker>;
template class CModifierFactory<CDAC_Modifier_Slardar_Amplify_Damage>;
template class CModifierFactory<CDAC_Modifier_Sniper_Assassinate>;
template class CModifierFactory<CDAC_Modifier_Slark_DarkPact_Pulses>;
template class CModifierFactory<CDAC_Modifier_Slark_DarkPact>;
template class CModifierFactory<CDAC_Modifier_Terrorblade_Metamorph>;
template class CModifierFactory<CDAC_Modifier_TrollWarlord_Fervor>;
template class CModifierFactory<CDAC_Modifier_Tiny_Toss_StunDamage>;
template class CModifierFactory<CDAC_Modifier_Tiny_Toss>;
template class CModifierFactory<CDAC_Modifier_Morphling_Waveform>;
template class CModifierFactory<CDAC_Modifier_DragonKnight_FrostBreath_Slow>;
template class CModifierFactory<CDAC_Modifier_DragonKnight_FrostBreath>;
template class CModifierFactory<CDAC_Modifier_DragonKnight_SplashAttack>;
template class CModifierFactory<CDAC_Modifier_DragonKnight_CorrosiveBreathDoT>;
template class CModifierFactory<CDAC_Modifier_DragonKnight_CorrosiveBreath>;
template class CModifierFactory<CDAC_Modifier_DragonKnight_DragonForm>;
template class CModifierFactory<CDAC_Modifier_DragonKnight_BreatheFire_Reduction>;
template class CModifierFactory<CDAC_Modifier_PhantomAssassin_CoupdeGrace>;
template class CModifierFactory<CDAC_Modifier_Viper_ViperStrike_Slow>;
template class CModifierFactory<CDAC_Modifier_Viper_NetherToxin>;
template class CModifierFactory<CDAC_Modifier_Viper_NetherToxinRoot>;
template class CModifierFactory<CDAC_Modifier_Batrider_StickyNapalm>;
template class CModifierFactory<CDAC_Modifier_Gyrocopter_Call_Down_Slow>;
template class CModifierFactory<CDAC_Modifier_Gyrocopter_Call_Down>;
template class CModifierFactory<CDAC_Modifier_Enchantress_NaturesAttendants>;
template class CModifierFactory<CDAC_Modifier_TemplarAssassin_Meld_Debuff>;
template class CModifierFactory<CDAC_Modifier_TemplarAssassin_Meld>;
template class CModifierFactory<CDAC_Modifier_TemplarAssassin_RefractionAbsorb>;
template class CModifierFactory<CDAC_Modifier_TemplarAssassin_RefractionDamage>;
template class CModifierFactory<CDAC_Modifier_Slark_EssenceShiftDeBuff>;
template class CModifierFactory<CDAC_Modifier_Slark_EssenceShiftBuff>;
template class CModifierFactory<CDAC_Modifier_Slark_EssenceShift>;
template class CModifierFactory<CDAC_Modifier_Slark_Pounce_Disable>;
template class CModifierFactory<CDAC_Modifier_Assassin_Slark>;
template class CModifierFactory<CDAC_Modifier_Assassin_Leap>;
template class CModifierFactory<CDAC_Modifier_IgnoreMaxMS>;
template class CModifierFactory<CDAC_Modifier_BlackKingBar_Immune>;
template class CModifierFactory<CDAC_Modifier_BlackKingBar>;
template class CModifierFactory<CDAC_Modifier_BigTimeContract>;
template class CModifierFactory<CDAC_Modifier_BattleFury>;
template class CModifierFactory<CDAC_Modifier_BasherWeaken>;
template class CModifierFactory<CDAC_Modifier_CraniumBasher>;
template class CModifierFactory<CDAC_Modifier_Barricade_Buff_Rot1>;
template class CModifierFactory<CDAC_Modifier_Barricade_Aura_Rot1>;
template class CModifierFactory<CDAC_Modifier_Barricade_Buff>;
template class CModifierFactory<CDAC_Modifier_Barricade_Aura>;
template class CModifierFactory<CDAC_Modifier_Armlet>;
template class CModifierFactory<CDAC_Modifier_ArcaneBoots_Armor_Buff>;
template class CModifierFactory<CDAC_Modifier_ArcaneBoots_SpellAmp_Buff>;
template class CModifierFactory<CDAC_Modifier_AeonDiskBuff>;
template class CModifierFactory<CDAC_Modifier_AeonDisk>;
template class CModifierFactory<CDAC_Modifier_Aegis_Limbo>;
template class CModifierFactory<CDAC_Modifier_Aegis>;
template class CModifierFactory<CDAC_Modifier_GlovesOfHaste>;
template class CModifierFactory<CDAC_Modifier_Charges>;
template class CModifierFactory<CDAC_Modifier_ForceStaff_Push>;
template class CModifierFactory<CDAC_Modifier_ForceStaff_AI>;
template class CModifierFactory<CDAC_Modifier_EulSlow>;
template class CModifierFactory<CDAC_Modifier_Eul_Debuff>;
template class CModifierFactory<CDAC_Modifier_Eul>;
template class CModifierFactory<CDAC_Modifier_DwarfHat>;
template class CModifierFactory<CDAC_Modifier_DragonLance>;
template class CModifierFactory<CDAC_Modifier_DivineRapier>;
template class CModifierFactory<CDAC_Modifier_ManaBurnImmune>;
template class CModifierFactory<CDAC_Modifier_DiffusalBlade>;
template class CModifierFactory<CDAC_Modifier_Desolator_Debuff>;
template class CModifierFactory<CDAC_Modifier_Desolator>;
template class CModifierFactory<CDAC_Modifier_DemonHat>;
template class CModifierFactory<CDAC_Modifier_Crystalis>;
template class CModifierFactory<CDAC_Modifier_CraggyCoat>;
template class CModifierFactory<CDAC_Modifier_Claymore>;
template class CModifierFactory<CDAC_Modifier_DisableMovement>;
template class CModifierFactory<CDAC_Modifier_HypeHarvester>;
template class CModifierFactory<CDAC_Modifier_HypeBreaker>;
template class CModifierFactory<CDAC_Modifier_HealingAura_PFX_Old>;
template class CModifierFactory<CDAC_Modifier_HealingAura_Old>;
template class CModifierFactory<CDAC_Modifier_TargetDummy_DisableHealingOld>;
template class CModifierFactory<CDAC_Modifier_TargetDummyTauntOld>;
template class CModifierFactory<CDAC_Modifier_Barricade_Buff_Old>;
template class CModifierFactory<CDAC_Modifier_Barricade_Aura_Old>;
template class CModifierFactory<CDAC_Modifier_RaiseZombiesAuraOld>;
template class CModifierFactory<CDAC_Modifier_ReplaceSynergy>;
template class CModifierFactory<CDAC_Modifier_ForceStaff_Push_Old>;
template class CModifierFactory<CDAC_Modifier_ForceStaff_AIOld>;
template class CModifierFactory<CDAC_Modifier_SheepStick_DebuffOLD>;
template class CModifierFactory<CDAC_Modifier_SheepstickOLD>;
template class CModifierFactory<CDAC_Modifier_Pipe_BarrierOLD>;
template class CModifierFactory<CDAC_Modifier_PipeOLD>;
template class CModifierFactory<CDAC_Modifier_BloodthornOld_Debuff>;
template class CModifierFactory<CDOTA_Modifier_Item_BloodthornOld>;
template class CModifierFactory<CDAC_Modifier_CraniumBasherOld>;
template class CModifierFactory<CDAC_Modifier_Vanguard_Old>;
template class CModifierFactory<CDAC_Modifier_Hood_Of_DefianceOld>;
template class CModifierFactory<CDAC_Modifier_Item_Shivas_Guard_Old_Blast_Debuff>;
template class CModifierFactory<CDAC_Modifier_Shivas_Guard_Old_Blast>;
template class CModifierFactory<CDAC_Modifier_Shivas_Guard_Old>;
template class CModifierFactory<CDAC_Modifier_BlightStone_Debuff>;
template class CModifierFactory<CDAC_Modifier_BlightStone>;
template class CModifierFactory<CDAC_Modifier_MoonShardOLD>;
template class CModifierFactory<CDAC_Modifier_GlovesOfHasteOld>;
template class CModifierFactory<CDAC_Modifier_ChainMail_Old>;
template class CModifierFactory<CDAC_Modifier_MagesGhostWhenLowHealth>;
template class CModifierFactory<CDAC_Modifier_FinalFlashHat_Debuff>;
template class CModifierFactory<CDAC_Modifier_FinalFlashHat>;
template class CModifierFactory<CDAC_Modifier_Naga_Skin_Debuff>;
template class CModifierFactory<CDAC_Modifier_Naga_Skin>;
template class CModifierFactory<CDAC_Modifier_Dragons_Hoard>;
template class CModifierFactory<CDAC_Modifier_Goblin_Gold>;
template class CModifierFactory<CDAC_Modifier_GoldOnLastHitHat>;
template class CModifierFactory<CDAC_Modifier_Druid_Death_Heal_Over_Time>;
template class CModifierFactory<CDAC_Modifier_Druid_Death_Explosion>;
template class CModifierFactory<CDAC_Modifier_ElementalsMakeEidolons>;
template class CModifierFactory<CDAC_Modifier_Mech_Explosion>;
template class CModifierFactory<CDAC_Modifier_SummoningStone>;
template class CModifierFactory<CDAC_Modifier_TrollASPDBuff>;
template class CModifierFactory<CDAC_Modifier_TrollASPDAura>;
template class CModifierFactory<CDAC_Modifier_TrollASPD>;
template class CModifierFactory<CDAC_Modifier_BeastBleed_Debuff>;
template class CModifierFactory<CDAC_Modifier_BeastBleed>;
template class CModifierFactory<CDAC_Modifier_AssassinsBlind_Debuff>;
template class CModifierFactory<CDAC_Modifier_AssassinsBlind>;
template class CModifierFactory<CDAC_Modifier_UndeadsStopHealing>;
template class CModifierFactory<CDAC_Modifier_Elves_StartInvisible>;
template class CModifierFactory<CDAC_Modifier_Humans_DebuffResist>;
template class CModifierFactory<CDAC_Modifier_Shaman_Hop>;
template class CModifierFactory<CDAC_Modifier_Shaman_Hex>;
template class CModifierFactory<CDAC_Modifier_Shaman_Conversion>;
template class CModifierFactory<CDAC_Modifier_WarlockLifestealBuff>;
template class CModifierFactory<CDAC_Modifier_WarlockLifestealAura>;
template class CModifierFactory<CDAC_Modifier_WarlockLifesteal>;
template class CModifierFactory<CDAC_Modifier_WarriorsNeverDie_Hat>;
template class CModifierFactory<CDAC_Modifier_WarriorsNeverDie>;
template class CModifierFactory<CDAC_Modifier_NagaSponge>;
template class CModifierFactory<CDAC_Modifier_Skadi_SlowOLD>;
template class CModifierFactory<CDAC_Modifier_SkadiOLD>;
template class CModifierFactory<CDAC_Modifier_RadianceOld_Debuff>;
template class CModifierFactory<CDAC_Modifier_RadianceOld>;
template class CModifierFactory<CDAC_Modifier_Daedalus>;
template class CModifierFactory<CDAC_Modifier_BlackKingBar_ImmuneOLD>;
template class CModifierFactory<CDAC_Modifier_AssaultCuirassDebuff>;
template class CModifierFactory<CDAC_Modifier_AssaultCuirassDebuffAura>;
template class CModifierFactory<CDAC_Modifier_AssaultCuirassBuff>;
template class CModifierFactory<CDAC_Modifier_AssaultCuirassBuffAura>;
template class CModifierFactory<CDAC_Modifier_AssaultCuirass>;
template class CModifierFactory<CDAC_Modifier_DivineRapierOld>;
template class CModifierFactory<CDAC_Modifier_HeartOfTarrasqueOld>;
template class CModifierFactory<CDAC_Modifier_RefresherOrbOLD>;
template class CModifierFactory<DAC_Modifier_MaelstromChainOld>;
template class CModifierFactory<CDAC_Modifier_MaelstromOld>;
template class CModifierFactory<CDAC_Modifier_SacredRelic>;
template class CModifierFactory<CDAC_Modifier_BattleFuryOLD>;
template class CModifierFactory<CDAC_Modifier_BladeMailOld>;
template class CModifierFactory<CDAC_Modifier_MaskOfMadnessOld>;
template class CModifierFactory<CDAC_Modifier_Cloak>;
template class CModifierFactory<CDAC_Modifier_VitalityBoosterOld>;
template class CModifierFactory<CDAC_Modifier_OctarineFragment>;
template class CModifierFactory<CDAC_Modifier_TranquilBoots>;
template class CModifierFactory<CDAC_Modifier_ManaSponge>;
template class CModifierFactory<CDAC_Modifier_VoidStoneOld>;
template class CModifierFactory<CDAC_Modifier_BloodboundHat>;
template class CModifierFactory<CDAC_Modifier_ClaymoreOld>;
template class CModifierFactory<CDAC_Modifier_ChainmailBuff>;
template class CModifierFactory<CDAC_Modifier_ChainmailBuffAura>;
template class CModifierFactory<CDAC_Modifier_ChainMail>;
template class CModifierFactory<CDAC_Modifier_Butterfly>;
template class CModifierFactory<CDAC_Modifier_BruteHat>;
template class CModifierFactory<CDAC_Modifier_Bloodthorn_Debuff>;
template class CModifierFactory<CDOTA_Modifier_Bloodthorn>;
template class CModifierFactory<CDAC_Modifier_BlinkDaggerCrit>;
template class CModifierFactory<CDAC_Modifier_BladeMail>;
template class CModifierFactory<CDAC_Modifier_OrbOfVenom_Dot>;
template class CModifierFactory<CDAC_Modifier_OrbOfVenom>;
template class CModifierFactory<CDAC_Modifier_OctarineEssence_Shield>;
template class CModifierFactory<CDAC_Modifier_OctarineEssence>;
template class CModifierFactory<CDAC_Modifier_NecronomiconSummon>;
template class CModifierFactory<CDAC_Modifier_Necronomicon>;
template class CModifierFactory<CDAC_Modifier_MoonShard>;
template class CModifierFactory<CDAC_Modifier_MonkeyKingBar>;
template class CModifierFactory<CDAC_Modifier_Mekansm_Shield_Buff>;
template class CModifierFactory<CDAC_Modifier_Mekansm_Aspd_Buff>;
template class CModifierFactory<CDAC_Modifier_MaskOfMadness>;
template class CModifierFactory<CDAC_Modifier_MaskOfDeathBuff>;
template class CModifierFactory<CDAC_Modifier_MaskOfDeath>;
template class CModifierFactory<CDAC_Modifier_MangoTree_DisableHealing>;
template class CModifierFactory<CDAC_Modifier_Mango>;
template class CModifierFactory<CDAC_Modifier_Maelstrom_Rot1>;
template class CModifierFactory<DAC_Modifier_MaelstromChain>;
template class CModifierFactory<CDAC_Modifier_Maelstrom>;
template class CModifierFactory<CDAC_Modifier_Kaya>;
template class CModifierFactory<CDAC_Modifier_HuntingHat>;
template class CModifierFactory<CDAC_Modifier_HornOfTheAlpha_Summon>;
template class CModifierFactory<CDAC_Modifier_HornOfTheAlpha>;
template class CModifierFactory<CDAC_Modifier_Hood_Of_Defiance_Rot1>;
template class CModifierFactory<CDAC_Modifier_HoodOfDefianceDebuff>;
template class CModifierFactory<CDAC_Modifier_HoodOfDefianceDebuffAura>;
template class CModifierFactory<CDAC_Modifier_Hood_Of_Defiance>;
template class CModifierFactory<CDAC_Modifier_HeavensHalberd_Debuff>;
template class CModifierFactory<CDAC_Modifier_HeavensHalberd>;
template class CModifierFactory<CDAC_Modifier_HeartOfTarrasque>;
template class CModifierFactory<CDAC_Modifier_HealingAura_Buff>;
template class CModifierFactory<CDAC_Modifier_HealingAura_PFX>;
template class CModifierFactory<CDAC_Modifier_HealingAura>;
template class CModifierFactory<CDAC_Modifier_Headdress_Rot1>;
template class CModifierFactory<CDAC_Modifier_HeaddressBuff>;
template class CModifierFactory<CDAC_Modifier_HeaddressBuffAura>;
template class CModifierFactory<CDAC_Modifier_Headdress>;
template class CModifierFactory<CDAC_Modifier_Hand_Of_Midas>;
template class CModifierFactory<CDAC_Modifier_Zombie_Tag>;
template class CModifierFactory<CDAC_Modifier_Tombstone_PFX>;
template class CModifierFactory<CDAC_Modifier_RaiseZombiesBuff>;
template class CModifierFactory<CDAC_Modifier_RaiseZombiesAura>;
template class CModifierFactory<CDAC_Modifier_TargetDummy_DisableHealing>;
template class CModifierFactory<CDAC_Modifier_TargetDummyTaunt>;
template class CModifierFactory<CDAC_Modifier_TankBuster>;
template class CModifierFactory<CDAC_Modifier_SuperAttackSpeed>;
template class CModifierFactory<CDAC_Modifier_Talisman_of_Evasion>;
template class CModifierFactory<CDAC_Modifier_SwordsmanHat>;
template class CModifierFactory<CDAC_Modifier_StonehallPike>;
template class CModifierFactory<CDAC_Modifier_StonehallCloak>;
template class CModifierFactory<CDAC_Modifier_Skadi_Disarm>;
template class CModifierFactory<CDAC_Modifier_Skadi_Slow>;
template class CModifierFactory<CDAC_Modifier_Skadi>;
template class CModifierFactory<CDOTA_Modifier_CantTargetCaster>;
template class CModifierFactory<CDAC_Modifier_SilverEdge>;
template class CModifierFactory<CDAC_Modifier_Item_ShivasGuard_Armor_Buff>;
template class CModifierFactory<CDAC_Modifier_Item_ShivasGuard_Blast_Debuff>;
template class CModifierFactory<CDAC_Modifier_ShivasGuard_Blast>;
template class CModifierFactory<CDAC_Modifier_ShivasGuard>;
template class CModifierFactory<CDAC_Modifier_SheepStick_Taunt>;
template class CModifierFactory<CDAC_Modifier_SheepStick_Debuff>;
template class CModifierFactory<CDAC_Modifier_Sheepstick>;
template class CModifierFactory<CDAC_Modifier_Satanic_LifeSteal>;
template class CModifierFactory<CDAC_Modifier_Satanic>;
template class CModifierFactory<CDAC_Modifier_RefresherOrb>;
template class CModifierFactory<CDAC_Modifier_Radiance_Debuff>;
template class CModifierFactory<CDAC_Modifier_Radiance>;
template class CModifierFactory<CDAC_Modifier_QuellingBlade>;
template class CModifierFactory<CDAC_Modifier_PoisonerHat>;
template class CModifierFactory<CDAC_Modifier_Pipe_Barrier>;
template class CModifierFactory<CDAC_Modifier_Pipe>;
template class CModifierFactory<CDAC_Modifier_PaladinSword_HealingAmp>;
template class CModifierFactory<CDAC_Modifier_PaladinSword>;
template class CModifierFactory<CDAC_Modifier_SpiderlingDeath>;
template class CModifierFactory<CDAC_Modifier_WispDeath>;
template class CModifierFactory<CDAC_Modifier_MangoTreeDeath>;
template class CModifierFactory<CDAC_Modifier_SerpentWardDeath>;
template class CModifierFactory<CDAC_Modifier_LinaDeath>;
template class CModifierFactory<CDAC_Modifier_CrystalMaidenDeath>;
template class CModifierFactory<CDAC_Modifier_GenericInvisibility>;
template class CModifierFactory<CDAC_Modifier_WalkBackTeleport>;
template class CModifierFactory<CDAC_Modifier_BloodSeeker_Movement>;
template class CModifierFactory<CDAC_Modifier_Phased_Movement>;
template class CModifierFactory<CDAC_Modifier_PrestigeDamage>;
template class CModifierFactory<CDAC_Modifier_GlobalUnitChanges>;
template class CModifierFactory<CDAC_Modifier_UnderlordExtraHype>;
template class CModifierFactory<CDAC_Modifier_UnderlordEmpowerAnimation>;
template class CModifierFactory<CDAC_Modifier_UnderlordPassive>;
template class CModifierFactory<CDAC_Modifier_WillBeMotionControlled>;
template class CModifierFactory<CDAC_Modifier_Poison>;
template class CModifierFactory<CDAC_Modifier_BonusHP>;
template class CModifierFactory<CDAC_Modifier_Weaken>;
template class CModifierFactory<CDAC_Modifier_Generic_ForceAttackTarget>;
template class CModifierFactory<CDAC_Modifier_Break>;
template class CModifierFactory<CDAC_Modifier_Root>;
template class CModifierFactory<CDAC_Modifier_OnFire>;
template class CModifierFactory<CDAC_Modifier_NeutralBuff>;
template class CModifierFactory<CDAC_Modifier_Untargettable>;
template class CModifierFactory<CDAC_Modifier__BonusManaPerHit>;
template class CModifierFactory<CDAC_Modifier_UpgradedRank>;
template class CModifierFactory<CDAC_Modifier_VigilantTarget>;
template class CModifierFactory<CDAC_Modifier_DwarfTarget>;
template class CModifierFactory<CDAC_Modifier_Tutorial_Buff>;
template class CModifierFactory<CDAC_Modifier_Add_ManaPerDamage>;
template class CModifierFactory<CDAC_Modifier_Add_AttackDamage>;
template class CModifierFactory<CDAC_Modifier_Disarmed>;
template class CModifierFactory<CDAC_Modifier_Silence>;
template class CModifierFactory<CDAC_Modifier_Stunned>;
template class CModifierFactory<CDAC_Modifier_WitlessShako>;
template class CModifierFactory<CDAC_Modifier_VoidStone>;
template class CModifierFactory<CDAC_Modifier_VladmirsOffering_Buff>;
template class CModifierFactory<CDAC_Modifier_VladmirsOffering>;
template class CModifierFactory<CDAC_Modifier_VitalityBooster_Rot1>;
template class CModifierFactory<CDAC_Modifier_VitalityBooster>;
template class CModifierFactory<CDAC_Modifier_VestureZombieNeverDie>;
template class CModifierFactory<CDAC_Modifier_VestureOfTheTyrant_Ally>;
template class CModifierFactory<CDAC_Modifier_VestureOfTheTyrant>;
template class CModifierFactory<CDAC_Modifier_Vanguard>;
template class CModifierFactory<CDAC_Modifier_Anessix_AbsoluteUnit>;
template class CModifierFactory<CDAC_Modifier_Anessix_HellInACell>;
template class CModifierFactory<CDAC_Modifier_Anessix_EnthrallSpawn>;
template class CModifierFactory<CDAC_Modifier_Anessix_EnthrallTarget>;
template class CModifierFactory<CDAC_Modifier_Anessix_EnthrallTargeting>;
template class CModifierFactory<CDAC_Modifier_AnessixMartyrsBoon>;
template class CModifierFactory<CDAC_Modifier_Anessix_PurePain_AttackSpeed>;
template class CModifierFactory<CDAC_Modifier_PurePainExtraArmor>;
template class CModifierFactory<CDAC_Modifier_Anessix_PurePain>;
template class CModifierFactory<CDAC_Modifier_Anessix_DemonicRage>;
template class CModifierFactory<CDAC_Modifier_Anessix_DemonicBreakAttack>;
template class CModifierFactory<CDAC_Modifier_Anessix_Revenge>;
template class CModifierFactory<CDAC_Modifier_Anessix_DemonicBoost>;
template class CModifierFactory<CDAC_Modifier_Anessix_ArcherPassive>;
template class CModifierFactory<CDAC_Modifier_DemonSummon>;
template class CModifierFactory<CDAC_Modifier_DemonWarriorBash>;
template class CModifierFactory<CDAC_Modifier_DemonWarriorProtect_Buff>;
template class CModifierFactory<CDAC_Modifier_DemonWarriorProtect_Aura>;
template class CModifierFactory<CDAC_Modifier_Anessix_CompanionPassive>;
template class CModifierFactory<CDAC_Modifier_Anessix_Passive>;
template class CModifierFactory<CDAC_Modifier_TeamHealsFromEnemyBurn>;
template class CModifierFactory<CDAC_Modifier_Cinderwall_Aura>;
template class CModifierFactory<CDAC_Modifier_EnemyOnFireMySide>;
template class CModifierFactory<CDAC_Modifier_FastCastTime>;
template class CModifierFactory<CDAC_Modifier_RapidFire>;
template class CModifierFactory<CDAC_Modifier_AwayTeam>;
template class CModifierFactory<CDAC_Modifier_OnFireSilencedTalent>;
template class CModifierFactory<CDAC_Modifier_SuperChargedTalent>;
template class CModifierFactory<CDAC_Modifier_ManaExplodeTalent>;
template class CModifierFactory<CDAC_Modifier_CriticalResponse_Buff>;
template class CModifierFactory<CDAC_Modifier_CriticalResponse>;
template class CModifierFactory<CDAC_Modifier_PositiveFeedback>;
template class CModifierFactory<CDAC_Modifier_LightningRound>;
template class CModifierFactory<CDAC_Modifier_IgniteOnCrit>;
template class CModifierFactory<CDAC_Modifier_AttackSpeedSilenceBonus>;
template class CModifierFactory<CDAC_Modifier_DontSufferAlone>;
template class CModifierFactory<CDAC_Modifier_CorrosiveRain>;
template class CModifierFactory<CDAC_Modifier_InfernalImmunity>;
template class CModifierFactory<CDAC_Modifier_SpookyScary_Break>;
template class CModifierFactory<CDAC_Modifier_SpookyScary>;
template class CModifierFactory<CDAC_Modifier_WildRumpus>;
template class CModifierFactory<CDAC_Modifier_Talent_BegBorrowHeal>;
template class CModifierFactory<CDAC_Modifier_EnthrallVictim>;
template class CModifierFactory<CDAC_Modifier_EnthrallTrigger>;
template class CModifierFactory<CDAC_Modifier_AsAboveSoBelow>;
template class CModifierFactory<CDAC_Modifier_MartyrsBoon>;
template class CModifierFactory<CDAC_Modifier_AnessixsGift>;
template class CModifierFactory<CDAC_Modifier_TalentDawningRistul>;
template class CModifierFactory<CDAC_Modifier_TalentSpeedyBlueBar>;
template class CModifierFactory<CDAC_Modifier_TalentFrontlineArmor>;
template class CModifierFactory<CDAC_Modifier_Synergy_Magus>;
template class CModifierFactory<CDAC_Modifier_Synergy_Rogue>;
template class CModifierFactory<CDAC_Modifier_Synergy_Swordsman>;
template class CModifierFactory<CDAC_Modifier_Synergy_Wild>;
template class CModifierFactory<CDAC_Modifier_Synergy_Fallen>;
template class CModifierFactory<CDAC_Modifier_Synergy_Void>;
template class CModifierFactory<CDAC_Modifier_Synergy_Vigilant>;
template class CModifierFactory<CDAC_Modifier_Synergy_Summoner_Buff>;
template class CModifierFactory<CDAC_Modifier_Synergy_Summoner>;
template class CModifierFactory<CDAC_Modifier_Synergy_Champion>;
template class CModifierFactory<CDAC_Modifier_Synergy_SpiritBrother>;
template class CModifierFactory<CDAC_Modifier_Synergy_Healer>;
template class CModifierFactory<CDAC_Modifier_Synergy_Brutal>;
template class CModifierFactory<CDAC_Modifier_Synergy_Insect>;
template class CModifierFactory<CDAC_Modifier_Synergy_Dwarf>;
template class CModifierFactory<CDAC_Modifier_Synergy_Warrior>;
template class CModifierFactory<CDAC_Modifier_Synergy_Warlock>;
template class CModifierFactory<CDAC_Modifier_Synergy_Shaman_Old>;
template class CModifierFactory<CDAC_Modifier_Synergy_Shaman_Voodoo>;
template class CModifierFactory<CDAC_Modifier_Synergy_Shaman>;
template class CModifierFactory<CDAC_Modifier_Synergy_Inventor>;
template class CModifierFactory<CDAC_Modifier_Synergy_Mech>;
template class CModifierFactory<CDAC_Modifier_Synergy_Mage_Debuff>;
template class CModifierFactory<CDAC_Modifier_Synergy_Knight_Buff>;
template class CModifierFactory<CDAC_Modifier_Synergy_Knight>;
template class CModifierFactory<CDAC_Modifier_Synergy_Hunter>;
template class CModifierFactory<CDAC_Modifier_Synergy_Druid>;
template class CModifierFactory<CDAC_Modifier_Demon_Hunter_Demon_Self_Buff>;
template class CModifierFactory<CDAC_Modifier_Synergy_DemonHunter_DisableDemons>;
template class CModifierFactory<CDAC_Modifier_Synergy_DemonHunter_DemonBuff>;
template class CModifierFactory<CDAC_Modifier_Synergy_DemonHunter>;
template class CModifierFactory<CDAC_Modifier_Synergy_Assassin>;
template class CModifierFactory<CDAC_Modifier_Synergy_Satyr>;
template class CModifierFactory<CDAC_Modifier_Synergy_Undead_Debuff>;
template class CModifierFactory<CDAC_Modifier_Synergy_Troll>;
template class CModifierFactory<CDAC_Modifier_Synergy_Brawny>;
template class CModifierFactory<CDAC_Modifier_Synergy_Orc>;
template class CModifierFactory<CDAC_Modifier_Synergy_Ogre>;
template class CModifierFactory<CDAC_Modifier_Synergy_Naga>;
template class CModifierFactory<CDAC_Modifier_Synergy_Human_Silence>;
template class CModifierFactory<CDAC_Modifier_Synergy_Human>;
template class CModifierFactory<CDAC_Modifier_Synergy_Goblin>;
template class CModifierFactory<CDAC_Modifier_Synergy_Elf_Buff>;
template class CModifierFactory<CDAC_Modifier_Synergy_Elf>;
template class CModifierFactory<CDAC_Modifier_Synergy_Primordial>;
template class CModifierFactory<CDAC_Modifier_Synergy_Element>;
template class CModifierFactory<CDAC_Modifier_Synergy_Dragon>;
template class CModifierFactory<CDAC_Modifier_Synergy_MegaDemon>;
template class CModifierFactory<CDAC_Modifier_Synergy_Demon>;
template class CModifierFactory<CDAC_Modifier_Synergy_Savage>;
template class CModifierFactory<CDAC_Modifier_Synergy_Beast>;
template class CModifierFactory<CDAC_Modifier_WildSummon>;
template class CModifierFactory<CDAC_Modifier_Synergy_Fallen_DamageBuff>;
template class CModifierFactory<CDAC_Modifier_Synergy_Fallen_FX>;
template class CModifierFactory<CDAC_Modifier_SpiritBrother_OutsideTheTriangleSlow>;
template class CModifierFactory<CDAC_Modifier_SpiritBrother_TriangleAttack>;
template class CModifierFactory<CDAC_Modifier_SpiritBrother_JumpForTriangleAttack>;
template class CModifierFactory<CDAC_Modifier_Brutalized>;
template class CModifierFactory<CDAC_Modifier_Inventor_Delayed_Explosion>;
template class CModifierFactory<CDAC_Modifier_Primordial_Slow>;
template class CModifierFactory<CDAC_Modifier_Primordial_Malefice_Killer>;
template class CModifierFactory<CDAC_Modifier_AssassinWound>;
template class CModifierFactory<CDAC_Modifier_DemonSilence>;
template class CModifierFactory<CDAC_Modifier_OgreEnrage>;
template class CModifierFactory<CDAC_Modifier_WarlockSynergySpiritLink>;
template class CModifierFactory<CDAC_Modifier_WildAlliance_Wrath>;
template class CModifierFactory<CDAC_Modifier_WildAlliance_SpiritLink>;
template class CModifierFactory<CDAC_Modifier_WildAlliance_Roar_Buff>;
template class CModifierFactory<CDAC_Modifier_WildAlliance_Roar>;
template class CModifierFactory<CDAC_Modifier_WildAlliance_Inspire_Buff>;
template class CModifierFactory<CDAC_Modifier_WildAlliance_Inspire>;
template class CModifierFactory<CDAC_Modifier_WildAlliance_Push>;
template class CModifierFactory<CDAC_Modifier_WildAlliance_Untouchable>;
template class CModifierFactory<CDAC_Modifier_WildAlliance_Bonus>;
template class CModifierFactory<CDAC_Modifier_Evasion>;
template class CModifierFactory<CDAC_Modifier_CriticalStrike>;
template class CModifierFactory<CDAC_Modifier_Alchemist_ChemicalRage>;
template class CModifierFactory<CDAC_Modifier_Alchemist_ChemicalRageTransform>;
template class CModifierFactory<CDAC_Modifier_Alchemist_3star>;
template class CModifierFactory<CDAC_Modifier_Kunkka_Tidebringer>;
template class CModifierFactory<CDAC_Modifier_Kunkka_3star>;
template class CModifierFactory<CDAC_Modifier_BountyHunter_3star>;
template class CModifierFactory<CDAC_Modifier_Enchantress_Untouchable_Slow>;
template class CModifierFactory<CDAC_Modifier_Enchantress_3star>;
template class CModifierFactory<CDAC_Modifier_Spectre_3star_Trigger>;
template class CModifierFactory<CDAC_Modifier_Spectre_3star>;
template class CModifierFactory<CDAC_Modifier_Spectre_SpectralDagger_Slow>;
template class CModifierFactory<CDAC_Modifier_Spectre_SpectralDagger_Buff>;
template class CModifierFactory<CDAC_Modifier_Spectre_SpectralDagger>;
template class CModifierFactory<CDAC_Modifier_Pangolier_ShieldCrash_Targeting>;
template class CModifierFactory<CDAC_Modifier_Pangolier_ShieldCrash_Buff>;
template class CModifierFactory<CDAC_Modifier_Pangolier_ShieldCrashJump>;
template class CModifierFactory<CDAC_Modifier_Lich_FrostShield_Slow>;
template class CModifierFactory<CDAC_Modifier_Lich_FrostShield>;
template class CModifierFactory<CDAC_Modifier_Rubick_SpellSteal>;
template class CModifierFactory<CDAC_Modifier_Rubick_FadeBolt_Debuff>;
template class CModifierFactory<CDAC_Modifier_Rubick_FadeBolt>;
template class CModifierFactory<CDAC_Modifier_WraithKing_WraithBlast>;
template class CModifierFactory<CDAC_Modifier_Meepo_Clone>;
template class CModifierFactory<CDAC_Modifier_Meepo_DividedWeStand>;
template class CModifierFactory<CDAC_Modifier_Meepo_Poof_Teleport>;
template class CModifierFactory<CDAC_Modifier_Meepo_Poof_Channel>;
template class CModifierFactory<CDAC_Modifier_SpiritBreaker_3star>;
template class CModifierFactory<CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_TargetBounce>;
template class CModifierFactory<CDAC_Modifier_SpiritBreaker_ChargeOfDarkness_Bounce>;
template class CModifierFactory<CDAC_Modifier_SpiritBreaker_ChargeOfDarkness>;
template class CModifierFactory<CDAC_Modifier_Death_Prophet_Exorcism_Spirit_Death>;
template class CModifierFactory<CDAC_Modifier_Death_Prophet_Exorcism_Spirit>;
template class CModifierFactory<CDAC_Modifier_DeathProphet_Exorcism>;
template class CModifierFactory<CDAC_Modifier_VengefulSpirit_3star>;
template class CModifierFactory<CDAC_Modifier_VengefulSpirit_WaveOfTerror>;
template class CModifierFactory<CDAC_Modifier_Puzzle_KillXUnitsWinCondition>;
template class CModifierFactory<CDAC_Modifier_Puzzle_KillUnitWinConditionAny>;
template class CModifierFactory<CDAC_Modifier_Puzzle_NoOtherKillerWinCondition>;
template class CModifierFactory<CDAC_Modifier_Puzzle_Axezilla>;
template class CModifierFactory<CDAC_Modifier_PuzzleInvulnerable>;
template class CModifierFactory<CDAC_Modifier_Puzzle_ForceKillCount>;
template class CModifierFactory<CDAC_Modifier_PuzzleForceBigTimeContract>;
template class CModifierFactory<CDAC_Modifier_Puzzle_KillUnitWinCondition>;
template class CModifierFactory<CDAC_Modifier_Underlord_HPDrain>;
template class CModifierFactory<CDAC_Modifier_Jull_HappyHour>;
template class CModifierFactory<CDAC_Modifier_Jull_BarrelsOfFunDebuff>;
template class CModifierFactory<CDAC_Modifier_Jull_BarrelsOfFunBuff>;
template class CModifierFactory<CDAC_Modifier_Jull_Punchtron_Knockback>;
template class CModifierFactory<CDAC_Modifier_Jull_BeeftronMiss>;
template class CModifierFactory<CDAC_Modifier_Jull_BeeftronDot>;
template class CModifierFactory<CDAC_Modifier_Jull_BeeftronDamageReduction>;
template class CModifierFactory<CDAC_Modifier_Jull_RowArmor>;
template class CModifierFactory<CDAC_Modifier_JullPassive>;
template class CModifierFactory<CDAC_Modifier_Hobgen_MeltingPoint>;
template class CModifierFactory<CDAC_Modifier_Hobgen_FireSuppression>;
template class CModifierFactory<CDAC_Modifier_Hobgen_AirStrike_DoT>;
template class CModifierFactory<CDAC_Modifier_AirStrikeDamageDelay>;
template class CModifierFactory<CDAC_Modifier_Hobgen_AirStrike>;
template class CModifierFactory<CDAC_Modifier_Hobgen_KeepItSecret>;
template class CModifierFactory<CDAC_Modifier_Hobgen_BurningDownTheHouse>;
template class CModifierFactory<CDAC_Modifier_Hobgen_HotRod>;
template class CModifierFactory<CDAC_Modifier_Hobgen_Pyrotechnics>;
template class CModifierFactory<CDAC_Modifier_Hobgen_MoltenArmor>;
template class CModifierFactory<CDAC_Modifier_Hobgen_LetsGoCrazy_Aura>;
template class CModifierFactory<CDAC_Modifier_Hobgen_LetsGoCrazy>;
template class CModifierFactory<CDAC_Modifier_HobgenLetsGoCrazyCast>;
template class CModifierFactory<CDAC_Modifier_Hobgen_Supercharge_AbilityMana>;
template class CModifierFactory<CDAC_Modifier_Hobgen_Supercharge_Explode>;
template class CModifierFactory<CDAC_Modifier_Hobgen_Supercharge_DamageReduce>;
template class CModifierFactory<CDAC_Modifier_Hobgen_Supercharge_TargetFire>;
template class CModifierFactory<CDAC_Modifier_Hobgen_Supercharge>;
template class CModifierFactory<CDAC_Modifier_Hobgen_Frustrated_Cast>;
template class CModifierFactory<CDAC_Modifier_Hobgen_Afterburn>;
template class CModifierFactory<CDAC_Modifier_Hobgen_Shockwave>;
template class CModifierFactory<CDAC_Modifier_HobgenPassive>;
template class CModifierFactory<CDAC_Modifier_EnnoCrewCheer>;
template class CModifierFactory<CDAC_Modifier_EnnoAirBrawlTarget>;
template class CModifierFactory<CDAC_Modifier_EnnoAirBrawlSelf>;
template class CModifierFactory<CDAC_Modifier_EnnoAirBrawlPoison>;
template class CModifierFactory<CDAC_Modifier_Enno_Steal>;
template class CModifierFactory<CDAC_Modifier_EnnoStealAnimation>;
template class CModifierFactory<CDAC_Modifier_EnnoGrappleOut>;
template class CModifierFactory<CDAC_Modifier_Enno_EscapeArtist>;
template class CModifierFactory<CDAC_Modifier_EnnoPoisonSpinCast>;
