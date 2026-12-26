// src: str (class name strings of the 365 server.dll entity classes whose getter is out of line: each getter's
//      class info names the class); disasm server.dll:0x002030 (21 B), 0x002050, 0x091ec0.
// Dynamic initialisers of the entity-class cache pointers: `g_pEntityClass_<class> = GetEntityClass_<class>()`
// (ENTITY_CLASS_INSTANCE of source2/entity_class_init.h). The variable is the pointer the getter itself tests;
// each line's comment gives the initialiser, the pointer and the getter it calls. The getters are reached through
// their declarations here (their bodies are recorded in the entity-class getter sources; a class whose getter source
// holds the whole registration has its initialiser there).
#include "source2/entity_class_init.h"

namespace ServerEntityClassInit {
using namespace EntityClassInit;

// src: server.dll:0x002030 (21 B) pointer server.dll:0x126f200, getter server.dll:0x09fb90 str "CPointClientUIWorldTextPanel"
DECLARE_ENTITY_CLASS(CPointClientUIWorldTextPanel);
ENTITY_CLASS_INSTANCE(CPointClientUIWorldTextPanel);
// src: server.dll:0x002050 (21 B) pointer server.dll:0x126f208, getter server.dll:0x09fe60 str "CPointHintUi"
DECLARE_ENTITY_CLASS(CPointHintUi);
ENTITY_CLASS_INSTANCE(CPointHintUi);
// src: server.dll:0x002c10 (21 B) pointer server.dll:0x126f4a8, getter server.dll:0x0b4b70 str "CDACGameRulesProxy"
DECLARE_ENTITY_CLASS(CDACGameRulesProxy);
ENTITY_CLASS_INSTANCE(CDACGameRulesProxy);
// src: server.dll:0x0109d0 (21 B) pointer server.dll:0x126f778, getter server.dll:0x0d16d0 str "CDAC_Ability_Slark_Pounce"
DECLARE_ENTITY_CLASS(CDAC_Ability_Slark_Pounce);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Slark_Pounce);
// src: server.dll:0x010a20 (21 B) pointer server.dll:0x126f808, getter server.dll:0x0d1a50 str "CDAC_Ability_Slark_Essence_Shift"
DECLARE_ENTITY_CLASS(CDAC_Ability_Slark_Essence_Shift);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Slark_Essence_Shift);
// src: server.dll:0x010a70 (21 B) pointer server.dll:0x126f898, getter server.dll:0x0d23a0 str "CDAC_TemplarAssassin_Refraction"
DECLARE_ENTITY_CLASS(CDAC_TemplarAssassin_Refraction);
ENTITY_CLASS_INSTANCE(CDAC_TemplarAssassin_Refraction);
// src: server.dll:0x010ac0 (21 B) pointer server.dll:0x126f928, getter server.dll:0x0d3d60 str "CDAC_Ability_TemplarAssassin_Meld"
DECLARE_ENTITY_CLASS(CDAC_Ability_TemplarAssassin_Meld);
ENTITY_CLASS_INSTANCE(CDAC_Ability_TemplarAssassin_Meld);
// src: server.dll:0x010b10 (21 B) pointer server.dll:0x126f9b8, getter server.dll:0x0d4be0 str "CDAC_Ability_Enchantress_NaturesAttendants"
DECLARE_ENTITY_CLASS(CDAC_Ability_Enchantress_NaturesAttendants);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Enchantress_NaturesAttendants);
// src: server.dll:0x010b60 (21 B) pointer server.dll:0x126fa48, getter server.dll:0x0d6230 str "CDAC_Ability_Gyrocopter_Call_Down"
DECLARE_ENTITY_CLASS(CDAC_Ability_Gyrocopter_Call_Down);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Gyrocopter_Call_Down);
// src: server.dll:0x010bb0 (21 B) pointer server.dll:0x126fad8, getter server.dll:0x0d84f0 str "CDAC_Ability_Batrider_StickyNapalm"
DECLARE_ENTITY_CLASS(CDAC_Ability_Batrider_StickyNapalm);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Batrider_StickyNapalm);
// src: server.dll:0x010c00 (21 B) pointer server.dll:0x126fb68, getter server.dll:0x0da430 str "CDAC_Viper_NetherToxin"
DECLARE_ENTITY_CLASS(CDAC_Viper_NetherToxin);
ENTITY_CLASS_INSTANCE(CDAC_Viper_NetherToxin);
// src: server.dll:0x010c50 (21 B) pointer server.dll:0x126fbf8, getter server.dll:0x0db560 str "CDAC_Ability_Viper_ViperStrike"
DECLARE_ENTITY_CLASS(CDAC_Ability_Viper_ViperStrike);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Viper_ViperStrike);
// src: server.dll:0x010ca0 (21 B) pointer server.dll:0x126fc88, getter server.dll:0x0dd190 str "CDAC_Ability_PhantomAssassin_CoupdeGrace"
DECLARE_ENTITY_CLASS(CDAC_Ability_PhantomAssassin_CoupdeGrace);
ENTITY_CLASS_INSTANCE(CDAC_Ability_PhantomAssassin_CoupdeGrace);
// src: server.dll:0x010cf0 (21 B) pointer server.dll:0x126fc90, getter server.dll:0x0ddf00 str "CDAC_Ability_DragonKnight_BreatheFire"
DECLARE_ENTITY_CLASS(CDAC_Ability_DragonKnight_BreatheFire);
ENTITY_CLASS_INSTANCE(CDAC_Ability_DragonKnight_BreatheFire);
// src: server.dll:0x010d40 (21 B) pointer server.dll:0x126fc98, getter server.dll:0x0df500 str "CDAC_Ability_DragonKnight_ElderDragonForm"
DECLARE_ENTITY_CLASS(CDAC_Ability_DragonKnight_ElderDragonForm);
ENTITY_CLASS_INSTANCE(CDAC_Ability_DragonKnight_ElderDragonForm);
// src: server.dll:0x010d90 (21 B) pointer server.dll:0x126fca0, getter server.dll:0x0e1f60 str "CDAC_Ability_Morphling_Waveform"
DECLARE_ENTITY_CLASS(CDAC_Ability_Morphling_Waveform);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Morphling_Waveform);
// src: server.dll:0x010de0 (21 B) pointer server.dll:0x126fca8, getter server.dll:0x0e36e0 str "CDAC_Ability_Tiny_Toss"
DECLARE_ENTITY_CLASS(CDAC_Ability_Tiny_Toss);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Tiny_Toss);
// src: server.dll:0x010e30 (21 B) pointer server.dll:0x126fcb0, getter server.dll:0x0e51a0 str "CDAC_Ability_TrollWarlord_Fervor"
DECLARE_ENTITY_CLASS(CDAC_Ability_TrollWarlord_Fervor);
ENTITY_CLASS_INSTANCE(CDAC_Ability_TrollWarlord_Fervor);
// src: server.dll:0x010e80 (21 B) pointer server.dll:0x126fcb8, getter server.dll:0x0e5920 str "CDAC_Ability_Terrorblade_Metamorph"
DECLARE_ENTITY_CLASS(CDAC_Ability_Terrorblade_Metamorph);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Terrorblade_Metamorph);
// src: server.dll:0x010ed0 (21 B) pointer server.dll:0x126fcc0, getter server.dll:0x0e6ff0 str "CDAC_Ability_Slark_DarkPact"
DECLARE_ENTITY_CLASS(CDAC_Ability_Slark_DarkPact);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Slark_DarkPact);
// src: server.dll:0x010f20 (21 B) pointer server.dll:0x126fcc8, getter server.dll:0x0e9040 str "CDAC_Ability_Tinker_HeatSeekingMissile"
DECLARE_ENTITY_CLASS(CDAC_Ability_Tinker_HeatSeekingMissile);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Tinker_HeatSeekingMissile);
// src: server.dll:0x010f70 (21 B) pointer server.dll:0x126fcd0, getter server.dll:0x0e9db0 str "CDAC_Ability_Sniper_Assassinate"
DECLARE_ENTITY_CLASS(CDAC_Ability_Sniper_Assassinate);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Sniper_Assassinate);
// src: server.dll:0x010fc0 (21 B) pointer server.dll:0x126fcd8, getter server.dll:0x0eb870 str "CDAC_Ability_Slardar_Amplify_Damage"
DECLARE_ENTITY_CLASS(CDAC_Ability_Slardar_Amplify_Damage);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Slardar_Amplify_Damage);
// src: server.dll:0x011010 (21 B) pointer server.dll:0x126fce0, getter server.dll:0x0ecb20 str "CDAC_Ability_ChaosKnight_Chaos_Bolt"
DECLARE_ENTITY_CLASS(CDAC_Ability_ChaosKnight_Chaos_Bolt);
ENTITY_CLASS_INSTANCE(CDAC_Ability_ChaosKnight_Chaos_Bolt);
// src: server.dll:0x011060 (21 B) pointer server.dll:0x126fce8, getter server.dll:0x0eda80 str "CDAC_Ability_Puck_IllusoryOrb"
DECLARE_ENTITY_CLASS(CDAC_Ability_Puck_IllusoryOrb);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Puck_IllusoryOrb);
// src: server.dll:0x0110b0 (21 B) pointer server.dll:0x126fcf0, getter server.dll:0x0eec70 str "CDAC_Ability_Alchemist_AcidSpray"
DECLARE_ENTITY_CLASS(CDAC_Ability_Alchemist_AcidSpray);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Alchemist_AcidSpray);
// src: server.dll:0x011100 (21 B) pointer server.dll:0x126fcf8, getter server.dll:0x0f00c0 str "CDAC_Ability_KeeperOfTheLight_Illuminate"
DECLARE_ENTITY_CLASS(CDAC_Ability_KeeperOfTheLight_Illuminate);
ENTITY_CLASS_INSTANCE(CDAC_Ability_KeeperOfTheLight_Illuminate);
// src: server.dll:0x011150 (21 B) pointer server.dll:0x126fd00, getter server.dll:0x0f1910 str "CDAC_Axe_BerserkersCall"
DECLARE_ENTITY_CLASS(CDAC_Axe_BerserkersCall);
ENTITY_CLASS_INSTANCE(CDAC_Axe_BerserkersCall);
// src: server.dll:0x0111a0 (21 B) pointer server.dll:0x126fd08, getter server.dll:0x0f29a0 str "CDAC_Mirana_Arrow"
DECLARE_ENTITY_CLASS(CDAC_Mirana_Arrow);
ENTITY_CLASS_INSTANCE(CDAC_Mirana_Arrow);
// src: server.dll:0x0111f0 (21 B) pointer server.dll:0x126fd10, getter server.dll:0x0f4300 str "CDAC_Ability_Tidehunter_Ravage"
DECLARE_ENTITY_CLASS(CDAC_Ability_Tidehunter_Ravage);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Tidehunter_Ravage);
// src: server.dll:0x011240 (21 B) pointer server.dll:0x126fd18, getter server.dll:0x0f5f20 str "CDAC_Ability_Razor_PlasmaField"
DECLARE_ENTITY_CLASS(CDAC_Ability_Razor_PlasmaField);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Razor_PlasmaField);
// src: server.dll:0x011290 (21 B) pointer server.dll:0x126fd20, getter server.dll:0x0f7430 str "CDAC_Ability_ShadowFiend_Requiem"
DECLARE_ENTITY_CLASS(CDAC_Ability_ShadowFiend_Requiem);
ENTITY_CLASS_INSTANCE(CDAC_Ability_ShadowFiend_Requiem);
// src: server.dll:0x0112e0 (21 B) pointer server.dll:0x126fd28, getter server.dll:0x0f8b40 str "CDAC_Ability_Drow_Trueshot_Aura"
DECLARE_ENTITY_CLASS(CDAC_Ability_Drow_Trueshot_Aura);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Drow_Trueshot_Aura);
// src: server.dll:0x011330 (21 B) pointer server.dll:0x126fd30, getter server.dll:0x0f9320 str "CDAC_Ability_Puck_PhaseShift"
DECLARE_ENTITY_CLASS(CDAC_Ability_Puck_PhaseShift);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Puck_PhaseShift);
// src: server.dll:0x011380 (21 B) pointer server.dll:0x126fd38, getter server.dll:0x0f9d80 str "CDAC_Ability_Viper_Corrosive_Skin"
DECLARE_ENTITY_CLASS(CDAC_Ability_Viper_Corrosive_Skin);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Viper_Corrosive_Skin);
// src: server.dll:0x0113d0 (21 B) pointer server.dll:0x126fd40, getter server.dll:0x0fa730 str "CDAC_Ability_AntiMage_ManaBreak"
DECLARE_ENTITY_CLASS(CDAC_Ability_AntiMage_ManaBreak);
ENTITY_CLASS_INSTANCE(CDAC_Ability_AntiMage_ManaBreak);
// src: server.dll:0x011420 (21 B) pointer server.dll:0x126fd48, getter server.dll:0x0fb460 str "CDAC_Ability_Luna_MoonGlaive"
DECLARE_ENTITY_CLASS(CDAC_Ability_Luna_MoonGlaive);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Luna_MoonGlaive);
// src: server.dll:0x011850 (21 B) pointer server.dll:0x126fd60, getter server.dll:0x0ffe90 str "CDAC_Ability_WitchDoctor_ParalyzingCask"
DECLARE_ENTITY_CLASS(CDAC_Ability_WitchDoctor_ParalyzingCask);
ENTITY_CLASS_INSTANCE(CDAC_Ability_WitchDoctor_ParalyzingCask);
// src: server.dll:0x0118a0 (21 B) pointer server.dll:0x126fd68, getter server.dll:0x1023a0 str "CDAC_Ability_BountyHunter_ShurikenToss"
DECLARE_ENTITY_CLASS(CDAC_Ability_BountyHunter_ShurikenToss);
ENTITY_CLASS_INSTANCE(CDAC_Ability_BountyHunter_ShurikenToss);
// src: server.dll:0x0118f0 (21 B) pointer server.dll:0x126fd70, getter server.dll:0x102e40 str "CDAC_Ability_SandKing_BurrowStrike"
DECLARE_ENTITY_CLASS(CDAC_Ability_SandKing_BurrowStrike);
ENTITY_CLASS_INSTANCE(CDAC_Ability_SandKing_BurrowStrike);
// src: server.dll:0x011940 (21 B) pointer server.dll:0x126fd78, getter server.dll:0x105b70 str "CDAC_Juggernaut_BladeFury"
DECLARE_ENTITY_CLASS(CDAC_Juggernaut_BladeFury);
ENTITY_CLASS_INSTANCE(CDAC_Juggernaut_BladeFury);
// src: server.dll:0x011990 (21 B) pointer server.dll:0x126fd80, getter server.dll:0x1070b0 str "CDAC_QueenOfPain_ScreamOfPain"
DECLARE_ENTITY_CLASS(CDAC_QueenOfPain_ScreamOfPain);
ENTITY_CLASS_INSTANCE(CDAC_QueenOfPain_ScreamOfPain);
// src: server.dll:0x0119e0 (21 B) pointer server.dll:0x126fd88, getter server.dll:0x107bc0 str "CDAC_Ogre_Magi_Bloodlust"
DECLARE_ENTITY_CLASS(CDAC_Ogre_Magi_Bloodlust);
ENTITY_CLASS_INSTANCE(CDAC_Ogre_Magi_Bloodlust);
// src: server.dll:0x011a30 (21 B) pointer server.dll:0x126fd90, getter server.dll:0x1090c0 str "CDAC_Ability_Pudge_Pound"
DECLARE_ENTITY_CLASS(CDAC_Ability_Pudge_Pound);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Pudge_Pound);
// src: server.dll:0x011a80 (21 B) pointer server.dll:0x126fd98, getter server.dll:0x1093a0 str "CDAC_Pudge_MeatHook"
DECLARE_ENTITY_CLASS(CDAC_Pudge_MeatHook);
ENTITY_CLASS_INSTANCE(CDAC_Pudge_MeatHook);
// src: server.dll:0x011ad0 (21 B) pointer server.dll:0x126fda0, getter server.dll:0x10c080 str "CDAC_Timbersaw_WhirlingDeath"
DECLARE_ENTITY_CLASS(CDAC_Timbersaw_WhirlingDeath);
ENTITY_CLASS_INSTANCE(CDAC_Timbersaw_WhirlingDeath);
// src: server.dll:0x011b20 (21 B) pointer server.dll:0x126fda8, getter server.dll:0x10cac0 str "CDAC_Necrophos_DeathPulse"
DECLARE_ENTITY_CLASS(CDAC_Necrophos_DeathPulse);
ENTITY_CLASS_INSTANCE(CDAC_Necrophos_DeathPulse);
// src: server.dll:0x011b70 (21 B) pointer server.dll:0x126fdb0, getter server.dll:0x10d8d0 str "CDAC_Clockwerk_BatteryAssault"
DECLARE_ENTITY_CLASS(CDAC_Clockwerk_BatteryAssault);
ENTITY_CLASS_INSTANCE(CDAC_Clockwerk_BatteryAssault);
// src: server.dll:0x011bc0 (21 B) pointer server.dll:0x126fdb8, getter server.dll:0x10eca0 str "CDAC_Enigma_MidnightPulse"
DECLARE_ENTITY_CLASS(CDAC_Enigma_MidnightPulse);
ENTITY_CLASS_INSTANCE(CDAC_Enigma_MidnightPulse);
// src: server.dll:0x011c10 (21 B) pointer server.dll:0x126fdc0, getter server.dll:0x110260 str "CDAC_Ability_Medusa_StoneGaze"
DECLARE_ENTITY_CLASS(CDAC_Ability_Medusa_StoneGaze);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Medusa_StoneGaze);
// src: server.dll:0x011c60 (21 B) pointer server.dll:0x126fdc8, getter server.dll:0x113480 str "CDAC_Ability_Treant_LeechSeed"
DECLARE_ENTITY_CLASS(CDAC_Ability_Treant_LeechSeed);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Treant_LeechSeed);
// src: server.dll:0x011cb0 (21 B) pointer server.dll:0x126fdd0, getter server.dll:0x115c30 str "CDAC_Ability_Tusk_WalrusPunch"
DECLARE_ENTITY_CLASS(CDAC_Ability_Tusk_WalrusPunch);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Tusk_WalrusPunch);
// src: server.dll:0x011d00 (21 B) pointer server.dll:0x126fdd8, getter server.dll:0x1185d0 str "CDAC_Ability_Omniknight_Purification"
DECLARE_ENTITY_CLASS(CDAC_Ability_Omniknight_Purification);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Omniknight_Purification);
// src: server.dll:0x011d50 (21 B) pointer server.dll:0x126fde0, getter server.dll:0x119670 str "CDAC_Ability_LoneDruid_SpiritBear_Entangle"
DECLARE_ENTITY_CLASS(CDAC_Ability_LoneDruid_SpiritBear_Entangle);
ENTITY_CLASS_INSTANCE(CDAC_Ability_LoneDruid_SpiritBear_Entangle);
// src: server.dll:0x011da0 (21 B) pointer server.dll:0x126fde8, getter server.dll:0x11a810 str "CDAC_DoomBringer_Doom"
DECLARE_ENTITY_CLASS(CDAC_DoomBringer_Doom);
ENTITY_CLASS_INSTANCE(CDAC_DoomBringer_Doom);
// src: server.dll:0x011df0 (21 B) pointer server.dll:0x126fdf0, getter server.dll:0x11b470 str "CDAC_Venomancer_PlagueWard"
DECLARE_ENTITY_CLASS(CDAC_Venomancer_PlagueWard);
ENTITY_CLASS_INSTANCE(CDAC_Venomancer_PlagueWard);
// src: server.dll:0x011e40 (21 B) pointer server.dll:0x126fdf8, getter server.dll:0x11c060 str "CDAC_Ability_Venomancer_VenomousGale"
DECLARE_ENTITY_CLASS(CDAC_Ability_Venomancer_VenomousGale);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Venomancer_VenomousGale);
// src: server.dll:0x011e90 (21 B) pointer server.dll:0x126fe00, getter server.dll:0x11dd10 str "CDAC_Ability_Venomancer_PoisonSting"
DECLARE_ENTITY_CLASS(CDAC_Ability_Venomancer_PoisonSting);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Venomancer_PoisonSting);
// src: server.dll:0x011ee0 (21 B) pointer server.dll:0x126fe08, getter server.dll:0x11e3a0 str "CDAC_NaturesProphet_Summon"
DECLARE_ENTITY_CLASS(CDAC_NaturesProphet_Summon);
ENTITY_CLASS_INSTANCE(CDAC_NaturesProphet_Summon);
// src: server.dll:0x011f30 (21 B) pointer server.dll:0x126fe10, getter server.dll:0x11f1c0 str "CDAC_LoneDruid_SummonBear"
DECLARE_ENTITY_CLASS(CDAC_LoneDruid_SummonBear);
ENTITY_CLASS_INSTANCE(CDAC_LoneDruid_SummonBear);
// src: server.dll:0x011f80 (21 B) pointer server.dll:0x126fe18, getter server.dll:0x1200f0 str "CDAC_Lycan_WolfSpawnAndShift"
DECLARE_ENTITY_CLASS(CDAC_Lycan_WolfSpawnAndShift);
ENTITY_CLASS_INSTANCE(CDAC_Lycan_WolfSpawnAndShift);
// src: server.dll:0x011fd0 (21 B) pointer server.dll:0x126fe20, getter server.dll:0x1214f0 str "CDAC_TechiesBomb"
DECLARE_ENTITY_CLASS(CDAC_TechiesBomb);
ENTITY_CLASS_INSTANCE(CDAC_TechiesBomb);
// src: server.dll:0x012020 (21 B) pointer server.dll:0x126fe28, getter server.dll:0x122ba0 str "CDAC_Ability_Windrunner_Powershot"
DECLARE_ENTITY_CLASS(CDAC_Ability_Windrunner_Powershot);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Windrunner_Powershot);
// src: server.dll:0x012070 (21 B) pointer server.dll:0x126fe30, getter server.dll:0x1246f0 str "CDAC_Ability_Disruptor_StaticStorm"
DECLARE_ENTITY_CLASS(CDAC_Ability_Disruptor_StaticStorm);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Disruptor_StaticStorm);
// src: server.dll:0x0120c0 (21 B) pointer server.dll:0x126fe38, getter server.dll:0x1257d0 str "CDAC_Ability_Lina_LagunaBlade"
DECLARE_ENTITY_CLASS(CDAC_Ability_Lina_LagunaBlade);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Lina_LagunaBlade);
// src: server.dll:0x012110 (21 B) pointer server.dll:0x126fe40, getter server.dll:0x126940 str "CDAC_Ability_Abaddon_AphoticShield"
DECLARE_ENTITY_CLASS(CDAC_Ability_Abaddon_AphoticShield);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Abaddon_AphoticShield);
// src: server.dll:0x012160 (21 B) pointer server.dll:0x126fe48, getter server.dll:0x127de0 str "CDAC_Ability_Kunkka_GhostShip"
DECLARE_ENTITY_CLASS(CDAC_Ability_Kunkka_GhostShip);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Kunkka_GhostShip);
// src: server.dll:0x0121b0 (21 B) pointer server.dll:0x126fe50, getter server.dll:0x129f00 str "CDAC_Ability_ShadowShamanVoodoo"
DECLARE_ENTITY_CLASS(CDAC_Ability_ShadowShamanVoodoo);
ENTITY_CLASS_INSTANCE(CDAC_Ability_ShadowShamanVoodoo);
// src: server.dll:0x012200 (21 B) pointer server.dll:0x126fe58, getter server.dll:0x12a890 str "CDAC_Ability_CrystalMaiden_BrillianceAura"
DECLARE_ENTITY_CLASS(CDAC_Ability_CrystalMaiden_BrillianceAura);
ENTITY_CLASS_INSTANCE(CDAC_Ability_CrystalMaiden_BrillianceAura);
// src: server.dll:0x012250 (21 B) pointer server.dll:0x126fe60, getter server.dll:0x12af90 str "CDAC_Ability_Beastmaster_WildAxes"
DECLARE_ENTITY_CLASS(CDAC_Ability_Beastmaster_WildAxes);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Beastmaster_WildAxes);
// src: server.dll:0x0122a0 (21 B) pointer server.dll:0x126fe68, getter server.dll:0x12d190 str "CDAC_Ability_Sven_GodsStrength"
DECLARE_ENTITY_CLASS(CDAC_Ability_Sven_GodsStrength);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Sven_GodsStrength);
// src: server.dll:0x0122f0 (21 B) pointer server.dll:0x126fe70, getter server.dll:0x12de80 str "CDAC_Ability_Sven_Cleave"
DECLARE_ENTITY_CLASS(CDAC_Ability_Sven_Cleave);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Sven_Cleave);
// src: server.dll:0x012340 (21 B) pointer server.dll:0x126fe78, getter server.dll:0x12e610 str "CDAC_Ability_Lifestealer_Feast"
DECLARE_ENTITY_CLASS(CDAC_Ability_Lifestealer_Feast);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Lifestealer_Feast);
// src: server.dll:0x012390 (21 B) pointer server.dll:0x126fe80, getter server.dll:0x12edb0 str "CDAC_Ability_Sven_Great_Cleave"
DECLARE_ENTITY_CLASS(CDAC_Ability_Sven_Great_Cleave);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Sven_Great_Cleave);
// src: server.dll:0x0123e0 (21 B) pointer server.dll:0x126fe88, getter server.dll:0x12f580 str "CDAC_Ability_Warlock_Shadow_Word"
DECLARE_ENTITY_CLASS(CDAC_Ability_Warlock_Shadow_Word);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Warlock_Shadow_Word);
// src: server.dll:0x012430 (21 B) pointer server.dll:0x126fe90, getter server.dll:0x130f20 str "CDAC_Ability_Bloodseeker_BloodRage"
DECLARE_ENTITY_CLASS(CDAC_Ability_Bloodseeker_BloodRage);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Bloodseeker_BloodRage);
// src: server.dll:0x012480 (21 B) pointer server.dll:0x126fe98, getter server.dll:0x131d20 str "CDAC_ArcWarden_MagneticField"
DECLARE_ENTITY_CLASS(CDAC_ArcWarden_MagneticField);
ENTITY_CLASS_INSTANCE(CDAC_ArcWarden_MagneticField);
// src: server.dll:0x0124d0 (21 B) pointer server.dll:0x126fea0, getter server.dll:0x133190 str "CDAC_ArcWarden_TempestDouble"
DECLARE_ENTITY_CLASS(CDAC_ArcWarden_TempestDouble);
ENTITY_CLASS_INSTANCE(CDAC_ArcWarden_TempestDouble);
// src: server.dll:0x012520 (21 B) pointer server.dll:0x126fea8, getter server.dll:0x135090 str "CDAC_ArcWarden_TempestDouble_NoItems"
DECLARE_ENTITY_CLASS(CDAC_ArcWarden_TempestDouble_NoItems);
ENTITY_CLASS_INSTANCE(CDAC_ArcWarden_TempestDouble_NoItems);
// src: server.dll:0x012570 (21 B) pointer server.dll:0x126feb0, getter server.dll:0x1361e0 str "CDAC_Ability_SandKing_CausticFinale"
DECLARE_ENTITY_CLASS(CDAC_Ability_SandKing_CausticFinale);
ENTITY_CLASS_INSTANCE(CDAC_Ability_SandKing_CausticFinale);
// src: server.dll:0x0125c0 (21 B) pointer server.dll:0x126feb8, getter server.dll:0x137890 str "CDAC_Ability_Medusa_SplitShot"
DECLARE_ENTITY_CLASS(CDAC_Ability_Medusa_SplitShot);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Medusa_SplitShot);
// src: server.dll:0x012610 (21 B) pointer server.dll:0x126fec0, getter server.dll:0x138770 str "CDAC_Ability_BlackDragon_SplashAttack"
DECLARE_ENTITY_CLASS(CDAC_Ability_BlackDragon_SplashAttack);
ENTITY_CLASS_INSTANCE(CDAC_Ability_BlackDragon_SplashAttack);
// src: server.dll:0x012660 (21 B) pointer server.dll:0x126fec8, getter server.dll:0x138e30 str "CDAC_Ability_Roshan_SpellImmune"
DECLARE_ENTITY_CLASS(CDAC_Ability_Roshan_SpellImmune);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Roshan_SpellImmune);
// src: server.dll:0x0126b0 (21 B) pointer server.dll:0x126fed0, getter server.dll:0x139560 str "CDAC_Thunder_Lizard_Bloodlust"
DECLARE_ENTITY_CLASS(CDAC_Thunder_Lizard_Bloodlust);
ENTITY_CLASS_INSTANCE(CDAC_Thunder_Lizard_Bloodlust);
// src: server.dll:0x012700 (21 B) pointer server.dll:0x126fed8, getter server.dll:0x13b2e0 str "CDAC_Ability_FacelessVoid_TimeWalk"
DECLARE_ENTITY_CLASS(CDAC_Ability_FacelessVoid_TimeWalk);
ENTITY_CLASS_INSTANCE(CDAC_Ability_FacelessVoid_TimeWalk);
// src: server.dll:0x012750 (21 B) pointer server.dll:0x126fee0, getter server.dll:0x13c480 str "CDAC_Ability_FacelessVoid_Chronocube"
DECLARE_ENTITY_CLASS(CDAC_Ability_FacelessVoid_Chronocube);
ENTITY_CLASS_INSTANCE(CDAC_Ability_FacelessVoid_Chronocube);
// src: server.dll:0x0127a0 (21 B) pointer server.dll:0x126fee8, getter server.dll:0x13e0b0 str "CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake"
DECLARE_ENTITY_CLASS(CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake);
// src: server.dll:0x0127f0 (21 B) pointer server.dll:0x126fef0, getter server.dll:0x13e6f0 str "CDAC_Ability_Legion_Commander_Duel"
DECLARE_ENTITY_CLASS(CDAC_Ability_Legion_Commander_Duel);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Legion_Commander_Duel);
// src: server.dll:0x012840 (21 B) pointer server.dll:0x126fef8, getter server.dll:0x1429b0 str "CDAC_Ability_Nyx_Assassin_SpikedCarapace"
DECLARE_ENTITY_CLASS(CDAC_Ability_Nyx_Assassin_SpikedCarapace);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Nyx_Assassin_SpikedCarapace);
// src: server.dll:0x012890 (21 B) pointer server.dll:0x126ff00, getter server.dll:0x143970 str "CDAC_Ability_Nyx_Assassin_Vendetta"
DECLARE_ENTITY_CLASS(CDAC_Ability_Nyx_Assassin_Vendetta);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Nyx_Assassin_Vendetta);
// src: server.dll:0x0128e0 (21 B) pointer server.dll:0x126ff08, getter server.dll:0x144690 str "CDAC_Ability_Weaver_Shukuchi"
DECLARE_ENTITY_CLASS(CDAC_Ability_Weaver_Shukuchi);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Weaver_Shukuchi);
// src: server.dll:0x012930 (21 B) pointer server.dll:0x126ff10, getter server.dll:0x148130 str "CDAC_Ability_Broodmother_Spin_Web"
DECLARE_ENTITY_CLASS(CDAC_Ability_Broodmother_Spin_Web);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Broodmother_Spin_Web);
// src: server.dll:0x012980 (21 B) pointer server.dll:0x126ff18, getter server.dll:0x148f30 str "CDAC_Ability_Broodmother_Spawn_Spiderlings"
DECLARE_ENTITY_CLASS(CDAC_Ability_Broodmother_Spawn_Spiderlings);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Broodmother_Spawn_Spiderlings);
// src: server.dll:0x0129d0 (21 B) pointer server.dll:0x126ff20, getter server.dll:0x14b1a0 str "CDAC_Enigma_Primordial_Bonus"
DECLARE_ENTITY_CLASS(CDAC_Enigma_Primordial_Bonus);
ENTITY_CLASS_INSTANCE(CDAC_Enigma_Primordial_Bonus);
// src: server.dll:0x012a20 (21 B) pointer server.dll:0x126ff28, getter server.dll:0x14b5c0 str "CDAC_Gyrocopter_Deadeye_Bonus"
DECLARE_ENTITY_CLASS(CDAC_Gyrocopter_Deadeye_Bonus);
ENTITY_CLASS_INSTANCE(CDAC_Gyrocopter_Deadeye_Bonus);
// src: server.dll:0x012a70 (21 B) pointer server.dll:0x126ff30, getter server.dll:0x14be50 str "CDAC_FacelessVoid_Assassin_Bonus"
DECLARE_ENTITY_CLASS(CDAC_FacelessVoid_Assassin_Bonus);
ENTITY_CLASS_INSTANCE(CDAC_FacelessVoid_Assassin_Bonus);
// src: server.dll:0x012ac0 (21 B) pointer server.dll:0x126ff38, getter server.dll:0x14c570 str "CDAC_Lich_Mage_Bonus"
DECLARE_ENTITY_CLASS(CDAC_Lich_Mage_Bonus);
ENTITY_CLASS_INSTANCE(CDAC_Lich_Mage_Bonus);
// src: server.dll:0x012b10 (21 B) pointer server.dll:0x126ff40, getter server.dll:0x14c910 str "CDAC_Medusa_Hunter_Bonus"
DECLARE_ENTITY_CLASS(CDAC_Medusa_Hunter_Bonus);
ENTITY_CLASS_INSTANCE(CDAC_Medusa_Hunter_Bonus);
// src: server.dll:0x012b60 (21 B) pointer server.dll:0x126ff48, getter server.dll:0x14cfb0 str "CDAC_Techies_Inventor_Bonus"
DECLARE_ENTITY_CLASS(CDAC_Techies_Inventor_Bonus);
ENTITY_CLASS_INSTANCE(CDAC_Techies_Inventor_Bonus);
// src: server.dll:0x012bb0 (21 B) pointer server.dll:0x126ff50, getter server.dll:0x14d2c0 str "CDAC_VoidSpirit_Spirit_Bonus"
DECLARE_ENTITY_CLASS(CDAC_VoidSpirit_Spirit_Bonus);
ENTITY_CLASS_INSTANCE(CDAC_VoidSpirit_Spirit_Bonus);
// src: server.dll:0x012c00 (21 B) pointer server.dll:0x126ff58, getter server.dll:0x14d5d0 str "CDAC_Warlord_Troll_Bonus"
DECLARE_ENTITY_CLASS(CDAC_Warlord_Troll_Bonus);
ENTITY_CLASS_INSTANCE(CDAC_Warlord_Troll_Bonus);
// src: server.dll:0x012c50 (21 B) pointer server.dll:0x126ff60, getter server.dll:0x14df30 str "CDAC_Disruptor_Warlock_Bonus"
DECLARE_ENTITY_CLASS(CDAC_Disruptor_Warlock_Bonus);
ENTITY_CLASS_INSTANCE(CDAC_Disruptor_Warlock_Bonus);
// src: server.dll:0x012ca0 (21 B) pointer server.dll:0x126ff68, getter server.dll:0x14e240 str "CDAC_Sven_Knight_Bonus"
DECLARE_ENTITY_CLASS(CDAC_Sven_Knight_Bonus);
ENTITY_CLASS_INSTANCE(CDAC_Sven_Knight_Bonus);
// src: server.dll:0x012cf0 (21 B) pointer server.dll:0x126ff70, getter server.dll:0x14f490 str "CDAC_Ability_Hobgen_Firebomb"
DECLARE_ENTITY_CLASS(CDAC_Ability_Hobgen_Firebomb);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Hobgen_Firebomb);
// src: server.dll:0x012d40 (21 B) pointer server.dll:0x126ff78, getter server.dll:0x1503a0 str "CDAC_Ability_Wisp_Tether"
DECLARE_ENTITY_CLASS(CDAC_Ability_Wisp_Tether);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Wisp_Tether);
// src: server.dll:0x012d90 (21 B) pointer server.dll:0x126ff80, getter server.dll:0x152f70 str "CDAC_Ability_Wisp_Relocate"
DECLARE_ENTITY_CLASS(CDAC_Ability_Wisp_Relocate);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Wisp_Relocate);
// src: server.dll:0x012de0 (21 B) pointer server.dll:0x126ff88, getter server.dll:0x156000 str "CDAC_Ability_Magnus_Empower"
DECLARE_ENTITY_CLASS(CDAC_Ability_Magnus_Empower);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Magnus_Empower);
// src: server.dll:0x012e30 (21 B) pointer server.dll:0x126ff90, getter server.dll:0x157000 str "CDAC_Ability_Shadow_Demon_Demonic_Purge"
DECLARE_ENTITY_CLASS(CDAC_Ability_Shadow_Demon_Demonic_Purge);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Shadow_Demon_Demonic_Purge);
// src: server.dll:0x012e80 (21 B) pointer server.dll:0x126ff98, getter server.dll:0x158ff0 str "CDAC_Ability_Bristleback_QuillSpray"
DECLARE_ENTITY_CLASS(CDAC_Ability_Bristleback_QuillSpray);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Bristleback_QuillSpray);
// src: server.dll:0x012ed0 (21 B) pointer server.dll:0x126ffa0, getter server.dll:0x15a620 str "CDAC_Ability_Dazzle_ShadowWave"
DECLARE_ENTITY_CLASS(CDAC_Ability_Dazzle_ShadowWave);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Dazzle_ShadowWave);
// src: server.dll:0x012f20 (21 B) pointer server.dll:0x126ffa8, getter server.dll:0x15cd90 str "CDAC_Ability_CrystalMaiden_Frostbite"
DECLARE_ENTITY_CLASS(CDAC_Ability_CrystalMaiden_Frostbite);
ENTITY_CLASS_INSTANCE(CDAC_Ability_CrystalMaiden_Frostbite);
// src: server.dll:0x012f70 (21 B) pointer server.dll:0x126ffb0, getter server.dll:0x15da00 str "CDAC_Ability_Storm_Spirit_Ball_Lightning"
DECLARE_ENTITY_CLASS(CDAC_Ability_Storm_Spirit_Ball_Lightning);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Storm_Spirit_Ball_Lightning);
// src: server.dll:0x012fc0 (21 B) pointer server.dll:0x126ffb8, getter server.dll:0x15f530 str "CDAC_Ability_EmberSpirit_SleightOfFist"
DECLARE_ENTITY_CLASS(CDAC_Ability_EmberSpirit_SleightOfFist);
ENTITY_CLASS_INSTANCE(CDAC_Ability_EmberSpirit_SleightOfFist);
// src: server.dll:0x013010 (21 B) pointer server.dll:0x126ffc0, getter server.dll:0x1625b0 str "CDAC_Ability_Earth_Spirit_Geomagnetic_Grip"
DECLARE_ENTITY_CLASS(CDAC_Ability_Earth_Spirit_Geomagnetic_Grip);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Earth_Spirit_Geomagnetic_Grip);
// src: server.dll:0x013060 (21 B) pointer server.dll:0x126ffc8, getter server.dll:0x163e00 str "CDAC_Ability_VoidSpirit_Dissimilate"
DECLARE_ENTITY_CLASS(CDAC_Ability_VoidSpirit_Dissimilate);
ENTITY_CLASS_INSTANCE(CDAC_Ability_VoidSpirit_Dissimilate);
// src: server.dll:0x0130b0 (21 B) pointer server.dll:0x126ffd0, getter server.dll:0x166fb0 str "CDAC_Ability_GrannyLizard_ShotgunBlast"
DECLARE_ENTITY_CLASS(CDAC_Ability_GrannyLizard_ShotgunBlast);
ENTITY_CLASS_INSTANCE(CDAC_Ability_GrannyLizard_ShotgunBlast);
// src: server.dll:0x013100 (21 B) pointer server.dll:0x126ffd8, getter server.dll:0x168c70 str "CDAC_Ability_GrannyLizard_Bazooka"
DECLARE_ENTITY_CLASS(CDAC_Ability_GrannyLizard_Bazooka);
ENTITY_CLASS_INSTANCE(CDAC_Ability_GrannyLizard_Bazooka);
// src: server.dll:0x013150 (21 B) pointer server.dll:0x126ffe0, getter server.dll:0x16ba40 str "CDAC_Ability_LegionCommander_ChampionBonus"
DECLARE_ENTITY_CLASS(CDAC_Ability_LegionCommander_ChampionBonus);
ENTITY_CLASS_INSTANCE(CDAC_Ability_LegionCommander_ChampionBonus);
// src: server.dll:0x0131a0 (21 B) pointer server.dll:0x126ffe8, getter server.dll:0x16bd20 str "CDAC_Ability_EmberSpirit_Element"
DECLARE_ENTITY_CLASS(CDAC_Ability_EmberSpirit_Element);
ENTITY_CLASS_INSTANCE(CDAC_Ability_EmberSpirit_Element);
// src: server.dll:0x0131f0 (21 B) pointer server.dll:0x126fff0, getter server.dll:0x16bff0 str "CDAC_Ability_VoidSpirit_Element"
DECLARE_ENTITY_CLASS(CDAC_Ability_VoidSpirit_Element);
ENTITY_CLASS_INSTANCE(CDAC_Ability_VoidSpirit_Element);
// src: server.dll:0x013240 (21 B) pointer server.dll:0x126fff8, getter server.dll:0x16c2c0 str "CDAC_Ability_StormSpirit_Element"
DECLARE_ENTITY_CLASS(CDAC_Ability_StormSpirit_Element);
ENTITY_CLASS_INSTANCE(CDAC_Ability_StormSpirit_Element);
// src: server.dll:0x013290 (21 B) pointer server.dll:0x1270000, getter server.dll:0x16c590 str "CDAC_Ability_EarthSpirit_Element"
DECLARE_ENTITY_CLASS(CDAC_Ability_EarthSpirit_Element);
ENTITY_CLASS_INSTANCE(CDAC_Ability_EarthSpirit_Element);
// src: server.dll:0x0132e0 (21 B) pointer server.dll:0x1270008, getter server.dll:0x16c860 str "CDAC_Ability_LegionCommander_Element"
DECLARE_ENTITY_CLASS(CDAC_Ability_LegionCommander_Element);
ENTITY_CLASS_INSTANCE(CDAC_Ability_LegionCommander_Element);
// src: server.dll:0x013330 (21 B) pointer server.dll:0x1270010, getter server.dll:0x16cb30 str "CDAC_Ability_Axe_Culling_Blade"
DECLARE_ENTITY_CLASS(CDAC_Ability_Axe_Culling_Blade);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Axe_Culling_Blade);
// src: server.dll:0x013380 (21 B) pointer server.dll:0x1270018, getter server.dll:0x16d6e0 str "CDAC_Ability_Axe_CounterHelix"
DECLARE_ENTITY_CLASS(CDAC_Ability_Axe_CounterHelix);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Axe_CounterHelix);
// src: server.dll:0x0133d0 (21 B) pointer server.dll:0x1270020, getter server.dll:0x16e290 str "CDAC_ShadowShaman_MassSerpentWard"
DECLARE_ENTITY_CLASS(CDAC_ShadowShaman_MassSerpentWard);
ENTITY_CLASS_INSTANCE(CDAC_ShadowShaman_MassSerpentWard);
// src: server.dll:0x013420 (21 B) pointer server.dll:0x1270028, getter server.dll:0x16fb60 str "CDAC_Ability_Windrunner_Shackleshot"
DECLARE_ENTITY_CLASS(CDAC_Ability_Windrunner_Shackleshot);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Windrunner_Shackleshot);
// src: server.dll:0x013470 (21 B) pointer server.dll:0x1270030, getter server.dll:0x171370 str "CDAC_Ability_Razor_StaticLink"
DECLARE_ENTITY_CLASS(CDAC_Ability_Razor_StaticLink);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Razor_StaticLink);
// src: server.dll:0x0134c0 (21 B) pointer server.dll:0x1270038, getter server.dll:0x171fd0 str "CDAC_Ability_CrystalMaiden_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_CrystalMaiden_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_CrystalMaiden_3star);
// src: server.dll:0x013510 (21 B) pointer server.dll:0x1270040, getter server.dll:0x172550 str "CDAC_Ability_Terrorblade_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_Terrorblade_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Terrorblade_3star);
// src: server.dll:0x013560 (21 B) pointer server.dll:0x1270048, getter server.dll:0x172ec0 str "CDAC_Ability_Tiny_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_Tiny_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Tiny_3star);
// src: server.dll:0x0135b0 (21 B) pointer server.dll:0x1270050, getter server.dll:0x1736f0 str "CDAC_Ability_Luna_Eclipse"
DECLARE_ENTITY_CLASS(CDAC_Ability_Luna_Eclipse);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Luna_Eclipse);
// src: server.dll:0x013600 (21 B) pointer server.dll:0x1270058, getter server.dll:0x175730 str "CDAC_Ability_Dazzle_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_Dazzle_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Dazzle_3star);
// src: server.dll:0x013650 (21 B) pointer server.dll:0x1270060, getter server.dll:0x176500 str "CDAC_Ability_Broodmother_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_Broodmother_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Broodmother_3star);
// src: server.dll:0x0136a0 (21 B) pointer server.dll:0x1270068, getter server.dll:0x176eb0 str "CDAC_Ability_Pudge_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_Pudge_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Pudge_3star);
// src: server.dll:0x0136f0 (21 B) pointer server.dll:0x1270070, getter server.dll:0x177ae0 str "CDAC_Ability_Viper_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_Viper_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Viper_3star);
// src: server.dll:0x013740 (21 B) pointer server.dll:0x1270078, getter server.dll:0x178e10 str "CDAC_Ability_Beastmaster_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_Beastmaster_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Beastmaster_3star);
// src: server.dll:0x013790 (21 B) pointer server.dll:0x1270080, getter server.dll:0x179310 str "CDAC_Ability_Juggernaut_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_Juggernaut_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Juggernaut_3star);
// src: server.dll:0x0137e0 (21 B) pointer server.dll:0x1270088, getter server.dll:0x1798a0 str "CDAC_Ability_QueenofPain_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_QueenofPain_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_QueenofPain_3star);
// src: server.dll:0x013830 (21 B) pointer server.dll:0x1270090, getter server.dll:0x179ec0 str "CDAC_Ability_DrowRanger_FrostArrow"
DECLARE_ENTITY_CLASS(CDAC_Ability_DrowRanger_FrostArrow);
ENTITY_CLASS_INSTANCE(CDAC_Ability_DrowRanger_FrostArrow);
// src: server.dll:0x013880 (21 B) pointer server.dll:0x1270098, getter server.dll:0x17a6c0 str "CDAC_Ability_Abaddon_Frostmourne"
DECLARE_ENTITY_CLASS(CDAC_Ability_Abaddon_Frostmourne);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Abaddon_Frostmourne);
// src: server.dll:0x0138d0 (21 B) pointer server.dll:0x12700a0, getter server.dll:0x17af80 str "CDAC_Ability_Morphling_Champion"
DECLARE_ENTITY_CLASS(CDAC_Ability_Morphling_Champion);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Morphling_Champion);
// src: server.dll:0x013920 (21 B) pointer server.dll:0x12700a8, getter server.dll:0x17b8c0 str "CDAC_Ability_Shadow_Fiend_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_Shadow_Fiend_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Shadow_Fiend_3star);
// src: server.dll:0x013970 (21 B) pointer server.dll:0x12700b0, getter server.dll:0x17bc20 str "CDAC_Ability_Magnus_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_Magnus_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Magnus_3star);
// src: server.dll:0x0139c0 (21 B) pointer server.dll:0x12700b8, getter server.dll:0x17cab0 str "CDAC_Ability_StormSpirit_Overload"
DECLARE_ENTITY_CLASS(CDAC_Ability_StormSpirit_Overload);
ENTITY_CLASS_INSTANCE(CDAC_Ability_StormSpirit_Overload);
// src: server.dll:0x013a10 (21 B) pointer server.dll:0x12700c0, getter server.dll:0x17dd00 str "CDAC_Ability_Lifestealer_Rage"
DECLARE_ENTITY_CLASS(CDAC_Ability_Lifestealer_Rage);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Lifestealer_Rage);
// src: server.dll:0x018300 (21 B) pointer server.dll:0x12706d8, getter server.dll:0x225d40 str "CDAC_Ability_Barricade_Aura"
DECLARE_ENTITY_CLASS(CDAC_Ability_Barricade_Aura);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Barricade_Aura);
// src: server.dll:0x018350 (21 B) pointer server.dll:0x1270768, getter server.dll:0x227260 str "CDAC_Ability_Barricade_Aura_Rot1"
DECLARE_ENTITY_CLASS(CDAC_Ability_Barricade_Aura_Rot1);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Barricade_Aura_Rot1);
// src: server.dll:0x026350 (21 B) pointer server.dll:0x1272658, getter server.dll:0x24f470 str "CDAC_Ability_Tombstone_Raise_Zombies_Old"
DECLARE_ENTITY_CLASS(CDAC_Ability_Tombstone_Raise_Zombies_Old);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Tombstone_Raise_Zombies_Old);
// src: server.dll:0x0263a0 (21 B) pointer server.dll:0x12726e8, getter server.dll:0x250120 str "CDAC_Ability_Barricade_Aura_Old"
DECLARE_ENTITY_CLASS(CDAC_Ability_Barricade_Aura_Old);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Barricade_Aura_Old);
// src: server.dll:0x0263f0 (21 B) pointer server.dll:0x1272778, getter server.dll:0x251010 str "CDAC_TargetDummyTauntOld"
DECLARE_ENTITY_CLASS(CDAC_TargetDummyTauntOld);
ENTITY_CLASS_INSTANCE(CDAC_TargetDummyTauntOld);
// src: server.dll:0x026440 (21 B) pointer server.dll:0x1272808, getter server.dll:0x251a20 str "CDAC_Ability_HealingWard_HealingAura_Old"
DECLARE_ENTITY_CLASS(CDAC_Ability_HealingWard_HealingAura_Old);
ENTITY_CLASS_INSTANCE(CDAC_Ability_HealingWard_HealingAura_Old);
// src: server.dll:0x02ac70 (21 B) pointer server.dll:0x1273348, getter server.dll:0x26ce10 str "CDAC_Ability_HealingWard_HealingAura"
DECLARE_ENTITY_CLASS(CDAC_Ability_HealingWard_HealingAura);
ENTITY_CLASS_INSTANCE(CDAC_Ability_HealingWard_HealingAura);
// src: server.dll:0x02d290 (21 B) pointer server.dll:0x12738e8, getter server.dll:0x275610 str "CDAC_MangoTree_MangoThrow"
DECLARE_ENTITY_CLASS(CDAC_MangoTree_MangoThrow);
ENTITY_CLASS_INSTANCE(CDAC_MangoTree_MangoThrow);
// src: server.dll:0x033820 (21 B) pointer server.dll:0x1273df0, getter server.dll:0x290a60 str "CDAC_TargetDummyTaunt"
DECLARE_ENTITY_CLASS(CDAC_TargetDummyTaunt);
ENTITY_CLASS_INSTANCE(CDAC_TargetDummyTaunt);
// src: server.dll:0x033c30 (21 B) pointer server.dll:0x1273df8, getter server.dll:0x2921b0 str "CDAC_Ability_Tombstone_Raise_Zombies"
DECLARE_ENTITY_CLASS(CDAC_Ability_Tombstone_Raise_Zombies);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Tombstone_Raise_Zombies);
// src: server.dll:0x038620 (21 B) pointer server.dll:0x1274118, getter server.dll:0x2c7d90 str "CDAC_NPC_AssassinBase"
DECLARE_ENTITY_CLASS(CDAC_NPC_AssassinBase);
ENTITY_CLASS_INSTANCE(CDAC_NPC_AssassinBase);
// src: server.dll:0x038670 (21 B) pointer server.dll:0x12741a8, getter server.dll:0x2c8fd0 str "CDAC_NPC_Bloodseeker"
DECLARE_ENTITY_CLASS(CDAC_NPC_Bloodseeker);
ENTITY_CLASS_INSTANCE(CDAC_NPC_Bloodseeker);
// src: server.dll:0x0386c0 (21 B) pointer server.dll:0x1274238, getter server.dll:0x2c96a0 str "CDAC_NPC_ArcWarden"
DECLARE_ENTITY_CLASS(CDAC_NPC_ArcWarden);
ENTITY_CLASS_INSTANCE(CDAC_NPC_ArcWarden);
// src: server.dll:0x03bdd0 (21 B) pointer server.dll:0x1274448, getter server.dll:0x2f45b0 str "CDAC_Ability_VengefulSpirit_WaveOfTerror"
DECLARE_ENTITY_CLASS(CDAC_Ability_VengefulSpirit_WaveOfTerror);
ENTITY_CLASS_INSTANCE(CDAC_Ability_VengefulSpirit_WaveOfTerror);
// src: server.dll:0x03be20 (21 B) pointer server.dll:0x1274538, getter server.dll:0x2f5720 str "CDAC_Ability_VengefulSpirit_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_VengefulSpirit_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_VengefulSpirit_3star);
// src: server.dll:0x03be70 (21 B) pointer server.dll:0x12745c8, getter server.dll:0x2f5f70 str "CDAC_Ability_DeathProphet_Exorcism"
DECLARE_ENTITY_CLASS(CDAC_Ability_DeathProphet_Exorcism);
ENTITY_CLASS_INSTANCE(CDAC_Ability_DeathProphet_Exorcism);
// src: server.dll:0x03bec0 (21 B) pointer server.dll:0x1274658, getter server.dll:0x2f8fe0 str "CDAC_Ability_SpiritBreaker_ChargeOfDarkness"
DECLARE_ENTITY_CLASS(CDAC_Ability_SpiritBreaker_ChargeOfDarkness);
ENTITY_CLASS_INSTANCE(CDAC_Ability_SpiritBreaker_ChargeOfDarkness);
// src: server.dll:0x03bf10 (21 B) pointer server.dll:0x12746e8, getter server.dll:0x2fd010 str "CDAC_Ability_SpiritBreaker_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_SpiritBreaker_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_SpiritBreaker_3star);
// src: server.dll:0x03bf60 (21 B) pointer server.dll:0x1274838, getter server.dll:0x2fd7f0 str "CDAC_Ability_Meepo_Poof"
DECLARE_ENTITY_CLASS(CDAC_Ability_Meepo_Poof);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Meepo_Poof);
// src: server.dll:0x03bfb0 (21 B) pointer server.dll:0x12748c8, getter server.dll:0x300020 str "CDAC_Ability_Meepo_DividedWeStand"
DECLARE_ENTITY_CLASS(CDAC_Ability_Meepo_DividedWeStand);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Meepo_DividedWeStand);
// src: server.dll:0x03c000 (21 B) pointer server.dll:0x1274958, getter server.dll:0x301710 str "CDAC_Ability_WraithKing_WraithfireBlast"
DECLARE_ENTITY_CLASS(CDAC_Ability_WraithKing_WraithfireBlast);
ENTITY_CLASS_INSTANCE(CDAC_Ability_WraithKing_WraithfireBlast);
// src: server.dll:0x03c050 (21 B) pointer server.dll:0x12749e8, getter server.dll:0x302cd0 str "CDAC_Ability_WraithKing_RaiseDead"
DECLARE_ENTITY_CLASS(CDAC_Ability_WraithKing_RaiseDead);
ENTITY_CLASS_INSTANCE(CDAC_Ability_WraithKing_RaiseDead);
// src: server.dll:0x03c0a0 (21 B) pointer server.dll:0x1274a78, getter server.dll:0x302fa0 str "CDAC_Ability_Rubick_FadeBolt"
DECLARE_ENTITY_CLASS(CDAC_Ability_Rubick_FadeBolt);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Rubick_FadeBolt);
// src: server.dll:0x03c0f0 (21 B) pointer server.dll:0x1274b08, getter server.dll:0x304590 str "CDAC_Ability_Rubick_SpellSteal"
DECLARE_ENTITY_CLASS(CDAC_Ability_Rubick_SpellSteal);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Rubick_SpellSteal);
// src: server.dll:0x03c140 (21 B) pointer server.dll:0x1274b98, getter server.dll:0x305b50 str "CDAC_Ability_Lich_FrostShield"
DECLARE_ENTITY_CLASS(CDAC_Ability_Lich_FrostShield);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Lich_FrostShield);
// src: server.dll:0x03c190 (21 B) pointer server.dll:0x1274c28, getter server.dll:0x307740 str "CDAC_Ability_Pangolier_ShieldCrash"
DECLARE_ENTITY_CLASS(CDAC_Ability_Pangolier_ShieldCrash);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Pangolier_ShieldCrash);
// src: server.dll:0x03c1e0 (21 B) pointer server.dll:0x1274dd8, getter server.dll:0x309a40 str "CDAC_Ability_Spectre_SpectralDagger"
DECLARE_ENTITY_CLASS(CDAC_Ability_Spectre_SpectralDagger);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Spectre_SpectralDagger);
// src: server.dll:0x03c230 (21 B) pointer server.dll:0x1274e68, getter server.dll:0x30bf00 str "CDAC_Ability_Spectre_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_Spectre_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Spectre_3star);
// src: server.dll:0x03c280 (21 B) pointer server.dll:0x1274ef8, getter server.dll:0x30d380 str "CDAC_Ability_Enchantress_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_Enchantress_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Enchantress_3star);
// src: server.dll:0x03c2d0 (21 B) pointer server.dll:0x1274f88, getter server.dll:0x30e070 str "CDAC_Ability_BountyHunter_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_BountyHunter_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_BountyHunter_3star);
// src: server.dll:0x03c320 (21 B) pointer server.dll:0x1275018, getter server.dll:0x30e9e0 str "CDAC_Ability_Kunkka_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_Kunkka_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Kunkka_3star);
// src: server.dll:0x03c370 (21 B) pointer server.dll:0x12750a8, getter server.dll:0x30fa20 str "CDAC_Ability_Alchemist_3star"
DECLARE_ENTITY_CLASS(CDAC_Ability_Alchemist_3star);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Alchemist_3star);
// src: server.dll:0x03c3c0 (21 B) pointer server.dll:0x1275138, getter server.dll:0x3107e0 str "CDAC_Ability_WildAlliance_Crit"
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_Crit);
ENTITY_CLASS_INSTANCE(CDAC_Ability_WildAlliance_Crit);
// src: server.dll:0x03c410 (21 B) pointer server.dll:0x12751c8, getter server.dll:0x310e80 str "CDAC_Ability_WildAlliance_Evasion"
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_Evasion);
ENTITY_CLASS_INSTANCE(CDAC_Ability_WildAlliance_Evasion);
// src: server.dll:0x03c460 (21 B) pointer server.dll:0x1275708, getter server.dll:0x3114a0 str "CDAC_Ability_WildAlliance_Enchantress"
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_Enchantress);
ENTITY_CLASS_INSTANCE(CDAC_Ability_WildAlliance_Enchantress);
// src: server.dll:0x03c4b0 (21 B) pointer server.dll:0x1275798, getter server.dll:0x311820 str "CDAC_Ability_WildAlliance_Magnus"
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_Magnus);
ENTITY_CLASS_INSTANCE(CDAC_Ability_WildAlliance_Magnus);
// src: server.dll:0x03c500 (21 B) pointer server.dll:0x12757a0, getter server.dll:0x312540 str "CDAC_Ability_WildAlliance_TreantProtector"
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_TreantProtector);
ENTITY_CLASS_INSTANCE(CDAC_Ability_WildAlliance_TreantProtector);
// src: server.dll:0x03c550 (21 B) pointer server.dll:0x12757a8, getter server.dll:0x312c50 str "CDAC_Ability_WildAlliance_Beastmaster"
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_Beastmaster);
ENTITY_CLASS_INSTANCE(CDAC_Ability_WildAlliance_Beastmaster);
// src: server.dll:0x03c5a0 (21 B) pointer server.dll:0x12757b0, getter server.dll:0x313680 str "CDAC_Ability_WildAlliance_LoneDruid"
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_LoneDruid);
ENTITY_CLASS_INSTANCE(CDAC_Ability_WildAlliance_LoneDruid);
// src: server.dll:0x03c5f0 (21 B) pointer server.dll:0x12757b8, getter server.dll:0x314140 str "CDAC_Ability_WildAlliance_NaturesProphet"
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_NaturesProphet);
ENTITY_CLASS_INSTANCE(CDAC_Ability_WildAlliance_NaturesProphet);
// src: server.dll:0x03c640 (21 B) pointer server.dll:0x12757c0, getter server.dll:0x314700 str "CDAC_Ability_WildAlliance_SplashAttack"
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_SplashAttack);
ENTITY_CLASS_INSTANCE(CDAC_Ability_WildAlliance_SplashAttack);
// src: server.dll:0x045c80 (21 B) pointer server.dll:0x12758a8, getter server.dll:0x353ed0 str "CDAC_Ability_Cinderwall_Aura"
DECLARE_ENTITY_CLASS(CDAC_Ability_Cinderwall_Aura);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Cinderwall_Aura);
// src: server.dll:0x048430 (21 B) pointer server.dll:0x1275cf8, getter server.dll:0x354b80 str "CDAC_Ability_Anessix_Passive"
DECLARE_ENTITY_CLASS(CDAC_Ability_Anessix_Passive);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Anessix_Passive);
// src: server.dll:0x048480 (21 B) pointer server.dll:0x1275d88, getter server.dll:0x3563f0 str "CDAC_Ability_DemonWarriorProtect"
DECLARE_ENTITY_CLASS(CDAC_Ability_DemonWarriorProtect);
ENTITY_CLASS_INSTANCE(CDAC_Ability_DemonWarriorProtect);
// src: server.dll:0x0484d0 (21 B) pointer server.dll:0x1275e18, getter server.dll:0x3579c0 str "CDAC_Ability_DemonWarriorBash"
DECLARE_ENTITY_CLASS(CDAC_Ability_DemonWarriorBash);
ENTITY_CLASS_INSTANCE(CDAC_Ability_DemonWarriorBash);
// src: server.dll:0x048520 (21 B) pointer server.dll:0x1275ea8, getter server.dll:0x358750 str "CDAC_Ability_AnessixArcherPassive"
DECLARE_ENTITY_CLASS(CDAC_Ability_AnessixArcherPassive);
ENTITY_CLASS_INSTANCE(CDAC_Ability_AnessixArcherPassive);
// src: server.dll:0x04dfc0 (21 B) pointer server.dll:0x1276538, getter server.dll:0x389c80 str "CDAC_Ability_Hobgen_Passive"
DECLARE_ENTITY_CLASS(CDAC_Ability_Hobgen_Passive);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Hobgen_Passive);
// src: server.dll:0x050450 (21 B) pointer server.dll:0x1276868, getter server.dll:0x394900 str "CDAC_Ability_Jull_Passive"
DECLARE_ENTITY_CLASS(CDAC_Ability_Jull_Passive);
ENTITY_CLASS_INSTANCE(CDAC_Ability_Jull_Passive);
// src: server.dll:0x051ab0 (21 B) pointer server.dll:0x1277198, getter server.dll:0x3c68a0 str "CPointEntity"
DECLARE_ENTITY_CLASS(CPointEntity);
ENTITY_CLASS_INSTANCE(CPointEntity);
// src: server.dll:0x051ea0 (21 B) pointer server.dll:0x12772b8, getter server.dll:0x3b0cf0 str "CEnvCombinedLightProbeVolume"
DECLARE_ENTITY_CLASS(CEnvCombinedLightProbeVolume);
ENTITY_CLASS_INSTANCE(CEnvCombinedLightProbeVolume);
// src: server.dll:0x0520a0 (21 B) pointer server.dll:0x1277538, getter server.dll:0x3b29f0 str "CEnvCubemap"
DECLARE_ENTITY_CLASS(CEnvCubemap);
ENTITY_CLASS_INSTANCE(CEnvCubemap);
// src: server.dll:0x0520c0 (21 B) pointer server.dll:0x12775c8, getter server.dll:0x3b2d70 str "CEnvCubemapBox"
DECLARE_ENTITY_CLASS(CEnvCubemapBox);
ENTITY_CLASS_INSTANCE(CEnvCubemapBox);
// src: server.dll:0x0524b0 (21 B) pointer server.dll:0x12779b8, getter server.dll:0x3b5460 str "CEnvLightProbeVolume"
DECLARE_ENTITY_CLASS(CEnvLightProbeVolume);
ENTITY_CLASS_INSTANCE(CEnvLightProbeVolume);
// src: server.dll:0x052570 (21 B) pointer server.dll:0x12779c8, getter server.dll:0x3b7c70 str "CEnvSky"
DECLARE_ENTITY_CLASS(CEnvSky);
ENTITY_CLASS_INSTANCE(CEnvSky);
// src: server.dll:0x052e50 (21 B) pointer server.dll:0x1277b58, getter server.dll:0x3bf410 str "CTonemapController2Alias_env_tonemap_controller2"
DECLARE_ENTITY_CLASS(CTonemapController2Alias_env_tonemap_controller2);
ENTITY_CLASS_INSTANCE(CTonemapController2Alias_env_tonemap_controller2);
// src: server.dll:0x053120 (21 B) pointer server.dll:0x1277b68, getter server.dll:0x3bf140 str "CTonemapTrigger"
DECLARE_ENTITY_CLASS(CTonemapTrigger);
ENTITY_CLASS_INSTANCE(CTonemapTrigger);
// src: server.dll:0x053a10 (21 B) pointer server.dll:0x1277b88, getter server.dll:0x3cb610 str "CFogTrigger"
DECLARE_ENTITY_CLASS(CFogTrigger);
ENTITY_CLASS_INSTANCE(CFogTrigger);
// src: server.dll:0x053a30 (21 B) pointer server.dll:0x1277b90, getter server.dll:0x3d5a00 str "CFogController"
DECLARE_ENTITY_CLASS(CFogController);
ENTITY_CLASS_INSTANCE(CFogController);
// src: server.dll:0x053a50 (21 B) pointer server.dll:0x1277b98, getter server.dll:0x3cc330 str "CInfoTarget"
DECLARE_ENTITY_CLASS(CInfoTarget);
ENTITY_CLASS_INSTANCE(CInfoTarget);
// src: server.dll:0x053aa0 (21 B) pointer server.dll:0x1277ba0, getter server.dll:0x3cc710 str "CInfoParticleTarget"
DECLARE_ENTITY_CLASS(CInfoParticleTarget);
ENTITY_CLASS_INSTANCE(CInfoParticleTarget);
// src: server.dll:0x053eb0 (21 B) pointer server.dll:0x1277bb0, getter server.dll:0x3cd3b0 str "CInfoWorldLayer"
DECLARE_ENTITY_CLASS(CInfoWorldLayer);
ENTITY_CLASS_INSTANCE(CInfoWorldLayer);
// src: server.dll:0x054340 (21 B) pointer server.dll:0x1277bc0, getter server.dll:0x3ce580 str "CLightEntity"
DECLARE_ENTITY_CLASS(CLightEntity);
ENTITY_CLASS_INSTANCE(CLightEntity);
// src: server.dll:0x054a80 (21 B) pointer server.dll:0x1277be0, getter server.dll:0x3cf6f0 str "CLightEnvironmentEntity"
DECLARE_ENTITY_CLASS(CLightEnvironmentEntity);
ENTITY_CLASS_INSTANCE(CLightEnvironmentEntity);
// src: server.dll:0x0550b0 (21 B) pointer server.dll:0x1277c00, getter server.dll:0x3d3190 str "CPostProcessingVolume"
DECLARE_ENTITY_CLASS(CPostProcessingVolume);
ENTITY_CLASS_INSTANCE(CPostProcessingVolume);
// src: server.dll:0x055770 (21 B) pointer server.dll:0x1277c80, getter server.dll:0x3dfe30 str "CBaseViewModel"
DECLARE_ENTITY_CLASS(CBaseViewModel);
ENTITY_CLASS_INSTANCE(CBaseViewModel);
// src: server.dll:0x055bd0 (21 B) pointer server.dll:0x1277c98, getter server.dll:0x3df760 str "CGameRulesProxy"
DECLARE_ENTITY_CLASS(CGameRulesProxy);
ENTITY_CLASS_INSTANCE(CGameRulesProxy);
// src: server.dll:0x0589a0 (21 B) pointer server.dll:0x1278df8, getter server.dll:0x423ae0 str "CAmbientGeneric"
DECLARE_ENTITY_CLASS(CAmbientGeneric);
ENTITY_CLASS_INSTANCE(CAmbientGeneric);
// src: server.dll:0x0589c0 (21 B) pointer server.dll:0x1278e88, getter server.dll:0x437aa0 str "CBaseAnimating"
DECLARE_ENTITY_CLASS(CBaseAnimating);
ENTITY_CLASS_INSTANCE(CBaseAnimating);
// src: server.dll:0x0589e0 (21 B) pointer server.dll:0x1278f18, getter server.dll:0x437320 str "CBaseAnimatingOverlay"
DECLARE_ENTITY_CLASS(CBaseAnimatingOverlay);
ENTITY_CLASS_INSTANCE(CBaseAnimatingOverlay);
// src: server.dll:0x058c50 (21 B) pointer server.dll:0x1279038, getter server.dll:0x436d10 str "CBaseEntity"
DECLARE_ENTITY_CLASS(CBaseEntity);
ENTITY_CLASS_INSTANCE(CBaseEntity);
// src: server.dll:0x058c70 (21 B) pointer server.dll:0x12790c8, getter server.dll:0x435910 str "CServerOnlyEntity"
DECLARE_ENTITY_CLASS(CServerOnlyEntity);
ENTITY_CLASS_INSTANCE(CServerOnlyEntity);
// src: server.dll:0x0591d0 (21 B) pointer server.dll:0x1279318, getter server.dll:0x4354c0 str "CBaseModelEntity"
DECLARE_ENTITY_CLASS(CBaseModelEntity);
ENTITY_CLASS_INSTANCE(CBaseModelEntity);
// src: server.dll:0x05a060 (21 B) pointer server.dll:0x1279c08, getter server.dll:0x4312c0 str "CRagdollMagnet"
DECLARE_ENTITY_CLASS(CRagdollMagnet);
ENTITY_CLASS_INSTANCE(CRagdollMagnet);
// src: server.dll:0x05a2d0 (21 B) pointer server.dll:0x1279d28, getter server.dll:0x437fd0 str "CDynamicPropAlias_dynamic_prop"
DECLARE_ENTITY_CLASS(CDynamicPropAlias_dynamic_prop);
ENTITY_CLASS_INSTANCE(CDynamicPropAlias_dynamic_prop);
// src: server.dll:0x05a340 (21 B) pointer server.dll:0x1279db8, getter server.dll:0x4382a0 str "CDynamicPropAlias_prop_dynamic_override"
DECLARE_ENTITY_CLASS(CDynamicPropAlias_prop_dynamic_override);
ENTITY_CLASS_INSTANCE(CDynamicPropAlias_prop_dynamic_override);
// src: server.dll:0x05a3b0 (21 B) pointer server.dll:0x127a660, getter server.dll:0x438810 str "CEntityBlocker"
DECLARE_ENTITY_CLASS(CEntityBlocker);
ENTITY_CLASS_INSTANCE(CEntityBlocker);
// src: server.dll:0x05a400 (21 B) pointer server.dll:0x127a668, getter server.dll:0x438bb0 str "CEntityDissolve"
DECLARE_ENTITY_CLASS(CEntityDissolve);
ENTITY_CLASS_INSTANCE(CEntityDissolve);
// src: server.dll:0x05a420 (21 B) pointer server.dll:0x127a670, getter server.dll:0x438f60 str "CEnvDOFController"
DECLARE_ENTITY_CLASS(CEnvDOFController);
ENTITY_CLASS_INSTANCE(CEnvDOFController);
// src: server.dll:0x05a440 (21 B) pointer server.dll:0x127a678, getter server.dll:0x439300 str "CEnvPlayerSurfaceTrigger"
DECLARE_ENTITY_CLASS(CEnvPlayerSurfaceTrigger);
ENTITY_CLASS_INSTANCE(CEnvPlayerSurfaceTrigger);
// src: server.dll:0x05a6b0 (21 B) pointer server.dll:0x127a688, getter server.dll:0x439f80 str "CMessage"
DECLARE_ENTITY_CLASS(CMessage);
ENTITY_CLASS_INSTANCE(CMessage);
// src: server.dll:0x05a6d0 (21 B) pointer server.dll:0x127a690, getter server.dll:0x43aef0 str "CEnvMicrophone"
DECLARE_ENTITY_CLASS(CEnvMicrophone);
ENTITY_CLASS_INSTANCE(CEnvMicrophone);
// src: server.dll:0x05a940 (21 B) pointer server.dll:0x127a6a0, getter server.dll:0x43a3b0 str "CFilterMultiple"
DECLARE_ENTITY_CLASS(CFilterMultiple);
ENTITY_CLASS_INSTANCE(CFilterMultiple);
// src: server.dll:0x05a960 (21 B) pointer server.dll:0x127a6a8, getter server.dll:0x43a670 str "CFilterProximity"
DECLARE_ENTITY_CLASS(CFilterProximity);
ENTITY_CLASS_INSTANCE(CFilterProximity);
// src: server.dll:0x05a980 (21 B) pointer server.dll:0x127a6b0, getter server.dll:0x43a930 str "CFilterLOS"
DECLARE_ENTITY_CLASS(CFilterLOS);
ENTITY_CLASS_INSTANCE(CFilterLOS);
// src: server.dll:0x05a9a0 (21 B) pointer server.dll:0x127a6b8, getter server.dll:0x43ac00 str "CFilterClass"
DECLARE_ENTITY_CLASS(CFilterClass);
ENTITY_CLASS_INSTANCE(CFilterClass);
// src: server.dll:0x05b3a0 (21 B) pointer server.dll:0x127a6e8, getter server.dll:0x43c620 str "CFuncOccluder"
DECLARE_ENTITY_CLASS(CFuncOccluder);
ENTITY_CLASS_INSTANCE(CFuncOccluder);
// src: server.dll:0x05b3c0 (21 B) pointer server.dll:0x127a6f0, getter server.dll:0x43c9a0 str "CFuncRotating"
DECLARE_ENTITY_CLASS(CFuncRotating);
ENTITY_CLASS_INSTANCE(CFuncRotating);
// src: server.dll:0x05b3e0 (21 B) pointer server.dll:0x127a6f8, getter server.dll:0x43cff0 str "CInfoData"
DECLARE_ENTITY_CLASS(CInfoData);
ENTITY_CLASS_INSTANCE(CInfoData);
// src: server.dll:0x05b430 (21 B) pointer server.dll:0x127a700, getter server.dll:0x43edf0 str "CItemGenericTriggerHelper"
DECLARE_ENTITY_CLASS(CItemGenericTriggerHelper);
ENTITY_CLASS_INSTANCE(CItemGenericTriggerHelper);
// src: server.dll:0x05b450 (21 B) pointer server.dll:0x127a708, getter server.dll:0x43f0b0 str "CItemGeneric"
DECLARE_ENTITY_CLASS(CItemGeneric);
ENTITY_CLASS_INSTANCE(CItemGeneric);
// src: server.dll:0x05ce50 (21 B) pointer server.dll:0x127a780, getter server.dll:0x441a40 str "CPhysExplosion"
DECLARE_ENTITY_CLASS(CPhysExplosion);
ENTITY_CLASS_INSTANCE(CPhysExplosion);
// src: server.dll:0x05ce70 (21 B) pointer server.dll:0x127a788, getter server.dll:0x441d00 str "CPhysImpact"
DECLARE_ENTITY_CLASS(CPhysImpact);
ENTITY_CLASS_INSTANCE(CPhysImpact);
// src: server.dll:0x05d0e0 (21 B) pointer server.dll:0x127a798, getter server.dll:0x445aa0 str "CInfoPlayerStart"
DECLARE_ENTITY_CLASS(CInfoPlayerStart);
ENTITY_CLASS_INSTANCE(CInfoPlayerStart);
// src: server.dll:0x05d180 (21 B) pointer server.dll:0x127a7a8, getter server.dll:0x4458e0 str "CBasePlayer"
DECLARE_ENTITY_CLASS(CBasePlayer);
ENTITY_CLASS_INSTANCE(CBasePlayer);
// src: server.dll:0x05d1a0 (21 B) pointer server.dll:0x127a7b0, getter server.dll:0x443d00 str "CPlayerResource"
DECLARE_ENTITY_CLASS(CPlayerResource);
ENTITY_CLASS_INSTANCE(CPlayerResource);
// src: server.dll:0x05d410 (21 B) pointer server.dll:0x127a7c0, getter server.dll:0x444460 str "CPointTemplate"
DECLARE_ENTITY_CLASS(CPointTemplate);
ENTITY_CLASS_INSTANCE(CPointTemplate);
// src: server.dll:0x05df40 (21 B) pointer server.dll:0x127a7f0, getter server.dll:0x446c10 str "CSoundEnt"
DECLARE_ENTITY_CLASS(CSoundEnt);
ENTITY_CLASS_INSTANCE(CSoundEnt);
// src: server.dll:0x05e5c0 (21 B) pointer server.dll:0x127a810, getter server.dll:0x4477c0 str "CSpotlightEnd"
DECLARE_ENTITY_CLASS(CSpotlightEnd);
ENTITY_CLASS_INSTANCE(CSpotlightEnd);
// src: server.dll:0x05e5e0 (21 B) pointer server.dll:0x127a818, getter server.dll:0x447c10 str "CTeam"
DECLARE_ENTITY_CLASS(CTeam);
ENTITY_CLASS_INSTANCE(CTeam);
// src: server.dll:0x05ea40 (21 B) pointer server.dll:0x127a830, getter server.dll:0x448240 str "CTriggerSndSosOpvar"
DECLARE_ENTITY_CLASS(CTriggerSndSosOpvar);
ENTITY_CLASS_INSTANCE(CTriggerSndSosOpvar);
// src: server.dll:0x05eea0 (21 B) pointer server.dll:0x127a848, getter server.dll:0x448880 str "CTriggerCallback"
DECLARE_ENTITY_CLASS(CTriggerCallback);
ENTITY_CLASS_INSTANCE(CTriggerCallback);
// src: server.dll:0x05f110 (21 B) pointer server.dll:0x127a858, getter server.dll:0x448b50 str "CTriggerLerpObject"
DECLARE_ENTITY_CLASS(CTriggerLerpObject);
ENTITY_CLASS_INSTANCE(CTriggerLerpObject);
// src: server.dll:0x05f130 (21 B) pointer server.dll:0x127a860, getter server.dll:0x448e20 str "CChangeLevel"
DECLARE_ENTITY_CLASS(CChangeLevel);
ENTITY_CLASS_INSTANCE(CChangeLevel);
// src: server.dll:0x05f150 (21 B) pointer server.dll:0x127a868, getter server.dll:0x4490f0 str "CTriggerTeleport"
DECLARE_ENTITY_CLASS(CTriggerTeleport);
ENTITY_CLASS_INSTANCE(CTriggerTeleport);
// src: server.dll:0x065010 (21 B) pointer server.dll:0x127bb98, getter server.dll:0x793df0 str "CInfoGameEventProxy"
DECLARE_ENTITY_CLASS(CInfoGameEventProxy);
ENTITY_CLASS_INSTANCE(CInfoGameEventProxy);
// src: server.dll:0x065030 (21 B) pointer server.dll:0x127bc28, getter server.dll:0x7943a0 str "CDecal"
DECLARE_ENTITY_CLASS(CDecal);
ENTITY_CLASS_INSTANCE(CDecal);
// src: server.dll:0x065050 (21 B) pointer server.dll:0x127bcb8, getter server.dll:0x7955e0 str "CProjectedDecal"
DECLARE_ENTITY_CLASS(CProjectedDecal);
ENTITY_CLASS_INSTANCE(CProjectedDecal);
// src: server.dll:0x065070 (21 B) pointer server.dll:0x127bd48, getter server.dll:0x7960e0 str "CWorld"
DECLARE_ENTITY_CLASS(CWorld);
ENTITY_CLASS_INSTANCE(CWorld);
// src: server.dll:0x0672f0 (21 B) pointer server.dll:0x127c528, getter server.dll:0x7e6ba0 str "CBaseFlexAlias_funCBaseFlex"
DECLARE_ENTITY_CLASS(CBaseFlexAlias_funCBaseFlex);
ENTITY_CLASS_INSTANCE(CBaseFlexAlias_funCBaseFlex);
// src: server.dll:0x068220 (21 B) pointer server.dll:0x127c768, getter server.dll:0x7f6270 str "CFuncVehicleClip"
DECLARE_ENTITY_CLASS(CFuncVehicleClip);
ENTITY_CLASS_INSTANCE(CFuncVehicleClip);
// src: server.dll:0x068490 (21 B) pointer server.dll:0x127c888, getter server.dll:0x7f6ac0 str "CFuncIllusionary"
DECLARE_ENTITY_CLASS(CFuncIllusionary);
ENTITY_CLASS_INSTANCE(CFuncIllusionary);
// src: server.dll:0x0684e0 (21 B) pointer server.dll:0x127c918, getter server.dll:0x7f9a40 str "CFuncVPhysicsClip"
DECLARE_ENTITY_CLASS(CFuncVPhysicsClip);
ENTITY_CLASS_INSTANCE(CFuncVPhysicsClip);
// src: server.dll:0x068500 (21 B) pointer server.dll:0x127c9a8, getter server.dll:0x7fa5d0 str "CFuncInteractionLayerClip"
DECLARE_ENTITY_CLASS(CFuncInteractionLayerClip);
ENTITY_CLASS_INSTANCE(CFuncInteractionLayerClip);
// src: server.dll:0x069060 (21 B) pointer server.dll:0x127cbb8, getter server.dll:0x7fd830 str "CPointClientCommand"
DECLARE_ENTITY_CLASS(CPointClientCommand);
ENTITY_CLASS_INSTANCE(CPointClientCommand);
// src: server.dll:0x069080 (21 B) pointer server.dll:0x127cc48, getter server.dll:0x7fdc40 str "CPointServerCommand"
DECLARE_ENTITY_CLASS(CPointServerCommand);
ENTITY_CLASS_INSTANCE(CPointServerCommand);
// src: server.dll:0x0690a0 (21 B) pointer server.dll:0x127cd98, getter server.dll:0x7fdfe0 str "CPointBroadcastClientCommand"
DECLARE_ENTITY_CLASS(CPointBroadcastClientCommand);
ENTITY_CLASS_INSTANCE(CPointBroadcastClientCommand);
// src: server.dll:0x0692e0 (21 B) pointer server.dll:0x127d128, getter server.dll:0x808420 str "CColorCorrectionVolume"
DECLARE_ENTITY_CLASS(CColorCorrectionVolume);
ENTITY_CLASS_INSTANCE(CColorCorrectionVolume);
// src: server.dll:0x06a1c0 (21 B) pointer server.dll:0x127d488, getter server.dll:0x811040 str "CTargetChangeGravity"
DECLARE_ENTITY_CLASS(CTargetChangeGravity);
ENTITY_CLASS_INSTANCE(CTargetChangeGravity);
// src: server.dll:0x06aa50 (21 B) pointer server.dll:0x127d6c8, getter server.dll:0x8172e0 str "CDynamicLight"
DECLARE_ENTITY_CLASS(CDynamicLight);
ENTITY_CLASS_INSTANCE(CDynamicLight);
// src: server.dll:0x06b3c0 (21 B) pointer server.dll:0x127d8c8, getter server.dll:0x81d6a0 str "CEnvEntityMaker"
DECLARE_ENTITY_CLASS(CEnvEntityMaker);
ENTITY_CLASS_INSTANCE(CEnvEntityMaker);
// src: server.dll:0x06b440 (21 B) pointer server.dll:0x127d958, getter server.dll:0x822e40 str "CInfoInstructorHintTarget"
DECLARE_ENTITY_CLASS(CInfoInstructorHintTarget);
ENTITY_CLASS_INSTANCE(CInfoInstructorHintTarget);
// src: server.dll:0x06b460 (21 B) pointer server.dll:0x127daa8, getter server.dll:0x81fe60 str "CEnvInstructorHint"
DECLARE_ENTITY_CLASS(CEnvInstructorHint);
ENTITY_CLASS_INSTANCE(CEnvInstructorHint);
// src: server.dll:0x06b480 (21 B) pointer server.dll:0x127db38, getter server.dll:0x820120 str "CEnvInstructorVRHint"
DECLARE_ENTITY_CLASS(CEnvInstructorVRHint);
ENTITY_CLASS_INSTANCE(CEnvInstructorVRHint);
// src: server.dll:0x06b4a0 (21 B) pointer server.dll:0x127dbc8, getter server.dll:0x8203e0 str "CInstructorEventEntity"
DECLARE_ENTITY_CLASS(CInstructorEventEntity);
ENTITY_CLASS_INSTANCE(CInstructorEventEntity);
// src: server.dll:0x06b920 (21 B) pointer server.dll:0x127dd58, getter server.dll:0x827c40 str "CEnvScreenOverlay"
DECLARE_ENTITY_CLASS(CEnvScreenOverlay);
ENTITY_CLASS_INSTANCE(CEnvScreenOverlay);
// src: server.dll:0x06b940 (21 B) pointer server.dll:0x127dde8, getter server.dll:0x828730 str "CEnvScreenEffect"
DECLARE_ENTITY_CLASS(CEnvScreenEffect);
ENTITY_CLASS_INSTANCE(CEnvScreenEffect);
// src: server.dll:0x06b990 (21 B) pointer server.dll:0x127de78, getter server.dll:0x828dc0 str "CTextureToggle"
DECLARE_ENTITY_CLASS(CTextureToggle);
ENTITY_CLASS_INSTANCE(CTextureToggle);
// src: server.dll:0x06bc10 (21 B) pointer server.dll:0x127df58, getter server.dll:0x829940 str "CEnvZoom"
DECLARE_ENTITY_CLASS(CEnvZoom);
ENTITY_CLASS_INSTANCE(CEnvZoom);
// src: server.dll:0x06c3a0 (21 B) pointer server.dll:0x127e1e8, getter server.dll:0x82efa0 str "CCredits"
DECLARE_ENTITY_CLASS(CCredits);
ENTITY_CLASS_INSTANCE(CCredits);
// src: server.dll:0x06c4f0 (21 B) pointer server.dll:0x127e378, getter server.dll:0x831530 str "CEnvShake"
DECLARE_ENTITY_CLASS(CEnvShake);
ENTITY_CLASS_INSTANCE(CEnvShake);
// src: server.dll:0x06c510 (21 B) pointer server.dll:0x127e408, getter server.dll:0x833800 str "CEnvTilt"
DECLARE_ENTITY_CLASS(CEnvTilt);
ENTITY_CLASS_INSTANCE(CEnvTilt);
// src: server.dll:0x06c540 (21 B) pointer server.dll:0x127e498, getter server.dll:0x834740 str "CEnvSpark"
DECLARE_ENTITY_CLASS(CEnvSpark);
ENTITY_CLASS_INSTANCE(CEnvSpark);
// src: server.dll:0x06c570 (21 B) pointer server.dll:0x127e528, getter server.dll:0x835760 str "CShower"
DECLARE_ENTITY_CLASS(CShower);
ENTITY_CLASS_INSTANCE(CShower);
// src: server.dll:0x06d520 (21 B) pointer server.dll:0x127e648, getter server.dll:0x8380c0 str "CFilterName"
DECLARE_ENTITY_CLASS(CFilterName);
ENTITY_CLASS_INSTANCE(CFilterName);
// src: server.dll:0x06d540 (21 B) pointer server.dll:0x127e6d8, getter server.dll:0x838410 str "CFilterModel"
DECLARE_ENTITY_CLASS(CFilterModel);
ENTITY_CLASS_INSTANCE(CFilterModel);
// src: server.dll:0x06d560 (21 B) pointer server.dll:0x127e768, getter server.dll:0x838790 str "CFilterContext"
DECLARE_ENTITY_CLASS(CFilterContext);
ENTITY_CLASS_INSTANCE(CFilterContext);
// src: server.dll:0x06d580 (21 B) pointer server.dll:0x127e7f8, getter server.dll:0x838b80 str "FilterTeam"
DECLARE_ENTITY_CLASS(FilterTeam);
ENTITY_CLASS_INSTANCE(FilterTeam);
// src: server.dll:0x06d5a0 (21 B) pointer server.dll:0x127e888, getter server.dll:0x838e80 str "CFilterMassGreater"
DECLARE_ENTITY_CLASS(CFilterMassGreater);
ENTITY_CLASS_INSTANCE(CFilterMassGreater);
// src: server.dll:0x06d5c0 (21 B) pointer server.dll:0x127e918, getter server.dll:0x839240 str "FilterDamageType"
DECLARE_ENTITY_CLASS(FilterDamageType);
ENTITY_CLASS_INSTANCE(FilterDamageType);
// src: server.dll:0x06d5e0 (21 B) pointer server.dll:0x127e9a8, getter server.dll:0x839540 str "FilterHealth"
DECLARE_ENTITY_CLASS(FilterHealth);
ENTITY_CLASS_INSTANCE(FilterHealth);
// src: server.dll:0x06d600 (21 B) pointer server.dll:0x127ea38, getter server.dll:0x839820 str "CFilterEnemy"
DECLARE_ENTITY_CLASS(CFilterEnemy);
ENTITY_CLASS_INSTANCE(CFilterEnemy);
// src: server.dll:0x06d990 (21 B) pointer server.dll:0x127eac8, getter server.dll:0x83cf70 str "CGenericFlexCyclerAlias_cycler"
DECLARE_ENTITY_CLASS(CGenericFlexCyclerAlias_cycler);
ENTITY_CLASS_INSTANCE(CGenericFlexCyclerAlias_cycler);
// src: server.dll:0x06e580 (21 B) pointer server.dll:0x127ed08, getter server.dll:0x844a30 str "CFunc_LOD"
DECLARE_ENTITY_CLASS(CFunc_LOD);
ENTITY_CLASS_INSTANCE(CFunc_LOD);
// src: server.dll:0x06fa50 (21 B) pointer server.dll:0x127f128, getter server.dll:0x861fe0 str "CPointGamestatsCounter"
DECLARE_ENTITY_CLASS(CPointGamestatsCounter);
ENTITY_CLASS_INSTANCE(CPointGamestatsCounter);
// src: server.dll:0x070500 (21 B) pointer server.dll:0x127f438, getter server.dll:0x86e4a0 str "CInfoOverlayAccessor"
DECLARE_ENTITY_CLASS(CInfoOverlayAccessor);
ENTITY_CLASS_INSTANCE(CInfoOverlayAccessor);
// src: server.dll:0x070520 (21 B) pointer server.dll:0x127f4c8, getter server.dll:0x86e830 str "CInfoIntermission"
DECLARE_ENTITY_CLASS(CInfoIntermission);
ENTITY_CLASS_INSTANCE(CInfoIntermission);
// src: server.dll:0x070ba0 (21 B) pointer server.dll:0x127f5e8, getter server.dll:0x873fb0 str "CScriptItem"
DECLARE_ENTITY_CLASS(CScriptItem);
ENTITY_CLASS_INSTANCE(CScriptItem);
// src: server.dll:0x070c60 (21 B) pointer server.dll:0x127fac8, getter server.dll:0x8748c0 str "CLightGlow"
DECLARE_ENTITY_CLASS(CLightGlow);
ENTITY_CLASS_INSTANCE(CLightGlow);
// src: server.dll:0x070c90 (21 B) pointer server.dll:0x127fb58, getter server.dll:0x875290 str "CPointEntityAlias_water_lod_control"
DECLARE_ENTITY_CLASS(CPointEntityAlias_water_lod_control);
ENTITY_CLASS_INSTANCE(CPointEntityAlias_water_lod_control);
// src: server.dll:0x070f80 (21 B) pointer server.dll:0x127fc78, getter server.dll:0x876480 str "CLightSpotAlias_light_glspot"
DECLARE_ENTITY_CLASS(CLightSpotAlias_light_glspot);
ENTITY_CLASS_INSTANCE(CLightSpotAlias_light_glspot);
// src: server.dll:0x0745f0 (21 B) pointer server.dll:0x1281378, getter server.dll:0x886ac0 str "CLogicActiveAutosave"
DECLARE_ENTITY_CLASS(CLogicActiveAutosave);
ENTITY_CLASS_INSTANCE(CLogicActiveAutosave);
// src: server.dll:0x075430 (21 B) pointer server.dll:0x1281708, getter server.dll:0x88b170 str "CMarkupVolumeTagged_Group"
DECLARE_ENTITY_CLASS(CMarkupVolumeTagged_Group);
ENTITY_CLASS_INSTANCE(CMarkupVolumeTagged_Group);
// src: server.dll:0x075480 (21 B) pointer server.dll:0x1281798, getter server.dll:0x88b440 str "CMarkupVolumeTagged_Nav"
DECLARE_ENTITY_CLASS(CMarkupVolumeTagged_Nav);
ENTITY_CLASS_INSTANCE(CMarkupVolumeTagged_Nav);
// src: server.dll:0x0754d0 (21 B) pointer server.dll:0x1281828, getter server.dll:0x88b710 str "CMarkupVolumeTagged_NavL4D"
DECLARE_ENTITY_CLASS(CMarkupVolumeTagged_NavL4D);
ENTITY_CLASS_INSTANCE(CMarkupVolumeTagged_NavL4D);
// src: server.dll:0x075520 (21 B) pointer server.dll:0x12818b8, getter server.dll:0x88b9e0 str "CMarkupVolumeTagged_NavHLVR"
DECLARE_ENTITY_CLASS(CMarkupVolumeTagged_NavHLVR);
ENTITY_CLASS_INSTANCE(CMarkupVolumeTagged_NavHLVR);
// src: server.dll:0x075dc0 (21 B) pointer server.dll:0x1281b98, getter server.dll:0x890150 str "CMessageEntity"
DECLARE_ENTITY_CLASS(CMessageEntity);
ENTITY_CLASS_INSTANCE(CMessageEntity);
// src: server.dll:0x076470 (21 B) pointer server.dll:0x1282048, getter server.dll:0x895cf0 str "CTriggerBrush"
DECLARE_ENTITY_CLASS(CTriggerBrush);
ENTITY_CLASS_INSTANCE(CTriggerBrush);
// src: server.dll:0x076760 (21 B) pointer server.dll:0x1282168, getter server.dll:0x898130 str "CBaseMoveBehavior"
DECLARE_ENTITY_CLASS(CBaseMoveBehavior);
ENTITY_CLASS_INSTANCE(CBaseMoveBehavior);
// src: server.dll:0x078750 (21 B) pointer server.dll:0x12824d8, getter server.dll:0x8a1020 str "CKeepUpright"
DECLARE_ENTITY_CLASS(CKeepUpright);
ENTITY_CLASS_INSTANCE(CKeepUpright);
// src: server.dll:0x079670 (21 B) pointer server.dll:0x1282718, getter server.dll:0x8a6dd0 str "CPhysHingeAlias_phys_hinge_local"
DECLARE_ENTITY_CLASS(CPhysHingeAlias_phys_hinge_local);
ENTITY_CLASS_INSTANCE(CPhysHingeAlias_phys_hinge_local);
// src: server.dll:0x0796e0 (21 B) pointer server.dll:0x12827a8, getter server.dll:0x8a8390 str "CPhysBallSocket"
DECLARE_ENTITY_CLASS(CPhysBallSocket);
ENTITY_CLASS_INSTANCE(CPhysBallSocket);
// src: server.dll:0x079700 (21 B) pointer server.dll:0x1282838, getter server.dll:0x8a89c0 str "CPhysSlideConstraint"
DECLARE_ENTITY_CLASS(CPhysSlideConstraint);
ENTITY_CLASS_INSTANCE(CPhysSlideConstraint);
// src: server.dll:0x079720 (21 B) pointer server.dll:0x12828c8, getter server.dll:0x8aa440 str "CPhysFixed"
DECLARE_ENTITY_CLASS(CPhysFixed);
ENTITY_CLASS_INSTANCE(CPhysFixed);
// src: server.dll:0x079740 (21 B) pointer server.dll:0x1282958, getter server.dll:0x8ab1b0 str "CPhysPulley"
DECLARE_ENTITY_CLASS(CPhysPulley);
ENTITY_CLASS_INSTANCE(CPhysPulley);
// src: server.dll:0x079760 (21 B) pointer server.dll:0x12829e8, getter server.dll:0x8ab720 str "CPhysLength"
DECLARE_ENTITY_CLASS(CPhysLength);
ENTITY_CLASS_INSTANCE(CPhysLength);
// src: server.dll:0x079780 (21 B) pointer server.dll:0x1282a78, getter server.dll:0x8abc40 str "CRagdollConstraint"
DECLARE_ENTITY_CLASS(CRagdollConstraint);
ENTITY_CLASS_INSTANCE(CRagdollConstraint);
// src: server.dll:0x0797a0 (21 B) pointer server.dll:0x1282b08, getter server.dll:0x8ac670 str "CGenericConstraint"
DECLARE_ENTITY_CLASS(CGenericConstraint);
ENTITY_CLASS_INSTANCE(CGenericConstraint);
// src: server.dll:0x07a2f0 (21 B) pointer server.dll:0x1282d78, getter server.dll:0x8bd360 str "CRagdollPropAlias_physics_prop_ragdoll"
DECLARE_ENTITY_CLASS(CRagdollPropAlias_physics_prop_ragdoll);
ENTITY_CLASS_INSTANCE(CRagdollPropAlias_physics_prop_ragdoll);
// src: server.dll:0x07a360 (21 B) pointer server.dll:0x1282e08, getter server.dll:0x8c40b0 str "CRagdollPropAttached"
DECLARE_ENTITY_CLASS(CRagdollPropAttached);
ENTITY_CLASS_INSTANCE(CRagdollPropAttached);
// src: server.dll:0x07ace0 (21 B) pointer server.dll:0x12830c8, getter server.dll:0x8d4110 str "CSimplePhysicsBrush"
DECLARE_ENTITY_CLASS(CSimplePhysicsBrush);
ENTITY_CLASS_INSTANCE(CSimplePhysicsBrush);
// src: server.dll:0x07ad30 (21 B) pointer server.dll:0x1283158, getter server.dll:0x8d4570 str "CSimplePhysicsProp"
DECLARE_ENTITY_CLASS(CSimplePhysicsProp);
ENTITY_CLASS_INSTANCE(CSimplePhysicsProp);
// src: server.dll:0x07afd0 (21 B) pointer server.dll:0x1283278, getter server.dll:0x8d6bf0 str "CPointPush"
DECLARE_ENTITY_CLASS(CPointPush);
ENTITY_CLASS_INSTANCE(CPointPush);
// src: server.dll:0x07bc50 (21 B) pointer server.dll:0x1283358, getter server.dll:0x8ebc50 str "CSprayCan"
DECLARE_ENTITY_CLASS(CSprayCan);
ENTITY_CLASS_INSTANCE(CSprayCan);
// src: server.dll:0x07bca0 (21 B) pointer server.dll:0x12833e8, getter server.dll:0x8f0b70 str "CStripWeapons"
DECLARE_ENTITY_CLASS(CStripWeapons);
ENTITY_CLASS_INSTANCE(CStripWeapons);
// src: server.dll:0x07bf10 (21 B) pointer server.dll:0x1283508, getter server.dll:0x8f1730 str "CMovementSpeedMod"
DECLARE_ENTITY_CLASS(CMovementSpeedMod);
ENTITY_CLASS_INSTANCE(CMovementSpeedMod);
// src: server.dll:0x07cbd0 (21 B) pointer server.dll:0x1283748, getter server.dll:0x8fec80 str "CPointHMDAnchorOverride"
DECLARE_ENTITY_CLASS(CPointHMDAnchorOverride);
ENTITY_CLASS_INSTANCE(CPointHMDAnchorOverride);
// src: server.dll:0x07d510 (21 B) pointer server.dll:0x12838f8, getter server.dll:0x90b110 str "CPointValueRemapper"
DECLARE_ENTITY_CLASS(CPointValueRemapper);
ENTITY_CLASS_INSTANCE(CPointValueRemapper);
// src: server.dll:0x07d880 (21 B) pointer server.dll:0x1283c68, getter server.dll:0x911b50 str "CPointAngularVelocitySensor"
DECLARE_ENTITY_CLASS(CPointAngularVelocitySensor);
ENTITY_CLASS_INSTANCE(CPointAngularVelocitySensor);
// src: server.dll:0x07d8a0 (21 B) pointer server.dll:0x1283cf8, getter server.dll:0x913a50 str "CPointVelocitySensor"
DECLARE_ENTITY_CLASS(CPointVelocitySensor);
ENTITY_CLASS_INSTANCE(CPointVelocitySensor);
// src: server.dll:0x07e0a0 (21 B) pointer server.dll:0x1285598, getter server.dll:0x90a920 str "CPropHMDAvatar"
DECLARE_ENTITY_CLASS(CPropHMDAvatar);
ENTITY_CLASS_INSTANCE(CPropHMDAvatar);
// src: server.dll:0x07e850 (21 B) pointer server.dll:0x1285628, getter server.dll:0x90acb0 str "CPropVRHand"
DECLARE_ENTITY_CLASS(CPropVRHand);
ENTITY_CLASS_INSTANCE(CPropVRHand);
// src: server.dll:0x07f380 (21 B) pointer server.dll:0x12858a8, getter server.dll:0x922570 str "COrnamentProp"
DECLARE_ENTITY_CLASS(COrnamentProp);
ENTITY_CLASS_INSTANCE(COrnamentProp);
// src: server.dll:0x07f3a0 (21 B) pointer server.dll:0x1285938, getter server.dll:0x922c10 str "CPhysicsPropAlias_physics_prop"
DECLARE_ENTITY_CLASS(CPhysicsPropAlias_physics_prop);
ENTITY_CLASS_INSTANCE(CPhysicsPropAlias_physics_prop);
// src: server.dll:0x07f410 (21 B) pointer server.dll:0x1285a58, getter server.dll:0x922ee0 str "CPhysicsPropOverride"
DECLARE_ENTITY_CLASS(CPhysicsPropOverride);
ENTITY_CLASS_INSTANCE(CPhysicsPropOverride);
// src: server.dll:0x07f460 (21 B) pointer server.dll:0x1285b48, getter server.dll:0x9299b0 str "CPhysicsPropRespawnable"
DECLARE_ENTITY_CLASS(CPhysicsPropRespawnable);
ENTITY_CLASS_INSTANCE(CPhysicsPropRespawnable);
// src: server.dll:0x0801f0 (21 B) pointer server.dll:0x1286168, getter server.dll:0x92ff80 str "CRopeKeyframeAlias_move_rope"
DECLARE_ENTITY_CLASS(CRopeKeyframeAlias_move_rope);
ENTITY_CLASS_INSTANCE(CRopeKeyframeAlias_move_rope);
// src: server.dll:0x080750 (21 B) pointer server.dll:0x12861f8, getter server.dll:0x936fe0 str "CSceneEntityAlias_logic_choreographed_scene"
DECLARE_ENTITY_CLASS(CSceneEntityAlias_logic_choreographed_scene);
ENTITY_CLASS_INSTANCE(CSceneEntityAlias_logic_choreographed_scene);
// src: server.dll:0x082c90 (21 B) pointer server.dll:0x12868b8, getter server.dll:0x955ba0 str "CAISound"
DECLARE_ENTITY_CLASS(CAISound);
ENTITY_CLASS_INSTANCE(CAISound);
// src: server.dll:0x083c10 (21 B) pointer server.dll:0x1286be8, getter server.dll:0x95a2d0 str "CSoundEventEntityAlias_snd_event_point"
DECLARE_ENTITY_CLASS(CSoundEventEntityAlias_snd_event_point);
ENTITY_CLASS_INSTANCE(CSoundEventEntityAlias_snd_event_point);
// src: server.dll:0x083c80 (21 B) pointer server.dll:0x1286c78, getter server.dll:0x95c280 str "CSoundEventAABBEntity"
DECLARE_ENTITY_CLASS(CSoundEventAABBEntity);
ENTITY_CLASS_INSTANCE(CSoundEventAABBEntity);
// src: server.dll:0x084050 (21 B) pointer server.dll:0x1286d98, getter server.dll:0x95d080 str "CEnvSoundscapeProxyAlias_snd_soundscape_proxy"
DECLARE_ENTITY_CLASS(CEnvSoundscapeProxyAlias_snd_soundscape_proxy);
ENTITY_CLASS_INSTANCE(CEnvSoundscapeProxyAlias_snd_soundscape_proxy);
// src: server.dll:0x0840c0 (21 B) pointer server.dll:0x1286e28, getter server.dll:0x95d720 str "CEnvSoundscapeAlias_snd_soundscape"
DECLARE_ENTITY_CLASS(CEnvSoundscapeAlias_snd_soundscape);
ENTITY_CLASS_INSTANCE(CEnvSoundscapeAlias_snd_soundscape);
// src: server.dll:0x084130 (21 B) pointer server.dll:0x1286eb8, getter server.dll:0x95ed00 str "CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable"
DECLARE_ENTITY_CLASS(CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable);
ENTITY_CLASS_INSTANCE(CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable);
// src: server.dll:0x0841a0 (21 B) pointer server.dll:0x1286f48, getter server.dll:0x95f370 str "CTriggerSoundscape"
DECLARE_ENTITY_CLASS(CTriggerSoundscape);
ENTITY_CLASS_INSTANCE(CTriggerSoundscape);
// src: server.dll:0x084640 (21 B) pointer server.dll:0x1287068, getter server.dll:0x965b50 str "CSpriteAlias_env_glow"
DECLARE_ENTITY_CLASS(CSpriteAlias_env_glow);
ENTITY_CLASS_INSTANCE(CSpriteAlias_env_glow);
// src: server.dll:0x084aa0 (21 B) pointer server.dll:0x1287188, getter server.dll:0x968ac0 str "CBaseDMStart"
DECLARE_ENTITY_CLASS(CBaseDMStart);
ENTITY_CLASS_INSTANCE(CBaseDMStart);
// src: server.dll:0x084ac0 (21 B) pointer server.dll:0x1287218, getter server.dll:0x968d90 str "CInfoLandmark"
DECLARE_ENTITY_CLASS(CInfoLandmark);
ENTITY_CLASS_INSTANCE(CInfoLandmark);
// src: server.dll:0x0866b0 (21 B) pointer server.dll:0x1287598, getter server.dll:0x970710 str "CTriggerRemove"
DECLARE_ENTITY_CLASS(CTriggerRemove);
ENTITY_CLASS_INSTANCE(CTriggerRemove);
// src: server.dll:0x086dc0 (21 B) pointer server.dll:0x12877d8, getter server.dll:0x974320 str "CScriptTriggerOnce"
DECLARE_ENTITY_CLASS(CScriptTriggerOnce);
ENTITY_CLASS_INSTANCE(CScriptTriggerOnce);
// src: server.dll:0x086de0 (21 B) pointer server.dll:0x1287868, getter server.dll:0x9746c0 str "CTriggerLook"
DECLARE_ENTITY_CLASS(CTriggerLook);
ENTITY_CLASS_INSTANCE(CTriggerLook);
// src: server.dll:0x086e00 (21 B) pointer server.dll:0x12878f8, getter server.dll:0x9761b0 str "CTriggerVolume"
DECLARE_ENTITY_CLASS(CTriggerVolume);
ENTITY_CLASS_INSTANCE(CTriggerVolume);
// src: server.dll:0x087230 (21 B) pointer server.dll:0x1287aa8, getter server.dll:0x97bf00 str "CInfoTeleportDestination"
DECLARE_ENTITY_CLASS(CInfoTeleportDestination);
ENTITY_CLASS_INSTANCE(CInfoTeleportDestination);
// src: server.dll:0x087280 (21 B) pointer server.dll:0x1287b38, getter server.dll:0x97c1c0 str "CTriggerToggleSave"
DECLARE_ENTITY_CLASS(CTriggerToggleSave);
ENTITY_CLASS_INSTANCE(CTriggerToggleSave);
// src: server.dll:0x0872a0 (21 B) pointer server.dll:0x1287bc8, getter server.dll:0x97c570 str "CTriggerSave"
DECLARE_ENTITY_CLASS(CTriggerSave);
ENTITY_CLASS_INSTANCE(CTriggerSave);
// src: server.dll:0x0872c0 (21 B) pointer server.dll:0x1287c58, getter server.dll:0x97cbf0 str "CTriggerGravity"
DECLARE_ENTITY_CLASS(CTriggerGravity);
ENTITY_CLASS_INSTANCE(CTriggerGravity);
// src: server.dll:0x087780 (21 B) pointer server.dll:0x1287e08, getter server.dll:0x980050 str "CTriggerProximity"
DECLARE_ENTITY_CLASS(CTriggerProximity);
ENTITY_CLASS_INSTANCE(CTriggerProximity);
// src: server.dll:0x0877a0 (21 B) pointer server.dll:0x1287f58, getter server.dll:0x980680 str "CLogicProximity"
DECLARE_ENTITY_CLASS(CLogicProximity);
ENTITY_CLASS_INSTANCE(CLogicProximity);
// src: server.dll:0x087a40 (21 B) pointer server.dll:0x1288078, getter server.dll:0x9818c0 str "CTriggerPlayerMovement"
DECLARE_ENTITY_CLASS(CTriggerPlayerMovement);
ENTITY_CLASS_INSTANCE(CTriggerPlayerMovement);
// src: server.dll:0x087a60 (21 B) pointer server.dll:0x1288108, getter server.dll:0x981e10 str "CServerRagdollTrigger"
DECLARE_ENTITY_CLASS(CServerRagdollTrigger);
ENTITY_CLASS_INSTANCE(CServerRagdollTrigger);
// src: server.dll:0x087ab0 (21 B) pointer server.dll:0x1288198, getter server.dll:0x982440 str "CTriggerActiveWeaponDetect"
DECLARE_ENTITY_CLASS(CTriggerActiveWeaponDetect);
ENTITY_CLASS_INSTANCE(CTriggerActiveWeaponDetect);
// src: server.dll:0x087ad0 (21 B) pointer server.dll:0x1288228, getter server.dll:0x982f90 str "CTriggerPhysics"
DECLARE_ENTITY_CLASS(CTriggerPhysics);
ENTITY_CLASS_INSTANCE(CTriggerPhysics);
// src: server.dll:0x087af0 (21 B) pointer server.dll:0x12882b8, getter server.dll:0x986630 str "CTriggerDetectBulletFire"
DECLARE_ENTITY_CLASS(CTriggerDetectBulletFire);
ENTITY_CLASS_INSTANCE(CTriggerDetectBulletFire);
// src: server.dll:0x087b10 (21 B) pointer server.dll:0x1288348, getter server.dll:0x986a30 str "CTriggerDetectExplosion"
DECLARE_ENTITY_CLASS(CTriggerDetectExplosion);
ENTITY_CLASS_INSTANCE(CTriggerDetectExplosion);
// src: server.dll:0x087d50 (21 B) pointer server.dll:0x1288598, getter server.dll:0x98cfb0 str "CVRHandModelOverride"
DECLARE_ENTITY_CLASS(CVRHandModelOverride);
ENTITY_CLASS_INSTANCE(CVRHandModelOverride);
// src: server.dll:0x088270 (21 B) pointer server.dll:0x12888a8, getter server.dll:0x9da8f0 str "CBaseAttributableItem"
DECLARE_ENTITY_CLASS(CBaseAttributableItem);
ENTITY_CLASS_INSTANCE(CBaseAttributableItem);
// src: server.dll:0x08de40 (21 B) pointer server.dll:0x12890f8, getter server.dll:0xa021f0 str "CFuncNavObstruction"
DECLARE_ENTITY_CLASS(CFuncNavObstruction);
ENTITY_CLASS_INSTANCE(CFuncNavObstruction);
// src: server.dll:0x091b60 (21 B) pointer server.dll:0x1289678, getter server.dll:0xa6a820 str "CInfoSpawnGroupLandmark"
DECLARE_ENTITY_CLASS(CInfoSpawnGroupLandmark);
ENTITY_CLASS_INSTANCE(CInfoSpawnGroupLandmark);
// src: server.dll:0x091ea0 (21 B) pointer server.dll:0x1289798, getter server.dll:0xa6e680 str "CDevtestHierarchy"
DECLARE_ENTITY_CLASS(CDevtestHierarchy);
ENTITY_CLASS_INSTANCE(CDevtestHierarchy);
// src: server.dll:0x091ec0 (21 B) pointer server.dll:0x1289828, getter server.dll:0xa6f2c0 str "CDevtestHierarchyChild"
DECLARE_ENTITY_CLASS(CDevtestHierarchyChild);
ENTITY_CLASS_INSTANCE(CDevtestHierarchyChild);

} // namespace ServerEntityClassInit
