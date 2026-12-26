// src: str (designer / class / description strings of 472 server.dll entity classes; each class info names its class);
//      disasm server.dll:0x0027a0 (587 B), 0x0807c0, 0x9da8f0.
// Entity class registrations in the shared-header form (source2/entity_class_init.h), one block per class in
// address order: the class info (designer name, C++ name, description, schema binding, data description map; a base
// class whose info is expanded in its derived classes' getters is given first) and the getter. A getter that only
// its own cache-pointer initialiser calls is expanded there (IMPLEMENT_ENTITY_CLASS: the initialiser is the shipped
// function); the others stay out of line and their 21-byte initialisers are in entity_class_instances_server.cpp.
// The classes of this source have no recorded data description; their maps are declared at namespace scope under
// guessed names (g_<class>_DataDescMap) until the classes are declared.
#include "source2/entity_class_init.h"
#include "source2/schema_class_ops.h"

class CBaseEntity;
class CDAC_Ability;
class CDAC_NPC;
class CBasePlayer;
class CDACPlayer;
class CDAC_Underlord_Thinker;
class CDAC_Ability_Lich_ChainFrost_3star;
class CDAC_Ability_WildAlliance_WrathOfNature;
class CDAC_Item_Aegis;
class CDAC_Item_AeonDisk;
class CDAC_Item_ArcaneBoots;
class CDAC_Item_Armlet;
class CDAC_Item_CraniumBasher;
class CDAC_Item_BattleFury;
class CDAC_Item_BigTimeContract;
class CDAC_Item_Black_King_Bar;
class CDAC_Item_BladeMail;
class CDAC_Item_BlinkDagger;
class CDAC_Item_Bloodthorn;
class CDAC_Item_BruteHat;
class CDAC_Item_Butterfly;
class CDAC_Item_ChainMail;
class CDAC_Item_ClaymoreOld;
class CDAC_Item_BloodboundHat;
class CDAC_Item_VoidStoneOld;
class CDAC_Item_ManaSponge;
class CDAC_Item_TranquilBoots;
class CDAC_Item_OctarineFragment;
class CDAC_Item_VitalityBoosterOld;
class CDAC_Item_Cloak;
class CDAC_Item_BlinkDaggerOld;
class CDAC_Item_MaskOfMadnessOld;
class CDAC_Item_BladeMailOld;
class CDAC_Item_BattleFuryOLD;
class CDAC_Item_DagonOLD;
class CDAC_Item_SacredRelic;
class CDAC_Item_MaelstromOld;
class CDAC_Item_RefresherOrbOLD;
class CDAC_Item_HeartOfTarrasqueOld;
class CDAC_Item_DivineRapierOld;
class CDAC_Item_AssaultCuirass;
class CDAC_Item_Black_King_BarOLD;
class CDAC_Item_MekansmOld;
class CDAC_Item_ArcaneBootsOld;
class CDAC_Item_Daedalus;
class CDAC_Item_RadianceOld;
class CDAC_Item_SkadiOLD;
class CDAC_Item_Never_Die_Hat;
class CDAC_Item_GoldOnLastHitHat;
class CDAC_Item_Final_Flash_Hat;
class CDAC_Item_ChainMail_Old;
class CDAC_Item_GlovesOfHasteOld;
class CDAC_Item_MoonShardOLD;
class CDAC_Item_BlightStone;
class CDAC_Item_Shivas_Guard_Old;
class CDAC_Item_Hood_Of_DefianceOld;
class CDAC_Item_Vanguard_Old;
class CDAC_Item_CraniumBasherOld;
class CDAC_Item_BloodthornOld;
class CDAC_Item_PipeOLD;
class CDAC_Item_SheepStickOLD;
class CDAC_Item_ForceStaffOld;
class CDAC_Item_TestSwarm;
class CDAC_Item_HypeBreaker;
class CDAC_Item_HypeHarvester;
class CDAC_Item_Claymore;
class CDAC_Item_CraggyCoat;
class CDAC_Item_Crystalis;
class CDAC_Item_Dagon;
class CDAC_Item_DemonHat;
class CDAC_Item_Desolator;
class CDAC_Item_DiffusalBlade;
class CDAC_Item_DivineRapier;
class CDAC_Item_DragonLance;
class CDAC_Item_DwarfHat;
class CDAC_Item_Eul;
class CDAC_Item_ForceStaff;
class CDAC_Item_GlovesOfHaste;
class CDAC_Item_Hand_Of_Midas;
class CDAC_Item_Headdress;
class CDAC_Item_Headdress_Rot1;
class CDAC_Item_HeartOfTarrasque;
class CDAC_Item_HeavensHalberd;
class CDAC_Item_Hood_Of_Defiance;
class CDAC_Item_Hood_Of_Defiance_Rot1;
class CDAC_Item_HornOfTheAlpha;
class CDAC_Item_HuntingHat;
class CDAC_Item_Kaya;
class CDAC_Item_Maelstrom;
class CDAC_Item_Maelstrom_Rot1;
class CDAC_Item_MaskOfDeath;
class CDAC_Item_MaskOfMadness;
class CDAC_Item_Mekansm;
class CDAC_Item_MonkeyKingBar;
class CDAC_Item_MoonShard;
class CDAC_Item_Necronomicon;
class CDAC_Item_OctarineEssence;
class CDAC_Item_OrbOfVenom;
class CDAC_Item_PaladinSword;
class CDAC_Item_Pipe;
class CDAC_Item_PoisonerHat;
class CDAC_Item_QuellingBlade;
class CDAC_Item_Radiance;
class CDAC_Item_RefresherOrb;
class CDAC_Item_Satanic;
class CDAC_Item_SheepStick;
class CDAC_Item_ShivasGuard;
class CDAC_Item_SilverEdge;
class CDAC_Item_Skadi;
class CDAC_Item_StonehallCloak;
class CDAC_Item_StonehallPike;
class CDAC_Item_SwordsmanHat;
class CDAC_Item_Talisman_of_Evasion;
class CDAC_Item_TankBuster;
class CDAC_Item_Vanguard;
class CDAC_Item_VestureOfTheTyrant;
class CDAC_Item_VitalityBooster;
class CDAC_Item_VitalityBooster_Rot1;
class CDAC_Item_VladmirsOffering;
class CDAC_Item_VoidStone;
class CDAC_Item_WitlessShako;
class CDAC_Item_AnessixsGift;
class CDAC_Ability_Anessix_PurePain;
class CDAC_Ability_Anessix_MartyrsBoon;
class CDAC_Ability_Anessix_Enthrall;
class CDAC_Ability_Anessix_SummonGolem;
class CDAC_Ability_Enno_PoisonSpin;
class CDAC_Ability_Enno_EscapeArtist;
class CDAC_Ability_Enno_Steal;
class CDAC_Ability_Enno_AirBrawl;
class CDAC_Ability_Hobgen_Explosivo;
class CDAC_Ability_Hobgen_Supercharged;
class CDAC_Ability_Hobgen_LetsGoCrazy;
class CDAC_Ability_Hobgen_AirStrike;
class CDAC_Ability_Jull_Beeftron;
class CDAC_Ability_Jull_Punchtron;
class CDAC_Ability_Jull_BarrelsOfFun;
class CDAC_Ability_Jull_HappyHour;
class CEnvClock;
class CEnvCubemapFog;
class CTonemapController2;
class CEnvVolumetricFogController;
class CEnvVolumetricFogVolume;
class CInfoVisibilityBox;
class CBaseModelEntity;
class CLightSpotEntity;
class CLightOrthoEntity;
class CLightDirectionalEntity;
class CMultiLightProxy;
class CPointCamera;
class CBaseAnimating;
class CBaseCombatWeapon;
class CEnvDetailController;
class CPoseController;
class CSpriteOriented;
class CBaseMultiplayerPlayer;
class CColorCorrection;
class CEnvProjectedTexture;
class CFuncAreaPortalWindow;
class CLogicBranch;
class CLogicRelay;
class CMarkupVolumeTagged;
class CParticleLight;
class CPathParticleRope;
class CPhysBox;
class CPhysMagnet;
class CPointPrefab;
class CPostProcessController;
class CSkyboxReference;
class CSkyCamera;
class CEnvSoundscapeProxy;
class CEnvSoundscapeTriggerable;
class CBaseTrigger;
class CTriggerHurtGhost;
class CTriggerCamera;
class CInfoDynamicShadowHintBox;
class CBaseFlex;
class CFlexExpresser;
class CFogVolume;
class CGameGibManager;
class CBaseVRHandAttachment;
class CFuncWallToggle;
class CFuncConveyor;
class CPointCommentaryNode;
class CCommentaryViewPosition;
class CCommentaryAuto;
class CHapticRelay;
class CDebugHistory;
class CEnvBeam;
class CEnvFade;
class CEnvExplosion;
class CAreaPortal;
class CPushable;
class CFuncTimescale;
class CGameUI;
class CGameWeaponManager;
class CGunTarget;
class CWorldItem;
class CLightSpot;
class CLightDirectional;
class CLogicAchievement;
class CLogicGameEventListener;
class CLogicMeasureMovement;
class CLogicNavigation;
class CLogicNPCCounter;
class CLogicNPCCounterOBB;
class CLogicPlayerProxy;
class CLogicAuto;
class CTimerEntity;
class CLogicLineToEntity;
class CMathRemap;
class CMathColorBlend;
class CEnvGlobal;
class CMultiSource;
class CMathCounter;
class CLogicCase;
class CLogicCompare;
class CLogicDistanceAutosave;
class CLogicCollisionPair;
class CLogicBranchList;
class CLogicGameEvent;
class CMarkupVolumeTagged_AI_HLVR;
class CMarkupVolumeTagged_NavCitadel;
class CMaterialModifyControl;
class CFuncCombineBarrier;
class CFuncElectrifiedVolume;
class CPhysThruster;
class CPhysTorque;
class CPhysMotor;
class CConstraintAnchor;
class CPhysicsEntitySolver;
class CPhysicsSpring;
class CPhysConvert;
class CRevertSaved;
class CPointEntityFinder;
class CPointHMDAnchor;
class CPointPlayerMoveConstraint;
class CPointSpotlight;
class CPointWorldText;
class CEnableMotionFixup;
class CFuncPropRespawnZone;
class CRagdollManager;
class CSceneEntity;
class CInstancedSceneEntity;
class CSceneListManager;
class CShadowControl;
class CSoundOpvarSetEntity;
class CSoundOpvarSetOBBEntity;
class CSoundStackSave;
class CSoundEventEntity;
class CSoundEventParameter;
class CNullEntity;
class CScriptTriggerHurt;
class CScriptTriggerMultiple;
class CScriptTriggerPush;
class CAI_ChangeTarget;
class CAI_ChangeHintGroup;
class CTriggerImpact;
class CEconEntity;
class CTFWearableItem;
class CScriptNavBlocker;
class CInfoSpawnGroupLoadUnload;
class CDevtestHierarchy2;
class CDAC_Ability_Slark_Pounce;
class CDAC_Ability_Slark_Essence_Shift;
class CDAC_TemplarAssassin_Refraction;
class CDAC_Ability_TemplarAssassin_Meld;
class CDAC_Ability_Enchantress_NaturesAttendants;
class CDAC_Ability_Gyrocopter_Call_Down;
class CDAC_Ability_Batrider_StickyNapalm;
class CDAC_Viper_NetherToxin;
class CDAC_Ability_Viper_ViperStrike;
class CDAC_Ability_PhantomAssassin_CoupdeGrace;
class CDAC_Ability_DragonKnight_BreatheFire;
class CDAC_Ability_DragonKnight_ElderDragonForm;
class CDAC_Ability_Morphling_Waveform;
class CDAC_Ability_Tiny_Toss;
class CDAC_Ability_TrollWarlord_Fervor;
class CDAC_Ability_Terrorblade_Metamorph;
class CDAC_Ability_Slark_DarkPact;
class CDAC_Ability_Tinker_HeatSeekingMissile;
class CDAC_Ability_Sniper_Assassinate;
class CDAC_Ability_Slardar_Amplify_Damage;
class CDAC_Ability_ChaosKnight_Chaos_Bolt;
class CDAC_Ability_Puck_IllusoryOrb;
class CDAC_Ability_Alchemist_AcidSpray;
class CDAC_Ability_KeeperOfTheLight_Illuminate;
class CDAC_Axe_BerserkersCall;
class CDAC_Mirana_Arrow;
class CDAC_Ability_Tidehunter_Ravage;
class CDAC_Ability_Razor_PlasmaField;
class CDAC_Ability_ShadowFiend_Requiem;
class CDAC_Ability_Drow_Trueshot_Aura;
class CDAC_Ability_Puck_PhaseShift;
class CDAC_Ability_Viper_Corrosive_Skin;
class CDAC_Ability_AntiMage_ManaBreak;
class CDAC_Ability_Luna_MoonGlaive;
class CDAC_Ability_WitchDoctor_ParalyzingCask;
class CDAC_Ability_BountyHunter_ShurikenToss;
class CDAC_Ability_SandKing_BurrowStrike;
class CDAC_Juggernaut_BladeFury;
class CDAC_QueenOfPain_ScreamOfPain;
class CDAC_Ogre_Magi_Bloodlust;
class CDAC_Ability_Pudge_Pound;
class CDAC_Pudge_MeatHook;
class CDAC_Timbersaw_WhirlingDeath;
class CDAC_Necrophos_DeathPulse;
class CDAC_Clockwerk_BatteryAssault;
class CDAC_Enigma_MidnightPulse;
class CDAC_Ability_Medusa_StoneGaze;
class CDAC_Ability_Treant_LeechSeed;
class CDAC_Ability_Tusk_WalrusPunch;
class CDAC_Ability_Omniknight_Purification;
class CDAC_Ability_LoneDruid_SpiritBear_Entangle;
class CDAC_DoomBringer_Doom;
class CDAC_Venomancer_PlagueWard;
class CDAC_Ability_Venomancer_VenomousGale;
class CDAC_Ability_Venomancer_PoisonSting;
class CDAC_NaturesProphet_Summon;
class CDAC_LoneDruid_SummonBear;
class CDAC_Lycan_WolfSpawnAndShift;
class CDAC_TechiesBomb;
class CDAC_Ability_Windrunner_Powershot;
class CDAC_Ability_Disruptor_StaticStorm;
class CDAC_Ability_Lina_LagunaBlade;
class CDAC_Ability_Abaddon_AphoticShield;
class CDAC_Ability_Kunkka_GhostShip;
class CDAC_Ability_ShadowShamanVoodoo;
class CDAC_Ability_CrystalMaiden_BrillianceAura;
class CDAC_Ability_Beastmaster_WildAxes;
class CDAC_Ability_Sven_GodsStrength;
class CDAC_Ability_Sven_Cleave;
class CDAC_Ability_Lifestealer_Feast;
class CDAC_Ability_Sven_Great_Cleave;
class CDAC_Ability_Warlock_Shadow_Word;
class CDAC_Ability_Bloodseeker_BloodRage;
class CDAC_ArcWarden_MagneticField;
class CDAC_ArcWarden_TempestDouble;
class CDAC_ArcWarden_TempestDouble_NoItems;
class CDAC_Ability_SandKing_CausticFinale;
class CDAC_Ability_Medusa_SplitShot;
class CDAC_Ability_BlackDragon_SplashAttack;
class CDAC_Ability_Roshan_SpellImmune;
class CDAC_Thunder_Lizard_Bloodlust;
class CDAC_Ability_FacelessVoid_TimeWalk;
class CDAC_Ability_FacelessVoid_Chronocube;
class CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake;
class CDAC_Ability_Legion_Commander_Duel;
class CDAC_Ability_Nyx_Assassin_SpikedCarapace;
class CDAC_Ability_Nyx_Assassin_Vendetta;
class CDAC_Ability_Weaver_Shukuchi;
class CDAC_Ability_Broodmother_Spin_Web;
class CDAC_Ability_Broodmother_Spawn_Spiderlings;
class CDAC_Enigma_Primordial_Bonus;
class CDAC_Gyrocopter_Deadeye_Bonus;
class CDAC_FacelessVoid_Assassin_Bonus;
class CDAC_Lich_Mage_Bonus;
class CDAC_Medusa_Hunter_Bonus;
class CDAC_Techies_Inventor_Bonus;
class CDAC_VoidSpirit_Spirit_Bonus;
class CDAC_Warlord_Troll_Bonus;
class CDAC_Disruptor_Warlock_Bonus;
class CDAC_Sven_Knight_Bonus;
class CDAC_Ability_Hobgen_Firebomb;
class CDAC_Ability_Wisp_Tether;
class CDAC_Ability_Wisp_Relocate;
class CDAC_Ability_Magnus_Empower;
class CDAC_Ability_Shadow_Demon_Demonic_Purge;
class CDAC_Ability_Bristleback_QuillSpray;
class CDAC_Ability_Dazzle_ShadowWave;
class CDAC_Ability_CrystalMaiden_Frostbite;
class CDAC_Ability_Storm_Spirit_Ball_Lightning;
class CDAC_Ability_EmberSpirit_SleightOfFist;
class CDAC_Ability_Earth_Spirit_Geomagnetic_Grip;
class CDAC_Ability_VoidSpirit_Dissimilate;
class CDAC_Ability_GrannyLizard_ShotgunBlast;
class CDAC_Ability_GrannyLizard_Bazooka;
class CDAC_Ability_LegionCommander_ChampionBonus;
class CDAC_Ability_EmberSpirit_Element;
class CDAC_Ability_VoidSpirit_Element;
class CDAC_Ability_StormSpirit_Element;
class CDAC_Ability_EarthSpirit_Element;
class CDAC_Ability_LegionCommander_Element;
class CDAC_Ability_Axe_Culling_Blade;
class CDAC_Ability_Axe_CounterHelix;
class CDAC_ShadowShaman_MassSerpentWard;
class CDAC_Ability_Windrunner_Shackleshot;
class CDAC_Ability_Razor_StaticLink;
class CDAC_Ability_CrystalMaiden_3star;
class CDAC_Ability_Terrorblade_3star;
class CDAC_Ability_Tiny_3star;
class CDAC_Ability_Luna_Eclipse;
class CDAC_Ability_Dazzle_3star;
class CDAC_Ability_Broodmother_3star;
class CDAC_Ability_Pudge_3star;
class CDAC_Ability_Viper_3star;
class CDAC_Ability_Beastmaster_3star;
class CDAC_Ability_Juggernaut_3star;
class CDAC_Ability_QueenofPain_3star;
class CDAC_Ability_DrowRanger_FrostArrow;
class CDAC_Ability_Abaddon_Frostmourne;
class CDAC_Ability_Morphling_Champion;
class CDAC_Ability_Shadow_Fiend_3star;
class CDAC_Ability_Magnus_3star;
class CDAC_Ability_StormSpirit_Overload;
class CDAC_Ability_Lifestealer_Rage;
class CDAC_Ability_Barricade_Aura;
class CDAC_Ability_Barricade_Aura_Rot1;
class CDAC_Ability_Tombstone_Raise_Zombies_Old;
class CDAC_Ability_Barricade_Aura_Old;
class CDAC_TargetDummyTauntOld;
class CDAC_Ability_HealingWard_HealingAura_Old;
class CDAC_Ability_HealingWard_HealingAura;
class CDAC_MangoTree_MangoThrow;
class CDAC_TargetDummyTaunt;
class CDAC_Ability_Tombstone_Raise_Zombies;
class CDAC_NPC_AssassinBase;
class CDAC_NPC_Bloodseeker;
class CDAC_NPC_ArcWarden;
class CDAC_Ability_VengefulSpirit_WaveOfTerror;
class CDAC_Ability_VengefulSpirit_3star;
class CDAC_Ability_DeathProphet_Exorcism;
class CDAC_Ability_SpiritBreaker_ChargeOfDarkness;
class CDAC_Ability_SpiritBreaker_3star;
class CDAC_Ability_Meepo_Poof;
class CDAC_Ability_Meepo_DividedWeStand;
class CDAC_Ability_WraithKing_WraithfireBlast;
class CDAC_Ability_WraithKing_RaiseDead;
class CDAC_Ability_Rubick_FadeBolt;
class CDAC_Ability_Rubick_SpellSteal;
class CDAC_Ability_Lich_FrostShield;
class CDAC_Ability_Pangolier_ShieldCrash;
class CDAC_Ability_Spectre_SpectralDagger;
class CDAC_Ability_Spectre_3star;
class CDAC_Ability_Enchantress_3star;
class CDAC_Ability_BountyHunter_3star;
class CDAC_Ability_Kunkka_3star;
class CDAC_Ability_Alchemist_3star;
class CDAC_Ability_WildAlliance_Crit;
class CDAC_Ability_WildAlliance_Evasion;
class CDAC_Ability_WildAlliance_Enchantress;
class CDAC_Ability_WildAlliance_Magnus;
class CDAC_Ability_WildAlliance_TreantProtector;
class CDAC_Ability_WildAlliance_Beastmaster;
class CDAC_Ability_WildAlliance_LoneDruid;
class CDAC_Ability_WildAlliance_NaturesProphet;
class CDAC_Ability_WildAlliance_SplashAttack;
class CDAC_Ability_Cinderwall_Aura;
class CDAC_Ability_Anessix_Passive;
class CDAC_Ability_DemonWarriorProtect;
class CDAC_Ability_DemonWarriorBash;
class CDAC_Ability_AnessixArcherPassive;
class CDAC_Ability_Hobgen_Passive;
class CDAC_Ability_Jull_Passive;
class CEnvCubemap;
class CEnvCubemapBox;
class CInfoWorldLayer;
class CFogController;
class CPlayerResource;
class CPointTemplate;
class CTeam;
class CBaseFlexAlias_funCBaseFlex;
class CGenericFlexCyclerAlias_cycler;
class CLightSpotAlias_light_glspot;
class CMarkupVolumeTagged_Group;
class CMarkupVolumeTagged_Nav;
class CMarkupVolumeTagged_NavL4D;
class CMarkupVolumeTagged_NavHLVR;
class CPhysHingeAlias_phys_hinge_local;
class CPointHMDAnchorOverride;
class CRopeKeyframeAlias_move_rope;
class CSceneEntityAlias_logic_choreographed_scene;
class CSoundEventEntityAlias_snd_event_point;
class CSoundEventAABBEntity;
class CEnvSoundscapeProxyAlias_snd_soundscape_proxy;
class CEnvSoundscapeAlias_snd_soundscape;
class CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable;
class CSpriteAlias_env_glow;
class CVRHandModelOverride;
class CBaseAttributableItem;

template <> ScriptClassDesc_t* GetScriptDesc<CBaseEntity>(); // src: server.dll:0x427f00 (script description getter of CBaseEntity)
template <> ScriptClassDesc_t* GetScriptDesc<CBasePlayer>(); // src: server.dll:0x442f30 (script description getter of CBasePlayer)
template <> ScriptClassDesc_t* GetScriptDesc<CBaseModelEntity>(); // src: server.dll:0x42eef0 (script description getter of CBaseModelEntity)
template <> ScriptClassDesc_t* GetScriptDesc<CBaseAnimating>(); // src: server.dll:0x424b40 (script description getter of CBaseAnimating)
template <> ScriptClassDesc_t* GetScriptDesc<CEnvProjectedTexture>(); // src: server.dll:0x439780 (script description getter of CEnvProjectedTexture)
template <> ScriptClassDesc_t* GetScriptDesc<CMarkupVolumeTagged>(); // src: server.dll:0x440200 (script description getter of CMarkupVolumeTagged)
template <> ScriptClassDesc_t* GetScriptDesc<CBaseTrigger>(); // src: server.dll:0x449460 (script description getter of CBaseTrigger)
template <> ScriptClassDesc_t* GetScriptDesc<CBaseFlex>(); // src: server.dll:0x42e380 (script description getter of CBaseFlex)
template <> ScriptClassDesc_t* GetScriptDesc<CPointWorldText>(); // src: server.dll:0x911910 (script description getter of CPointWorldText)
template <> ScriptClassDesc_t* GetScriptDesc<CSceneEntity>(); // src: server.dll:0x939db0 (script description getter of CSceneEntity)
template <> ScriptClassDesc_t* GetScriptDesc<CInfoWorldLayer>(); // src: server.dll:0x3ce0c0 (script description getter of CInfoWorldLayer)
template <> ScriptClassDesc_t* GetScriptDesc<CPointTemplate>(); // src: server.dll:0x4448f0 (script description getter of CPointTemplate)

namespace ServerEntityClassInit {
using namespace EntityClassInit;

DECLARE_ENTITY_CLASS_INFO(CBaseEntity); // src: server.dll:0x0a3bd0 (class info getter of CBaseEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBasePlayer); // src: server.dll:0x0c6ec0 (class info getter of CBasePlayer, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CDAC_Ability_Lich_ChainFrost); // src: server.dll:0x0feac0 (class info getter of CDAC_Ability_Lich_ChainFrost, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CDAC_Ability_NaturesProphet_WrathOfNature); // src: server.dll:0x0fd4c0 (class info getter of CDAC_Ability_NaturesProphet_WrathOfNature, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CDAC_Item); // src: server.dll:0x0b66c0 (class info getter of CDAC_Item, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CDAC_Ability_Underlord); // src: server.dll:0x0b4ea0 (class info getter of CDAC_Ability_Underlord, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CLightEntity); // src: server.dll:0x3ce430 (class info getter of CLightEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CLogicalEntity); // src: server.dll:0x3d5cb0 (class info getter of CLogicalEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBaseAnimating); // src: server.dll:0x0c6c40 (class info getter of CBaseAnimating, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CSprite); // src: server.dll:0x3e0f90 (class info getter of CSprite, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CModelPointEntity); // src: server.dll:0x434be0 (class info getter of CModelPointEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CFuncAreaPortalBase); // src: server.dll:0x43be60 (class info getter of CFuncAreaPortalBase, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CMarkupVolume); // src: server.dll:0x43fd90 (class info getter of CMarkupVolume, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CServerOnlyPointEntity); // src: server.dll:0x4357d0 (class info getter of CServerOnlyPointEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBreakable); // src: server.dll:0x43c100 (class info getter of CBreakable, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CEnvSoundscape); // src: server.dll:0x447190 (class info getter of CEnvSoundscape, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CTriggerHurt); // src: server.dll:0x4485d0 (class info getter of CTriggerHurt, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CInfoDynamicShadowHint); // src: server.dll:0x44bc80 (class info getter of CInfoDynamicShadowHint, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CFlexExpresserShim); // src: server.dll:0x44dcf0 (class info getter of CFlexExpresserShim, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CServerOnlyModelEntity); // src: server.dll:0x434d30 (class info getter of CServerOnlyModelEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CFuncWall); // src: server.dll:0x7f5c20 (class info getter of CFuncWall, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBeam); // src: server.dll:0x3dbec0 (class info getter of CBeam, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBaseToggle); // src: server.dll:0x3c7190 (class info getter of CBaseToggle, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CLight); // src: server.dll:0x43f720 (class info getter of CLight, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CLogicNPCCounterAABB); // src: server.dll:0x87c140 (class info getter of CLogicNPCCounterAABB, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CMarkupVolumeWithRef); // src: server.dll:0x43fee0 (class info getter of CMarkupVolumeWithRef, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CFuncBrush); // src: server.dll:0x4407a0 (class info getter of CFuncBrush, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CPhysForce); // src: server.dll:0x89e7c0 (class info getter of CPhysForce, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CSceneEntity); // src: server.dll:0x936800 (class info getter of CSceneEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CSoundOpvarSetAABBEntity); // src: server.dll:0x950450 (class info getter of CSoundOpvarSetAABBEntity, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CTriggerMultiple); // src: server.dll:0x448100 (class info getter of CTriggerMultiple, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CTriggerPush); // src: server.dll:0x9795e0 (class info getter of CTriggerPush, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CBaseFlex); // src: server.dll:0x0c6d80 (class info getter of CBaseFlex, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CEconWearable); // src: server.dll:0x9dcd20 (class info getter of CEconWearable, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CFuncNavBlocker); // src: server.dll:0x44ce50 (class info getter of CFuncNavBlocker, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CGenericFlexCycler); // src: server.dll:0x43bb00 (class info getter of CGenericFlexCycler, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CPhysHinge); // src: server.dll:0x8a5440 (class info getter of CPhysHinge, out of line in the shipped module)
DECLARE_ENTITY_CLASS_INFO(CRopeKeyframe); // src: server.dll:0x4462e0 (class info getter of CRopeKeyframe, out of line in the shipped module)

extern datamap_t g_CDAC_Ability_DataDescMap; // src: server.dll:0x1140250; guess: name (the class's m_DataMap)
// src: str "dac_ability" / "CDAC_Ability"; info static server.dll:0x1299998, schema binding server.dll:0x113c500, data description map server.dll:0x1140250
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability, CBaseEntity, "dac_ability", "CDAC_Ability",
                            &SchemaClassBindingStorage<CDAC_Ability>::s_Binding, &g_CDAC_Ability_DataDescMap);
// src: server.dll:0x0027a0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1299880
DECLARE_ENTITY_CLASS(CDAC_Ability);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability, CBaseEntity);

extern datamap_t g_CDAC_NPC_DataDescMap; // src: server.dll:0x113e240; guess: name (the class's m_DataMap)
// src: str "dac_npc" / "CDAC_NPC"; info static server.dll:0x1299c88, schema binding server.dll:0x113c420, data description map server.dll:0x113e240
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_NPC, CBaseEntity, "dac_npc", "CDAC_NPC",
                            &SchemaClassBindingStorage<CDAC_NPC>::s_Binding, &g_CDAC_NPC_DataDescMap);
// src: server.dll:0x002e50 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1299b70
DECLARE_ENTITY_CLASS(CDAC_NPC);
IMPLEMENT_ENTITY_CLASS(CDAC_NPC, CBaseEntity);

extern datamap_t g_CDACPlayer_DataDescMap; // src: server.dll:0x113e098; guess: name (the class's m_DataMap)
// src: str "player" / "CDACPlayer"; info static server.dll:0x1299350, schema binding server.dll:0x113c650, data description map server.dll:0x113e098
IMPLEMENT_ENTITY_CLASS_INFO(CDACPlayer, CBasePlayer, "player", "CDACPlayer",
                            &SchemaClassBindingStorage<CDACPlayer>::s_Binding, &g_CDACPlayer_DataDescMap);
// src: server.dll:0x0030d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1299100
DECLARE_ENTITY_CLASS(CDACPlayer);
IMPLEMENT_ENTITY_CLASS(CDACPlayer, CBasePlayer);

extern datamap_t g_CDAC_Underlord_Thinker_DataDescMap; // src: server.dll:0x113c7a0; guess: name (the class's m_DataMap)
// src: str "dac_underlord_thinker" / "CDAC_Underlord_Thinker"; info static server.dll:0x1299048, schema binding server.dll:0x113c6c0, data description map server.dll:0x113c7a0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Underlord_Thinker, CBaseEntity, "dac_underlord_thinker", "CDAC_Underlord_Thinker",
                            &SchemaClassBindingStorage<CDAC_Underlord_Thinker>::s_Binding, &g_CDAC_Underlord_Thinker_DataDescMap);
// src: server.dll:0x003350 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1298f30
DECLARE_ENTITY_CLASS(CDAC_Underlord_Thinker);
IMPLEMENT_ENTITY_CLASS(CDAC_Underlord_Thinker, CBaseEntity);

extern datamap_t g_CDAC_Ability_Lich_ChainFrost_3star_DataDescMap; // src: server.dll:0x11409a0; guess: name (the class's m_DataMap)
// src: str "lich_3star" / "CDAC_Ability_Lich_ChainFrost_3star"; info static server.dll:0x129dfa0, schema binding server.dll:0x1147b80, data description map server.dll:0x11409a0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Lich_ChainFrost_3star, CDAC_Ability_Lich_ChainFrost, "lich_3star", "CDAC_Ability_Lich_ChainFrost_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_Lich_ChainFrost_3star>::s_Binding, &g_CDAC_Ability_Lich_ChainFrost_3star_DataDescMap);
// src: server.dll:0x013a60 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12c8da0
DECLARE_ENTITY_CLASS(CDAC_Ability_Lich_ChainFrost_3star);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Lich_ChainFrost_3star, CBaseEntity);

extern datamap_t g_CDAC_Ability_WildAlliance_WrathOfNature_DataDescMap; // src: server.dll:0x1140958; guess: name (the class's m_DataMap)
// src: str "wild_alliance_wrath_of_nature" / "CDAC_Ability_WildAlliance_WrathOfNature"; info static server.dll:0x129df68, schema binding server.dll:0x1147bf0, data description map server.dll:0x1140958
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_WildAlliance_WrathOfNature, CDAC_Ability_NaturesProphet_WrathOfNature, "wild_alliance_wrath_of_nature", "CDAC_Ability_WildAlliance_WrathOfNature",
                            &SchemaClassBindingStorage<CDAC_Ability_WildAlliance_WrathOfNature>::s_Binding, &g_CDAC_Ability_WildAlliance_WrathOfNature_DataDescMap);
// src: server.dll:0x013ce0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12c8ec0
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_WrathOfNature);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_WildAlliance_WrathOfNature, CBaseEntity);

extern datamap_t g_CDAC_Item_Aegis_DataDescMap; // src: server.dll:0x11485b0; guess: name (the class's m_DataMap)
// src: str "aegis_new" / "CDAC_Item_Aegis"; info static server.dll:0x12a05b8, schema binding server.dll:0x1147ec0, data description map server.dll:0x11485b0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Aegis, CDAC_Item, "aegis_new", "CDAC_Item_Aegis",
                            &SchemaClassBindingStorage<CDAC_Item_Aegis>::s_Binding, &g_CDAC_Item_Aegis_DataDescMap);
// src: server.dll:0x017090 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12c98a0
DECLARE_ENTITY_CLASS(CDAC_Item_Aegis);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Aegis, CBaseEntity);

extern datamap_t g_CDAC_Item_AeonDisk_DataDescMap; // src: server.dll:0x1148568; guess: name (the class's m_DataMap)
// src: str "aeon_disk" / "CDAC_Item_AeonDisk"; info static server.dll:0x12a0518, schema binding server.dll:0x1147f30, data description map server.dll:0x1148568
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_AeonDisk, CDAC_Item, "aeon_disk", "CDAC_Item_AeonDisk",
                            &SchemaClassBindingStorage<CDAC_Item_AeonDisk>::s_Binding, &g_CDAC_Item_AeonDisk_DataDescMap);
// src: server.dll:0x0174f0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12c99c0
DECLARE_ENTITY_CLASS(CDAC_Item_AeonDisk);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_AeonDisk, CBaseEntity);

extern datamap_t g_CDAC_Item_ArcaneBoots_DataDescMap; // src: server.dll:0x1148520; guess: name (the class's m_DataMap)
// src: str "arcane_boots_new" / "CDAC_Item_ArcaneBoots"; info static server.dll:0x12a0478, schema binding server.dll:0x1147fa0, data description map server.dll:0x1148520
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_ArcaneBoots, CDAC_Item, "arcane_boots_new", "CDAC_Item_ArcaneBoots",
                            &SchemaClassBindingStorage<CDAC_Item_ArcaneBoots>::s_Binding, &g_CDAC_Item_ArcaneBoots_DataDescMap);
// src: server.dll:0x017950 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12c9ae0
DECLARE_ENTITY_CLASS(CDAC_Item_ArcaneBoots);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_ArcaneBoots, CBaseEntity);

extern datamap_t g_CDAC_Item_Armlet_DataDescMap; // src: server.dll:0x11484d8; guess: name (the class's m_DataMap)
// src: str "armlet" / "CDAC_Item_Armlet"; info static server.dll:0x12a03d8, schema binding server.dll:0x1148010, data description map server.dll:0x11484d8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Armlet, CDAC_Item, "armlet", "CDAC_Item_Armlet",
                            &SchemaClassBindingStorage<CDAC_Item_Armlet>::s_Binding, &g_CDAC_Item_Armlet_DataDescMap);
// src: server.dll:0x017cc0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12c9c00
DECLARE_ENTITY_CLASS(CDAC_Item_Armlet);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Armlet, CBaseEntity);

extern datamap_t g_CDAC_Item_CraniumBasher_DataDescMap; // src: server.dll:0x1148400; guess: name (the class's m_DataMap)
// src: str "basher_new" / "CDAC_Item_CraniumBasher"; info static server.dll:0x12a01e8, schema binding server.dll:0x1148160, data description map server.dll:0x1148400
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_CraniumBasher, CDAC_Item, "basher_new", "CDAC_Item_CraniumBasher",
                            &SchemaClassBindingStorage<CDAC_Item_CraniumBasher>::s_Binding, &g_CDAC_Item_CraniumBasher_DataDescMap);
// src: server.dll:0x018580 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12c9f60
DECLARE_ENTITY_CLASS(CDAC_Item_CraniumBasher);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_CraniumBasher, CBaseEntity);

extern datamap_t g_CDAC_Item_BattleFury_DataDescMap; // src: server.dll:0x11483b8; guess: name (the class's m_DataMap)
// src: str "battle_fury_new" / "CDAC_Item_BattleFury"; info static server.dll:0x12a0148, schema binding server.dll:0x11481d0, data description map server.dll:0x11483b8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_BattleFury, CDAC_Item, "battle_fury_new", "CDAC_Item_BattleFury",
                            &SchemaClassBindingStorage<CDAC_Item_BattleFury>::s_Binding, &g_CDAC_Item_BattleFury_DataDescMap);
// src: server.dll:0x0188f0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ca080
DECLARE_ENTITY_CLASS(CDAC_Item_BattleFury);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_BattleFury, CBaseEntity);

extern datamap_t g_CDAC_Item_BigTimeContract_DataDescMap; // src: server.dll:0x1148370; guess: name (the class's m_DataMap)
// src: str "big_time_contract" / "CDAC_Item_BigTimeContract"; info static server.dll:0x12a00a8, schema binding server.dll:0x1148240, data description map server.dll:0x1148370
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_BigTimeContract, CDAC_Item, "big_time_contract", "CDAC_Item_BigTimeContract",
                            &SchemaClassBindingStorage<CDAC_Item_BigTimeContract>::s_Binding, &g_CDAC_Item_BigTimeContract_DataDescMap);
// src: server.dll:0x018c60 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ca1a0
DECLARE_ENTITY_CLASS(CDAC_Item_BigTimeContract);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_BigTimeContract, CBaseEntity);

extern datamap_t g_CDAC_Item_Black_King_Bar_DataDescMap; // src: server.dll:0x1148328; guess: name (the class's m_DataMap)
// src: str "black_king_bar_new" / "CDAC_Item_Black_King_Bar"; info static server.dll:0x12a0008, schema binding server.dll:0x11482b0, data description map server.dll:0x1148328
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Black_King_Bar, CDAC_Item, "black_king_bar_new", "CDAC_Item_Black_King_Bar",
                            &SchemaClassBindingStorage<CDAC_Item_Black_King_Bar>::s_Binding, &g_CDAC_Item_Black_King_Bar_DataDescMap);
// src: server.dll:0x0190c0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ca2c0
DECLARE_ENTITY_CLASS(CDAC_Item_Black_King_Bar);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Black_King_Bar, CBaseEntity);

extern datamap_t g_CDAC_Item_BladeMail_DataDescMap; // src: server.dll:0x114bc08; guess: name (the class's m_DataMap)
// src: str "blade_mail_new" / "CDAC_Item_BladeMail"; info static server.dll:0x12a3168, schema binding server.dll:0x1148c20, data description map server.dll:0x114bc08
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_BladeMail, CDAC_Item, "blade_mail_new", "CDAC_Item_BladeMail",
                            &SchemaClassBindingStorage<CDAC_Item_BladeMail>::s_Binding, &g_CDAC_Item_BladeMail_DataDescMap);
// src: server.dll:0x019430 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ca3e0
DECLARE_ENTITY_CLASS(CDAC_Item_BladeMail);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_BladeMail, CBaseEntity);

extern datamap_t g_CDAC_Item_BlinkDagger_DataDescMap; // src: server.dll:0x114bbc0; guess: name (the class's m_DataMap)
// src: str "blink_dagger_new" / "CDAC_Item_BlinkDagger"; info static server.dll:0x12a30c8, schema binding server.dll:0x1148c90, data description map server.dll:0x114bbc0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_BlinkDagger, CDAC_Item, "blink_dagger_new", "CDAC_Item_BlinkDagger",
                            &SchemaClassBindingStorage<CDAC_Item_BlinkDagger>::s_Binding, &g_CDAC_Item_BlinkDagger_DataDescMap);
// src: server.dll:0x0197a0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ca500
DECLARE_ENTITY_CLASS(CDAC_Item_BlinkDagger);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_BlinkDagger, CBaseEntity);

extern datamap_t g_CDAC_Item_Bloodthorn_DataDescMap; // src: server.dll:0x114bb78; guess: name (the class's m_DataMap)
// src: str "bloodthorn_new" / "CDAC_Item_Bloodthorn"; info static server.dll:0x12a3028, schema binding server.dll:0x1148d00, data description map server.dll:0x114bb78
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Bloodthorn, CDAC_Item, "bloodthorn_new", "CDAC_Item_Bloodthorn",
                            &SchemaClassBindingStorage<CDAC_Item_Bloodthorn>::s_Binding, &g_CDAC_Item_Bloodthorn_DataDescMap);
// src: server.dll:0x019c00 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ca620
DECLARE_ENTITY_CLASS(CDAC_Item_Bloodthorn);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Bloodthorn, CBaseEntity);

extern datamap_t g_CDAC_Item_BruteHat_DataDescMap; // src: server.dll:0x114bb30; guess: name (the class's m_DataMap)
// src: str "brute_hat" / "CDAC_Item_BruteHat"; info static server.dll:0x12a2f88, schema binding server.dll:0x1148d70, data description map server.dll:0x114bb30
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_BruteHat, CDAC_Item, "brute_hat", "CDAC_Item_BruteHat",
                            &SchemaClassBindingStorage<CDAC_Item_BruteHat>::s_Binding, &g_CDAC_Item_BruteHat_DataDescMap);
// src: server.dll:0x019f70 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ca740
DECLARE_ENTITY_CLASS(CDAC_Item_BruteHat);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_BruteHat, CBaseEntity);

extern datamap_t g_CDAC_Item_Butterfly_DataDescMap; // src: server.dll:0x114bae8; guess: name (the class's m_DataMap)
// src: str "butterfly" / "CDAC_Item_Butterfly"; info static server.dll:0x12a2ee8, schema binding server.dll:0x1148de0, data description map server.dll:0x114bae8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Butterfly, CDAC_Item, "butterfly", "CDAC_Item_Butterfly",
                            &SchemaClassBindingStorage<CDAC_Item_Butterfly>::s_Binding, &g_CDAC_Item_Butterfly_DataDescMap);
// src: server.dll:0x01a2e0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ca860
DECLARE_ENTITY_CLASS(CDAC_Item_Butterfly);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Butterfly, CBaseEntity);

extern datamap_t g_CDAC_Item_ChainMail_DataDescMap; // src: server.dll:0x114baa0; guess: name (the class's m_DataMap)
// src: str "chainmail_new" / "CDAC_Item_ChainMail"; info static server.dll:0x12a2e48, schema binding server.dll:0x1148e50, data description map server.dll:0x114baa0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_ChainMail, CDAC_Item, "chainmail_new", "CDAC_Item_ChainMail",
                            &SchemaClassBindingStorage<CDAC_Item_ChainMail>::s_Binding, &g_CDAC_Item_ChainMail_DataDescMap);
// src: server.dll:0x01a830 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ca980
DECLARE_ENTITY_CLASS(CDAC_Item_ChainMail);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_ChainMail, CBaseEntity);

extern datamap_t g_CDAC_Item_ClaymoreOld_DataDescMap; // src: server.dll:0x114ba58; guess: name (the class's m_DataMap)
// src: str "claymore" / "CDAC_Item_ClaymoreOld"; info static server.dll:0x12a2da8, schema binding server.dll:0x1148ec0, data description map server.dll:0x114ba58
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_ClaymoreOld, CDAC_Item, "claymore", "CDAC_Item_ClaymoreOld",
                            &SchemaClassBindingStorage<CDAC_Item_ClaymoreOld>::s_Binding, &g_CDAC_Item_ClaymoreOld_DataDescMap);
// src: server.dll:0x01ff50 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12caaa0
DECLARE_ENTITY_CLASS(CDAC_Item_ClaymoreOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_ClaymoreOld, CBaseEntity);

extern datamap_t g_CDAC_Item_BloodboundHat_DataDescMap; // src: server.dll:0x114ba10; guess: name (the class's m_DataMap)
// src: str "bloodbound_hat" / "CDAC_Item_BloodboundHat"; info static server.dll:0x12a2d70, schema binding server.dll:0x1148f30, data description map server.dll:0x114ba10
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_BloodboundHat, CDAC_Item, "bloodbound_hat", "CDAC_Item_BloodboundHat",
                            &SchemaClassBindingStorage<CDAC_Item_BloodboundHat>::s_Binding, &g_CDAC_Item_BloodboundHat_DataDescMap);
// src: server.dll:0x0201d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cabc0
DECLARE_ENTITY_CLASS(CDAC_Item_BloodboundHat);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_BloodboundHat, CBaseEntity);

extern datamap_t g_CDAC_Item_VoidStoneOld_DataDescMap; // src: server.dll:0x114b9c8; guess: name (the class's m_DataMap)
// src: str "void_stone" / "CDAC_Item_VoidStoneOld"; info static server.dll:0x12a2d38, schema binding server.dll:0x1148fa0, data description map server.dll:0x114b9c8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_VoidStoneOld, CDAC_Item, "void_stone", "CDAC_Item_VoidStoneOld",
                            &SchemaClassBindingStorage<CDAC_Item_VoidStoneOld>::s_Binding, &g_CDAC_Item_VoidStoneOld_DataDescMap);
// src: server.dll:0x020450 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cace0
DECLARE_ENTITY_CLASS(CDAC_Item_VoidStoneOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_VoidStoneOld, CBaseEntity);

extern datamap_t g_CDAC_Item_ManaSponge_DataDescMap; // src: server.dll:0x114b980; guess: name (the class's m_DataMap)
// src: str "mana_sponge" / "CDAC_Item_ManaSponge"; info static server.dll:0x12a2d00, schema binding server.dll:0x1149010, data description map server.dll:0x114b980
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_ManaSponge, CDAC_Item, "mana_sponge", "CDAC_Item_ManaSponge",
                            &SchemaClassBindingStorage<CDAC_Item_ManaSponge>::s_Binding, &g_CDAC_Item_ManaSponge_DataDescMap);
// src: server.dll:0x0206d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cae00
DECLARE_ENTITY_CLASS(CDAC_Item_ManaSponge);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_ManaSponge, CBaseEntity);

extern datamap_t g_CDAC_Item_TranquilBoots_DataDescMap; // src: server.dll:0x114b938; guess: name (the class's m_DataMap)
// src: str "tranquil_boots" / "CDAC_Item_TranquilBoots"; info static server.dll:0x12a2cc8, schema binding server.dll:0x1149080, data description map server.dll:0x114b938
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_TranquilBoots, CDAC_Item, "tranquil_boots", "CDAC_Item_TranquilBoots",
                            &SchemaClassBindingStorage<CDAC_Item_TranquilBoots>::s_Binding, &g_CDAC_Item_TranquilBoots_DataDescMap);
// src: server.dll:0x020950 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12caf20
DECLARE_ENTITY_CLASS(CDAC_Item_TranquilBoots);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_TranquilBoots, CBaseEntity);

extern datamap_t g_CDAC_Item_OctarineFragment_DataDescMap; // src: server.dll:0x114b8f0; guess: name (the class's m_DataMap)
// src: str "octarine_fragment" / "CDAC_Item_OctarineFragment"; info static server.dll:0x12a2c90, schema binding server.dll:0x11490f0, data description map server.dll:0x114b8f0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_OctarineFragment, CDAC_Item, "octarine_fragment", "CDAC_Item_OctarineFragment",
                            &SchemaClassBindingStorage<CDAC_Item_OctarineFragment>::s_Binding, &g_CDAC_Item_OctarineFragment_DataDescMap);
// src: server.dll:0x020bd0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cb040
DECLARE_ENTITY_CLASS(CDAC_Item_OctarineFragment);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_OctarineFragment, CBaseEntity);

extern datamap_t g_CDAC_Item_VitalityBoosterOld_DataDescMap; // src: server.dll:0x114b8a8; guess: name (the class's m_DataMap)
// src: str "vitality_booster" / "CDAC_Item_VitalityBoosterOld"; info static server.dll:0x12a2c58, schema binding server.dll:0x1149160, data description map server.dll:0x114b8a8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_VitalityBoosterOld, CDAC_Item, "vitality_booster", "CDAC_Item_VitalityBoosterOld",
                            &SchemaClassBindingStorage<CDAC_Item_VitalityBoosterOld>::s_Binding, &g_CDAC_Item_VitalityBoosterOld_DataDescMap);
// src: server.dll:0x020e50 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cb160
DECLARE_ENTITY_CLASS(CDAC_Item_VitalityBoosterOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_VitalityBoosterOld, CBaseEntity);

extern datamap_t g_CDAC_Item_Cloak_DataDescMap; // src: server.dll:0x114b860; guess: name (the class's m_DataMap)
// src: str "cloak" / "CDAC_Item_Cloak"; info static server.dll:0x12a2c20, schema binding server.dll:0x11491d0, data description map server.dll:0x114b860
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Cloak, CDAC_Item, "cloak", "CDAC_Item_Cloak",
                            &SchemaClassBindingStorage<CDAC_Item_Cloak>::s_Binding, &g_CDAC_Item_Cloak_DataDescMap);
// src: server.dll:0x0210d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cb280
DECLARE_ENTITY_CLASS(CDAC_Item_Cloak);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Cloak, CBaseEntity);

extern datamap_t g_CDAC_Item_BlinkDaggerOld_DataDescMap; // src: server.dll:0x114b818; guess: name (the class's m_DataMap)
// src: str "blink_dagger" / "CDAC_Item_BlinkDaggerOld"; info static server.dll:0x12a2be8, schema binding server.dll:0x1149240, data description map server.dll:0x114b818
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_BlinkDaggerOld, CDAC_Item, "blink_dagger", "CDAC_Item_BlinkDaggerOld",
                            &SchemaClassBindingStorage<CDAC_Item_BlinkDaggerOld>::s_Binding, &g_CDAC_Item_BlinkDaggerOld_DataDescMap);
// src: server.dll:0x021350 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cb3a0
DECLARE_ENTITY_CLASS(CDAC_Item_BlinkDaggerOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_BlinkDaggerOld, CBaseEntity);

extern datamap_t g_CDAC_Item_MaskOfMadnessOld_DataDescMap; // src: server.dll:0x114b7d0; guess: name (the class's m_DataMap)
// src: str "mask_of_madness" / "CDAC_Item_MaskOfMadnessOld"; info static server.dll:0x12a2bb0, schema binding server.dll:0x11492b0, data description map server.dll:0x114b7d0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_MaskOfMadnessOld, CDAC_Item, "mask_of_madness", "CDAC_Item_MaskOfMadnessOld",
                            &SchemaClassBindingStorage<CDAC_Item_MaskOfMadnessOld>::s_Binding, &g_CDAC_Item_MaskOfMadnessOld_DataDescMap);
// src: server.dll:0x0215d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cb4c0
DECLARE_ENTITY_CLASS(CDAC_Item_MaskOfMadnessOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_MaskOfMadnessOld, CBaseEntity);

extern datamap_t g_CDAC_Item_BladeMailOld_DataDescMap; // src: server.dll:0x114b788; guess: name (the class's m_DataMap)
// src: str "blade_mail" / "CDAC_Item_BladeMailOld"; info static server.dll:0x12a2b78, schema binding server.dll:0x1149320, data description map server.dll:0x114b788
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_BladeMailOld, CDAC_Item, "blade_mail", "CDAC_Item_BladeMailOld",
                            &SchemaClassBindingStorage<CDAC_Item_BladeMailOld>::s_Binding, &g_CDAC_Item_BladeMailOld_DataDescMap);
// src: server.dll:0x021850 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cb5e0
DECLARE_ENTITY_CLASS(CDAC_Item_BladeMailOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_BladeMailOld, CBaseEntity);

extern datamap_t g_CDAC_Item_BattleFuryOLD_DataDescMap; // src: server.dll:0x114b740; guess: name (the class's m_DataMap)
// src: str "battle_fury" / "CDAC_Item_BattleFuryOLD"; info static server.dll:0x12a2b40, schema binding server.dll:0x1149390, data description map server.dll:0x114b740
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_BattleFuryOLD, CDAC_Item, "battle_fury", "CDAC_Item_BattleFuryOLD",
                            &SchemaClassBindingStorage<CDAC_Item_BattleFuryOLD>::s_Binding, &g_CDAC_Item_BattleFuryOLD_DataDescMap);
// src: server.dll:0x021ad0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cb700
DECLARE_ENTITY_CLASS(CDAC_Item_BattleFuryOLD);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_BattleFuryOLD, CBaseEntity);

extern datamap_t g_CDAC_Item_DagonOLD_DataDescMap; // src: server.dll:0x114b6f8; guess: name (the class's m_DataMap)
// src: str "dagon" / "CDAC_Item_DagonOLD"; info static server.dll:0x12a2b08, schema binding server.dll:0x1149400, data description map server.dll:0x114b6f8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_DagonOLD, CDAC_Item, "dagon", "CDAC_Item_DagonOLD",
                            &SchemaClassBindingStorage<CDAC_Item_DagonOLD>::s_Binding, &g_CDAC_Item_DagonOLD_DataDescMap);
// src: server.dll:0x021d50 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cb820
DECLARE_ENTITY_CLASS(CDAC_Item_DagonOLD);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_DagonOLD, CBaseEntity);

extern datamap_t g_CDAC_Item_SacredRelic_DataDescMap; // src: server.dll:0x114b6b0; guess: name (the class's m_DataMap)
// src: str "sacred_relic" / "CDAC_Item_SacredRelic"; info static server.dll:0x12a2ad0, schema binding server.dll:0x1149470, data description map server.dll:0x114b6b0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_SacredRelic, CDAC_Item, "sacred_relic", "CDAC_Item_SacredRelic",
                            &SchemaClassBindingStorage<CDAC_Item_SacredRelic>::s_Binding, &g_CDAC_Item_SacredRelic_DataDescMap);
// src: server.dll:0x021fd0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cb940
DECLARE_ENTITY_CLASS(CDAC_Item_SacredRelic);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_SacredRelic, CBaseEntity);

extern datamap_t g_CDAC_Item_MaelstromOld_DataDescMap; // src: server.dll:0x114b668; guess: name (the class's m_DataMap)
// src: str "maelstrom" / "CDAC_Item_MaelstromOld"; info static server.dll:0x12a2a98, schema binding server.dll:0x11494e0, data description map server.dll:0x114b668
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_MaelstromOld, CDAC_Item, "maelstrom", "CDAC_Item_MaelstromOld",
                            &SchemaClassBindingStorage<CDAC_Item_MaelstromOld>::s_Binding, &g_CDAC_Item_MaelstromOld_DataDescMap);
// src: server.dll:0x022250 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cba60
DECLARE_ENTITY_CLASS(CDAC_Item_MaelstromOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_MaelstromOld, CBaseEntity);

extern datamap_t g_CDAC_Item_RefresherOrbOLD_DataDescMap; // src: server.dll:0x114b620; guess: name (the class's m_DataMap)
// src: str "refresher_orb" / "CDAC_Item_RefresherOrbOLD"; info static server.dll:0x12a2a60, schema binding server.dll:0x1149550, data description map server.dll:0x114b620
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_RefresherOrbOLD, CDAC_Item, "refresher_orb", "CDAC_Item_RefresherOrbOLD",
                            &SchemaClassBindingStorage<CDAC_Item_RefresherOrbOLD>::s_Binding, &g_CDAC_Item_RefresherOrbOLD_DataDescMap);
// src: server.dll:0x0224d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cbb80
DECLARE_ENTITY_CLASS(CDAC_Item_RefresherOrbOLD);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_RefresherOrbOLD, CBaseEntity);

extern datamap_t g_CDAC_Item_HeartOfTarrasqueOld_DataDescMap; // src: server.dll:0x114b5d8; guess: name (the class's m_DataMap)
// src: str "heart_of_tarrasque" / "CDAC_Item_HeartOfTarrasqueOld"; info static server.dll:0x12a2a28, schema binding server.dll:0x11495c0, data description map server.dll:0x114b5d8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_HeartOfTarrasqueOld, CDAC_Item, "heart_of_tarrasque", "CDAC_Item_HeartOfTarrasqueOld",
                            &SchemaClassBindingStorage<CDAC_Item_HeartOfTarrasqueOld>::s_Binding, &g_CDAC_Item_HeartOfTarrasqueOld_DataDescMap);
// src: server.dll:0x022750 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cbca0
DECLARE_ENTITY_CLASS(CDAC_Item_HeartOfTarrasqueOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_HeartOfTarrasqueOld, CBaseEntity);

extern datamap_t g_CDAC_Item_DivineRapierOld_DataDescMap; // src: server.dll:0x114b590; guess: name (the class's m_DataMap)
// src: str "divine_rapier" / "CDAC_Item_DivineRapierOld"; info static server.dll:0x12a29f0, schema binding server.dll:0x1149630, data description map server.dll:0x114b590
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_DivineRapierOld, CDAC_Item, "divine_rapier", "CDAC_Item_DivineRapierOld",
                            &SchemaClassBindingStorage<CDAC_Item_DivineRapierOld>::s_Binding, &g_CDAC_Item_DivineRapierOld_DataDescMap);
// src: server.dll:0x0229d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cbdc0
DECLARE_ENTITY_CLASS(CDAC_Item_DivineRapierOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_DivineRapierOld, CBaseEntity);

extern datamap_t g_CDAC_Item_AssaultCuirass_DataDescMap; // src: server.dll:0x114b548; guess: name (the class's m_DataMap)
// src: str "assault_cuirass" / "CDAC_Item_AssaultCuirass"; info static server.dll:0x12a29b8, schema binding server.dll:0x11496a0, data description map server.dll:0x114b548
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_AssaultCuirass, CDAC_Item, "assault_cuirass", "CDAC_Item_AssaultCuirass",
                            &SchemaClassBindingStorage<CDAC_Item_AssaultCuirass>::s_Binding, &g_CDAC_Item_AssaultCuirass_DataDescMap);
// src: server.dll:0x022c50 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cbee0
DECLARE_ENTITY_CLASS(CDAC_Item_AssaultCuirass);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_AssaultCuirass, CBaseEntity);

extern datamap_t g_CDAC_Item_Black_King_BarOLD_DataDescMap; // src: server.dll:0x114b4e0; guess: name (the class's m_DataMap)
// src: str "black_king_bar" / "CDAC_Item_Black_King_BarOLD"; info static server.dll:0x12a2980, schema binding server.dll:0x1149710, data description map server.dll:0x114b4e0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Black_King_BarOLD, CDAC_Item, "black_king_bar", "CDAC_Item_Black_King_BarOLD",
                            &SchemaClassBindingStorage<CDAC_Item_Black_King_BarOLD>::s_Binding, &g_CDAC_Item_Black_King_BarOLD_DataDescMap);
// src: server.dll:0x022ed0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cc000
DECLARE_ENTITY_CLASS(CDAC_Item_Black_King_BarOLD);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Black_King_BarOLD, CBaseEntity);

extern datamap_t g_CDAC_Item_MekansmOld_DataDescMap; // src: server.dll:0x114b498; guess: name (the class's m_DataMap)
// src: str "mekansm" / "CDAC_Item_MekansmOld"; info static server.dll:0x12a2948, schema binding server.dll:0x1149780, data description map server.dll:0x114b498
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_MekansmOld, CDAC_Item, "mekansm", "CDAC_Item_MekansmOld",
                            &SchemaClassBindingStorage<CDAC_Item_MekansmOld>::s_Binding, &g_CDAC_Item_MekansmOld_DataDescMap);
// src: server.dll:0x023150 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cc120
DECLARE_ENTITY_CLASS(CDAC_Item_MekansmOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_MekansmOld, CBaseEntity);

extern datamap_t g_CDAC_Item_ArcaneBootsOld_DataDescMap; // src: server.dll:0x114b450; guess: name (the class's m_DataMap)
// src: str "arcane_boots" / "CDAC_Item_ArcaneBootsOld"; info static server.dll:0x12a2910, schema binding server.dll:0x11497f0, data description map server.dll:0x114b450
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_ArcaneBootsOld, CDAC_Item, "arcane_boots", "CDAC_Item_ArcaneBootsOld",
                            &SchemaClassBindingStorage<CDAC_Item_ArcaneBootsOld>::s_Binding, &g_CDAC_Item_ArcaneBootsOld_DataDescMap);
// src: server.dll:0x0233d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cc240
DECLARE_ENTITY_CLASS(CDAC_Item_ArcaneBootsOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_ArcaneBootsOld, CBaseEntity);

extern datamap_t g_CDAC_Item_Daedalus_DataDescMap; // src: server.dll:0x114b408; guess: name (the class's m_DataMap)
// src: str "daedalus" / "CDAC_Item_Daedalus"; info static server.dll:0x12a28d8, schema binding server.dll:0x1149860, data description map server.dll:0x114b408
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Daedalus, CDAC_Item, "daedalus", "CDAC_Item_Daedalus",
                            &SchemaClassBindingStorage<CDAC_Item_Daedalus>::s_Binding, &g_CDAC_Item_Daedalus_DataDescMap);
// src: server.dll:0x023650 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cc360
DECLARE_ENTITY_CLASS(CDAC_Item_Daedalus);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Daedalus, CBaseEntity);

extern datamap_t g_CDAC_Item_RadianceOld_DataDescMap; // src: server.dll:0x114b3c0; guess: name (the class's m_DataMap)
// src: str "radiance" / "CDAC_Item_RadianceOld"; info static server.dll:0x12a28a0, schema binding server.dll:0x11498d0, data description map server.dll:0x114b3c0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_RadianceOld, CDAC_Item, "radiance", "CDAC_Item_RadianceOld",
                            &SchemaClassBindingStorage<CDAC_Item_RadianceOld>::s_Binding, &g_CDAC_Item_RadianceOld_DataDescMap);
// src: server.dll:0x0238d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cc480
DECLARE_ENTITY_CLASS(CDAC_Item_RadianceOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_RadianceOld, CBaseEntity);

extern datamap_t g_CDAC_Item_SkadiOLD_DataDescMap; // src: server.dll:0x114b378; guess: name (the class's m_DataMap)
// src: str "skadi" / "CDAC_Item_SkadiOLD"; info static server.dll:0x12a2868, schema binding server.dll:0x1149940, data description map server.dll:0x114b378
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_SkadiOLD, CDAC_Item, "skadi", "CDAC_Item_SkadiOLD",
                            &SchemaClassBindingStorage<CDAC_Item_SkadiOLD>::s_Binding, &g_CDAC_Item_SkadiOLD_DataDescMap);
// src: server.dll:0x023b50 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cc5a0
DECLARE_ENTITY_CLASS(CDAC_Item_SkadiOLD);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_SkadiOLD, CBaseEntity);

extern datamap_t g_CDAC_Item_Never_Die_Hat_DataDescMap; // src: server.dll:0x114b330; guess: name (the class's m_DataMap)
// src: str "never_die_hat" / "CDAC_Item_Never_Die_Hat"; info static server.dll:0x12a2830, schema binding server.dll:0x11499b0, data description map server.dll:0x114b330
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Never_Die_Hat, CDAC_Item, "never_die_hat", "CDAC_Item_Never_Die_Hat",
                            &SchemaClassBindingStorage<CDAC_Item_Never_Die_Hat>::s_Binding, &g_CDAC_Item_Never_Die_Hat_DataDescMap);
// src: server.dll:0x023dd0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cc6c0
DECLARE_ENTITY_CLASS(CDAC_Item_Never_Die_Hat);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Never_Die_Hat, CBaseEntity);

extern datamap_t g_CDAC_Item_GoldOnLastHitHat_DataDescMap; // src: server.dll:0x114b2e8; guess: name (the class's m_DataMap)
// src: str "gold_on_last_hit_hat" / "CDAC_Item_GoldOnLastHitHat"; info static server.dll:0x12a27f8, schema binding server.dll:0x1149a20, data description map server.dll:0x114b2e8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_GoldOnLastHitHat, CDAC_Item, "gold_on_last_hit_hat", "CDAC_Item_GoldOnLastHitHat",
                            &SchemaClassBindingStorage<CDAC_Item_GoldOnLastHitHat>::s_Binding, &g_CDAC_Item_GoldOnLastHitHat_DataDescMap);
// src: server.dll:0x024050 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cc7e0
DECLARE_ENTITY_CLASS(CDAC_Item_GoldOnLastHitHat);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_GoldOnLastHitHat, CBaseEntity);

extern datamap_t g_CDAC_Item_Final_Flash_Hat_DataDescMap; // src: server.dll:0x114b2a0; guess: name (the class's m_DataMap)
// src: str "final_flash_hat" / "CDAC_Item_Final_Flash_Hat"; info static server.dll:0x12a27c0, schema binding server.dll:0x1149a90, data description map server.dll:0x114b2a0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Final_Flash_Hat, CDAC_Item, "final_flash_hat", "CDAC_Item_Final_Flash_Hat",
                            &SchemaClassBindingStorage<CDAC_Item_Final_Flash_Hat>::s_Binding, &g_CDAC_Item_Final_Flash_Hat_DataDescMap);
// src: server.dll:0x0242d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cc900
DECLARE_ENTITY_CLASS(CDAC_Item_Final_Flash_Hat);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Final_Flash_Hat, CBaseEntity);

extern datamap_t g_CDAC_Item_ChainMail_Old_DataDescMap; // src: server.dll:0x114b258; guess: name (the class's m_DataMap)
// src: str "chainmail" / "CDAC_Item_ChainMail_Old"; info static server.dll:0x12a2788, schema binding server.dll:0x1149b00, data description map server.dll:0x114b258
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_ChainMail_Old, CDAC_Item, "chainmail", "CDAC_Item_ChainMail_Old",
                            &SchemaClassBindingStorage<CDAC_Item_ChainMail_Old>::s_Binding, &g_CDAC_Item_ChainMail_Old_DataDescMap);
// src: server.dll:0x024550 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cca20
DECLARE_ENTITY_CLASS(CDAC_Item_ChainMail_Old);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_ChainMail_Old, CBaseEntity);

extern datamap_t g_CDAC_Item_GlovesOfHasteOld_DataDescMap; // src: server.dll:0x114b210; guess: name (the class's m_DataMap)
// src: str "gloves_of_haste" / "CDAC_Item_GlovesOfHasteOld"; info static server.dll:0x12a2750, schema binding server.dll:0x1149b70, data description map server.dll:0x114b210
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_GlovesOfHasteOld, CDAC_Item, "gloves_of_haste", "CDAC_Item_GlovesOfHasteOld",
                            &SchemaClassBindingStorage<CDAC_Item_GlovesOfHasteOld>::s_Binding, &g_CDAC_Item_GlovesOfHasteOld_DataDescMap);
// src: server.dll:0x0247d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ccb40
DECLARE_ENTITY_CLASS(CDAC_Item_GlovesOfHasteOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_GlovesOfHasteOld, CBaseEntity);

extern datamap_t g_CDAC_Item_MoonShardOLD_DataDescMap; // src: server.dll:0x114b1c8; guess: name (the class's m_DataMap)
// src: str "moon_shard" / "CDAC_Item_MoonShardOLD"; info static server.dll:0x12a2718, schema binding server.dll:0x1149be0, data description map server.dll:0x114b1c8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_MoonShardOLD, CDAC_Item, "moon_shard", "CDAC_Item_MoonShardOLD",
                            &SchemaClassBindingStorage<CDAC_Item_MoonShardOLD>::s_Binding, &g_CDAC_Item_MoonShardOLD_DataDescMap);
// src: server.dll:0x024a50 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ccc60
DECLARE_ENTITY_CLASS(CDAC_Item_MoonShardOLD);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_MoonShardOLD, CBaseEntity);

extern datamap_t g_CDAC_Item_BlightStone_DataDescMap; // src: server.dll:0x114b180; guess: name (the class's m_DataMap)
// src: str "blight_stone" / "CDAC_Item_BlightStone"; info static server.dll:0x12a26e0, schema binding server.dll:0x1149c50, data description map server.dll:0x114b180
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_BlightStone, CDAC_Item, "blight_stone", "CDAC_Item_BlightStone",
                            &SchemaClassBindingStorage<CDAC_Item_BlightStone>::s_Binding, &g_CDAC_Item_BlightStone_DataDescMap);
// src: server.dll:0x024cd0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ccd80
DECLARE_ENTITY_CLASS(CDAC_Item_BlightStone);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_BlightStone, CBaseEntity);

extern datamap_t g_CDAC_Item_Shivas_Guard_Old_DataDescMap; // src: server.dll:0x114b138; guess: name (the class's m_DataMap)
// src: str "shivas_guard" / "CDAC_Item_Shivas_Guard_Old"; info static server.dll:0x12a26a8, schema binding server.dll:0x1149cc0, data description map server.dll:0x114b138
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Shivas_Guard_Old, CDAC_Item, "shivas_guard", "CDAC_Item_Shivas_Guard_Old",
                            &SchemaClassBindingStorage<CDAC_Item_Shivas_Guard_Old>::s_Binding, &g_CDAC_Item_Shivas_Guard_Old_DataDescMap);
// src: server.dll:0x024f50 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ccea0
DECLARE_ENTITY_CLASS(CDAC_Item_Shivas_Guard_Old);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Shivas_Guard_Old, CBaseEntity);

extern datamap_t g_CDAC_Item_Hood_Of_DefianceOld_DataDescMap; // src: server.dll:0x114b0f0; guess: name (the class's m_DataMap)
// src: str "hood_of_defiance" / "CDAC_Item_Hood_Of_DefianceOld"; info static server.dll:0x12a2670, schema binding server.dll:0x1149d30, data description map server.dll:0x114b0f0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Hood_Of_DefianceOld, CDAC_Item, "hood_of_defiance", "CDAC_Item_Hood_Of_DefianceOld",
                            &SchemaClassBindingStorage<CDAC_Item_Hood_Of_DefianceOld>::s_Binding, &g_CDAC_Item_Hood_Of_DefianceOld_DataDescMap);
// src: server.dll:0x0251d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ccfc0
DECLARE_ENTITY_CLASS(CDAC_Item_Hood_Of_DefianceOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Hood_Of_DefianceOld, CBaseEntity);

extern datamap_t g_CDAC_Item_Vanguard_Old_DataDescMap; // src: server.dll:0x114b0a8; guess: name (the class's m_DataMap)
// src: str "vanguard" / "CDAC_Item_Vanguard_Old"; info static server.dll:0x12a2638, schema binding server.dll:0x1149da0, data description map server.dll:0x114b0a8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Vanguard_Old, CDAC_Item, "vanguard", "CDAC_Item_Vanguard_Old",
                            &SchemaClassBindingStorage<CDAC_Item_Vanguard_Old>::s_Binding, &g_CDAC_Item_Vanguard_Old_DataDescMap);
// src: server.dll:0x025450 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cd0e0
DECLARE_ENTITY_CLASS(CDAC_Item_Vanguard_Old);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Vanguard_Old, CBaseEntity);

extern datamap_t g_CDAC_Item_CraniumBasherOld_DataDescMap; // src: server.dll:0x114b060; guess: name (the class's m_DataMap)
// src: str "basher" / "CDAC_Item_CraniumBasherOld"; info static server.dll:0x12a2600, schema binding server.dll:0x1149e10, data description map server.dll:0x114b060
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_CraniumBasherOld, CDAC_Item, "basher", "CDAC_Item_CraniumBasherOld",
                            &SchemaClassBindingStorage<CDAC_Item_CraniumBasherOld>::s_Binding, &g_CDAC_Item_CraniumBasherOld_DataDescMap);
// src: server.dll:0x0256d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cd200
DECLARE_ENTITY_CLASS(CDAC_Item_CraniumBasherOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_CraniumBasherOld, CBaseEntity);

extern datamap_t g_CDAC_Item_BloodthornOld_DataDescMap; // src: server.dll:0x114b018; guess: name (the class's m_DataMap)
// src: str "bloodthorn" / "CDAC_Item_BloodthornOld"; info static server.dll:0x12a25c8, schema binding server.dll:0x1149e80, data description map server.dll:0x114b018
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_BloodthornOld, CDAC_Item, "bloodthorn", "CDAC_Item_BloodthornOld",
                            &SchemaClassBindingStorage<CDAC_Item_BloodthornOld>::s_Binding, &g_CDAC_Item_BloodthornOld_DataDescMap);
// src: server.dll:0x025950 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cd320
DECLARE_ENTITY_CLASS(CDAC_Item_BloodthornOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_BloodthornOld, CBaseEntity);

extern datamap_t g_CDAC_Item_PipeOLD_DataDescMap; // src: server.dll:0x114afb0; guess: name (the class's m_DataMap)
// src: str "pipe" / "CDAC_Item_PipeOLD"; info static server.dll:0x12a2590, schema binding server.dll:0x1149ef0, data description map server.dll:0x114afb0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_PipeOLD, CDAC_Item, "pipe", "CDAC_Item_PipeOLD",
                            &SchemaClassBindingStorage<CDAC_Item_PipeOLD>::s_Binding, &g_CDAC_Item_PipeOLD_DataDescMap);
// src: server.dll:0x025bd0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cd440
DECLARE_ENTITY_CLASS(CDAC_Item_PipeOLD);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_PipeOLD, CBaseEntity);

extern datamap_t g_CDAC_Item_SheepStickOLD_DataDescMap; // src: server.dll:0x114af68; guess: name (the class's m_DataMap)
// src: str "sheepstick" / "CDAC_Item_SheepStickOLD"; info static server.dll:0x12a2558, schema binding server.dll:0x1149f60, data description map server.dll:0x114af68
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_SheepStickOLD, CDAC_Item, "sheepstick", "CDAC_Item_SheepStickOLD",
                            &SchemaClassBindingStorage<CDAC_Item_SheepStickOLD>::s_Binding, &g_CDAC_Item_SheepStickOLD_DataDescMap);
// src: server.dll:0x025e50 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cd560
DECLARE_ENTITY_CLASS(CDAC_Item_SheepStickOLD);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_SheepStickOLD, CBaseEntity);

extern datamap_t g_CDAC_Item_ForceStaffOld_DataDescMap; // src: server.dll:0x114af00; guess: name (the class's m_DataMap)
// src: str "force_staff" / "CDAC_Item_ForceStaffOld"; info static server.dll:0x12a2520, schema binding server.dll:0x1149fd0, data description map server.dll:0x114af00
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_ForceStaffOld, CDAC_Item, "force_staff", "CDAC_Item_ForceStaffOld",
                            &SchemaClassBindingStorage<CDAC_Item_ForceStaffOld>::s_Binding, &g_CDAC_Item_ForceStaffOld_DataDescMap);
// src: server.dll:0x0260d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cd680
DECLARE_ENTITY_CLASS(CDAC_Item_ForceStaffOld);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_ForceStaffOld, CBaseEntity);

extern datamap_t g_CDAC_Item_TestSwarm_DataDescMap; // src: server.dll:0x114ad58; guess: name (the class's m_DataMap)
// src: str "test_swarm" / "CDAC_Item_TestSwarm"; info static server.dll:0x12a2408, schema binding server.dll:0x114a200, data description map server.dll:0x114ad58
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_TestSwarm, CDAC_Item, "test_swarm", "CDAC_Item_TestSwarm",
                            &SchemaClassBindingStorage<CDAC_Item_TestSwarm>::s_Binding, &g_CDAC_Item_TestSwarm_DataDescMap);
// src: server.dll:0x026490 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cdc20
DECLARE_ENTITY_CLASS(CDAC_Item_TestSwarm);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_TestSwarm, CBaseEntity);

extern datamap_t g_CDAC_Item_HypeBreaker_DataDescMap; // src: server.dll:0x114ad10; guess: name (the class's m_DataMap)
// src: str "hype_breaker" / "CDAC_Item_HypeBreaker"; info static server.dll:0x12a23d0, schema binding server.dll:0x114a270, data description map server.dll:0x114ad10
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_HypeBreaker, CDAC_Item, "hype_breaker", "CDAC_Item_HypeBreaker",
                            &SchemaClassBindingStorage<CDAC_Item_HypeBreaker>::s_Binding, &g_CDAC_Item_HypeBreaker_DataDescMap);
// src: server.dll:0x026710 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cdd40
DECLARE_ENTITY_CLASS(CDAC_Item_HypeBreaker);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_HypeBreaker, CBaseEntity);

extern datamap_t g_CDAC_Item_HypeHarvester_DataDescMap; // src: server.dll:0x114acc8; guess: name (the class's m_DataMap)
// src: str "hype_harvester" / "CDAC_Item_HypeHarvester"; info static server.dll:0x12a2398, schema binding server.dll:0x114a2e0, data description map server.dll:0x114acc8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_HypeHarvester, CDAC_Item, "hype_harvester", "CDAC_Item_HypeHarvester",
                            &SchemaClassBindingStorage<CDAC_Item_HypeHarvester>::s_Binding, &g_CDAC_Item_HypeHarvester_DataDescMap);
// src: server.dll:0x026990 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cde60
DECLARE_ENTITY_CLASS(CDAC_Item_HypeHarvester);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_HypeHarvester, CBaseEntity);

extern datamap_t g_CDAC_Item_Claymore_DataDescMap; // src: server.dll:0x114ac80; guess: name (the class's m_DataMap)
// src: str "claymore_new" / "CDAC_Item_Claymore"; info static server.dll:0x12a0ed8, schema binding server.dll:0x114a350, data description map server.dll:0x114ac80
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Claymore, CDAC_Item, "claymore_new", "CDAC_Item_Claymore",
                            &SchemaClassBindingStorage<CDAC_Item_Claymore>::s_Binding, &g_CDAC_Item_Claymore_DataDescMap);
// src: server.dll:0x026d00 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cdf80
DECLARE_ENTITY_CLASS(CDAC_Item_Claymore);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Claymore, CBaseEntity);

extern datamap_t g_CDAC_Item_CraggyCoat_DataDescMap; // src: server.dll:0x114ac38; guess: name (the class's m_DataMap)
// src: str "craggy_coat" / "CDAC_Item_CraggyCoat"; info static server.dll:0x12a0e38, schema binding server.dll:0x114a3c0, data description map server.dll:0x114ac38
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_CraggyCoat, CDAC_Item, "craggy_coat", "CDAC_Item_CraggyCoat",
                            &SchemaClassBindingStorage<CDAC_Item_CraggyCoat>::s_Binding, &g_CDAC_Item_CraggyCoat_DataDescMap);
// src: server.dll:0x027070 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ce0a0
DECLARE_ENTITY_CLASS(CDAC_Item_CraggyCoat);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_CraggyCoat, CBaseEntity);

extern datamap_t g_CDAC_Item_Crystalis_DataDescMap; // src: server.dll:0x114abf0; guess: name (the class's m_DataMap)
// src: str "crystalis" / "CDAC_Item_Crystalis"; info static server.dll:0x12a0d98, schema binding server.dll:0x114a430, data description map server.dll:0x114abf0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Crystalis, CDAC_Item, "crystalis", "CDAC_Item_Crystalis",
                            &SchemaClassBindingStorage<CDAC_Item_Crystalis>::s_Binding, &g_CDAC_Item_Crystalis_DataDescMap);
// src: server.dll:0x0273e0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ce1c0
DECLARE_ENTITY_CLASS(CDAC_Item_Crystalis);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Crystalis, CBaseEntity);

extern datamap_t g_CDAC_Item_Dagon_DataDescMap; // src: server.dll:0x114aba8; guess: name (the class's m_DataMap)
// src: str "dagon_new" / "CDAC_Item_Dagon"; info static server.dll:0x12a0cf8, schema binding server.dll:0x114a4a0, data description map server.dll:0x114aba8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Dagon, CDAC_Item, "dagon_new", "CDAC_Item_Dagon",
                            &SchemaClassBindingStorage<CDAC_Item_Dagon>::s_Binding, &g_CDAC_Item_Dagon_DataDescMap);
// src: server.dll:0x027660 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ce2e0
DECLARE_ENTITY_CLASS(CDAC_Item_Dagon);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Dagon, CBaseEntity);

extern datamap_t g_CDAC_Item_DemonHat_DataDescMap; // src: server.dll:0x114ab60; guess: name (the class's m_DataMap)
// src: str "demon_hat" / "CDAC_Item_DemonHat"; info static server.dll:0x12a0c58, schema binding server.dll:0x114a510, data description map server.dll:0x114ab60
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_DemonHat, CDAC_Item, "demon_hat", "CDAC_Item_DemonHat",
                            &SchemaClassBindingStorage<CDAC_Item_DemonHat>::s_Binding, &g_CDAC_Item_DemonHat_DataDescMap);
// src: server.dll:0x0279d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ce400
DECLARE_ENTITY_CLASS(CDAC_Item_DemonHat);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_DemonHat, CBaseEntity);

extern datamap_t g_CDAC_Item_Desolator_DataDescMap; // src: server.dll:0x114ab18; guess: name (the class's m_DataMap)
// src: str "desolator" / "CDAC_Item_Desolator"; info static server.dll:0x12a0bb8, schema binding server.dll:0x114a580, data description map server.dll:0x114ab18
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Desolator, CDAC_Item, "desolator", "CDAC_Item_Desolator",
                            &SchemaClassBindingStorage<CDAC_Item_Desolator>::s_Binding, &g_CDAC_Item_Desolator_DataDescMap);
// src: server.dll:0x027e30 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ce520
DECLARE_ENTITY_CLASS(CDAC_Item_Desolator);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Desolator, CBaseEntity);

extern datamap_t g_CDAC_Item_DiffusalBlade_DataDescMap; // src: server.dll:0x114aad0; guess: name (the class's m_DataMap)
// src: str "diffusal_blade" / "CDAC_Item_DiffusalBlade"; info static server.dll:0x12a0b18, schema binding server.dll:0x114a5f0, data description map server.dll:0x114aad0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_DiffusalBlade, CDAC_Item, "diffusal_blade", "CDAC_Item_DiffusalBlade",
                            &SchemaClassBindingStorage<CDAC_Item_DiffusalBlade>::s_Binding, &g_CDAC_Item_DiffusalBlade_DataDescMap);
// src: server.dll:0x028290 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ce640
DECLARE_ENTITY_CLASS(CDAC_Item_DiffusalBlade);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_DiffusalBlade, CBaseEntity);

extern datamap_t g_CDAC_Item_DivineRapier_DataDescMap; // src: server.dll:0x114aa88; guess: name (the class's m_DataMap)
// src: str "divine_rapier_new" / "CDAC_Item_DivineRapier"; info static server.dll:0x12a0a78, schema binding server.dll:0x114a660, data description map server.dll:0x114aa88
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_DivineRapier, CDAC_Item, "divine_rapier_new", "CDAC_Item_DivineRapier",
                            &SchemaClassBindingStorage<CDAC_Item_DivineRapier>::s_Binding, &g_CDAC_Item_DivineRapier_DataDescMap);
// src: server.dll:0x028600 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ce760
DECLARE_ENTITY_CLASS(CDAC_Item_DivineRapier);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_DivineRapier, CBaseEntity);

extern datamap_t g_CDAC_Item_DragonLance_DataDescMap; // src: server.dll:0x114aa40; guess: name (the class's m_DataMap)
// src: str "dragon_lance" / "CDAC_Item_DragonLance"; info static server.dll:0x12a09d8, schema binding server.dll:0x114a6d0, data description map server.dll:0x114aa40
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_DragonLance, CDAC_Item, "dragon_lance", "CDAC_Item_DragonLance",
                            &SchemaClassBindingStorage<CDAC_Item_DragonLance>::s_Binding, &g_CDAC_Item_DragonLance_DataDescMap);
// src: server.dll:0x028970 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ce880
DECLARE_ENTITY_CLASS(CDAC_Item_DragonLance);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_DragonLance, CBaseEntity);

extern datamap_t g_CDAC_Item_DwarfHat_DataDescMap; // src: server.dll:0x114a9f8; guess: name (the class's m_DataMap)
// src: str "dwarf_hat" / "CDAC_Item_DwarfHat"; info static server.dll:0x12a0938, schema binding server.dll:0x114a740, data description map server.dll:0x114a9f8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_DwarfHat, CDAC_Item, "dwarf_hat", "CDAC_Item_DwarfHat",
                            &SchemaClassBindingStorage<CDAC_Item_DwarfHat>::s_Binding, &g_CDAC_Item_DwarfHat_DataDescMap);
// src: server.dll:0x028ce0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ce9a0
DECLARE_ENTITY_CLASS(CDAC_Item_DwarfHat);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_DwarfHat, CBaseEntity);

extern datamap_t g_CDAC_Item_Eul_DataDescMap; // src: server.dll:0x114a9b0; guess: name (the class's m_DataMap)
// src: str "eul" / "CDAC_Item_Eul"; info static server.dll:0x12a0898, schema binding server.dll:0x114a7b0, data description map server.dll:0x114a9b0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Eul, CDAC_Item, "eul", "CDAC_Item_Eul",
                            &SchemaClassBindingStorage<CDAC_Item_Eul>::s_Binding, &g_CDAC_Item_Eul_DataDescMap);
// src: server.dll:0x029230 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ceac0
DECLARE_ENTITY_CLASS(CDAC_Item_Eul);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Eul, CBaseEntity);

extern datamap_t g_CDAC_Item_ForceStaff_DataDescMap; // src: server.dll:0x114a948; guess: name (the class's m_DataMap)
// src: str "force_staff_new" / "CDAC_Item_ForceStaff"; info static server.dll:0x12a07f8, schema binding server.dll:0x114a820, data description map server.dll:0x114a948
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_ForceStaff, CDAC_Item, "force_staff_new", "CDAC_Item_ForceStaff",
                            &SchemaClassBindingStorage<CDAC_Item_ForceStaff>::s_Binding, &g_CDAC_Item_ForceStaff_DataDescMap);
// src: server.dll:0x029780 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cebe0
DECLARE_ENTITY_CLASS(CDAC_Item_ForceStaff);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_ForceStaff, CBaseEntity);

extern datamap_t g_CDAC_Item_GlovesOfHaste_DataDescMap; // src: server.dll:0x114a900; guess: name (the class's m_DataMap)
// src: str "gloves_of_haste_new" / "CDAC_Item_GlovesOfHaste"; info static server.dll:0x12a0758, schema binding server.dll:0x114a890, data description map server.dll:0x114a900
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_GlovesOfHaste, CDAC_Item, "gloves_of_haste_new", "CDAC_Item_GlovesOfHaste",
                            &SchemaClassBindingStorage<CDAC_Item_GlovesOfHaste>::s_Binding, &g_CDAC_Item_GlovesOfHaste_DataDescMap);
// src: server.dll:0x029af0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ced00
DECLARE_ENTITY_CLASS(CDAC_Item_GlovesOfHaste);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_GlovesOfHaste, CBaseEntity);

extern datamap_t g_CDAC_Item_Hand_Of_Midas_DataDescMap; // src: server.dll:0x114cc20; guess: name (the class's m_DataMap)
// src: str "hand_of_midas" / "CDAC_Item_Hand_Of_Midas"; info static server.dll:0x12a3f58, schema binding server.dll:0x114bc50, data description map server.dll:0x114cc20
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Hand_Of_Midas, CDAC_Item, "hand_of_midas", "CDAC_Item_Hand_Of_Midas",
                            &SchemaClassBindingStorage<CDAC_Item_Hand_Of_Midas>::s_Binding, &g_CDAC_Item_Hand_Of_Midas_DataDescMap);
// src: server.dll:0x029e60 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cee20
DECLARE_ENTITY_CLASS(CDAC_Item_Hand_Of_Midas);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Hand_Of_Midas, CBaseEntity);

extern datamap_t g_CDAC_Item_Headdress_DataDescMap; // src: server.dll:0x114cbd8; guess: name (the class's m_DataMap)
// src: str "headdress" / "CDAC_Item_Headdress"; info static server.dll:0x12a3eb0, schema binding server.dll:0x114bcc0, data description map server.dll:0x114cbd8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Headdress, CDAC_Item, "headdress", "CDAC_Item_Headdress",
                            &SchemaClassBindingStorage<CDAC_Item_Headdress>::s_Binding, &g_CDAC_Item_Headdress_DataDescMap);
// src: server.dll:0x02a4a0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cef40
DECLARE_ENTITY_CLASS(CDAC_Item_Headdress);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Headdress, CBaseEntity);

extern datamap_t g_CDAC_Item_Headdress_Rot1_DataDescMap; // src: server.dll:0x114cb90; guess: name (the class's m_DataMap)
// src: str "headdress_rot1" / "CDAC_Item_Headdress_Rot1"; info static server.dll:0x12a3e78, schema binding server.dll:0x114bd30, data description map server.dll:0x114cb90
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Headdress_Rot1, CDAC_Item, "headdress_rot1", "CDAC_Item_Headdress_Rot1",
                            &SchemaClassBindingStorage<CDAC_Item_Headdress_Rot1>::s_Binding, &g_CDAC_Item_Headdress_Rot1_DataDescMap);
// src: server.dll:0x02a720 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cf060
DECLARE_ENTITY_CLASS(CDAC_Item_Headdress_Rot1);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Headdress_Rot1, CBaseEntity);

extern datamap_t g_CDAC_Item_HeartOfTarrasque_DataDescMap; // src: server.dll:0x114cb00; guess: name (the class's m_DataMap)
// src: str "heart_of_tarrasque_new" / "CDAC_Item_HeartOfTarrasque"; info static server.dll:0x12a3cc8, schema binding server.dll:0x114be10, data description map server.dll:0x114cb00
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_HeartOfTarrasque, CDAC_Item, "heart_of_tarrasque_new", "CDAC_Item_HeartOfTarrasque",
                            &SchemaClassBindingStorage<CDAC_Item_HeartOfTarrasque>::s_Binding, &g_CDAC_Item_HeartOfTarrasque_DataDescMap);
// src: server.dll:0x02adb0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cf2a0
DECLARE_ENTITY_CLASS(CDAC_Item_HeartOfTarrasque);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_HeartOfTarrasque, CBaseEntity);

extern datamap_t g_CDAC_Item_HeavensHalberd_DataDescMap; // src: server.dll:0x114cab8; guess: name (the class's m_DataMap)
// src: str "heavens_halberd" / "CDAC_Item_HeavensHalberd"; info static server.dll:0x12a3c28, schema binding server.dll:0x114be80, data description map server.dll:0x114cab8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_HeavensHalberd, CDAC_Item, "heavens_halberd", "CDAC_Item_HeavensHalberd",
                            &SchemaClassBindingStorage<CDAC_Item_HeavensHalberd>::s_Binding, &g_CDAC_Item_HeavensHalberd_DataDescMap);
// src: server.dll:0x02b210 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cf3c0
DECLARE_ENTITY_CLASS(CDAC_Item_HeavensHalberd);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_HeavensHalberd, CBaseEntity);

extern datamap_t g_CDAC_Item_Hood_Of_Defiance_DataDescMap; // src: server.dll:0x114ca70; guess: name (the class's m_DataMap)
// src: str "hood_of_defiance_new" / "CDAC_Item_Hood_Of_Defiance"; info static server.dll:0x12a3b80, schema binding server.dll:0x114bef0, data description map server.dll:0x114ca70
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Hood_Of_Defiance, CDAC_Item, "hood_of_defiance_new", "CDAC_Item_Hood_Of_Defiance",
                            &SchemaClassBindingStorage<CDAC_Item_Hood_Of_Defiance>::s_Binding, &g_CDAC_Item_Hood_Of_Defiance_DataDescMap);
// src: server.dll:0x02b850 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cf4e0
DECLARE_ENTITY_CLASS(CDAC_Item_Hood_Of_Defiance);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Hood_Of_Defiance, CBaseEntity);

extern datamap_t g_CDAC_Item_Hood_Of_Defiance_Rot1_DataDescMap; // src: server.dll:0x114ca28; guess: name (the class's m_DataMap)
// src: str "hood_of_defiance_rot1" / "CDAC_Item_Hood_Of_Defiance_Rot1"; info static server.dll:0x12a3b48, schema binding server.dll:0x114bf60, data description map server.dll:0x114ca28
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Hood_Of_Defiance_Rot1, CDAC_Item, "hood_of_defiance_rot1", "CDAC_Item_Hood_Of_Defiance_Rot1",
                            &SchemaClassBindingStorage<CDAC_Item_Hood_Of_Defiance_Rot1>::s_Binding, &g_CDAC_Item_Hood_Of_Defiance_Rot1_DataDescMap);
// src: server.dll:0x02bad0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cf600
DECLARE_ENTITY_CLASS(CDAC_Item_Hood_Of_Defiance_Rot1);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Hood_Of_Defiance_Rot1, CBaseEntity);

extern datamap_t g_CDAC_Item_HornOfTheAlpha_DataDescMap; // src: server.dll:0x114c9e0; guess: name (the class's m_DataMap)
// src: str "horn_of_the_alpha" / "CDAC_Item_HornOfTheAlpha"; info static server.dll:0x12a3a38, schema binding server.dll:0x114bfd0, data description map server.dll:0x114c9e0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_HornOfTheAlpha, CDAC_Item, "horn_of_the_alpha", "CDAC_Item_HornOfTheAlpha",
                            &SchemaClassBindingStorage<CDAC_Item_HornOfTheAlpha>::s_Binding, &g_CDAC_Item_HornOfTheAlpha_DataDescMap);
// src: server.dll:0x02bf30 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cf720
DECLARE_ENTITY_CLASS(CDAC_Item_HornOfTheAlpha);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_HornOfTheAlpha, CBaseEntity);

extern datamap_t g_CDAC_Item_HuntingHat_DataDescMap; // src: server.dll:0x114c998; guess: name (the class's m_DataMap)
// src: str "hunting_hat" / "CDAC_Item_HuntingHat"; info static server.dll:0x12a3998, schema binding server.dll:0x114c040, data description map server.dll:0x114c998
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_HuntingHat, CDAC_Item, "hunting_hat", "CDAC_Item_HuntingHat",
                            &SchemaClassBindingStorage<CDAC_Item_HuntingHat>::s_Binding, &g_CDAC_Item_HuntingHat_DataDescMap);
// src: server.dll:0x02c2a0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cf840
DECLARE_ENTITY_CLASS(CDAC_Item_HuntingHat);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_HuntingHat, CBaseEntity);

extern datamap_t g_CDAC_Item_Kaya_DataDescMap; // src: server.dll:0x114c950; guess: name (the class's m_DataMap)
// src: str "kaya" / "CDAC_Item_Kaya"; info static server.dll:0x12a38f8, schema binding server.dll:0x114c0b0, data description map server.dll:0x114c950
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Kaya, CDAC_Item, "kaya", "CDAC_Item_Kaya",
                            &SchemaClassBindingStorage<CDAC_Item_Kaya>::s_Binding, &g_CDAC_Item_Kaya_DataDescMap);
// src: server.dll:0x02c660 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cf960
DECLARE_ENTITY_CLASS(CDAC_Item_Kaya);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Kaya, CBaseEntity);

extern datamap_t g_CDAC_Item_Maelstrom_DataDescMap; // src: server.dll:0x114c908; guess: name (the class's m_DataMap)
// src: str "maelstrom_new" / "CDAC_Item_Maelstrom"; info static server.dll:0x12a3850, schema binding server.dll:0x114c120, data description map server.dll:0x114c908
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Maelstrom, CDAC_Item, "maelstrom_new", "CDAC_Item_Maelstrom",
                            &SchemaClassBindingStorage<CDAC_Item_Maelstrom>::s_Binding, &g_CDAC_Item_Maelstrom_DataDescMap);
// src: server.dll:0x02cbb0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cfa80
DECLARE_ENTITY_CLASS(CDAC_Item_Maelstrom);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Maelstrom, CBaseEntity);

extern datamap_t g_CDAC_Item_Maelstrom_Rot1_DataDescMap; // src: server.dll:0x114c8c0; guess: name (the class's m_DataMap)
// src: str "maelstrom_rot1" / "CDAC_Item_Maelstrom_Rot1"; info static server.dll:0x12a3818, schema binding server.dll:0x114c190, data description map server.dll:0x114c8c0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Maelstrom_Rot1, CDAC_Item, "maelstrom_rot1", "CDAC_Item_Maelstrom_Rot1",
                            &SchemaClassBindingStorage<CDAC_Item_Maelstrom_Rot1>::s_Binding, &g_CDAC_Item_Maelstrom_Rot1_DataDescMap);
// src: server.dll:0x02ce30 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cfba0
DECLARE_ENTITY_CLASS(CDAC_Item_Maelstrom_Rot1);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Maelstrom_Rot1, CBaseEntity);

extern datamap_t g_CDAC_Item_MaskOfDeath_DataDescMap; // src: server.dll:0x114c7e8; guess: name (the class's m_DataMap)
// src: str "mask_of_death" / "CDAC_Item_MaskOfDeath"; info static server.dll:0x12a3668, schema binding server.dll:0x114c270, data description map server.dll:0x114c7e8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_MaskOfDeath, CDAC_Item, "mask_of_death", "CDAC_Item_MaskOfDeath",
                            &SchemaClassBindingStorage<CDAC_Item_MaskOfDeath>::s_Binding, &g_CDAC_Item_MaskOfDeath_DataDescMap);
// src: server.dll:0x02d4c0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cfde0
DECLARE_ENTITY_CLASS(CDAC_Item_MaskOfDeath);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_MaskOfDeath, CBaseEntity);

extern datamap_t g_CDAC_Item_MaskOfMadness_DataDescMap; // src: server.dll:0x114c7a0; guess: name (the class's m_DataMap)
// src: str "mask_of_madness_new" / "CDAC_Item_MaskOfMadness"; info static server.dll:0x12a35c8, schema binding server.dll:0x114c2e0, data description map server.dll:0x114c7a0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_MaskOfMadness, CDAC_Item, "mask_of_madness_new", "CDAC_Item_MaskOfMadness",
                            &SchemaClassBindingStorage<CDAC_Item_MaskOfMadness>::s_Binding, &g_CDAC_Item_MaskOfMadness_DataDescMap);
// src: server.dll:0x02d830 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12cff00
DECLARE_ENTITY_CLASS(CDAC_Item_MaskOfMadness);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_MaskOfMadness, CBaseEntity);

extern datamap_t g_CDAC_Item_Mekansm_DataDescMap; // src: server.dll:0x114c758; guess: name (the class's m_DataMap)
// src: str "mekansm_new" / "CDAC_Item_Mekansm"; info static server.dll:0x12a3528, schema binding server.dll:0x114c350, data description map server.dll:0x114c758
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Mekansm, CDAC_Item, "mekansm_new", "CDAC_Item_Mekansm",
                            &SchemaClassBindingStorage<CDAC_Item_Mekansm>::s_Binding, &g_CDAC_Item_Mekansm_DataDescMap);
// src: server.dll:0x02dc90 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d0020
DECLARE_ENTITY_CLASS(CDAC_Item_Mekansm);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Mekansm, CBaseEntity);

extern datamap_t g_CDAC_Item_MonkeyKingBar_DataDescMap; // src: server.dll:0x114c710; guess: name (the class's m_DataMap)
// src: str "monkey_king_bar" / "CDAC_Item_MonkeyKingBar"; info static server.dll:0x12a3488, schema binding server.dll:0x114c3c0, data description map server.dll:0x114c710
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_MonkeyKingBar, CDAC_Item, "monkey_king_bar", "CDAC_Item_MonkeyKingBar",
                            &SchemaClassBindingStorage<CDAC_Item_MonkeyKingBar>::s_Binding, &g_CDAC_Item_MonkeyKingBar_DataDescMap);
// src: server.dll:0x02e000 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d0140
DECLARE_ENTITY_CLASS(CDAC_Item_MonkeyKingBar);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_MonkeyKingBar, CBaseEntity);

extern datamap_t g_CDAC_Item_MoonShard_DataDescMap; // src: server.dll:0x114c6c8; guess: name (the class's m_DataMap)
// src: str "moon_shard_new" / "CDAC_Item_MoonShard"; info static server.dll:0x12a33e8, schema binding server.dll:0x114c430, data description map server.dll:0x114c6c8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_MoonShard, CDAC_Item, "moon_shard_new", "CDAC_Item_MoonShard",
                            &SchemaClassBindingStorage<CDAC_Item_MoonShard>::s_Binding, &g_CDAC_Item_MoonShard_DataDescMap);
// src: server.dll:0x02e370 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d0260
DECLARE_ENTITY_CLASS(CDAC_Item_MoonShard);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_MoonShard, CBaseEntity);

extern datamap_t g_CDAC_Item_Necronomicon_DataDescMap; // src: server.dll:0x114c680; guess: name (the class's m_DataMap)
// src: str "necronomicon" / "CDAC_Item_Necronomicon"; info static server.dll:0x12a3348, schema binding server.dll:0x114c4a0, data description map server.dll:0x114c680
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Necronomicon, CDAC_Item, "necronomicon", "CDAC_Item_Necronomicon",
                            &SchemaClassBindingStorage<CDAC_Item_Necronomicon>::s_Binding, &g_CDAC_Item_Necronomicon_DataDescMap);
// src: server.dll:0x02e7d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d0380
DECLARE_ENTITY_CLASS(CDAC_Item_Necronomicon);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Necronomicon, CBaseEntity);

extern datamap_t g_CDAC_Item_OctarineEssence_DataDescMap; // src: server.dll:0x114c638; guess: name (the class's m_DataMap)
// src: str "octarine_essence" / "CDAC_Item_OctarineEssence"; info static server.dll:0x12a32a8, schema binding server.dll:0x114c510, data description map server.dll:0x114c638
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_OctarineEssence, CDAC_Item, "octarine_essence", "CDAC_Item_OctarineEssence",
                            &SchemaClassBindingStorage<CDAC_Item_OctarineEssence>::s_Binding, &g_CDAC_Item_OctarineEssence_DataDescMap);
// src: server.dll:0x02ec30 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d04a0
DECLARE_ENTITY_CLASS(CDAC_Item_OctarineEssence);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_OctarineEssence, CBaseEntity);

extern datamap_t g_CDAC_Item_OrbOfVenom_DataDescMap; // src: server.dll:0x114c5f0; guess: name (the class's m_DataMap)
// src: str "orb_of_venom" / "CDAC_Item_OrbOfVenom"; info static server.dll:0x12a3208, schema binding server.dll:0x114c580, data description map server.dll:0x114c5f0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_OrbOfVenom, CDAC_Item, "orb_of_venom", "CDAC_Item_OrbOfVenom",
                            &SchemaClassBindingStorage<CDAC_Item_OrbOfVenom>::s_Binding, &g_CDAC_Item_OrbOfVenom_DataDescMap);
// src: server.dll:0x02f090 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d05c0
DECLARE_ENTITY_CLASS(CDAC_Item_OrbOfVenom);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_OrbOfVenom, CBaseEntity);

extern datamap_t g_CDAC_Item_PaladinSword_DataDescMap; // src: server.dll:0x114d938; guess: name (the class's m_DataMap)
// src: str "paladin_sword" / "CDAC_Item_PaladinSword"; info static server.dll:0x12a4a98, schema binding server.dll:0x114cc70, data description map server.dll:0x114d938
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_PaladinSword, CDAC_Item, "paladin_sword", "CDAC_Item_PaladinSword",
                            &SchemaClassBindingStorage<CDAC_Item_PaladinSword>::s_Binding, &g_CDAC_Item_PaladinSword_DataDescMap);
// src: server.dll:0x02f4f0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d06e0
DECLARE_ENTITY_CLASS(CDAC_Item_PaladinSword);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_PaladinSword, CBaseEntity);

extern datamap_t g_CDAC_Item_Pipe_DataDescMap; // src: server.dll:0x114d900; guess: name (the class's m_DataMap)
// src: str "pipe_new" / "CDAC_Item_Pipe"; info static server.dll:0x12a49f8, schema binding server.dll:0x114cce0, data description map server.dll:0x114d900
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Pipe, CDAC_Item, "pipe_new", "CDAC_Item_Pipe",
                            &SchemaClassBindingStorage<CDAC_Item_Pipe>::s_Binding, &g_CDAC_Item_Pipe_DataDescMap);
// src: server.dll:0x02f950 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d0800
DECLARE_ENTITY_CLASS(CDAC_Item_Pipe);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Pipe, CBaseEntity);

extern datamap_t g_CDAC_Item_PoisonerHat_DataDescMap; // src: server.dll:0x114d888; guess: name (the class's m_DataMap)
// src: str "poisoner_hat" / "CDAC_Item_PoisonerHat"; info static server.dll:0x12a4958, schema binding server.dll:0x114cd50, data description map server.dll:0x114d888
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_PoisonerHat, CDAC_Item, "poisoner_hat", "CDAC_Item_PoisonerHat",
                            &SchemaClassBindingStorage<CDAC_Item_PoisonerHat>::s_Binding, &g_CDAC_Item_PoisonerHat_DataDescMap);
// src: server.dll:0x02fcc0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d0920
DECLARE_ENTITY_CLASS(CDAC_Item_PoisonerHat);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_PoisonerHat, CBaseEntity);

extern datamap_t g_CDAC_Item_QuellingBlade_DataDescMap; // src: server.dll:0x114d840; guess: name (the class's m_DataMap)
// src: str "quelling_blade" / "CDAC_Item_QuellingBlade"; info static server.dll:0x12a48b8, schema binding server.dll:0x114cdc0, data description map server.dll:0x114d840
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_QuellingBlade, CDAC_Item, "quelling_blade", "CDAC_Item_QuellingBlade",
                            &SchemaClassBindingStorage<CDAC_Item_QuellingBlade>::s_Binding, &g_CDAC_Item_QuellingBlade_DataDescMap);
// src: server.dll:0x030030 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d0a40
DECLARE_ENTITY_CLASS(CDAC_Item_QuellingBlade);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_QuellingBlade, CBaseEntity);

extern datamap_t g_CDAC_Item_Radiance_DataDescMap; // src: server.dll:0x114d7f8; guess: name (the class's m_DataMap)
// src: str "radiance_new" / "CDAC_Item_Radiance"; info static server.dll:0x12a4818, schema binding server.dll:0x114ce30, data description map server.dll:0x114d7f8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Radiance, CDAC_Item, "radiance_new", "CDAC_Item_Radiance",
                            &SchemaClassBindingStorage<CDAC_Item_Radiance>::s_Binding, &g_CDAC_Item_Radiance_DataDescMap);
// src: server.dll:0x030490 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d0b60
DECLARE_ENTITY_CLASS(CDAC_Item_Radiance);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Radiance, CBaseEntity);

extern datamap_t g_CDAC_Item_RefresherOrb_DataDescMap; // src: server.dll:0x114d7b0; guess: name (the class's m_DataMap)
// src: str "refresher_orb_new" / "CDAC_Item_RefresherOrb"; info static server.dll:0x12a4778, schema binding server.dll:0x114cea0, data description map server.dll:0x114d7b0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_RefresherOrb, CDAC_Item, "refresher_orb_new", "CDAC_Item_RefresherOrb",
                            &SchemaClassBindingStorage<CDAC_Item_RefresherOrb>::s_Binding, &g_CDAC_Item_RefresherOrb_DataDescMap);
// src: server.dll:0x030800 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d0c80
DECLARE_ENTITY_CLASS(CDAC_Item_RefresherOrb);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_RefresherOrb, CBaseEntity);

extern datamap_t g_CDAC_Item_Satanic_DataDescMap; // src: server.dll:0x114d768; guess: name (the class's m_DataMap)
// src: str "satanic" / "CDAC_Item_Satanic"; info static server.dll:0x12a46d8, schema binding server.dll:0x114cf10, data description map server.dll:0x114d768
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Satanic, CDAC_Item, "satanic", "CDAC_Item_Satanic",
                            &SchemaClassBindingStorage<CDAC_Item_Satanic>::s_Binding, &g_CDAC_Item_Satanic_DataDescMap);
// src: server.dll:0x030c60 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d0da0
DECLARE_ENTITY_CLASS(CDAC_Item_Satanic);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Satanic, CBaseEntity);

extern datamap_t g_CDAC_Item_SheepStick_DataDescMap; // src: server.dll:0x114d720; guess: name (the class's m_DataMap)
// src: str "sheepstick_new" / "CDAC_Item_SheepStick"; info static server.dll:0x12a4638, schema binding server.dll:0x114cf80, data description map server.dll:0x114d720
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_SheepStick, CDAC_Item, "sheepstick_new", "CDAC_Item_SheepStick",
                            &SchemaClassBindingStorage<CDAC_Item_SheepStick>::s_Binding, &g_CDAC_Item_SheepStick_DataDescMap);
// src: server.dll:0x0311b0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d0ec0
DECLARE_ENTITY_CLASS(CDAC_Item_SheepStick);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_SheepStick, CBaseEntity);

extern datamap_t g_CDAC_Item_ShivasGuard_DataDescMap; // src: server.dll:0x114d6d8; guess: name (the class's m_DataMap)
// src: str "shivas_guard_new" / "CDAC_Item_ShivasGuard"; info static server.dll:0x12a4598, schema binding server.dll:0x114cff0, data description map server.dll:0x114d6d8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_ShivasGuard, CDAC_Item, "shivas_guard_new", "CDAC_Item_ShivasGuard",
                            &SchemaClassBindingStorage<CDAC_Item_ShivasGuard>::s_Binding, &g_CDAC_Item_ShivasGuard_DataDescMap);
// src: server.dll:0x0317f0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d0fe0
DECLARE_ENTITY_CLASS(CDAC_Item_ShivasGuard);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_ShivasGuard, CBaseEntity);

extern datamap_t g_CDAC_Item_SilverEdge_DataDescMap; // src: server.dll:0x114d690; guess: name (the class's m_DataMap)
// src: str "silver_edge" / "CDAC_Item_SilverEdge"; info static server.dll:0x12a44f8, schema binding server.dll:0x114d060, data description map server.dll:0x114d690
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_SilverEdge, CDAC_Item, "silver_edge", "CDAC_Item_SilverEdge",
                            &SchemaClassBindingStorage<CDAC_Item_SilverEdge>::s_Binding, &g_CDAC_Item_SilverEdge_DataDescMap);
// src: server.dll:0x031c50 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d1100
DECLARE_ENTITY_CLASS(CDAC_Item_SilverEdge);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_SilverEdge, CBaseEntity);

extern datamap_t g_CDAC_Item_Skadi_DataDescMap; // src: server.dll:0x114d648; guess: name (the class's m_DataMap)
// src: str "skadi_new" / "CDAC_Item_Skadi"; info static server.dll:0x12a4458, schema binding server.dll:0x114d0d0, data description map server.dll:0x114d648
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Skadi, CDAC_Item, "skadi_new", "CDAC_Item_Skadi",
                            &SchemaClassBindingStorage<CDAC_Item_Skadi>::s_Binding, &g_CDAC_Item_Skadi_DataDescMap);
// src: server.dll:0x0321a0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d1220
DECLARE_ENTITY_CLASS(CDAC_Item_Skadi);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Skadi, CBaseEntity);

extern datamap_t g_CDAC_Item_StonehallCloak_DataDescMap; // src: server.dll:0x114d600; guess: name (the class's m_DataMap)
// src: str "stonehall_cloak" / "CDAC_Item_StonehallCloak"; info static server.dll:0x12a43b8, schema binding server.dll:0x114d140, data description map server.dll:0x114d600
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_StonehallCloak, CDAC_Item, "stonehall_cloak", "CDAC_Item_StonehallCloak",
                            &SchemaClassBindingStorage<CDAC_Item_StonehallCloak>::s_Binding, &g_CDAC_Item_StonehallCloak_DataDescMap);
// src: server.dll:0x032510 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d1340
DECLARE_ENTITY_CLASS(CDAC_Item_StonehallCloak);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_StonehallCloak, CBaseEntity);

extern datamap_t g_CDAC_Item_StonehallPike_DataDescMap; // src: server.dll:0x114d5b8; guess: name (the class's m_DataMap)
// src: str "stonehall_pike" / "CDAC_Item_StonehallPike"; info static server.dll:0x12a4318, schema binding server.dll:0x114d1b0, data description map server.dll:0x114d5b8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_StonehallPike, CDAC_Item, "stonehall_pike", "CDAC_Item_StonehallPike",
                            &SchemaClassBindingStorage<CDAC_Item_StonehallPike>::s_Binding, &g_CDAC_Item_StonehallPike_DataDescMap);
// src: server.dll:0x032880 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d1460
DECLARE_ENTITY_CLASS(CDAC_Item_StonehallPike);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_StonehallPike, CBaseEntity);

extern datamap_t g_CDAC_Item_SwordsmanHat_DataDescMap; // src: server.dll:0x114d570; guess: name (the class's m_DataMap)
// src: str "swordsman_hat" / "CDAC_Item_SwordsmanHat"; info static server.dll:0x12a4278, schema binding server.dll:0x114d220, data description map server.dll:0x114d570
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_SwordsmanHat, CDAC_Item, "swordsman_hat", "CDAC_Item_SwordsmanHat",
                            &SchemaClassBindingStorage<CDAC_Item_SwordsmanHat>::s_Binding, &g_CDAC_Item_SwordsmanHat_DataDescMap);
// src: server.dll:0x032bf0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d1580
DECLARE_ENTITY_CLASS(CDAC_Item_SwordsmanHat);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_SwordsmanHat, CBaseEntity);

extern datamap_t g_CDAC_Item_Talisman_of_Evasion_DataDescMap; // src: server.dll:0x114d528; guess: name (the class's m_DataMap)
// src: str "talisman_of_evasion" / "CDAC_Item_Talisman_of_Evasion"; info static server.dll:0x12a41d8, schema binding server.dll:0x114d290, data description map server.dll:0x114d528
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Talisman_of_Evasion, CDAC_Item, "talisman_of_evasion", "CDAC_Item_Talisman_of_Evasion",
                            &SchemaClassBindingStorage<CDAC_Item_Talisman_of_Evasion>::s_Binding, &g_CDAC_Item_Talisman_of_Evasion_DataDescMap);
// src: server.dll:0x033050 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d16a0
DECLARE_ENTITY_CLASS(CDAC_Item_Talisman_of_Evasion);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Talisman_of_Evasion, CBaseEntity);

extern datamap_t g_CDAC_Item_TankBuster_DataDescMap; // src: server.dll:0x114d4e0; guess: name (the class's m_DataMap)
// src: str "tank_buster" / "CDAC_Item_TankBuster"; info static server.dll:0x12a4138, schema binding server.dll:0x114d300, data description map server.dll:0x114d4e0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_TankBuster, CDAC_Item, "tank_buster", "CDAC_Item_TankBuster",
                            &SchemaClassBindingStorage<CDAC_Item_TankBuster>::s_Binding, &g_CDAC_Item_TankBuster_DataDescMap);
// src: server.dll:0x0333c0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d17c0
DECLARE_ENTITY_CLASS(CDAC_Item_TankBuster);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_TankBuster, CBaseEntity);

extern datamap_t g_CDAC_Item_Vanguard_DataDescMap; // src: server.dll:0x114e190; guess: name (the class's m_DataMap)
// src: str "vanguard_new" / "CDAC_Item_Vanguard"; info static server.dll:0x12a5118, schema binding server.dll:0x114d980, data description map server.dll:0x114e190
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_Vanguard, CDAC_Item, "vanguard_new", "CDAC_Item_Vanguard",
                            &SchemaClassBindingStorage<CDAC_Item_Vanguard>::s_Binding, &g_CDAC_Item_Vanguard_DataDescMap);
// src: server.dll:0x033d70 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d1b20
DECLARE_ENTITY_CLASS(CDAC_Item_Vanguard);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_Vanguard, CBaseEntity);

extern datamap_t g_CDAC_Item_VestureOfTheTyrant_DataDescMap; // src: server.dll:0x114e158; guess: name (the class's m_DataMap)
// src: str "vesture_of_the_tyrant" / "CDAC_Item_VestureOfTheTyrant"; info static server.dll:0x12a5070, schema binding server.dll:0x114d9f0, data description map server.dll:0x114e158
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_VestureOfTheTyrant, CDAC_Item, "vesture_of_the_tyrant", "CDAC_Item_VestureOfTheTyrant",
                            &SchemaClassBindingStorage<CDAC_Item_VestureOfTheTyrant>::s_Binding, &g_CDAC_Item_VestureOfTheTyrant_DataDescMap);
// src: server.dll:0x0342c0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d1c40
DECLARE_ENTITY_CLASS(CDAC_Item_VestureOfTheTyrant);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_VestureOfTheTyrant, CBaseEntity);

extern datamap_t g_CDAC_Item_VitalityBooster_DataDescMap; // src: server.dll:0x114e100; guess: name (the class's m_DataMap)
// src: str "vitality_booster_new" / "CDAC_Item_VitalityBooster"; info static server.dll:0x12a5038, schema binding server.dll:0x114da60, data description map server.dll:0x114e100
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_VitalityBooster, CDAC_Item, "vitality_booster_new", "CDAC_Item_VitalityBooster",
                            &SchemaClassBindingStorage<CDAC_Item_VitalityBooster>::s_Binding, &g_CDAC_Item_VitalityBooster_DataDescMap);
// src: server.dll:0x034720 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d1d60
DECLARE_ENTITY_CLASS(CDAC_Item_VitalityBooster);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_VitalityBooster, CBaseEntity);

extern datamap_t g_CDAC_Item_VitalityBooster_Rot1_DataDescMap; // src: server.dll:0x114e0c8; guess: name (the class's m_DataMap)
// src: str "vitality_booster_rot1" / "CDAC_Item_VitalityBooster_Rot1"; info static server.dll:0x12a4f98, schema binding server.dll:0x114dad0, data description map server.dll:0x114e0c8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_VitalityBooster_Rot1, CDAC_Item, "vitality_booster_rot1", "CDAC_Item_VitalityBooster_Rot1",
                            &SchemaClassBindingStorage<CDAC_Item_VitalityBooster_Rot1>::s_Binding, &g_CDAC_Item_VitalityBooster_Rot1_DataDescMap);
// src: server.dll:0x0349a0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d1e80
DECLARE_ENTITY_CLASS(CDAC_Item_VitalityBooster_Rot1);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_VitalityBooster_Rot1, CBaseEntity);

extern datamap_t g_CDAC_Item_VladmirsOffering_DataDescMap; // src: server.dll:0x114e070; guess: name (the class's m_DataMap)
// src: str "vladmirs_offering" / "CDAC_Item_VladmirsOffering"; info static server.dll:0x12a4ef8, schema binding server.dll:0x114db40, data description map server.dll:0x114e070
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_VladmirsOffering, CDAC_Item, "vladmirs_offering", "CDAC_Item_VladmirsOffering",
                            &SchemaClassBindingStorage<CDAC_Item_VladmirsOffering>::s_Binding, &g_CDAC_Item_VladmirsOffering_DataDescMap);
// src: server.dll:0x034e00 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d1fa0
DECLARE_ENTITY_CLASS(CDAC_Item_VladmirsOffering);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_VladmirsOffering, CBaseEntity);

extern datamap_t g_CDAC_Item_VoidStone_DataDescMap; // src: server.dll:0x114e028; guess: name (the class's m_DataMap)
// src: str "void_stone_new" / "CDAC_Item_VoidStone"; info static server.dll:0x12a4de8, schema binding server.dll:0x114dbb0, data description map server.dll:0x114e028
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_VoidStone, CDAC_Item, "void_stone_new", "CDAC_Item_VoidStone",
                            &SchemaClassBindingStorage<CDAC_Item_VoidStone>::s_Binding, &g_CDAC_Item_VoidStone_DataDescMap);
// src: server.dll:0x035170 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d20c0
DECLARE_ENTITY_CLASS(CDAC_Item_VoidStone);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_VoidStone, CBaseEntity);

extern datamap_t g_CDAC_Item_WitlessShako_DataDescMap; // src: server.dll:0x114dfe0; guess: name (the class's m_DataMap)
// src: str "witless_shako" / "CDAC_Item_WitlessShako"; info static server.dll:0x12a4d48, schema binding server.dll:0x114dc20, data description map server.dll:0x114dfe0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_WitlessShako, CDAC_Item, "witless_shako", "CDAC_Item_WitlessShako",
                            &SchemaClassBindingStorage<CDAC_Item_WitlessShako>::s_Binding, &g_CDAC_Item_WitlessShako_DataDescMap);
// src: server.dll:0x0354e0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d21e0
DECLARE_ENTITY_CLASS(CDAC_Item_WitlessShako);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_WitlessShako, CBaseEntity);

extern datamap_t g_CDAC_Item_AnessixsGift_DataDescMap; // src: server.dll:0x114e518; guess: name (the class's m_DataMap)
// src: str "anessixs_gift" / "CDAC_Item_AnessixsGift"; info static server.dll:0x12a5840, schema binding server.dll:0x11505f0, data description map server.dll:0x114e518
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Item_AnessixsGift, CDAC_Item, "anessixs_gift", "CDAC_Item_AnessixsGift",
                            &SchemaClassBindingStorage<CDAC_Item_AnessixsGift>::s_Binding, &g_CDAC_Item_AnessixsGift_DataDescMap);
// src: server.dll:0x045a00 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d4d10
DECLARE_ENTITY_CLASS(CDAC_Item_AnessixsGift);
IMPLEMENT_ENTITY_CLASS(CDAC_Item_AnessixsGift, CBaseEntity);

extern datamap_t g_CDAC_Ability_Anessix_PurePain_DataDescMap; // src: server.dll:0x114e310; guess: name (the class's m_DataMap)
// src: str "anessix_pure_pain" / "CDAC_Ability_Anessix_PurePain"; info static server.dll:0x12a5610, schema binding server.dll:0x1150890, data description map server.dll:0x114e310
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Anessix_PurePain, CDAC_Ability_Underlord, "anessix_pure_pain", "CDAC_Ability_Anessix_PurePain",
                            &SchemaClassBindingStorage<CDAC_Ability_Anessix_PurePain>::s_Binding, &g_CDAC_Ability_Anessix_PurePain_DataDescMap);
// src: server.dll:0x048570 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d53d0
DECLARE_ENTITY_CLASS(CDAC_Ability_Anessix_PurePain);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Anessix_PurePain, CBaseEntity);

extern datamap_t g_CDAC_Ability_Anessix_MartyrsBoon_DataDescMap; // src: server.dll:0x114e2d8; guess: name (the class's m_DataMap)
// src: str "anessix_martyrs_boon" / "CDAC_Ability_Anessix_MartyrsBoon"; info static server.dll:0x12a55d8, schema binding server.dll:0x1150900, data description map server.dll:0x114e2d8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Anessix_MartyrsBoon, CDAC_Ability_Underlord, "anessix_martyrs_boon", "CDAC_Ability_Anessix_MartyrsBoon",
                            &SchemaClassBindingStorage<CDAC_Ability_Anessix_MartyrsBoon>::s_Binding, &g_CDAC_Ability_Anessix_MartyrsBoon_DataDescMap);
// src: server.dll:0x0487f0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d54f0
DECLARE_ENTITY_CLASS(CDAC_Ability_Anessix_MartyrsBoon);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Anessix_MartyrsBoon, CBaseEntity);

extern datamap_t g_CDAC_Ability_Anessix_Enthrall_DataDescMap; // src: server.dll:0x114e280; guess: name (the class's m_DataMap)
// src: str "anessix_enthrall" / "CDAC_Ability_Anessix_Enthrall"; info static server.dll:0x12a55a0, schema binding server.dll:0x1150970, data description map server.dll:0x114e280
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Anessix_Enthrall, CDAC_Ability_Underlord, "anessix_enthrall", "CDAC_Ability_Anessix_Enthrall",
                            &SchemaClassBindingStorage<CDAC_Ability_Anessix_Enthrall>::s_Binding, &g_CDAC_Ability_Anessix_Enthrall_DataDescMap);
// src: server.dll:0x048a70 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d5610
DECLARE_ENTITY_CLASS(CDAC_Ability_Anessix_Enthrall);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Anessix_Enthrall, CBaseEntity);

extern datamap_t g_CDAC_Ability_Anessix_SummonGolem_DataDescMap; // src: server.dll:0x114e1f0; guess: name (the class's m_DataMap)
// src: str "anessix_summon_golem" / "CDAC_Ability_Anessix_SummonGolem"; info static server.dll:0x12a5568, schema binding server.dll:0x11509e0, data description map server.dll:0x114e1f0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Anessix_SummonGolem, CDAC_Ability_Underlord, "anessix_summon_golem", "CDAC_Ability_Anessix_SummonGolem",
                            &SchemaClassBindingStorage<CDAC_Ability_Anessix_SummonGolem>::s_Binding, &g_CDAC_Ability_Anessix_SummonGolem_DataDescMap);
// src: server.dll:0x048cf0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d5730
DECLARE_ENTITY_CLASS(CDAC_Ability_Anessix_SummonGolem);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Anessix_SummonGolem, CBaseEntity);

extern datamap_t g_CDAC_Ability_Enno_PoisonSpin_DataDescMap; // src: server.dll:0x11514d0; guess: name (the class's m_DataMap)
// src: str "enno_poison_spin" / "CDAC_Ability_Enno_PoisonSpin"; info static server.dll:0x12a7460, schema binding server.dll:0x1150a50, data description map server.dll:0x11514d0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Enno_PoisonSpin, CDAC_Ability_Underlord, "enno_poison_spin", "CDAC_Ability_Enno_PoisonSpin",
                            &SchemaClassBindingStorage<CDAC_Ability_Enno_PoisonSpin>::s_Binding, &g_CDAC_Ability_Enno_PoisonSpin_DataDescMap);
// src: server.dll:0x04ac80 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d5850
DECLARE_ENTITY_CLASS(CDAC_Ability_Enno_PoisonSpin);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Enno_PoisonSpin, CBaseEntity);

extern datamap_t g_CDAC_Ability_Enno_EscapeArtist_DataDescMap; // src: server.dll:0x1151488; guess: name (the class's m_DataMap)
// src: str "enno_escape_artist" / "CDAC_Ability_Enno_EscapeArtist"; info static server.dll:0x12a7428, schema binding server.dll:0x1150ac0, data description map server.dll:0x1151488
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Enno_EscapeArtist, CDAC_Ability_Underlord, "enno_escape_artist", "CDAC_Ability_Enno_EscapeArtist",
                            &SchemaClassBindingStorage<CDAC_Ability_Enno_EscapeArtist>::s_Binding, &g_CDAC_Ability_Enno_EscapeArtist_DataDescMap);
// src: server.dll:0x04af00 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d5970
DECLARE_ENTITY_CLASS(CDAC_Ability_Enno_EscapeArtist);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Enno_EscapeArtist, CBaseEntity);

extern datamap_t g_CDAC_Ability_Enno_Steal_DataDescMap; // src: server.dll:0x1151450; guess: name (the class's m_DataMap)
// src: str "enno_steal" / "CDAC_Ability_Enno_Steal"; info static server.dll:0x12a73f0, schema binding server.dll:0x1150b30, data description map server.dll:0x1151450
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Enno_Steal, CDAC_Ability_Underlord, "enno_steal", "CDAC_Ability_Enno_Steal",
                            &SchemaClassBindingStorage<CDAC_Ability_Enno_Steal>::s_Binding, &g_CDAC_Ability_Enno_Steal_DataDescMap);
// src: server.dll:0x04b180 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d5a90
DECLARE_ENTITY_CLASS(CDAC_Ability_Enno_Steal);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Enno_Steal, CBaseEntity);

extern datamap_t g_CDAC_Ability_Enno_AirBrawl_DataDescMap; // src: server.dll:0x11513d8; guess: name (the class's m_DataMap)
// src: str "enno_airbrawl" / "CDAC_Ability_Enno_AirBrawl"; info static server.dll:0x12a73b8, schema binding server.dll:0x1150ba0, data description map server.dll:0x11513d8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Enno_AirBrawl, CDAC_Ability_Underlord, "enno_airbrawl", "CDAC_Ability_Enno_AirBrawl",
                            &SchemaClassBindingStorage<CDAC_Ability_Enno_AirBrawl>::s_Binding, &g_CDAC_Ability_Enno_AirBrawl_DataDescMap);
// src: server.dll:0x04b400 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d5bb0
DECLARE_ENTITY_CLASS(CDAC_Ability_Enno_AirBrawl);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Enno_AirBrawl, CBaseEntity);

extern datamap_t g_CDAC_Ability_Hobgen_Explosivo_DataDescMap; // src: server.dll:0x1151318; guess: name (the class's m_DataMap)
// src: str "hobgen_explosivo" / "CDAC_Ability_Hobgen_Explosivo"; info static server.dll:0x12a7190, schema binding server.dll:0x1150c80, data description map server.dll:0x1151318
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Hobgen_Explosivo, CDAC_Ability_Underlord, "hobgen_explosivo", "CDAC_Ability_Hobgen_Explosivo",
                            &SchemaClassBindingStorage<CDAC_Ability_Hobgen_Explosivo>::s_Binding, &g_CDAC_Ability_Hobgen_Explosivo_DataDescMap);
// src: server.dll:0x04e010 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d5df0
DECLARE_ENTITY_CLASS(CDAC_Ability_Hobgen_Explosivo);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Hobgen_Explosivo, CBaseEntity);

extern datamap_t g_CDAC_Ability_Hobgen_Supercharged_DataDescMap; // src: server.dll:0x11512c0; guess: name (the class's m_DataMap)
// src: str "hobgen_supercharged" / "CDAC_Ability_Hobgen_Supercharged"; info static server.dll:0x12a7158, schema binding server.dll:0x1150cf0, data description map server.dll:0x11512c0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Hobgen_Supercharged, CDAC_Ability_Underlord, "hobgen_supercharged", "CDAC_Ability_Hobgen_Supercharged",
                            &SchemaClassBindingStorage<CDAC_Ability_Hobgen_Supercharged>::s_Binding, &g_CDAC_Ability_Hobgen_Supercharged_DataDescMap);
// src: server.dll:0x04e290 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d5f10
DECLARE_ENTITY_CLASS(CDAC_Ability_Hobgen_Supercharged);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Hobgen_Supercharged, CBaseEntity);

extern datamap_t g_CDAC_Ability_Hobgen_LetsGoCrazy_DataDescMap; // src: server.dll:0x1151288; guess: name (the class's m_DataMap)
// src: str "hobgen_letsgocrazy" / "CDAC_Ability_Hobgen_LetsGoCrazy"; info static server.dll:0x12a7120, schema binding server.dll:0x1150d60, data description map server.dll:0x1151288
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Hobgen_LetsGoCrazy, CDAC_Ability_Underlord, "hobgen_letsgocrazy", "CDAC_Ability_Hobgen_LetsGoCrazy",
                            &SchemaClassBindingStorage<CDAC_Ability_Hobgen_LetsGoCrazy>::s_Binding, &g_CDAC_Ability_Hobgen_LetsGoCrazy_DataDescMap);
// src: server.dll:0x04e510 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d6030
DECLARE_ENTITY_CLASS(CDAC_Ability_Hobgen_LetsGoCrazy);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Hobgen_LetsGoCrazy, CBaseEntity);

extern datamap_t g_CDAC_Ability_Hobgen_AirStrike_DataDescMap; // src: server.dll:0x1151230; guess: name (the class's m_DataMap)
// src: str "hobgen_airstrike" / "CDAC_Ability_Hobgen_AirStrike"; info static server.dll:0x12a70e8, schema binding server.dll:0x1150dd0, data description map server.dll:0x1151230
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Hobgen_AirStrike, CDAC_Ability_Underlord, "hobgen_airstrike", "CDAC_Ability_Hobgen_AirStrike",
                            &SchemaClassBindingStorage<CDAC_Ability_Hobgen_AirStrike>::s_Binding, &g_CDAC_Ability_Hobgen_AirStrike_DataDescMap);
// src: server.dll:0x04e790 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d6150
DECLARE_ENTITY_CLASS(CDAC_Ability_Hobgen_AirStrike);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Hobgen_AirStrike, CBaseEntity);

extern datamap_t g_CDAC_Ability_Jull_Beeftron_DataDescMap; // src: server.dll:0x11511b0; guess: name (the class's m_DataMap)
// src: str "jull_beeftron" / "CDAC_Ability_Jull_Beeftron"; info static server.dll:0x12a6e50, schema binding server.dll:0x1150eb0, data description map server.dll:0x11511b0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Jull_Beeftron, CDAC_Ability_Underlord, "jull_beeftron", "CDAC_Ability_Jull_Beeftron",
                            &SchemaClassBindingStorage<CDAC_Ability_Jull_Beeftron>::s_Binding, &g_CDAC_Ability_Jull_Beeftron_DataDescMap);
// src: server.dll:0x0504a0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d6390
DECLARE_ENTITY_CLASS(CDAC_Ability_Jull_Beeftron);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Jull_Beeftron, CBaseEntity);

extern datamap_t g_CDAC_Ability_Jull_Punchtron_DataDescMap; // src: server.dll:0x1151158; guess: name (the class's m_DataMap)
// src: str "jull_punchtron" / "CDAC_Ability_Jull_Punchtron"; info static server.dll:0x12a6e18, schema binding server.dll:0x1150f20, data description map server.dll:0x1151158
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Jull_Punchtron, CDAC_Ability_Underlord, "jull_punchtron", "CDAC_Ability_Jull_Punchtron",
                            &SchemaClassBindingStorage<CDAC_Ability_Jull_Punchtron>::s_Binding, &g_CDAC_Ability_Jull_Punchtron_DataDescMap);
// src: server.dll:0x050720 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d64b0
DECLARE_ENTITY_CLASS(CDAC_Ability_Jull_Punchtron);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Jull_Punchtron, CBaseEntity);

extern datamap_t g_CDAC_Ability_Jull_BarrelsOfFun_DataDescMap; // src: server.dll:0x11510f0; guess: name (the class's m_DataMap)
// src: str "jull_barrelsoffun" / "CDAC_Ability_Jull_BarrelsOfFun"; info static server.dll:0x12a6de0, schema binding server.dll:0x1150f90, data description map server.dll:0x11510f0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Jull_BarrelsOfFun, CDAC_Ability_Underlord, "jull_barrelsoffun", "CDAC_Ability_Jull_BarrelsOfFun",
                            &SchemaClassBindingStorage<CDAC_Ability_Jull_BarrelsOfFun>::s_Binding, &g_CDAC_Ability_Jull_BarrelsOfFun_DataDescMap);
// src: server.dll:0x0509a0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d65d0
DECLARE_ENTITY_CLASS(CDAC_Ability_Jull_BarrelsOfFun);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Jull_BarrelsOfFun, CBaseEntity);

extern datamap_t g_CDAC_Ability_Jull_HappyHour_DataDescMap; // src: server.dll:0x11510b8; guess: name (the class's m_DataMap)
// src: str "jull_happyhour" / "CDAC_Ability_Jull_HappyHour"; info static server.dll:0x12a6da8, schema binding server.dll:0x1151000, data description map server.dll:0x11510b8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Jull_HappyHour, CDAC_Ability_Underlord, "jull_happyhour", "CDAC_Ability_Jull_HappyHour",
                            &SchemaClassBindingStorage<CDAC_Ability_Jull_HappyHour>::s_Binding, &g_CDAC_Ability_Jull_HappyHour_DataDescMap);
// src: server.dll:0x050c20 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d66f0
DECLARE_ENTITY_CLASS(CDAC_Ability_Jull_HappyHour);
IMPLEMENT_ENTITY_CLASS(CDAC_Ability_Jull_HappyHour, CBaseEntity);

extern datamap_t g_CEnvClock_DataDescMap; // src: server.dll:0x1156138; guess: name (the class's m_DataMap)
// src: str "env_clock" / "CEnvClock"; info static server.dll:0x12a7b68, schema binding server.dll:0x1151520, data description map server.dll:0x1156138
IMPLEMENT_ENTITY_CLASS_INFO(CEnvClock, CBaseEntity, "env_clock", "CEnvClock",
                            &SchemaClassBindingStorage<CEnvClock>::s_Binding, &g_CEnvClock_DataDescMap);
// src: server.dll:0x051bb0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d69c0
DECLARE_ENTITY_CLASS(CEnvClock);
IMPLEMENT_ENTITY_CLASS(CEnvClock, CBaseEntity);

extern datamap_t g_CEnvCubemapFog_DataDescMap; // src: server.dll:0x11546b0; guess: name (the class's m_DataMap)
// src: str "env_cubemap_fog" / "CEnvCubemapFog"; info static server.dll:0x12a7ab8, schema binding server.dll:0x1151600, data description map server.dll:0x11546b0
IMPLEMENT_ENTITY_CLASS_INFO(CEnvCubemapFog, CBaseEntity, "env_cubemap_fog", "CEnvCubemapFog",
                            &SchemaClassBindingStorage<CEnvCubemapFog>::s_Binding, &g_CEnvCubemapFog_DataDescMap);
// src: server.dll:0x0521b0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d6d40
DECLARE_ENTITY_CLASS(CEnvCubemapFog);
IMPLEMENT_ENTITY_CLASS(CEnvCubemapFog, CBaseEntity);

extern datamap_t g_CTonemapController2_DataDescMap; // src: server.dll:0x11523e8; guess: name (the class's m_DataMap)
// src: str "env_tonemap_controller" / "CTonemapController2"; info static server.dll:0x12a7698, schema binding server.dll:0x11518a0, data description map server.dll:0x11523e8
IMPLEMENT_ENTITY_CLASS_INFO(CTonemapController2, CBaseEntity, "env_tonemap_controller", "Entity for controlling tonemap values from the map.",
                            &SchemaClassBindingStorage<CTonemapController2>::s_Binding, &g_CTonemapController2_DataDescMap);
// src: server.dll:0x052ec0 (594 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12a76e0
DECLARE_ENTITY_CLASS(CTonemapController2);
IMPLEMENT_ENTITY_CLASS(CTonemapController2, CBaseEntity);

extern datamap_t g_CEnvVolumetricFogController_DataDescMap; // src: server.dll:0x115cc80; guess: name (the class's m_DataMap)
// src: str "env_volumetric_fog_controller" / "CEnvVolumetricFogController"; info static server.dll:0x12a86a8, schema binding server.dll:0x1156c20, data description map server.dll:0x115cc80
IMPLEMENT_ENTITY_CLASS_INFO(CEnvVolumetricFogController, CBaseEntity, "env_volumetric_fog_controller", "CEnvVolumetricFogController",
                            &SchemaClassBindingStorage<CEnvVolumetricFogController>::s_Binding, &g_CEnvVolumetricFogController_DataDescMap);
// src: server.dll:0x0531e0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d7740
DECLARE_ENTITY_CLASS(CEnvVolumetricFogController);
IMPLEMENT_ENTITY_CLASS(CEnvVolumetricFogController, CBaseEntity);

extern datamap_t g_CEnvVolumetricFogVolume_DataDescMap; // src: server.dll:0x115b940; guess: name (the class's m_DataMap)
// src: str "env_volumetric_fog_volume" / "CEnvVolumetricFogVolume"; info static server.dll:0x12a8670, schema binding server.dll:0x1156c90, data description map server.dll:0x115b940
IMPLEMENT_ENTITY_CLASS_INFO(CEnvVolumetricFogVolume, CBaseEntity, "env_volumetric_fog_volume", "CEnvVolumetricFogVolume",
                            &SchemaClassBindingStorage<CEnvVolumetricFogVolume>::s_Binding, &g_CEnvVolumetricFogVolume_DataDescMap);
// src: server.dll:0x0534d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d7880
DECLARE_ENTITY_CLASS(CEnvVolumetricFogVolume);
IMPLEMENT_ENTITY_CLASS(CEnvVolumetricFogVolume, CBaseEntity);

extern datamap_t g_CInfoVisibilityBox_DataDescMap; // src: server.dll:0x1159ef0; guess: name (the class's m_DataMap)
// src: str "info_visibility_box" / "CInfoVisibilityBox"; info static server.dll:0x12a82e0, schema binding server.dll:0x1156e50, data description map server.dll:0x1159ef0
IMPLEMENT_ENTITY_CLASS_INFO(CInfoVisibilityBox, CBaseEntity, "info_visibility_box", "CInfoVisibilityBox",
                            &SchemaClassBindingStorage<CInfoVisibilityBox>::s_Binding, &g_CInfoVisibilityBox_DataDescMap);
// src: server.dll:0x053b90 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d7d40
DECLARE_ENTITY_CLASS(CInfoVisibilityBox);
IMPLEMENT_ENTITY_CLASS(CInfoVisibilityBox, CBaseEntity);

extern datamap_t g_CLightSpotEntity_DataDescMap; // src: server.dll:0x11593e8; guess: name (the class's m_DataMap)
// src: str "light_spot" / "CLightSpotEntity"; info static server.dll:0x12a8238, schema binding server.dll:0x1157010, data description map server.dll:0x11593e8
IMPLEMENT_ENTITY_CLASS_INFO(CLightSpotEntity, CLightEntity, "light_spot", "A spot light entity",
                            &SchemaClassBindingStorage<CLightSpotEntity>::s_Binding, &g_CLightSpotEntity_DataDescMap);
// src: server.dll:0x054360 (594 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d8100
DECLARE_ENTITY_CLASS(CLightSpotEntity);
IMPLEMENT_ENTITY_CLASS(CLightSpotEntity, CBaseModelEntity);

extern datamap_t g_CLightOrthoEntity_DataDescMap; // src: server.dll:0x11593b0; guess: name (the class's m_DataMap)
// src: str "light_ortho" / "CLightOrthoEntity"; info static server.dll:0x12a8198, schema binding server.dll:0x1156fa0, data description map server.dll:0x11593b0
IMPLEMENT_ENTITY_CLASS_INFO(CLightOrthoEntity, CLightEntity, "light_ortho", "An orthographic spot light entity",
                            &SchemaClassBindingStorage<CLightOrthoEntity>::s_Binding, &g_CLightOrthoEntity_DataDescMap);
// src: server.dll:0x0545c0 (594 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d8240
DECLARE_ENTITY_CLASS(CLightOrthoEntity);
IMPLEMENT_ENTITY_CLASS(CLightOrthoEntity, CBaseModelEntity);

extern datamap_t g_CLightDirectionalEntity_DataDescMap; // src: server.dll:0x1159378; guess: name (the class's m_DataMap)
// src: str "light_directional" / "CLightDirectionalEntity"; info static server.dll:0x12a80f0, schema binding server.dll:0x1157080, data description map server.dll:0x1159378
IMPLEMENT_ENTITY_CLASS_INFO(CLightDirectionalEntity, CLightEntity, "light_directional", "A directional light entity",
                            &SchemaClassBindingStorage<CLightDirectionalEntity>::s_Binding, &g_CLightDirectionalEntity_DataDescMap);
// src: server.dll:0x054820 (594 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d8380
DECLARE_ENTITY_CLASS(CLightDirectionalEntity);
IMPLEMENT_ENTITY_CLASS(CLightDirectionalEntity, CBaseModelEntity);

extern datamap_t g_CMultiLightProxy_DataDescMap; // src: server.dll:0x1159308; guess: name (the class's m_DataMap)
// src: str "logic_multilight_proxy" / "CMultiLightProxy"; info static server.dll:0x12a8018, schema binding server.dll:0x1157160, data description map server.dll:0x1159308
IMPLEMENT_ENTITY_CLASS_INFO(CMultiLightProxy, CLogicalEntity, "logic_multilight_proxy", "CMultiLightProxy",
                            &SchemaClassBindingStorage<CMultiLightProxy>::s_Binding, &g_CMultiLightProxy_DataDescMap);
// src: server.dll:0x054aa0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d8600
DECLARE_ENTITY_CLASS(CMultiLightProxy);
IMPLEMENT_ENTITY_CLASS(CMultiLightProxy, CBaseEntity);

extern datamap_t g_CPointCamera_DataDescMap; // src: server.dll:0x1158b18; guess: name (the class's m_DataMap)
// src: str "point_camera" / "CPointCamera"; info static server.dll:0x12a7f68, schema binding server.dll:0x11571d0, data description map server.dll:0x1158b18
IMPLEMENT_ENTITY_CLASS_INFO(CPointCamera, CBaseEntity, "point_camera", "CPointCamera",
                            &SchemaClassBindingStorage<CPointCamera>::s_Binding, &g_CPointCamera_DataDescMap);
// src: server.dll:0x054dc0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12a7e50
DECLARE_ENTITY_CLASS(CPointCamera);
IMPLEMENT_ENTITY_CLASS(CPointCamera, CBaseEntity);

extern datamap_t g_CBaseCombatWeapon_DataDescMap; // src: server.dll:0x1183bc0; guess: name (the class's m_DataMap)
// src: str "CBaseCombatWeapon" (no designer name); info static server.dll:0x12a9050, schema binding server.dll:0x115eab0, data description map server.dll:0x1183bc0
IMPLEMENT_ENTITY_CLASS_INFO(CBaseCombatWeapon, CBaseAnimating, nullptr, "CBaseCombatWeapon",
                            &SchemaClassBindingStorage<CBaseCombatWeapon>::s_Binding, &g_CBaseCombatWeapon_DataDescMap);
// src: server.dll:0x055520 (580 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12a9090
DECLARE_ENTITY_CLASS(CBaseCombatWeapon);
IMPLEMENT_ENTITY_CLASS(CBaseCombatWeapon, CBaseAnimating);

extern datamap_t g_CEnvDetailController_DataDescMap; // src: server.dll:0x1194e20; guess: name (the class's m_DataMap)
// src: str "env_detail_controller" / "CEnvDetailController"; info static server.dll:0x12a8bb8, schema binding server.dll:0x115f310, data description map server.dll:0x1194e20
IMPLEMENT_ENTITY_CLASS_INFO(CEnvDetailController, CBaseEntity, "env_detail_controller", "CEnvDetailController",
                            &SchemaClassBindingStorage<CEnvDetailController>::s_Binding, &g_CEnvDetailController_DataDescMap);
// src: server.dll:0x055980 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12a8c00
DECLARE_ENTITY_CLASS(CEnvDetailController);
IMPLEMENT_ENTITY_CLASS(CEnvDetailController, CBaseEntity);

extern datamap_t g_CPoseController_DataDescMap; // src: server.dll:0x11cc388; guess: name (the class's m_DataMap)
// src: str "point_posecontroller" / "CPoseController"; info static server.dll:0x12a92e8, schema binding server.dll:0x115f380, data description map server.dll:0x11cc388
IMPLEMENT_ENTITY_CLASS_INFO(CPoseController, CBaseEntity, "point_posecontroller", "CPoseController",
                            &SchemaClassBindingStorage<CPoseController>::s_Binding, &g_CPoseController_DataDescMap);
// src: server.dll:0x055c50 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12a91d0
DECLARE_ENTITY_CLASS(CPoseController);
IMPLEMENT_ENTITY_CLASS(CPoseController, CBaseEntity);

extern datamap_t g_CSpriteOriented_DataDescMap; // src: server.dll:0x11608e0; guess: name (the class's m_DataMap)
// src: str "env_sprite_oriented" / "CSpriteOriented"; info static server.dll:0x12a9398, schema binding server.dll:0x1160400, data description map server.dll:0x11608e0
IMPLEMENT_ENTITY_CLASS_INFO(CSpriteOriented, CSprite, "env_sprite_oriented", "CSpriteOriented",
                            &SchemaClassBindingStorage<CSpriteOriented>::s_Binding, &g_CSpriteOriented_DataDescMap);
// src: server.dll:0x056060 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12a93e0
DECLARE_ENTITY_CLASS(CSpriteOriented);
IMPLEMENT_ENTITY_CLASS(CSpriteOriented, CBaseModelEntity);

extern datamap_t g_CBaseMultiplayerPlayer_DataDescMap; // src: server.dll:0x11634a0; guess: name (the class's m_DataMap)
// src: str "CBaseMultiplayerPlayer" (no designer name); info static server.dll:0x12a9f98, schema binding server.dll:0x1162210, data description map server.dll:0x11634a0
IMPLEMENT_ENTITY_CLASS_INFO(CBaseMultiplayerPlayer, CBasePlayer, nullptr, "CBaseMultiplayerPlayer",
                            &SchemaClassBindingStorage<CBaseMultiplayerPlayer>::s_Binding, &g_CBaseMultiplayerPlayer_DataDescMap);
// src: server.dll:0x0595c0 (580 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12a9e80
DECLARE_ENTITY_CLASS(CBaseMultiplayerPlayer);
IMPLEMENT_ENTITY_CLASS(CBaseMultiplayerPlayer, CBasePlayer);

extern datamap_t g_CColorCorrection_DataDescMap; // src: server.dll:0x1194cd0; guess: name (the class's m_DataMap)
// src: str "color_correction" / "CColorCorrection"; info static server.dll:0x12a98d8, schema binding server.dll:0x1162a40, data description map server.dll:0x1194cd0
IMPLEMENT_ENTITY_CLASS_INFO(CColorCorrection, CBaseEntity, "color_correction", "CColorCorrection",
                            &SchemaClassBindingStorage<CColorCorrection>::s_Binding, &g_CColorCorrection_DataDescMap);
// src: server.dll:0x059e10 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12a9920
DECLARE_ENTITY_CLASS(CColorCorrection);
IMPLEMENT_ENTITY_CLASS(CColorCorrection, CBaseEntity);

extern datamap_t g_CEnvProjectedTexture_DataDescMap; // src: server.dll:0x119b530; guess: name (the class's m_DataMap)
// src: str "env_projectedtexture" / "CEnvProjectedTexture"; info static server.dll:0x12ac3d8, schema binding server.dll:0x1166a80, data description map server.dll:0x119b530
IMPLEMENT_ENTITY_CLASS_INFO(CEnvProjectedTexture, CModelPointEntity, "env_projectedtexture", "CEnvProjectedTexture",
                            &SchemaClassBindingStorage<CEnvProjectedTexture>::s_Binding, &g_CEnvProjectedTexture_DataDescMap);
// src: server.dll:0x05a460 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ac2c0
DECLARE_ENTITY_CLASS(CEnvProjectedTexture);
IMPLEMENT_ENTITY_CLASS(CEnvProjectedTexture, CEnvProjectedTexture);

extern datamap_t g_CFuncAreaPortalWindow_DataDescMap; // src: server.dll:0x119ea70; guess: name (the class's m_DataMap)
// src: str "func_areaportalwindow" / "CFuncAreaPortalWindow"; info static server.dll:0x12ab508, schema binding server.dll:0x1166f50, data description map server.dll:0x119ea70
IMPLEMENT_ENTITY_CLASS_INFO(CFuncAreaPortalWindow, CFuncAreaPortalBase, "func_areaportalwindow", "CFuncAreaPortalWindow",
                            &SchemaClassBindingStorage<CFuncAreaPortalWindow>::s_Binding, &g_CFuncAreaPortalWindow_DataDescMap);
// src: server.dll:0x05af90 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ab3f0
DECLARE_ENTITY_CLASS(CFuncAreaPortalWindow);
IMPLEMENT_ENTITY_CLASS(CFuncAreaPortalWindow, CBaseModelEntity);

extern datamap_t g_CLogicBranch_DataDescMap; // src: server.dll:0x11a6fe8; guess: name (the class's m_DataMap)
// src: str "logic_branch" / "CLogicBranch"; info static server.dll:0x12ae9a8, schema binding server.dll:0x1169460, data description map server.dll:0x11a6fe8
IMPLEMENT_ENTITY_CLASS_INFO(CLogicBranch, CLogicalEntity, "logic_branch", "CLogicBranch",
                            &SchemaClassBindingStorage<CLogicBranch>::s_Binding, &g_CLogicBranch_DataDescMap);
// src: server.dll:0x05b880 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ae890
DECLARE_ENTITY_CLASS(CLogicBranch);
IMPLEMENT_ENTITY_CLASS(CLogicBranch, CBaseEntity);

extern datamap_t g_CLogicRelay_DataDescMap; // src: server.dll:0x1181580; guess: name (the class's m_DataMap)
// src: str "logic_relay" / "CLogicRelay"; info static server.dll:0x12ae848, schema binding server.dll:0x11693f0, data description map server.dll:0x1181580
IMPLEMENT_ENTITY_CLASS_INFO(CLogicRelay, CLogicalEntity, "logic_relay", "CLogicRelay",
                            &SchemaClassBindingStorage<CLogicRelay>::s_Binding, &g_CLogicRelay_DataDescMap);
// src: server.dll:0x05bad0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ae730
DECLARE_ENTITY_CLASS(CLogicRelay);
IMPLEMENT_ENTITY_CLASS(CLogicRelay, CBaseEntity);

extern datamap_t g_CMarkupVolumeTagged_DataDescMap; // src: server.dll:0x11a6f78; guess: name (the class's m_DataMap)
// src: str "markup_volume_tagged" / "CMarkupVolumeTagged"; info static server.dll:0x12ae470, schema binding server.dll:0x11695b0, data description map server.dll:0x11a6f78
IMPLEMENT_ENTITY_CLASS_INFO(CMarkupVolumeTagged, CMarkupVolume, "markup_volume_tagged", "CMarkupVolumeTagged",
                            &SchemaClassBindingStorage<CMarkupVolumeTagged>::s_Binding, &g_CMarkupVolumeTagged_DataDescMap);
// src: server.dll:0x05bee0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ae4b0
DECLARE_ENTITY_CLASS(CMarkupVolumeTagged);
IMPLEMENT_ENTITY_CLASS(CMarkupVolumeTagged, CMarkupVolumeTagged);

extern datamap_t g_CParticleLight_DataDescMap; // src: server.dll:0x11bf988; guess: name (the class's m_DataMap)
// src: str "env_particlelight" / "CParticleLight"; info static server.dll:0x12ae178, schema binding server.dll:0x1169690, data description map server.dll:0x11bf988
IMPLEMENT_ENTITY_CLASS_INFO(CParticleLight, CServerOnlyPointEntity, "env_particlelight", "CParticleLight",
                            &SchemaClassBindingStorage<CParticleLight>::s_Binding, &g_CParticleLight_DataDescMap);
// src: server.dll:0x05c4b0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ae060
DECLARE_ENTITY_CLASS(CParticleLight);
IMPLEMENT_ENTITY_CLASS(CParticleLight, CBaseEntity);

extern datamap_t g_CPathParticleRope_DataDescMap; // src: server.dll:0x1181510; guess: name (the class's m_DataMap)
// src: str "path_particle_rope" / "CPathParticleRope"; info static server.dll:0x12adda8, schema binding server.dll:0x1169770, data description map server.dll:0x1181510
IMPLEMENT_ENTITY_CLASS_INFO(CPathParticleRope, CBaseEntity, "path_particle_rope", "CPathParticleRope",
                            &SchemaClassBindingStorage<CPathParticleRope>::s_Binding, &g_CPathParticleRope_DataDescMap);
// src: server.dll:0x05c760 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12addf0
DECLARE_ENTITY_CLASS(CPathParticleRope);
IMPLEMENT_ENTITY_CLASS(CPathParticleRope, CBaseEntity);

extern datamap_t g_CPhysBox_DataDescMap; // src: server.dll:0x11cc2e0; guess: name (the class's m_DataMap)
// src: str "func_physbox" / "CPhysBox"; info static server.dll:0x12adae8, schema binding server.dll:0x1169850, data description map server.dll:0x11cc2e0
IMPLEMENT_ENTITY_CLASS_INFO(CPhysBox, CBreakable, "func_physbox", "CPhysBox",
                            &SchemaClassBindingStorage<CPhysBox>::s_Binding, &g_CPhysBox_DataDescMap);
// src: server.dll:0x05cc00 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12adb30
DECLARE_ENTITY_CLASS(CPhysBox);
IMPLEMENT_ENTITY_CLASS(CPhysBox, CBaseModelEntity);

extern datamap_t g_CPhysMagnet_DataDescMap; // src: server.dll:0x11cc200; guess: name (the class's m_DataMap)
// src: str "phys_magnet" / "CPhysMagnet"; info static server.dll:0x12ad808, schema binding server.dll:0x11699a0, data description map server.dll:0x11cc200
IMPLEMENT_ENTITY_CLASS_INFO(CPhysMagnet, CBaseAnimating, "phys_magnet", "CPhysMagnet",
                            &SchemaClassBindingStorage<CPhysMagnet>::s_Binding, &g_CPhysMagnet_DataDescMap);
// src: server.dll:0x05ce90 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ad6f0
DECLARE_ENTITY_CLASS(CPhysMagnet);
IMPLEMENT_ENTITY_CLASS(CPhysMagnet, CBaseAnimating);

extern datamap_t g_CPointPrefab_DataDescMap; // src: server.dll:0x11cc120; guess: name (the class's m_DataMap)
// src: str "point_prefab" / "CPointPrefab"; info static server.dll:0x12ad2b8, schema binding server.dll:0x1169a80, data description map server.dll:0x11cc120
IMPLEMENT_ENTITY_CLASS_INFO(CPointPrefab, CServerOnlyPointEntity, "point_prefab", "CPointPrefab",
                            &SchemaClassBindingStorage<CPointPrefab>::s_Binding, &g_CPointPrefab_DataDescMap);
// src: server.dll:0x05d1c0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ad1a0
DECLARE_ENTITY_CLASS(CPointPrefab);
IMPLEMENT_ENTITY_CLASS(CPointPrefab, CBaseEntity);

extern datamap_t g_CPostProcessController_DataDescMap; // src: server.dll:0x11d6088; guess: name (the class's m_DataMap)
// src: str "postprocess_controller" / "CPostProcessController"; info static server.dll:0x12acef0, schema binding server.dll:0x1169b90, data description map server.dll:0x11d6088
IMPLEMENT_ENTITY_CLASS_INFO(CPostProcessController, CBaseEntity, "postprocess_controller", "CPostProcessController",
                            &SchemaClassBindingStorage<CPostProcessController>::s_Binding, &g_CPostProcessController_DataDescMap);
// src: server.dll:0x05d430 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12acf30
DECLARE_ENTITY_CLASS(CPostProcessController);
IMPLEMENT_ENTITY_CLASS(CPostProcessController, CBaseEntity);

extern datamap_t g_CSkyboxReference_DataDescMap; // src: server.dll:0x11e1388; guess: name (the class's m_DataMap)
// src: str "skybox_reference" / "CSkyboxReference"; info static server.dll:0x12b06d8, schema binding server.dll:0x116dd50, data description map server.dll:0x11e1388
IMPLEMENT_ENTITY_CLASS_INFO(CSkyboxReference, CBaseEntity, "skybox_reference", "CSkyboxReference",
                            &SchemaClassBindingStorage<CSkyboxReference>::s_Binding, &g_CSkyboxReference_DataDescMap);
// src: server.dll:0x05daa0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12b0580
DECLARE_ENTITY_CLASS(CSkyboxReference);
IMPLEMENT_ENTITY_CLASS(CSkyboxReference, CBaseEntity);

extern datamap_t g_CSkyCamera_DataDescMap; // src: server.dll:0x11e1350; guess: name (the class's m_DataMap)
// src: str "sky_camera" / "CSkyCamera"; info static server.dll:0x12b0698, schema binding server.dll:0x116ddc0, data description map server.dll:0x11e1350
IMPLEMENT_ENTITY_CLASS_INFO(CSkyCamera, CBaseEntity, "sky_camera", "CSkyCamera",
                            &SchemaClassBindingStorage<CSkyCamera>::s_Binding, &g_CSkyCamera_DataDescMap);
// src: server.dll:0x05dcf0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12b0720
DECLARE_ENTITY_CLASS(CSkyCamera);
IMPLEMENT_ENTITY_CLASS(CSkyCamera, CBaseEntity);

extern datamap_t g_CEnvSoundscapeProxy_DataDescMap; // src: server.dll:0x11e12a8; guess: name (the class's m_DataMap)
// src: str "env_soundscape_proxy" / "CEnvSoundscapeProxy"; info static server.dll:0x12b03d8, schema binding server.dll:0x116df10, data description map server.dll:0x11e12a8
IMPLEMENT_ENTITY_CLASS_INFO(CEnvSoundscapeProxy, CEnvSoundscape, "env_soundscape_proxy", "CEnvSoundscapeProxy",
                            &SchemaClassBindingStorage<CEnvSoundscapeProxy>::s_Binding, &g_CEnvSoundscapeProxy_DataDescMap);
// src: server.dll:0x05e120 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12b0050
DECLARE_ENTITY_CLASS(CEnvSoundscapeProxy);
IMPLEMENT_ENTITY_CLASS(CEnvSoundscapeProxy, CBaseEntity);

extern datamap_t g_CEnvSoundscapeTriggerable_DataDescMap; // src: server.dll:0x11e1238; guess: name (the class's m_DataMap)
// src: str "env_soundscape_triggerable" / "CEnvSoundscapeTriggerable"; info static server.dll:0x12b0010, schema binding server.dll:0x116df80, data description map server.dll:0x11e1238
IMPLEMENT_ENTITY_CLASS_INFO(CEnvSoundscapeTriggerable, CEnvSoundscape, "env_soundscape_triggerable", "CEnvSoundscapeTriggerable",
                            &SchemaClassBindingStorage<CEnvSoundscapeTriggerable>::s_Binding, &g_CEnvSoundscapeTriggerable_DataDescMap);
// src: server.dll:0x05e370 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12b0160
DECLARE_ENTITY_CLASS(CEnvSoundscapeTriggerable);
IMPLEMENT_ENTITY_CLASS(CEnvSoundscapeTriggerable, CBaseEntity);

extern datamap_t g_CTriggerHurtGhost_DataDescMap; // src: server.dll:0x116f0a0; guess: name (the class's m_DataMap)
// src: str "trigger_hurt_ghost" / "CTriggerHurtGhost"; info static server.dll:0x12af8d8, schema binding server.dll:0x116e290, data description map server.dll:0x116f0a0
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerHurtGhost, CTriggerHurt, "trigger_hurt_ghost", "CTriggerHurtGhost",
                            &SchemaClassBindingStorage<CTriggerHurtGhost>::s_Binding, &g_CTriggerHurtGhost_DataDescMap);
// src: server.dll:0x05ec20 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12af520
DECLARE_ENTITY_CLASS(CTriggerHurtGhost);
IMPLEMENT_ENTITY_CLASS(CTriggerHurtGhost, CBaseTrigger);

extern datamap_t g_CTriggerCamera_DataDescMap; // src: server.dll:0x11ea228; guess: name (the class's m_DataMap)
// src: str "point_viewcontrol" / "CTriggerCamera"; info static server.dll:0x12af3b8, schema binding server.dll:0x116e370, data description map server.dll:0x11ea228
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerCamera, CBaseEntity, "point_viewcontrol", "CTriggerCamera",
                            &SchemaClassBindingStorage<CTriggerCamera>::s_Binding, &g_CTriggerCamera_DataDescMap);
// src: server.dll:0x05eec0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12af400
DECLARE_ENTITY_CLASS(CTriggerCamera);
IMPLEMENT_ENTITY_CLASS(CTriggerCamera, CBaseEntity);

extern datamap_t g_CInfoDynamicShadowHintBox_DataDescMap; // src: server.dll:0x113a418; guess: name (the class's m_DataMap)
// src: str "info_dynamic_shadow_hint_box" / "CInfoDynamicShadowHintBox"; info static server.dll:0x12b0dd8, schema binding server.dll:0x1170b20, data description map server.dll:0x113a418
IMPLEMENT_ENTITY_CLASS_INFO(CInfoDynamicShadowHintBox, CInfoDynamicShadowHint, "info_dynamic_shadow_hint_box", "CInfoDynamicShadowHintBox",
                            &SchemaClassBindingStorage<CInfoDynamicShadowHintBox>::s_Binding, &g_CInfoDynamicShadowHintBox_DataDescMap);
// src: server.dll:0x05f330 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12b0cc0
DECLARE_ENTITY_CLASS(CInfoDynamicShadowHintBox);
IMPLEMENT_ENTITY_CLASS(CInfoDynamicShadowHintBox, CBaseEntity);

extern datamap_t g_CFlexExpresser_DataDescMap; // src: server.dll:0x1172b60; guess: name (the class's m_DataMap)
// src: str "prop_talker" / "CFlexExpresser"; info static server.dll:0x12b1278, schema binding server.dll:0x1172480, data description map server.dll:0x1172b60
IMPLEMENT_ENTITY_CLASS_INFO(CFlexExpresser, CFlexExpresserShim, "prop_talker", "CFlexExpresser",
                            &SchemaClassBindingStorage<CFlexExpresser>::s_Binding, &g_CFlexExpresser_DataDescMap);
// src: server.dll:0x05fa80 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12b1160
DECLARE_ENTITY_CLASS(CFlexExpresser);
IMPLEMENT_ENTITY_CLASS(CFlexExpresser, CBaseFlex);

extern datamap_t g_CFogVolume_DataDescMap; // src: server.dll:0x1172610; guess: name (the class's m_DataMap)
// src: str "fog_volume" / "CFogVolume"; info static server.dll:0x12b0f88, schema binding server.dll:0x11724f0, data description map server.dll:0x1172610
IMPLEMENT_ENTITY_CLASS_INFO(CFogVolume, CServerOnlyModelEntity, "fog_volume", "CFogVolume",
                            &SchemaClassBindingStorage<CFogVolume>::s_Binding, &g_CFogVolume_DataDescMap);
// src: server.dll:0x05fd30 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12b0fd0
DECLARE_ENTITY_CLASS(CFogVolume);
IMPLEMENT_ENTITY_CLASS(CFogVolume, CBaseModelEntity);

extern datamap_t g_CGameGibManager_DataDescMap; // src: server.dll:0x1175890; guess: name (the class's m_DataMap)
// src: str "game_gib_manager" / "CGameGibManager"; info static server.dll:0x12b3438, schema binding server.dll:0x11753e0, data description map server.dll:0x1175890
IMPLEMENT_ENTITY_CLASS_INFO(CGameGibManager, CBaseEntity, "game_gib_manager", "CGameGibManager",
                            &SchemaClassBindingStorage<CGameGibManager>::s_Binding, &g_CGameGibManager_DataDescMap);
// src: server.dll:0x0608d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12d8e20
DECLARE_ENTITY_CLASS(CGameGibManager);
IMPLEMENT_ENTITY_CLASS(CGameGibManager, CBaseEntity);

extern datamap_t g_CBaseVRHandAttachment_DataDescMap; // src: server.dll:0x1189cc0; guess: name (the class's m_DataMap)
// src: str "base_vr_hand_attachment" / "CBaseVRHandAttachment"; info static server.dll:0x12b3fb8, schema binding server.dll:0x1183c00, data description map server.dll:0x1189cc0
IMPLEMENT_ENTITY_CLASS_INFO(CBaseVRHandAttachment, CBaseAnimating, "base_vr_hand_attachment", "CBaseVRHandAttachment",
                            &SchemaClassBindingStorage<CBaseVRHandAttachment>::s_Binding, &g_CBaseVRHandAttachment_DataDescMap);
// src: server.dll:0x065d10 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12b3ea0
DECLARE_ENTITY_CLASS(CBaseVRHandAttachment);
IMPLEMENT_ENTITY_CLASS(CBaseVRHandAttachment, CBaseAnimating);

extern datamap_t g_CFuncWallToggle_DataDescMap; // src: server.dll:0x1192b10; guess: name (the class's m_DataMap)
// src: str "func_wall_toggle" / "CFuncWallToggle"; info static server.dll:0x12b5508, schema binding server.dll:0x118d5c0, data description map server.dll:0x1192b10
IMPLEMENT_ENTITY_CLASS_INFO(CFuncWallToggle, CFuncWall, "func_wall_toggle", "CFuncWallToggle",
                            &SchemaClassBindingStorage<CFuncWallToggle>::s_Binding, &g_CFuncWallToggle_DataDescMap);
// src: server.dll:0x067fd0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12da1e0
DECLARE_ENTITY_CLASS(CFuncWallToggle);
IMPLEMENT_ENTITY_CLASS(CFuncWallToggle, CBaseModelEntity);

extern datamap_t g_CFuncConveyor_DataDescMap; // src: server.dll:0x11928f8; guess: name (the class's m_DataMap)
// src: str "func_conveyor" / "CFuncConveyor"; info static server.dll:0x12b54d0, schema binding server.dll:0x118d710, data description map server.dll:0x11928f8
IMPLEMENT_ENTITY_CLASS_INFO(CFuncConveyor, CFuncWall, "func_conveyor", "CFuncConveyor",
                            &SchemaClassBindingStorage<CFuncConveyor>::s_Binding, &g_CFuncConveyor_DataDescMap);
// src: server.dll:0x068240 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12da420
DECLARE_ENTITY_CLASS(CFuncConveyor);
IMPLEMENT_ENTITY_CLASS(CFuncConveyor, CBaseModelEntity);

extern datamap_t g_CPointCommentaryNode_DataDescMap; // src: server.dll:0x118f340; guess: name (the class's m_DataMap)
// src: str "point_commentary_node" / "CPointCommentaryNode"; info static server.dll:0x12b42d0, schema binding server.dll:0x118da20, data description map server.dll:0x118f340
IMPLEMENT_ENTITY_CLASS_INFO(CPointCommentaryNode, CBaseAnimating, "point_commentary_node", "CPointCommentaryNode",
                            &SchemaClassBindingStorage<CPointCommentaryNode>::s_Binding, &g_CPointCommentaryNode_DataDescMap);
// src: server.dll:0x069870 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12dafd0
DECLARE_ENTITY_CLASS(CPointCommentaryNode);
IMPLEMENT_ENTITY_CLASS(CPointCommentaryNode, CBaseAnimating);

extern datamap_t g_CCommentaryViewPosition_DataDescMap; // src: server.dll:0x118e740; guess: name (the class's m_DataMap)
// src: str "point_commentary_viewpoint" / "CCommentaryViewPosition"; info static server.dll:0x12b4310, schema binding server.dll:0x118da90, data description map server.dll:0x118e740
IMPLEMENT_ENTITY_CLASS_INFO(CCommentaryViewPosition, CSprite, "point_commentary_viewpoint", "CCommentaryViewPosition",
                            &SchemaClassBindingStorage<CCommentaryViewPosition>::s_Binding, &g_CCommentaryViewPosition_DataDescMap);
// src: server.dll:0x069ac0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12db110
DECLARE_ENTITY_CLASS(CCommentaryViewPosition);
IMPLEMENT_ENTITY_CLASS(CCommentaryViewPosition, CBaseModelEntity);

extern datamap_t g_CCommentaryAuto_DataDescMap; // src: server.dll:0x118eac0; guess: name (the class's m_DataMap)
// src: str "commentary_auto" / "CCommentaryAuto"; info static server.dll:0x12b4298, schema binding server.dll:0x118db00, data description map server.dll:0x118eac0
IMPLEMENT_ENTITY_CLASS_INFO(CCommentaryAuto, CBaseEntity, "commentary_auto", "CCommentaryAuto",
                            &SchemaClassBindingStorage<CCommentaryAuto>::s_Binding, &g_CCommentaryAuto_DataDescMap);
// src: server.dll:0x069d40 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12db250
DECLARE_ENTITY_CLASS(CCommentaryAuto);
IMPLEMENT_ENTITY_CLASS(CCommentaryAuto, CBaseEntity);

extern datamap_t g_CHapticRelay_DataDescMap; // src: server.dll:0x118dfa0; guess: name (the class's m_DataMap)
// src: str "haptic_relay" / "CHapticRelay"; info static server.dll:0x12b41b8, schema binding server.dll:0x118dbe0, data description map server.dll:0x118dfa0
IMPLEMENT_ENTITY_CLASS_INFO(CHapticRelay, CLogicalEntity, "haptic_relay", "CHapticRelay",
                            &SchemaClassBindingStorage<CHapticRelay>::s_Binding, &g_CHapticRelay_DataDescMap);
// src: server.dll:0x06a570 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12b40a0
DECLARE_ENTITY_CLASS(CHapticRelay);
IMPLEMENT_ENTITY_CLASS(CHapticRelay, CBaseEntity);

extern datamap_t g_CDebugHistory_DataDescMap; // src: server.dll:0x1199350; guess: name (the class's m_DataMap)
// src: str "env_debughistory" / "CDebugHistory"; info static server.dll:0x12b5810, schema binding server.dll:0x1194ed0, data description map server.dll:0x1199350
IMPLEMENT_ENTITY_CLASS_INFO(CDebugHistory, CBaseEntity, "env_debughistory", "CDebugHistory",
                            &SchemaClassBindingStorage<CDebugHistory>::s_Binding, &g_CDebugHistory_DataDescMap);
// src: server.dll:0x06aee0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12db670
DECLARE_ENTITY_CLASS(CDebugHistory);
IMPLEMENT_ENTITY_CLASS(CDebugHistory, CBaseEntity);

extern datamap_t g_CEnvBeam_DataDescMap; // src: server.dll:0x11a34d8; guess: name (the class's m_DataMap)
// src: str "env_beam" / "CEnvBeam"; info static server.dll:0x12b5e78, schema binding server.dll:0x119b7a0, data description map server.dll:0x11a34d8
IMPLEMENT_ENTITY_CLASS_INFO(CEnvBeam, CBeam, "env_beam", "CEnvBeam",
                            &SchemaClassBindingStorage<CEnvBeam>::s_Binding, &g_CEnvBeam_DataDescMap);
// src: server.dll:0x06bc40 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12dc280
DECLARE_ENTITY_CLASS(CEnvBeam);
IMPLEMENT_ENTITY_CLASS(CEnvBeam, CBaseModelEntity);

extern datamap_t g_CEnvFade_DataDescMap; // src: server.dll:0x11a2470; guess: name (the class's m_DataMap)
// src: str "env_fade" / "CEnvFade"; info static server.dll:0x12b5e40, schema binding server.dll:0x119b880, data description map server.dll:0x11a2470
IMPLEMENT_ENTITY_CLASS_INFO(CEnvFade, CLogicalEntity, "env_fade", "CEnvFade",
                            &SchemaClassBindingStorage<CEnvFade>::s_Binding, &g_CEnvFade_DataDescMap);
// src: server.dll:0x06bf40 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12dc3a0
DECLARE_ENTITY_CLASS(CEnvFade);
IMPLEMENT_ENTITY_CLASS(CEnvFade, CBaseEntity);

extern datamap_t g_CEnvExplosion_DataDescMap; // src: server.dll:0x11a00d8; guess: name (the class's m_DataMap)
// src: str "env_explosion" / "CEnvExplosion"; info static server.dll:0x12b5ce8, schema binding server.dll:0x119bb20, data description map server.dll:0x11a00d8
IMPLEMENT_ENTITY_CLASS_INFO(CEnvExplosion, CModelPointEntity, "env_explosion", "CEnvExplosion",
                            &SchemaClassBindingStorage<CEnvExplosion>::s_Binding, &g_CEnvExplosion_DataDescMap);
// src: server.dll:0x06c5c0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12dca70
DECLARE_ENTITY_CLASS(CEnvExplosion);
IMPLEMENT_ENTITY_CLASS(CEnvExplosion, CBaseModelEntity);

extern datamap_t g_CAreaPortal_DataDescMap; // src: server.dll:0x119dab8; guess: name (the class's m_DataMap)
// src: str "func_areaportal" / "CAreaPortal"; info static server.dll:0x12b5978, schema binding server.dll:0x119bf80, data description map server.dll:0x119dab8
IMPLEMENT_ENTITY_CLASS_INFO(CAreaPortal, CFuncAreaPortalBase, "func_areaportal", "CAreaPortal",
                            &SchemaClassBindingStorage<CAreaPortal>::s_Binding, &g_CAreaPortal_DataDescMap);
// src: server.dll:0x06da90 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12dd5f0
DECLARE_ENTITY_CLASS(CAreaPortal);
IMPLEMENT_ENTITY_CLASS(CAreaPortal, CBaseModelEntity);

extern datamap_t g_CPushable_DataDescMap; // src: server.dll:0x119c380; guess: name (the class's m_DataMap)
// src: str "func_pushable" / "CPushable"; info static server.dll:0x12b5898, schema binding server.dll:0x119c060, data description map server.dll:0x119c380
IMPLEMENT_ENTITY_CLASS_INFO(CPushable, CBreakable, "func_pushable", "CPushable",
                            &SchemaClassBindingStorage<CPushable>::s_Binding, &g_CPushable_DataDescMap);
// src: server.dll:0x06e040 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12dd760
DECLARE_ENTITY_CLASS(CPushable);
IMPLEMENT_ENTITY_CLASS(CPushable, CBaseModelEntity);

extern datamap_t g_CFuncTimescale_DataDescMap; // src: server.dll:0x11a6f00; guess: name (the class's m_DataMap)
// src: str "func_timescale" / "CFuncTimescale"; info static server.dll:0x12b6338, schema binding server.dll:0x11a45d0, data description map server.dll:0x11a6f00
IMPLEMENT_ENTITY_CLASS_INFO(CFuncTimescale, CBaseEntity, "func_timescale", "CFuncTimescale",
                            &SchemaClassBindingStorage<CFuncTimescale>::s_Binding, &g_CFuncTimescale_DataDescMap);
// src: server.dll:0x06e800 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12dd9e0
DECLARE_ENTITY_CLASS(CFuncTimescale);
IMPLEMENT_ENTITY_CLASS(CFuncTimescale, CBaseEntity);

extern datamap_t g_CGameUI_DataDescMap; // src: server.dll:0x11a68c0; guess: name (the class's m_DataMap)
// src: str "game_ui" / "CGameUI"; info static server.dll:0x12b6300, schema binding server.dll:0x11a4640, data description map server.dll:0x11a68c0
IMPLEMENT_ENTITY_CLASS_INFO(CGameUI, CBaseEntity, "game_ui", "CGameUI",
                            &SchemaClassBindingStorage<CGameUI>::s_Binding, &g_CGameUI_DataDescMap);
// src: server.dll:0x06ef40 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ddb00
DECLARE_ENTITY_CLASS(CGameUI);
IMPLEMENT_ENTITY_CLASS(CGameUI, CBaseEntity);

extern datamap_t g_CGameWeaponManager_DataDescMap; // src: server.dll:0x11a5540; guess: name (the class's m_DataMap)
// src: str "game_weapon_manager" / "CGameWeaponManager"; info static server.dll:0x12b6020, schema binding server.dll:0x11a4720, data description map server.dll:0x11a5540
IMPLEMENT_ENTITY_CLASS_INFO(CGameWeaponManager, CBaseEntity, "game_weapon_manager", "CGameWeaponManager",
                            &SchemaClassBindingStorage<CGameWeaponManager>::s_Binding, &g_CGameWeaponManager_DataDescMap);
// src: server.dll:0x06fba0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fcee0
DECLARE_ENTITY_CLASS(CGameWeaponManager);
IMPLEMENT_ENTITY_CLASS(CGameWeaponManager, CBaseEntity);

extern datamap_t g_CGunTarget_DataDescMap; // src: server.dll:0x11a4c80; guess: name (the class's m_DataMap)
// src: str "func_guntarget" / "CGunTarget"; info static server.dll:0x12b5fe0, schema binding server.dll:0x11a4790, data description map server.dll:0x11a4c80
IMPLEMENT_ENTITY_CLASS_INFO(CGunTarget, CBaseToggle, "func_guntarget", "CGunTarget",
                            &SchemaClassBindingStorage<CGunTarget>::s_Binding, &g_CGunTarget_DataDescMap);
// src: server.dll:0x06fef0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fd000
DECLARE_ENTITY_CLASS(CGunTarget);
IMPLEMENT_ENTITY_CLASS(CGunTarget, CBaseModelEntity);

extern datamap_t g_CWorldItem_DataDescMap; // src: server.dll:0x11b40a0; guess: name (the class's m_DataMap)
// src: str "world_items" / "CWorldItem"; info static server.dll:0x12b7348, schema binding server.dll:0x11a7250, data description map server.dll:0x11b40a0
IMPLEMENT_ENTITY_CLASS_INFO(CWorldItem, CBaseAnimating, "world_items", "CWorldItem",
                            &SchemaClassBindingStorage<CWorldItem>::s_Binding, &g_CWorldItem_DataDescMap);
// src: server.dll:0x070950 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fd3d0
DECLARE_ENTITY_CLASS(CWorldItem);
IMPLEMENT_ENTITY_CLASS(CWorldItem, CBaseAnimating);

extern datamap_t g_CLightSpot_DataDescMap; // src: server.dll:0x11b3328; guess: name (the class's m_DataMap)
// src: str "light_spot_s1" / "CLightSpot"; info static server.dll:0x12b70b8, schema binding server.dll:0x11a7330, data description map server.dll:0x11b3328
IMPLEMENT_ENTITY_CLASS_INFO(CLightSpot, CLight, "light_spot_s1", "CLightSpot",
                            &SchemaClassBindingStorage<CLightSpot>::s_Binding, &g_CLightSpot_DataDescMap);
// src: server.dll:0x070d00 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fd870
DECLARE_ENTITY_CLASS(CLightSpot);
IMPLEMENT_ENTITY_CLASS(CLightSpot, CBaseEntity);

extern datamap_t g_CLightDirectional_DataDescMap; // src: server.dll:0x11b32a8; guess: name (the class's m_DataMap)
// src: str "light_directional_s1" / "CLightDirectional"; info static server.dll:0x12b70f0, schema binding server.dll:0x11a7410, data description map server.dll:0x11b32a8
IMPLEMENT_ENTITY_CLASS_INFO(CLightDirectional, CLight, "light_directional_s1", "CLightDirectional",
                            &SchemaClassBindingStorage<CLightDirectional>::s_Binding, &g_CLightDirectional_DataDescMap);
// src: server.dll:0x070ff0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fdab0
DECLARE_ENTITY_CLASS(CLightDirectional);
IMPLEMENT_ENTITY_CLASS(CLightDirectional, CBaseEntity);

extern datamap_t g_CLogicAchievement_DataDescMap; // src: server.dll:0x11b31a0; guess: name (the class's m_DataMap)
// src: str "logic_achievement" / "CLogicAchievement"; info static server.dll:0x12b7018, schema binding server.dll:0x11a74f0, data description map server.dll:0x11b31a0
IMPLEMENT_ENTITY_CLASS_INFO(CLogicAchievement, CLogicalEntity, "logic_achievement", "CLogicAchievement",
                            &SchemaClassBindingStorage<CLogicAchievement>::s_Binding, &g_CLogicAchievement_DataDescMap);
// src: server.dll:0x071280 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fdbd0
DECLARE_ENTITY_CLASS(CLogicAchievement);
IMPLEMENT_ENTITY_CLASS(CLogicAchievement, CBaseEntity);

extern datamap_t g_CLogicGameEventListener_DataDescMap; // src: server.dll:0x11b2d88; guess: name (the class's m_DataMap)
// src: str "logic_gameevent_listener" / "CLogicGameEventListener"; info static server.dll:0x12b6e90, schema binding server.dll:0x11a75d0, data description map server.dll:0x11b2d88
IMPLEMENT_ENTITY_CLASS_INFO(CLogicGameEventListener, CLogicalEntity, "logic_gameevent_listener", "CLogicGameEventListener",
                            &SchemaClassBindingStorage<CLogicGameEventListener>::s_Binding, &g_CLogicGameEventListener_DataDescMap);
// src: server.dll:0x0714e0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fdcf0
DECLARE_ENTITY_CLASS(CLogicGameEventListener);
IMPLEMENT_ENTITY_CLASS(CLogicGameEventListener, CBaseEntity);

extern datamap_t g_CLogicMeasureMovement_DataDescMap; // src: server.dll:0x11b2240; guess: name (the class's m_DataMap)
// src: str "logic_measure_movement" / "CLogicMeasureMovement"; info static server.dll:0x12b6e58, schema binding server.dll:0x11a7560, data description map server.dll:0x11b2240
IMPLEMENT_ENTITY_CLASS_INFO(CLogicMeasureMovement, CLogicalEntity, "logic_measure_movement", "CLogicMeasureMovement",
                            &SchemaClassBindingStorage<CLogicMeasureMovement>::s_Binding, &g_CLogicMeasureMovement_DataDescMap);
// src: server.dll:0x071740 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fde10
DECLARE_ENTITY_CLASS(CLogicMeasureMovement);
IMPLEMENT_ENTITY_CLASS(CLogicMeasureMovement, CBaseEntity);

extern datamap_t g_CLogicNavigation_DataDescMap; // src: server.dll:0x11b2208; guess: name (the class's m_DataMap)
// src: str "logic_navigation" / "CLogicNavigation"; info static server.dll:0x12b6e20, schema binding server.dll:0x11a7640, data description map server.dll:0x11b2208
IMPLEMENT_ENTITY_CLASS_INFO(CLogicNavigation, CLogicalEntity, "logic_navigation", "CLogicNavigation",
                            &SchemaClassBindingStorage<CLogicNavigation>::s_Binding, &g_CLogicNavigation_DataDescMap);
// src: server.dll:0x0719a0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fdf30
DECLARE_ENTITY_CLASS(CLogicNavigation);
IMPLEMENT_ENTITY_CLASS(CLogicNavigation, CBaseEntity);

extern datamap_t g_CLogicNPCCounter_DataDescMap; // src: server.dll:0x11b1d28; guess: name (the class's m_DataMap)
// src: str "logic_npc_counter_radius" / "CLogicNPCCounter"; info static server.dll:0x12b6de8, schema binding server.dll:0x11a76b0, data description map server.dll:0x11b1d28
IMPLEMENT_ENTITY_CLASS_INFO(CLogicNPCCounter, CBaseEntity, "logic_npc_counter_radius", "CLogicNPCCounter",
                            &SchemaClassBindingStorage<CLogicNPCCounter>::s_Binding, &g_CLogicNPCCounter_DataDescMap);
// src: server.dll:0x071eb0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fe050
DECLARE_ENTITY_CLASS(CLogicNPCCounter);
IMPLEMENT_ENTITY_CLASS(CLogicNPCCounter, CBaseEntity);

extern datamap_t g_CLogicNPCCounterOBB_DataDescMap; // src: server.dll:0x11b0760; guess: name (the class's m_DataMap)
// src: str "logic_npc_counter_obb" / "CLogicNPCCounterOBB"; info static server.dll:0x12b6d78, schema binding server.dll:0x11a7790, data description map server.dll:0x11b0760
IMPLEMENT_ENTITY_CLASS_INFO(CLogicNPCCounterOBB, CLogicNPCCounterAABB, "logic_npc_counter_obb", "CLogicNPCCounterOBB",
                            &SchemaClassBindingStorage<CLogicNPCCounterOBB>::s_Binding, &g_CLogicNPCCounterOBB_DataDescMap);
// src: server.dll:0x0722c0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fe290
DECLARE_ENTITY_CLASS(CLogicNPCCounterOBB);
IMPLEMENT_ENTITY_CLASS(CLogicNPCCounterOBB, CBaseEntity);

extern datamap_t g_CLogicPlayerProxy_DataDescMap; // src: server.dll:0x11afd80; guess: name (the class's m_DataMap)
// src: str "logic_playerproxy" / "CLogicPlayerProxy"; info static server.dll:0x12b6cc8, schema binding server.dll:0x11a7870, data description map server.dll:0x11afd80
IMPLEMENT_ENTITY_CLASS_INFO(CLogicPlayerProxy, CLogicalEntity, "logic_playerproxy", "CLogicPlayerProxy",
                            &SchemaClassBindingStorage<CLogicPlayerProxy>::s_Binding, &g_CLogicPlayerProxy_DataDescMap);
// src: server.dll:0x072520 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12b6bb0
DECLARE_ENTITY_CLASS(CLogicPlayerProxy);
IMPLEMENT_ENTITY_CLASS(CLogicPlayerProxy, CBaseEntity);

extern datamap_t g_CLogicAuto_DataDescMap; // src: server.dll:0x11afad0; guess: name (the class's m_DataMap)
// src: str "logic_auto" / "CLogicAuto"; info static server.dll:0x12b6b70, schema binding server.dll:0x11a7800, data description map server.dll:0x11afad0
IMPLEMENT_ENTITY_CLASS_INFO(CLogicAuto, CBaseEntity, "logic_auto", "CLogicAuto",
                            &SchemaClassBindingStorage<CLogicAuto>::s_Binding, &g_CLogicAuto_DataDescMap);
// src: server.dll:0x072780 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fe3b0
DECLARE_ENTITY_CLASS(CLogicAuto);
IMPLEMENT_ENTITY_CLASS(CLogicAuto, CBaseEntity);

extern datamap_t g_CTimerEntity_DataDescMap; // src: server.dll:0x11af408; guess: name (the class's m_DataMap)
// src: str "logic_timer" / "CTimerEntity"; info static server.dll:0x12b6ac8, schema binding server.dll:0x11a7950, data description map server.dll:0x11af408
IMPLEMENT_ENTITY_CLASS_INFO(CTimerEntity, CLogicalEntity, "logic_timer", "CTimerEntity",
                            &SchemaClassBindingStorage<CTimerEntity>::s_Binding, &g_CTimerEntity_DataDescMap);
// src: server.dll:0x072ed0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fe5f0
DECLARE_ENTITY_CLASS(CTimerEntity);
IMPLEMENT_ENTITY_CLASS(CTimerEntity, CBaseEntity);

extern datamap_t g_CLogicLineToEntity_DataDescMap; // src: server.dll:0x11ae488; guess: name (the class's m_DataMap)
// src: str "logic_lineto" / "CLogicLineToEntity"; info static server.dll:0x12b6b00, schema binding server.dll:0x11a79c0, data description map server.dll:0x11ae488
IMPLEMENT_ENTITY_CLASS_INFO(CLogicLineToEntity, CLogicalEntity, "logic_lineto", "CLogicLineToEntity",
                            &SchemaClassBindingStorage<CLogicLineToEntity>::s_Binding, &g_CLogicLineToEntity_DataDescMap);
// src: server.dll:0x073120 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fe710
DECLARE_ENTITY_CLASS(CLogicLineToEntity);
IMPLEMENT_ENTITY_CLASS(CLogicLineToEntity, CBaseEntity);

extern datamap_t g_CMathRemap_DataDescMap; // src: server.dll:0x11ae4c0; guess: name (the class's m_DataMap)
// src: str "math_remap" / "CMathRemap"; info static server.dll:0x12b6a90, schema binding server.dll:0x11a7a30, data description map server.dll:0x11ae4c0
IMPLEMENT_ENTITY_CLASS_INFO(CMathRemap, CLogicalEntity, "math_remap", "CMathRemap",
                            &SchemaClassBindingStorage<CMathRemap>::s_Binding, &g_CMathRemap_DataDescMap);
// src: server.dll:0x073370 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fe830
DECLARE_ENTITY_CLASS(CMathRemap);
IMPLEMENT_ENTITY_CLASS(CMathRemap, CBaseEntity);

extern datamap_t g_CMathColorBlend_DataDescMap; // src: server.dll:0x11ad940; guess: name (the class's m_DataMap)
// src: str "math_colorblend" / "CMathColorBlend"; info static server.dll:0x12b6a20, schema binding server.dll:0x11a7aa0, data description map server.dll:0x11ad940
IMPLEMENT_ENTITY_CLASS_INFO(CMathColorBlend, CLogicalEntity, "math_colorblend", "CMathColorBlend",
                            &SchemaClassBindingStorage<CMathColorBlend>::s_Binding, &g_CMathColorBlend_DataDescMap);
// src: server.dll:0x0735c0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fe950
DECLARE_ENTITY_CLASS(CMathColorBlend);
IMPLEMENT_ENTITY_CLASS(CMathColorBlend, CBaseEntity);

extern datamap_t g_CEnvGlobal_DataDescMap; // src: server.dll:0x11ad5f8; guess: name (the class's m_DataMap)
// src: str "env_global" / "CEnvGlobal"; info static server.dll:0x12b6a58, schema binding server.dll:0x11a7b10, data description map server.dll:0x11ad5f8
IMPLEMENT_ENTITY_CLASS_INFO(CEnvGlobal, CLogicalEntity, "env_global", "CEnvGlobal",
                            &SchemaClassBindingStorage<CEnvGlobal>::s_Binding, &g_CEnvGlobal_DataDescMap);
// src: server.dll:0x073810 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fea70
DECLARE_ENTITY_CLASS(CEnvGlobal);
IMPLEMENT_ENTITY_CLASS(CEnvGlobal, CBaseEntity);

extern datamap_t g_CMultiSource_DataDescMap; // src: server.dll:0x11ad908; guess: name (the class's m_DataMap)
// src: str "multisource" / "CMultiSource"; info static server.dll:0x12b69e8, schema binding server.dll:0x11a7b80, data description map server.dll:0x11ad908
IMPLEMENT_ENTITY_CLASS_INFO(CMultiSource, CLogicalEntity, "multisource", "CMultiSource",
                            &SchemaClassBindingStorage<CMultiSource>::s_Binding, &g_CMultiSource_DataDescMap);
// src: server.dll:0x073a60 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12feb90
DECLARE_ENTITY_CLASS(CMultiSource);
IMPLEMENT_ENTITY_CLASS(CMultiSource, CBaseEntity);

extern datamap_t g_CMathCounter_DataDescMap; // src: server.dll:0x11ac678; guess: name (the class's m_DataMap)
// src: str "math_counter" / "CMathCounter"; info static server.dll:0x12b6978, schema binding server.dll:0x11a7bf0, data description map server.dll:0x11ac678
IMPLEMENT_ENTITY_CLASS_INFO(CMathCounter, CLogicalEntity, "math_counter", "CMathCounter",
                            &SchemaClassBindingStorage<CMathCounter>::s_Binding, &g_CMathCounter_DataDescMap);
// src: server.dll:0x073cb0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fecb0
DECLARE_ENTITY_CLASS(CMathCounter);
IMPLEMENT_ENTITY_CLASS(CMathCounter, CBaseEntity);

extern datamap_t g_CLogicCase_DataDescMap; // src: server.dll:0x11ad070; guess: name (the class's m_DataMap)
// src: str "logic_case" / "CLogicCase"; info static server.dll:0x12b69b0, schema binding server.dll:0x11a7c60, data description map server.dll:0x11ad070
IMPLEMENT_ENTITY_CLASS_INFO(CLogicCase, CLogicalEntity, "logic_case", "CLogicCase",
                            &SchemaClassBindingStorage<CLogicCase>::s_Binding, &g_CLogicCase_DataDescMap);
// src: server.dll:0x073f00 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12fedd0
DECLARE_ENTITY_CLASS(CLogicCase);
IMPLEMENT_ENTITY_CLASS(CLogicCase, CBaseEntity);

extern datamap_t g_CLogicCompare_DataDescMap; // src: server.dll:0x11ac1c0; guess: name (the class's m_DataMap)
// src: str "logic_compare" / "CLogicCompare"; info static server.dll:0x12b6940, schema binding server.dll:0x11a7cd0, data description map server.dll:0x11ac1c0
IMPLEMENT_ENTITY_CLASS_INFO(CLogicCompare, CLogicalEntity, "logic_compare", "CLogicCompare",
                            &SchemaClassBindingStorage<CLogicCompare>::s_Binding, &g_CLogicCompare_DataDescMap);
// src: server.dll:0x074150 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12feef0
DECLARE_ENTITY_CLASS(CLogicCompare);
IMPLEMENT_ENTITY_CLASS(CLogicCompare, CBaseEntity);

extern datamap_t g_CLogicDistanceAutosave_DataDescMap; // src: server.dll:0x11ab5e0; guess: name (the class's m_DataMap)
// src: str "logic_distance_autosave" / "CLogicDistanceAutosave"; info static server.dll:0x12b6898, schema binding server.dll:0x11a7e90, data description map server.dll:0x11ab5e0
IMPLEMENT_ENTITY_CLASS_INFO(CLogicDistanceAutosave, CLogicalEntity, "logic_distance_autosave", "CLogicDistanceAutosave",
                            &SchemaClassBindingStorage<CLogicDistanceAutosave>::s_Binding, &g_CLogicDistanceAutosave_DataDescMap);
// src: server.dll:0x074610 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ff250
DECLARE_ENTITY_CLASS(CLogicDistanceAutosave);
IMPLEMENT_ENTITY_CLASS(CLogicDistanceAutosave, CBaseEntity);

extern datamap_t g_CLogicCollisionPair_DataDescMap; // src: server.dll:0x11aaaa0; guess: name (the class's m_DataMap)
// src: str "logic_collision_pair" / "CLogicCollisionPair"; info static server.dll:0x12b6828, schema binding server.dll:0x11a7e20, data description map server.dll:0x11aaaa0
IMPLEMENT_ENTITY_CLASS_INFO(CLogicCollisionPair, CLogicalEntity, "logic_collision_pair", "CLogicCollisionPair",
                            &SchemaClassBindingStorage<CLogicCollisionPair>::s_Binding, &g_CLogicCollisionPair_DataDescMap);
// src: server.dll:0x074860 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ff370
DECLARE_ENTITY_CLASS(CLogicCollisionPair);
IMPLEMENT_ENTITY_CLASS(CLogicCollisionPair, CBaseEntity);

extern datamap_t g_CLogicBranchList_DataDescMap; // src: server.dll:0x11aae20; guess: name (the class's m_DataMap)
// src: str "logic_branch_listener" / "CLogicBranchList"; info static server.dll:0x12b6860, schema binding server.dll:0x11a7f00, data description map server.dll:0x11aae20
IMPLEMENT_ENTITY_CLASS_INFO(CLogicBranchList, CLogicalEntity, "logic_branch_listener", "CLogicBranchList",
                            &SchemaClassBindingStorage<CLogicBranchList>::s_Binding, &g_CLogicBranchList_DataDescMap);
// src: server.dll:0x074ab0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ff490
DECLARE_ENTITY_CLASS(CLogicBranchList);
IMPLEMENT_ENTITY_CLASS(CLogicBranchList, CBaseEntity);

extern datamap_t g_CLogicGameEvent_DataDescMap; // src: server.dll:0x11aaa68; guess: name (the class's m_DataMap)
// src: str "logic_game_event" / "CLogicGameEvent"; info static server.dll:0x12b67f0, schema binding server.dll:0x11a8050, data description map server.dll:0x11aaa68
IMPLEMENT_ENTITY_CLASS_INFO(CLogicGameEvent, CLogicalEntity, "logic_game_event", "CLogicGameEvent",
                            &SchemaClassBindingStorage<CLogicGameEvent>::s_Binding, &g_CLogicGameEvent_DataDescMap);
// src: server.dll:0x074d00 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ff5b0
DECLARE_ENTITY_CLASS(CLogicGameEvent);
IMPLEMENT_ENTITY_CLASS(CLogicGameEvent, CBaseEntity);

extern datamap_t g_CMarkupVolumeTagged_AI_HLVR_DataDescMap; // src: server.dll:0x11a90d0; guess: name (the class's m_DataMap)
// src: str "ai_markup_hlvr" / "CMarkupVolumeTagged_AI_HLVR"; info static server.dll:0x12b6748, schema binding server.dll:0x11a8210, data description map server.dll:0x11a90d0
IMPLEMENT_ENTITY_CLASS_INFO(CMarkupVolumeTagged_AI_HLVR, CMarkupVolumeWithRef, "ai_markup_hlvr", "CMarkupVolumeTagged_AI_HLVR",
                            &SchemaClassBindingStorage<CMarkupVolumeTagged_AI_HLVR>::s_Binding, &g_CMarkupVolumeTagged_AI_HLVR_DataDescMap);
// src: server.dll:0x075570 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ffb50
DECLARE_ENTITY_CLASS(CMarkupVolumeTagged_AI_HLVR);
IMPLEMENT_ENTITY_CLASS(CMarkupVolumeTagged_AI_HLVR, CMarkupVolumeTagged);

extern datamap_t g_CMarkupVolumeTagged_NavCitadel_DataDescMap; // src: server.dll:0x11a9108; guess: name (the class's m_DataMap)
// src: str "func_nav_markup_citadel" / "CMarkupVolumeTagged_NavCitadel"; info static server.dll:0x12b66a0, schema binding server.dll:0x11a80c0, data description map server.dll:0x11a9108
IMPLEMENT_ENTITY_CLASS_INFO(CMarkupVolumeTagged_NavCitadel, CMarkupVolumeWithRef, "func_nav_markup_citadel", "CMarkupVolumeTagged_NavCitadel",
                            &SchemaClassBindingStorage<CMarkupVolumeTagged_NavCitadel>::s_Binding, &g_CMarkupVolumeTagged_NavCitadel_DataDescMap);
// src: server.dll:0x0757f0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ffc70
DECLARE_ENTITY_CLASS(CMarkupVolumeTagged_NavCitadel);
IMPLEMENT_ENTITY_CLASS(CMarkupVolumeTagged_NavCitadel, CMarkupVolumeTagged);

extern datamap_t g_CMaterialModifyControl_DataDescMap; // src: server.dll:0x11a9078; guess: name (the class's m_DataMap)
// src: str "material_modify_control" / "CMaterialModifyControl"; info static server.dll:0x12b64a8, schema binding server.dll:0x11a8280, data description map server.dll:0x11a9078
IMPLEMENT_ENTITY_CLASS_INFO(CMaterialModifyControl, CBaseEntity, "material_modify_control", "CMaterialModifyControl",
                            &SchemaClassBindingStorage<CMaterialModifyControl>::s_Binding, &g_CMaterialModifyControl_DataDescMap);
// src: server.dll:0x075b50 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ffda0
DECLARE_ENTITY_CLASS(CMaterialModifyControl);
IMPLEMENT_ENTITY_CLASS(CMaterialModifyControl, CBaseEntity);

extern datamap_t g_CFuncCombineBarrier_DataDescMap; // src: server.dll:0x11bf278; guess: name (the class's m_DataMap)
// src: str "func_combine_barrier" / "CFuncCombineBarrier"; info static server.dll:0x12b8b10, schema binding server.dll:0x11bfa00, data description map server.dll:0x11bf278
IMPLEMENT_ENTITY_CLASS_INFO(CFuncCombineBarrier, CFuncBrush, "func_combine_barrier", "CFuncCombineBarrier",
                            &SchemaClassBindingStorage<CFuncCombineBarrier>::s_Binding, &g_CFuncCombineBarrier_DataDescMap);
// src: server.dll:0x075fd0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1300030
DECLARE_ENTITY_CLASS(CFuncCombineBarrier);
IMPLEMENT_ENTITY_CLASS(CFuncCombineBarrier, CBaseModelEntity);

extern datamap_t g_CFuncElectrifiedVolume_DataDescMap; // src: server.dll:0x11bef28; guess: name (the class's m_DataMap)
// src: str "func_electrified_volume" / "CFuncElectrifiedVolume"; info static server.dll:0x12b8ad8, schema binding server.dll:0x11bfae0, data description map server.dll:0x11bef28
IMPLEMENT_ENTITY_CLASS_INFO(CFuncElectrifiedVolume, CFuncBrush, "func_electrified_volume", "CFuncElectrifiedVolume",
                            &SchemaClassBindingStorage<CFuncElectrifiedVolume>::s_Binding, &g_CFuncElectrifiedVolume_DataDescMap);
// src: server.dll:0x076220 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1300170
DECLARE_ENTITY_CLASS(CFuncElectrifiedVolume);
IMPLEMENT_ENTITY_CLASS(CFuncElectrifiedVolume, CBaseModelEntity);

extern datamap_t g_CPhysThruster_DataDescMap; // src: server.dll:0x11bd670; guess: name (the class's m_DataMap)
// src: str "phys_thruster" / "CPhysThruster"; info static server.dll:0x12b89b8, schema binding server.dll:0x11bfca0, data description map server.dll:0x11bd670
IMPLEMENT_ENTITY_CLASS_INFO(CPhysThruster, CPhysForce, "phys_thruster", "CPhysThruster",
                            &SchemaClassBindingStorage<CPhysThruster>::s_Binding, &g_CPhysThruster_DataDescMap);
// src: server.dll:0x078060 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1300750
DECLARE_ENTITY_CLASS(CPhysThruster);
IMPLEMENT_ENTITY_CLASS(CPhysThruster, CBaseEntity);

extern datamap_t g_CPhysTorque_DataDescMap; // src: server.dll:0x11bd158; guess: name (the class's m_DataMap)
// src: str "phys_torque" / "CPhysTorque"; info static server.dll:0x12b8980, schema binding server.dll:0x11bfd10, data description map server.dll:0x11bd158
IMPLEMENT_ENTITY_CLASS_INFO(CPhysTorque, CPhysForce, "phys_torque", "CPhysTorque",
                            &SchemaClassBindingStorage<CPhysTorque>::s_Binding, &g_CPhysTorque_DataDescMap);
// src: server.dll:0x0782b0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1300870
DECLARE_ENTITY_CLASS(CPhysTorque);
IMPLEMENT_ENTITY_CLASS(CPhysTorque, CBaseEntity);

extern datamap_t g_CPhysMotor_DataDescMap; // src: server.dll:0x11bcac8; guess: name (the class's m_DataMap)
// src: str "phys_motor" / "CPhysMotor"; info static server.dll:0x12b8948, schema binding server.dll:0x11bfd80, data description map server.dll:0x11bcac8
IMPLEMENT_ENTITY_CLASS_INFO(CPhysMotor, CLogicalEntity, "phys_motor", "CPhysMotor",
                            &SchemaClassBindingStorage<CPhysMotor>::s_Binding, &g_CPhysMotor_DataDescMap);
// src: server.dll:0x078500 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1300990
DECLARE_ENTITY_CLASS(CPhysMotor);
IMPLEMENT_ENTITY_CLASS(CPhysMotor, CBaseEntity);

extern datamap_t g_CConstraintAnchor_DataDescMap; // src: server.dll:0x11bbda0; guess: name (the class's m_DataMap)
// src: str "info_constraint_anchor" / "CConstraintAnchor"; info static server.dll:0x12b88a0, schema binding server.dll:0x11bfe60, data description map server.dll:0x11bbda0
IMPLEMENT_ENTITY_CLASS_INFO(CConstraintAnchor, CBaseAnimating, "info_constraint_anchor", "CConstraintAnchor",
                            &SchemaClassBindingStorage<CConstraintAnchor>::s_Binding, &g_CConstraintAnchor_DataDescMap);
// src: server.dll:0x079010 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1300bd0
DECLARE_ENTITY_CLASS(CConstraintAnchor);
IMPLEMENT_ENTITY_CLASS(CConstraintAnchor, CBaseAnimating);

extern datamap_t g_CPhysicsEntitySolver_DataDescMap; // src: server.dll:0x11b66f8; guess: name (the class's m_DataMap)
// src: str "physics_entity_solver" / "CPhysicsEntitySolver"; info static server.dll:0x12b85f0, schema binding server.dll:0x11c0330, data description map server.dll:0x11b66f8
IMPLEMENT_ENTITY_CLASS_INFO(CPhysicsEntitySolver, CLogicalEntity, "physics_entity_solver", "CPhysicsEntitySolver",
                            &SchemaClassBindingStorage<CPhysicsEntitySolver>::s_Binding, &g_CPhysicsEntitySolver_DataDescMap);
// src: server.dll:0x079d60 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1301840
DECLARE_ENTITY_CLASS(CPhysicsEntitySolver);
IMPLEMENT_ENTITY_CLASS(CPhysicsEntitySolver, CBaseEntity);

extern datamap_t g_CPhysicsSpring_DataDescMap; // src: server.dll:0x11cbb38; guess: name (the class's m_DataMap)
// src: str "phys_spring" / "CPhysicsSpring"; info static server.dll:0x12b95b0, schema binding server.dll:0x11c0480, data description map server.dll:0x11cbb38
IMPLEMENT_ENTITY_CLASS_INFO(CPhysicsSpring, CBaseEntity, "phys_spring", "CPhysicsSpring",
                            &SchemaClassBindingStorage<CPhysicsSpring>::s_Binding, &g_CPhysicsSpring_DataDescMap);
// src: server.dll:0x07aa90 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1301c40
DECLARE_ENTITY_CLASS(CPhysicsSpring);
IMPLEMENT_ENTITY_CLASS(CPhysicsSpring, CBaseEntity);

extern datamap_t g_CPhysConvert_DataDescMap; // src: server.dll:0x11caa50; guess: name (the class's m_DataMap)
// src: str "phys_convert" / "CPhysConvert"; info static server.dll:0x12b9540, schema binding server.dll:0x11c05d0, data description map server.dll:0x11caa50
IMPLEMENT_ENTITY_CLASS_INFO(CPhysConvert, CLogicalEntity, "phys_convert", "CPhysConvert",
                            &SchemaClassBindingStorage<CPhysConvert>::s_Binding, &g_CPhysConvert_DataDescMap);
// src: server.dll:0x07ad80 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1301fd0
DECLARE_ENTITY_CLASS(CPhysConvert);
IMPLEMENT_ENTITY_CLASS(CPhysConvert, CBaseEntity);

extern datamap_t g_CRevertSaved_DataDescMap; // src: server.dll:0x11c47e0; guess: name (the class's m_DataMap)
// src: str "player_loadsaved" / "CRevertSaved"; info static server.dll:0x12b8f00, schema binding server.dll:0x11c0720, data description map server.dll:0x11c47e0
IMPLEMENT_ENTITY_CLASS_INFO(CRevertSaved, CModelPointEntity, "player_loadsaved", "CRevertSaved",
                            &SchemaClassBindingStorage<CRevertSaved>::s_Binding, &g_CRevertSaved_DataDescMap);
// src: server.dll:0x07bcc0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x13024e0
DECLARE_ENTITY_CLASS(CRevertSaved);
IMPLEMENT_ENTITY_CLASS(CRevertSaved, CBaseModelEntity);

extern datamap_t g_CPointEntityFinder_DataDescMap; // src: server.dll:0x11c2fd8; guess: name (the class's m_DataMap)
// src: str "point_entity_finder" / "CPointEntityFinder"; info static server.dll:0x12b8de8, schema binding server.dll:0x11c0870, data description map server.dll:0x11c2fd8
IMPLEMENT_ENTITY_CLASS_INFO(CPointEntityFinder, CBaseEntity, "point_entity_finder", "CPointEntityFinder",
                            &SchemaClassBindingStorage<CPointEntityFinder>::s_Binding, &g_CPointEntityFinder_DataDescMap);
// src: server.dll:0x07c410 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1302760
DECLARE_ENTITY_CLASS(CPointEntityFinder);
IMPLEMENT_ENTITY_CLASS(CPointEntityFinder, CBaseEntity);

extern datamap_t g_CPointHMDAnchor_DataDescMap; // src: server.dll:0x11c2f50; guess: name (the class's m_DataMap)
// src: str "point_hmd_anchor" / "CPointHMDAnchor"; info static server.dll:0x12b8da8, schema binding server.dll:0x11c2cc0, data description map server.dll:0x11c2f50
IMPLEMENT_ENTITY_CLASS_INFO(CPointHMDAnchor, CBaseEntity, "point_hmd_anchor", "CPointHMDAnchor",
                            &SchemaClassBindingStorage<CPointHMDAnchor>::s_Binding, &g_CPointHMDAnchor_DataDescMap);
// src: server.dll:0x07c8c0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12b8c90
DECLARE_ENTITY_CLASS(CPointHMDAnchor);
IMPLEMENT_ENTITY_CLASS(CPointHMDAnchor, CBaseEntity);

extern datamap_t g_CPointPlayerMoveConstraint_DataDescMap; // src: server.dll:0x11c2750; guess: name (the class's m_DataMap)
// src: str "point_playermoveconstraint" / "CPointPlayerMoveConstraint"; info static server.dll:0x12b8ba8, schema binding server.dll:0x11c0950, data description map server.dll:0x11c2750
IMPLEMENT_ENTITY_CLASS_INFO(CPointPlayerMoveConstraint, CBaseEntity, "point_playermoveconstraint", "CPointPlayerMoveConstraint",
                            &SchemaClassBindingStorage<CPointPlayerMoveConstraint>::s_Binding, &g_CPointPlayerMoveConstraint_DataDescMap);
// src: server.dll:0x07cc00 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x13029e0
DECLARE_ENTITY_CLASS(CPointPlayerMoveConstraint);
IMPLEMENT_ENTITY_CLASS(CPointPlayerMoveConstraint, CBaseEntity);

extern datamap_t g_CPointSpotlight_DataDescMap; // src: server.dll:0x11c2570; guess: name (the class's m_DataMap)
// src: str "point_spotlight" / "CPointSpotlight"; info static server.dll:0x12b8b70, schema binding server.dll:0x11c09c0, data description map server.dll:0x11c2570
IMPLEMENT_ENTITY_CLASS_INFO(CPointSpotlight, CModelPointEntity, "point_spotlight", "CPointSpotlight",
                            &SchemaClassBindingStorage<CPointSpotlight>::s_Binding, &g_CPointSpotlight_DataDescMap);
// src: server.dll:0x07d0d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1302b30
DECLARE_ENTITY_CLASS(CPointSpotlight);
IMPLEMENT_ENTITY_CLASS(CPointSpotlight, CBaseModelEntity);

extern datamap_t g_CPointWorldText_DataDescMap; // src: server.dll:0x11d3dd8; guess: name (the class's m_DataMap)
// src: str "point_worldtext" / "CPointWorldText"; info static server.dll:0x12ba228, schema binding server.dll:0x11cc4a0, data description map server.dll:0x11d3dd8
IMPLEMENT_ENTITY_CLASS_INFO(CPointWorldText, CModelPointEntity, "point_worldtext", "CPointWorldText",
                            &SchemaClassBindingStorage<CPointWorldText>::s_Binding, &g_CPointWorldText_DataDescMap);
// src: server.dll:0x07d5d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12ba110
DECLARE_ENTITY_CLASS(CPointWorldText);
IMPLEMENT_ENTITY_CLASS(CPointWorldText, CPointWorldText);

extern datamap_t g_CEnableMotionFixup_DataDescMap; // src: server.dll:0x11cdf88; guess: name (the class's m_DataMap)
// src: str "point_enable_motion_fixup" / "CEnableMotionFixup"; info static server.dll:0x12b9c88, schema binding server.dll:0x11cc6d0, data description map server.dll:0x11cdf88
IMPLEMENT_ENTITY_CLASS_INFO(CEnableMotionFixup, CBaseEntity, "point_enable_motion_fixup", "CEnableMotionFixup",
                            &SchemaClassBindingStorage<CEnableMotionFixup>::s_Binding, &g_CEnableMotionFixup_DataDescMap);
// src: server.dll:0x07f100 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1303390
DECLARE_ENTITY_CLASS(CEnableMotionFixup);
IMPLEMENT_ENTITY_CLASS(CEnableMotionFixup, CBaseEntity);

extern datamap_t g_CFuncPropRespawnZone_DataDescMap; // src: server.dll:0x11cde00; guess: name (the class's m_DataMap)
// src: str "func_proprrespawnzone" / "CFuncPropRespawnZone"; info static server.dll:0x12b9828, schema binding server.dll:0x11cc890, data description map server.dll:0x11cde00
IMPLEMENT_ENTITY_CLASS_INFO(CFuncPropRespawnZone, CBaseEntity, "func_proprrespawnzone", "CFuncPropRespawnZone",
                            &SchemaClassBindingStorage<CFuncPropRespawnZone>::s_Binding, &g_CFuncPropRespawnZone_DataDescMap);
// src: server.dll:0x07f480 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1303960
DECLARE_ENTITY_CLASS(CFuncPropRespawnZone);
IMPLEMENT_ENTITY_CLASS(CFuncPropRespawnZone, CBaseEntity);

extern datamap_t g_CRagdollManager_DataDescMap; // src: server.dll:0x11cdbd8; guess: name (the class's m_DataMap)
// src: str "game_ragdoll_manager" / "CRagdollManager"; info static server.dll:0x12b96a0, schema binding server.dll:0x11cc900, data description map server.dll:0x11cdbd8
IMPLEMENT_ENTITY_CLASS_INFO(CRagdollManager, CBaseEntity, "game_ragdoll_manager", "CRagdollManager",
                            &SchemaClassBindingStorage<CRagdollManager>::s_Binding, &g_CRagdollManager_DataDescMap);
// src: server.dll:0x07fc10 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1303a80
DECLARE_ENTITY_CLASS(CRagdollManager);
IMPLEMENT_ENTITY_CLASS(CRagdollManager, CBaseEntity);

extern datamap_t g_CInstancedSceneEntity_DataDescMap; // src: server.dll:0x11de598; guess: name (the class's m_DataMap)
// src: str "instanced_scripted_scene" / "CInstancedSceneEntity"; info static server.dll:0x12bb048, schema binding server.dll:0x11d64f0, data description map server.dll:0x11de598
IMPLEMENT_ENTITY_CLASS_INFO(CInstancedSceneEntity, CSceneEntity, "instanced_scripted_scene", "CInstancedSceneEntity",
                            &SchemaClassBindingStorage<CInstancedSceneEntity>::s_Binding, &g_CInstancedSceneEntity_DataDescMap);
// src: server.dll:0x0807c0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1304120
DECLARE_ENTITY_CLASS(CInstancedSceneEntity);
IMPLEMENT_ENTITY_CLASS(CInstancedSceneEntity, CSceneEntity);

extern datamap_t g_CSceneListManager_DataDescMap; // src: server.dll:0x11de8a8; guess: name (the class's m_DataMap)
// src: str "logic_scene_list_manager" / "CSceneListManager"; info static server.dll:0x12bbda0, schema binding server.dll:0x11d63a0, data description map server.dll:0x11de8a8
IMPLEMENT_ENTITY_CLASS_INFO(CSceneListManager, CLogicalEntity, "logic_scene_list_manager", "CSceneListManager",
                            &SchemaClassBindingStorage<CSceneListManager>::s_Binding, &g_CSceneListManager_DataDescMap);
// src: server.dll:0x080a10 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1303d10
DECLARE_ENTITY_CLASS(CSceneListManager);
IMPLEMENT_ENTITY_CLASS(CSceneListManager, CBaseEntity);

extern datamap_t g_CShadowControl_DataDescMap; // src: server.dll:0x11dd3a8; guess: name (the class's m_DataMap)
// src: str "shadow_control" / "CShadowControl"; info static server.dll:0x12bafa0, schema binding server.dll:0x11d6560, data description map server.dll:0x11dd3a8
IMPLEMENT_ENTITY_CLASS_INFO(CShadowControl, CBaseEntity, "shadow_control", "CShadowControl",
                            &SchemaClassBindingStorage<CShadowControl>::s_Binding, &g_CShadowControl_DataDescMap);
// src: server.dll:0x0811d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1304250
DECLARE_ENTITY_CLASS(CShadowControl);
IMPLEMENT_ENTITY_CLASS(CShadowControl, CBaseEntity);

extern datamap_t g_CSoundOpvarSetEntity_DataDescMap; // src: server.dll:0x11db630; guess: name (the class's m_DataMap)
// src: str "snd_opvar_set" / "CSoundOpvarSetEntity"; info static server.dll:0x12baf60, schema binding server.dll:0x11d65d0, data description map server.dll:0x11db630
IMPLEMENT_ENTITY_CLASS_INFO(CSoundOpvarSetEntity, CBaseEntity, "snd_opvar_set", "CSoundOpvarSetEntity",
                            &SchemaClassBindingStorage<CSoundOpvarSetEntity>::s_Binding, &g_CSoundOpvarSetEntity_DataDescMap);
// src: server.dll:0x081b70 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x13043d0
DECLARE_ENTITY_CLASS(CSoundOpvarSetEntity);
IMPLEMENT_ENTITY_CLASS(CSoundOpvarSetEntity, CBaseEntity);

extern datamap_t g_CSoundOpvarSetOBBEntity_DataDescMap; // src: server.dll:0x11da610; guess: name (the class's m_DataMap)
// src: str "snd_opvar_set_obb" / "CSoundOpvarSetOBBEntity"; info static server.dll:0x12baeb8, schema binding server.dll:0x11d6720, data description map server.dll:0x11da610
IMPLEMENT_ENTITY_CLASS_INFO(CSoundOpvarSetOBBEntity, CSoundOpvarSetAABBEntity, "snd_opvar_set_obb", "CSoundOpvarSetOBBEntity",
                            &SchemaClassBindingStorage<CSoundOpvarSetOBBEntity>::s_Binding, &g_CSoundOpvarSetOBBEntity_DataDescMap);
// src: server.dll:0x0825b0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1304770
DECLARE_ENTITY_CLASS(CSoundOpvarSetOBBEntity);
IMPLEMENT_ENTITY_CLASS(CSoundOpvarSetOBBEntity, CBaseEntity);

extern datamap_t g_CSoundStackSave_DataDescMap; // src: server.dll:0x11d8390; guess: name (the class's m_DataMap)
// src: str "snd_stack_save" / "CSoundStackSave"; info static server.dll:0x12ba8e8, schema binding server.dll:0x11d6870, data description map server.dll:0x11d8390
IMPLEMENT_ENTITY_CLASS_INFO(CSoundStackSave, CLogicalEntity, "snd_stack_save", "CSoundStackSave",
                            &SchemaClassBindingStorage<CSoundStackSave>::s_Binding, &g_CSoundStackSave_DataDescMap);
// src: server.dll:0x083770 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1304a10
DECLARE_ENTITY_CLASS(CSoundStackSave);
IMPLEMENT_ENTITY_CLASS(CSoundStackSave, CBaseEntity);

extern datamap_t g_CSoundEventEntity_DataDescMap; // src: server.dll:0x11d8358; guess: name (the class's m_DataMap)
// src: str "point_soundevent" / "CSoundEventEntity"; info static server.dll:0x12ba8b0, schema binding server.dll:0x11d68e0, data description map server.dll:0x11d8358
IMPLEMENT_ENTITY_CLASS_INFO(CSoundEventEntity, CBaseEntity, "point_soundevent", "CSoundEventEntity",
                            &SchemaClassBindingStorage<CSoundEventEntity>::s_Binding, &g_CSoundEventEntity_DataDescMap);
// src: server.dll:0x0839c0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1304b30
DECLARE_ENTITY_CLASS(CSoundEventEntity);
IMPLEMENT_ENTITY_CLASS(CSoundEventEntity, CBaseEntity);

extern datamap_t g_CSoundEventParameter_DataDescMap; // src: server.dll:0x11d7918; guess: name (the class's m_DataMap)
// src: str "snd_event_param" / "CSoundEventParameter"; info static server.dll:0x12ba840, schema binding server.dll:0x11d6a30, data description map server.dll:0x11d7918
IMPLEMENT_ENTITY_CLASS_INFO(CSoundEventParameter, CBaseEntity, "snd_event_param", "CSoundEventParameter",
                            &SchemaClassBindingStorage<CSoundEventParameter>::s_Binding, &g_CSoundEventParameter_DataDescMap);
// src: server.dll:0x083ca0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1304e90
DECLARE_ENTITY_CLASS(CSoundEventParameter);
IMPLEMENT_ENTITY_CLASS(CSoundEventParameter, CBaseEntity);

extern datamap_t g_CNullEntity_DataDescMap; // src: server.dll:0x11e8848; guess: name (the class's m_DataMap)
// src: str "info_null" / "CNullEntity"; info static server.dll:0x12bd4e8, schema binding server.dll:0x11e15f0, data description map server.dll:0x11e8848
IMPLEMENT_ENTITY_CLASS_INFO(CNullEntity, CBaseEntity, "info_null", "CNullEntity",
                            &SchemaClassBindingStorage<CNullEntity>::s_Binding, &g_CNullEntity_DataDescMap);
// src: server.dll:0x084820 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1305600
DECLARE_ENTITY_CLASS(CNullEntity);
IMPLEMENT_ENTITY_CLASS(CNullEntity, CBaseEntity);

extern datamap_t g_CScriptTriggerHurt_DataDescMap; // src: server.dll:0x11e6c30; guess: name (the class's m_DataMap)
// src: str "script_trigger_hurt" / "CScriptTriggerHurt"; info static server.dll:0x12bcb90, schema binding server.dll:0x11e16d0, data description map server.dll:0x11e6c30
IMPLEMENT_ENTITY_CLASS_INFO(CScriptTriggerHurt, CTriggerHurt, "script_trigger_hurt", "CScriptTriggerHurt",
                            &SchemaClassBindingStorage<CScriptTriggerHurt>::s_Binding, &g_CScriptTriggerHurt_DataDescMap);
// src: server.dll:0x0866d0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1305b10
DECLARE_ENTITY_CLASS(CScriptTriggerHurt);
IMPLEMENT_ENTITY_CLASS(CScriptTriggerHurt, CBaseTrigger);

extern datamap_t g_CScriptTriggerMultiple_DataDescMap; // src: server.dll:0x11e6bc0; guess: name (the class's m_DataMap)
// src: str "script_trigger_multiple" / "CScriptTriggerMultiple"; info static server.dll:0x12bcb20, schema binding server.dll:0x11e1890, data description map server.dll:0x11e6bc0
IMPLEMENT_ENTITY_CLASS_INFO(CScriptTriggerMultiple, CTriggerMultiple, "script_trigger_multiple", "CScriptTriggerMultiple",
                            &SchemaClassBindingStorage<CScriptTriggerMultiple>::s_Binding, &g_CScriptTriggerMultiple_DataDescMap);
// src: server.dll:0x086920 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1305c40
DECLARE_ENTITY_CLASS(CScriptTriggerMultiple);
IMPLEMENT_ENTITY_CLASS(CScriptTriggerMultiple, CBaseTrigger);

extern datamap_t g_CScriptTriggerPush_DataDescMap; // src: server.dll:0x11e57c0; guess: name (the class's m_DataMap)
// src: str "script_trigger_push" / "CScriptTriggerPush"; info static server.dll:0x12bc7e8, schema binding server.dll:0x11e1b30, data description map server.dll:0x11e57c0
IMPLEMENT_ENTITY_CLASS_INFO(CScriptTriggerPush, CTriggerPush, "script_trigger_push", "CScriptTriggerPush",
                            &SchemaClassBindingStorage<CScriptTriggerPush>::s_Binding, &g_CScriptTriggerPush_DataDescMap);
// src: server.dll:0x086fe0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1306320
DECLARE_ENTITY_CLASS(CScriptTriggerPush);
IMPLEMENT_ENTITY_CLASS(CScriptTriggerPush, CBaseTrigger);

extern datamap_t g_CAI_ChangeTarget_DataDescMap; // src: server.dll:0x11e5300; guess: name (the class's m_DataMap)
// src: str "ai_changetarget" / "CAI_ChangeTarget"; info static server.dll:0x12bc6d0, schema binding server.dll:0x11e1c80, data description map server.dll:0x11e5300
IMPLEMENT_ENTITY_CLASS_INFO(CAI_ChangeTarget, CBaseEntity, "ai_changetarget", "CAI_ChangeTarget",
                            &SchemaClassBindingStorage<CAI_ChangeTarget>::s_Binding, &g_CAI_ChangeTarget_DataDescMap);
// src: server.dll:0x0872e0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x13068c0
DECLARE_ENTITY_CLASS(CAI_ChangeTarget);
IMPLEMENT_ENTITY_CLASS(CAI_ChangeTarget, CBaseEntity);

extern datamap_t g_CAI_ChangeHintGroup_DataDescMap; // src: server.dll:0x11e4fb0; guess: name (the class's m_DataMap)
// src: str "ai_changehintgroup" / "CAI_ChangeHintGroup"; info static server.dll:0x12bc588, schema binding server.dll:0x11e1ba0, data description map server.dll:0x11e4fb0
IMPLEMENT_ENTITY_CLASS_INFO(CAI_ChangeHintGroup, CBaseEntity, "ai_changehintgroup", "CAI_ChangeHintGroup",
                            &SchemaClassBindingStorage<CAI_ChangeHintGroup>::s_Binding, &g_CAI_ChangeHintGroup_DataDescMap);
// src: server.dll:0x087530 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x13069e0
DECLARE_ENTITY_CLASS(CAI_ChangeHintGroup);
IMPLEMENT_ENTITY_CLASS(CAI_ChangeHintGroup, CBaseEntity);

extern datamap_t g_CTriggerImpact_DataDescMap; // src: server.dll:0x11e4028; guess: name (the class's m_DataMap)
// src: str "trigger_impact" / "CTriggerImpact"; info static server.dll:0x12bc1d0, schema binding server.dll:0x11e1d60, data description map server.dll:0x11e4028
IMPLEMENT_ENTITY_CLASS_INFO(CTriggerImpact, CTriggerMultiple, "trigger_impact", "CTriggerImpact",
                            &SchemaClassBindingStorage<CTriggerImpact>::s_Binding, &g_CTriggerImpact_DataDescMap);
// src: server.dll:0x0877f0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1306d60
DECLARE_ENTITY_CLASS(CTriggerImpact);
IMPLEMENT_ENTITY_CLASS(CTriggerImpact, CBaseTrigger);

extern datamap_t g_CEconEntity_DataDescMap; // src: server.dll:0x11eb2b8; guess: name (the class's m_DataMap)
// src: str "CEconEntity" (no designer name); info static server.dll:0x12bd890, schema binding server.dll:0x11eb060, data description map server.dll:0x11eb2b8
IMPLEMENT_ENTITY_CLASS_INFO(CEconEntity, CBaseFlex, nullptr, "CEconEntity",
                            &SchemaClassBindingStorage<CEconEntity>::s_Binding, &g_CEconEntity_DataDescMap);
// src: server.dll:0x088020 (580 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12bd8d0
DECLARE_ENTITY_CLASS(CEconEntity);
IMPLEMENT_ENTITY_CLASS(CEconEntity, CBaseFlex);

extern datamap_t g_CTFWearableItem_DataDescMap; // src: server.dll:0x11ebb90; guess: name (the class's m_DataMap)
// src: str "CTFWearableItem" (no designer name); info static server.dll:0x12bdad0, schema binding server.dll:0x11eba90, data description map server.dll:0x11ebb90
IMPLEMENT_ENTITY_CLASS_INFO(CTFWearableItem, CEconWearable, nullptr, "CTFWearableItem",
                            &SchemaClassBindingStorage<CTFWearableItem>::s_Binding, &g_CTFWearableItem_DataDescMap);
// src: server.dll:0x08a500 (580 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x12bdb10
DECLARE_ENTITY_CLASS(CTFWearableItem);
IMPLEMENT_ENTITY_CLASS(CTFWearableItem, CBaseFlex);

extern datamap_t g_CScriptNavBlocker_DataDescMap; // src: server.dll:0x11ec270; guess: name (the class's m_DataMap)
// src: str "script_nav_blocker" / "CScriptNavBlocker"; info static server.dll:0x12bdf10, schema binding server.dll:0x11ec050, data description map server.dll:0x11ec270
IMPLEMENT_ENTITY_CLASS_INFO(CScriptNavBlocker, CFuncNavBlocker, "script_nav_blocker", "CScriptNavBlocker",
                            &SchemaClassBindingStorage<CScriptNavBlocker>::s_Binding, &g_CScriptNavBlocker_DataDescMap);
// src: server.dll:0x08dbf0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1309530
DECLARE_ENTITY_CLASS(CScriptNavBlocker);
IMPLEMENT_ENTITY_CLASS(CScriptNavBlocker, CBaseModelEntity);

extern datamap_t g_CInfoSpawnGroupLoadUnload_DataDescMap; // src: server.dll:0x11ecae0; guess: name (the class's m_DataMap)
// src: str "info_spawngroup_load_unload" / "CInfoSpawnGroupLoadUnload"; info static server.dll:0x12be1b8, schema binding server.dll:0x11ec8c0, data description map server.dll:0x11ecae0
IMPLEMENT_ENTITY_CLASS_INFO(CInfoSpawnGroupLoadUnload, CLogicalEntity, "info_spawngroup_load_unload", "CInfoSpawnGroupLoadUnload",
                            &SchemaClassBindingStorage<CInfoSpawnGroupLoadUnload>::s_Binding, &g_CInfoSpawnGroupLoadUnload_DataDescMap);
// src: server.dll:0x091bb0 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x1309d90
DECLARE_ENTITY_CLASS(CInfoSpawnGroupLoadUnload);
IMPLEMENT_ENTITY_CLASS(CInfoSpawnGroupLoadUnload, CBaseEntity);

extern datamap_t g_CDevtestHierarchy2_DataDescMap; // src: server.dll:0x11ed7f0; guess: name (the class's m_DataMap)
// src: str "devtest_hierarchy2" / "CDevtestHierarchy2"; info static server.dll:0x12be308, schema binding server.dll:0x11ed770, data description map server.dll:0x11ed7f0
IMPLEMENT_ENTITY_CLASS_INFO(CDevtestHierarchy2, CBaseAnimating, "devtest_hierarchy2", "CDevtestHierarchy2",
                            &SchemaClassBindingStorage<CDevtestHierarchy2>::s_Binding, &g_CDevtestHierarchy2_DataDescMap);
// src: server.dll:0x091f10 (587 B): initialiser of the cache pointer, getter expanded in it; class static server.dll:0x130a110
DECLARE_ENTITY_CLASS(CDevtestHierarchy2);
IMPLEMENT_ENTITY_CLASS(CDevtestHierarchy2, CBaseAnimating);

extern datamap_t g_CDAC_Ability_Slark_Pounce_DataDescMap; // src: server.dll:0x1143bc8; guess: name (the class's m_DataMap)
// src: str "slark_pounce" / "CDAC_Ability_Slark_Pounce"; info static server.dll:0x129ff58, schema binding server.dll:0x1143c10, data description map server.dll:0x1143bc8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Slark_Pounce, CDAC_Ability, "slark_pounce", "CDAC_Ability_Slark_Pounce",
                            &SchemaClassBindingStorage<CDAC_Ability_Slark_Pounce>::s_Binding, &g_CDAC_Ability_Slark_Pounce_DataDescMap);
// src: server.dll:0x0d16d0 (695 B): getter; cache pointer server.dll:0x126f778, initialiser server.dll:0x0109d0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Slark_Pounce);
ENTITY_CLASS_GETTER(CDAC_Ability_Slark_Pounce, CBaseEntity)

extern datamap_t g_CDAC_Ability_Slark_Essence_Shift_DataDescMap; // src: server.dll:0x1143b80; guess: name (the class's m_DataMap)
// src: str "slark_essence_shift" / "CDAC_Ability_Slark_Essence_Shift"; info static server.dll:0x129ff20, schema binding server.dll:0x1143c80, data description map server.dll:0x1143b80
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Slark_Essence_Shift, CDAC_Ability, "slark_essence_shift", "CDAC_Ability_Slark_Essence_Shift",
                            &SchemaClassBindingStorage<CDAC_Ability_Slark_Essence_Shift>::s_Binding, &g_CDAC_Ability_Slark_Essence_Shift_DataDescMap);
// src: server.dll:0x0d1a50 (695 B): getter; cache pointer server.dll:0x126f808, initialiser server.dll:0x010a20 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Slark_Essence_Shift);
ENTITY_CLASS_GETTER(CDAC_Ability_Slark_Essence_Shift, CBaseEntity)

extern datamap_t g_CDAC_TemplarAssassin_Refraction_DataDescMap; // src: server.dll:0x1143b38; guess: name (the class's m_DataMap)
// src: str "templar_assassin_refraction" / "CDAC_TemplarAssassin_Refraction"; info static server.dll:0x129fee8, schema binding server.dll:0x1143cf0, data description map server.dll:0x1143b38
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_TemplarAssassin_Refraction, CDAC_Ability, "templar_assassin_refraction", "CDAC_TemplarAssassin_Refraction",
                            &SchemaClassBindingStorage<CDAC_TemplarAssassin_Refraction>::s_Binding, &g_CDAC_TemplarAssassin_Refraction_DataDescMap);
// src: server.dll:0x0d23a0 (695 B): getter; cache pointer server.dll:0x126f898, initialiser server.dll:0x010a70 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_TemplarAssassin_Refraction);
ENTITY_CLASS_GETTER(CDAC_TemplarAssassin_Refraction, CBaseEntity)

extern datamap_t g_CDAC_Ability_TemplarAssassin_Meld_DataDescMap; // src: server.dll:0x1143ad0; guess: name (the class's m_DataMap)
// src: str "templar_assassin_meld" / "CDAC_Ability_TemplarAssassin_Meld"; info static server.dll:0x129feb0, schema binding server.dll:0x1143d60, data description map server.dll:0x1143ad0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_TemplarAssassin_Meld, CDAC_Ability, "templar_assassin_meld", "CDAC_Ability_TemplarAssassin_Meld",
                            &SchemaClassBindingStorage<CDAC_Ability_TemplarAssassin_Meld>::s_Binding, &g_CDAC_Ability_TemplarAssassin_Meld_DataDescMap);
// src: server.dll:0x0d3d60 (695 B): getter; cache pointer server.dll:0x126f928, initialiser server.dll:0x010ac0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_TemplarAssassin_Meld);
ENTITY_CLASS_GETTER(CDAC_Ability_TemplarAssassin_Meld, CBaseEntity)

extern datamap_t g_CDAC_Ability_Enchantress_NaturesAttendants_DataDescMap; // src: server.dll:0x1143a88; guess: name (the class's m_DataMap)
// src: str "enchantress_natures_attendants" / "CDAC_Ability_Enchantress_NaturesAttendants"; info static server.dll:0x129fe78, schema binding server.dll:0x1143dd0, data description map server.dll:0x1143a88
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Enchantress_NaturesAttendants, CDAC_Ability, "enchantress_natures_attendants", "CDAC_Ability_Enchantress_NaturesAttendants",
                            &SchemaClassBindingStorage<CDAC_Ability_Enchantress_NaturesAttendants>::s_Binding, &g_CDAC_Ability_Enchantress_NaturesAttendants_DataDescMap);
// src: server.dll:0x0d4be0 (695 B): getter; cache pointer server.dll:0x126f9b8, initialiser server.dll:0x010b10 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Enchantress_NaturesAttendants);
ENTITY_CLASS_GETTER(CDAC_Ability_Enchantress_NaturesAttendants, CBaseEntity)

extern datamap_t g_CDAC_Ability_Gyrocopter_Call_Down_DataDescMap; // src: server.dll:0x1143a40; guess: name (the class's m_DataMap)
// src: str "gyrocopter_call_down" / "CDAC_Ability_Gyrocopter_Call_Down"; info static server.dll:0x129fe40, schema binding server.dll:0x1143e40, data description map server.dll:0x1143a40
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Gyrocopter_Call_Down, CDAC_Ability, "gyrocopter_call_down", "CDAC_Ability_Gyrocopter_Call_Down",
                            &SchemaClassBindingStorage<CDAC_Ability_Gyrocopter_Call_Down>::s_Binding, &g_CDAC_Ability_Gyrocopter_Call_Down_DataDescMap);
// src: server.dll:0x0d6230 (695 B): getter; cache pointer server.dll:0x126fa48, initialiser server.dll:0x010b60 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Gyrocopter_Call_Down);
ENTITY_CLASS_GETTER(CDAC_Ability_Gyrocopter_Call_Down, CBaseEntity)

extern datamap_t g_CDAC_Ability_Batrider_StickyNapalm_DataDescMap; // src: server.dll:0x11439f8; guess: name (the class's m_DataMap)
// src: str "batrider_sticky_napalm" / "CDAC_Ability_Batrider_StickyNapalm"; info static server.dll:0x129fe08, schema binding server.dll:0x1143eb0, data description map server.dll:0x11439f8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Batrider_StickyNapalm, CDAC_Ability, "batrider_sticky_napalm", "CDAC_Ability_Batrider_StickyNapalm",
                            &SchemaClassBindingStorage<CDAC_Ability_Batrider_StickyNapalm>::s_Binding, &g_CDAC_Ability_Batrider_StickyNapalm_DataDescMap);
// src: server.dll:0x0d84f0 (695 B): getter; cache pointer server.dll:0x126fad8, initialiser server.dll:0x010bb0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Batrider_StickyNapalm);
ENTITY_CLASS_GETTER(CDAC_Ability_Batrider_StickyNapalm, CBaseEntity)

extern datamap_t g_CDAC_Viper_NetherToxin_DataDescMap; // src: server.dll:0x11439b0; guess: name (the class's m_DataMap)
// src: str "viper_nethertoxin" / "CDAC_Viper_NetherToxin"; info static server.dll:0x129fdd0, schema binding server.dll:0x1143f20, data description map server.dll:0x11439b0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Viper_NetherToxin, CDAC_Ability, "viper_nethertoxin", "CDAC_Viper_NetherToxin",
                            &SchemaClassBindingStorage<CDAC_Viper_NetherToxin>::s_Binding, &g_CDAC_Viper_NetherToxin_DataDescMap);
// src: server.dll:0x0da430 (695 B): getter; cache pointer server.dll:0x126fb68, initialiser server.dll:0x010c00 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Viper_NetherToxin);
ENTITY_CLASS_GETTER(CDAC_Viper_NetherToxin, CBaseEntity)

extern datamap_t g_CDAC_Ability_Viper_ViperStrike_DataDescMap; // src: server.dll:0x1143948; guess: name (the class's m_DataMap)
// src: str "viper_viper_strike" / "CDAC_Ability_Viper_ViperStrike"; info static server.dll:0x129fd98, schema binding server.dll:0x1143f90, data description map server.dll:0x1143948
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Viper_ViperStrike, CDAC_Ability, "viper_viper_strike", "CDAC_Ability_Viper_ViperStrike",
                            &SchemaClassBindingStorage<CDAC_Ability_Viper_ViperStrike>::s_Binding, &g_CDAC_Ability_Viper_ViperStrike_DataDescMap);
// src: server.dll:0x0db560 (695 B): getter; cache pointer server.dll:0x126fbf8, initialiser server.dll:0x010c50 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Viper_ViperStrike);
ENTITY_CLASS_GETTER(CDAC_Ability_Viper_ViperStrike, CBaseEntity)

extern datamap_t g_CDAC_Ability_PhantomAssassin_CoupdeGrace_DataDescMap; // src: server.dll:0x1143900; guess: name (the class's m_DataMap)
// src: str "phantom_assassin_coup_de_grace" / "CDAC_Ability_PhantomAssassin_CoupdeGrace"; info static server.dll:0x129fd60, schema binding server.dll:0x1144000, data description map server.dll:0x1143900
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_PhantomAssassin_CoupdeGrace, CDAC_Ability, "phantom_assassin_coup_de_grace", "CDAC_Ability_PhantomAssassin_CoupdeGrace",
                            &SchemaClassBindingStorage<CDAC_Ability_PhantomAssassin_CoupdeGrace>::s_Binding, &g_CDAC_Ability_PhantomAssassin_CoupdeGrace_DataDescMap);
// src: server.dll:0x0dd190 (695 B): getter; cache pointer server.dll:0x126fc88, initialiser server.dll:0x010ca0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_PhantomAssassin_CoupdeGrace);
ENTITY_CLASS_GETTER(CDAC_Ability_PhantomAssassin_CoupdeGrace, CBaseEntity)

extern datamap_t g_CDAC_Ability_DragonKnight_BreatheFire_DataDescMap; // src: server.dll:0x1143898; guess: name (the class's m_DataMap)
// src: str "dragon_knight_breathe_fire" / "CDAC_Ability_DragonKnight_BreatheFire"; info static server.dll:0x129fd28, schema binding server.dll:0x1144070, data description map server.dll:0x1143898
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_DragonKnight_BreatheFire, CDAC_Ability, "dragon_knight_breathe_fire", "CDAC_Ability_DragonKnight_BreatheFire",
                            &SchemaClassBindingStorage<CDAC_Ability_DragonKnight_BreatheFire>::s_Binding, &g_CDAC_Ability_DragonKnight_BreatheFire_DataDescMap);
// src: server.dll:0x0ddf00 (695 B): getter; cache pointer server.dll:0x126fc90, initialiser server.dll:0x010cf0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_DragonKnight_BreatheFire);
ENTITY_CLASS_GETTER(CDAC_Ability_DragonKnight_BreatheFire, CBaseEntity)

extern datamap_t g_CDAC_Ability_DragonKnight_ElderDragonForm_DataDescMap; // src: server.dll:0x1143850; guess: name (the class's m_DataMap)
// src: str "dragon_knight_elder_dragon_form" / "CDAC_Ability_DragonKnight_ElderDragonForm"; info static server.dll:0x129fcf0, schema binding server.dll:0x11440e0, data description map server.dll:0x1143850
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_DragonKnight_ElderDragonForm, CDAC_Ability, "dragon_knight_elder_dragon_form", "CDAC_Ability_DragonKnight_ElderDragonForm",
                            &SchemaClassBindingStorage<CDAC_Ability_DragonKnight_ElderDragonForm>::s_Binding, &g_CDAC_Ability_DragonKnight_ElderDragonForm_DataDescMap);
// src: server.dll:0x0df500 (695 B): getter; cache pointer server.dll:0x126fc98, initialiser server.dll:0x010d40 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_DragonKnight_ElderDragonForm);
ENTITY_CLASS_GETTER(CDAC_Ability_DragonKnight_ElderDragonForm, CBaseEntity)

extern datamap_t g_CDAC_Ability_Morphling_Waveform_DataDescMap; // src: server.dll:0x11437a8; guess: name (the class's m_DataMap)
// src: str "morphling_waveform" / "CDAC_Ability_Morphling_Waveform"; info static server.dll:0x129fcb8, schema binding server.dll:0x1144150, data description map server.dll:0x11437a8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Morphling_Waveform, CDAC_Ability, "morphling_waveform", "CDAC_Ability_Morphling_Waveform",
                            &SchemaClassBindingStorage<CDAC_Ability_Morphling_Waveform>::s_Binding, &g_CDAC_Ability_Morphling_Waveform_DataDescMap);
// src: server.dll:0x0e1f60 (695 B): getter; cache pointer server.dll:0x126fca0, initialiser server.dll:0x010d90 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Morphling_Waveform);
ENTITY_CLASS_GETTER(CDAC_Ability_Morphling_Waveform, CBaseEntity)

extern datamap_t g_CDAC_Ability_Tiny_Toss_DataDescMap; // src: server.dll:0x1143740; guess: name (the class's m_DataMap)
// src: str "tiny_toss" / "CDAC_Ability_Tiny_Toss"; info static server.dll:0x129fc80, schema binding server.dll:0x11441c0, data description map server.dll:0x1143740
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Tiny_Toss, CDAC_Ability, "tiny_toss", "CDAC_Ability_Tiny_Toss",
                            &SchemaClassBindingStorage<CDAC_Ability_Tiny_Toss>::s_Binding, &g_CDAC_Ability_Tiny_Toss_DataDescMap);
// src: server.dll:0x0e36e0 (695 B): getter; cache pointer server.dll:0x126fca8, initialiser server.dll:0x010de0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Tiny_Toss);
ENTITY_CLASS_GETTER(CDAC_Ability_Tiny_Toss, CBaseEntity)

extern datamap_t g_CDAC_Ability_TrollWarlord_Fervor_DataDescMap; // src: server.dll:0x11436f8; guess: name (the class's m_DataMap)
// src: str "troll_warlord_fervor" / "CDAC_Ability_TrollWarlord_Fervor"; info static server.dll:0x129fc48, schema binding server.dll:0x1144230, data description map server.dll:0x11436f8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_TrollWarlord_Fervor, CDAC_Ability, "troll_warlord_fervor", "CDAC_Ability_TrollWarlord_Fervor",
                            &SchemaClassBindingStorage<CDAC_Ability_TrollWarlord_Fervor>::s_Binding, &g_CDAC_Ability_TrollWarlord_Fervor_DataDescMap);
// src: server.dll:0x0e51a0 (695 B): getter; cache pointer server.dll:0x126fcb0, initialiser server.dll:0x010e30 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_TrollWarlord_Fervor);
ENTITY_CLASS_GETTER(CDAC_Ability_TrollWarlord_Fervor, CBaseEntity)

extern datamap_t g_CDAC_Ability_Terrorblade_Metamorph_DataDescMap; // src: server.dll:0x11436b0; guess: name (the class's m_DataMap)
// src: str "terrorblade_metamorph" / "CDAC_Ability_Terrorblade_Metamorph"; info static server.dll:0x129fc10, schema binding server.dll:0x11442a0, data description map server.dll:0x11436b0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Terrorblade_Metamorph, CDAC_Ability, "terrorblade_metamorph", "CDAC_Ability_Terrorblade_Metamorph",
                            &SchemaClassBindingStorage<CDAC_Ability_Terrorblade_Metamorph>::s_Binding, &g_CDAC_Ability_Terrorblade_Metamorph_DataDescMap);
// src: server.dll:0x0e5920 (695 B): getter; cache pointer server.dll:0x126fcb8, initialiser server.dll:0x010e80 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Terrorblade_Metamorph);
ENTITY_CLASS_GETTER(CDAC_Ability_Terrorblade_Metamorph, CBaseEntity)

extern datamap_t g_CDAC_Ability_Slark_DarkPact_DataDescMap; // src: server.dll:0x1143668; guess: name (the class's m_DataMap)
// src: str "slark_3star" / "CDAC_Ability_Slark_DarkPact"; info static server.dll:0x129fbd8, schema binding server.dll:0x1144310, data description map server.dll:0x1143668
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Slark_DarkPact, CDAC_Ability, "slark_3star", "CDAC_Ability_Slark_DarkPact",
                            &SchemaClassBindingStorage<CDAC_Ability_Slark_DarkPact>::s_Binding, &g_CDAC_Ability_Slark_DarkPact_DataDescMap);
// src: server.dll:0x0e6ff0 (695 B): getter; cache pointer server.dll:0x126fcc0, initialiser server.dll:0x010ed0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Slark_DarkPact);
ENTITY_CLASS_GETTER(CDAC_Ability_Slark_DarkPact, CBaseEntity)

extern datamap_t g_CDAC_Ability_Tinker_HeatSeekingMissile_DataDescMap; // src: server.dll:0x1143620; guess: name (the class's m_DataMap)
// src: str "tinker_heat_seeking_missile" / "CDAC_Ability_Tinker_HeatSeekingMissile"; info static server.dll:0x129fba0, schema binding server.dll:0x1144380, data description map server.dll:0x1143620
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Tinker_HeatSeekingMissile, CDAC_Ability, "tinker_heat_seeking_missile", "CDAC_Ability_Tinker_HeatSeekingMissile",
                            &SchemaClassBindingStorage<CDAC_Ability_Tinker_HeatSeekingMissile>::s_Binding, &g_CDAC_Ability_Tinker_HeatSeekingMissile_DataDescMap);
// src: server.dll:0x0e9040 (695 B): getter; cache pointer server.dll:0x126fcc8, initialiser server.dll:0x010f20 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Tinker_HeatSeekingMissile);
ENTITY_CLASS_GETTER(CDAC_Ability_Tinker_HeatSeekingMissile, CBaseEntity)

extern datamap_t g_CDAC_Ability_Sniper_Assassinate_DataDescMap; // src: server.dll:0x1143570; guess: name (the class's m_DataMap)
// src: str "sniper_assassinate" / "CDAC_Ability_Sniper_Assassinate"; info static server.dll:0x129fb68, schema binding server.dll:0x11443f0, data description map server.dll:0x1143570
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Sniper_Assassinate, CDAC_Ability, "sniper_assassinate", "CDAC_Ability_Sniper_Assassinate",
                            &SchemaClassBindingStorage<CDAC_Ability_Sniper_Assassinate>::s_Binding, &g_CDAC_Ability_Sniper_Assassinate_DataDescMap);
// src: server.dll:0x0e9db0 (695 B): getter; cache pointer server.dll:0x126fcd0, initialiser server.dll:0x010f70 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Sniper_Assassinate);
ENTITY_CLASS_GETTER(CDAC_Ability_Sniper_Assassinate, CBaseEntity)

extern datamap_t g_CDAC_Ability_Slardar_Amplify_Damage_DataDescMap; // src: server.dll:0x1143528; guess: name (the class's m_DataMap)
// src: str "slardar_amplify_damage" / "CDAC_Ability_Slardar_Amplify_Damage"; info static server.dll:0x129fb30, schema binding server.dll:0x1144460, data description map server.dll:0x1143528
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Slardar_Amplify_Damage, CDAC_Ability, "slardar_amplify_damage", "CDAC_Ability_Slardar_Amplify_Damage",
                            &SchemaClassBindingStorage<CDAC_Ability_Slardar_Amplify_Damage>::s_Binding, &g_CDAC_Ability_Slardar_Amplify_Damage_DataDescMap);
// src: server.dll:0x0eb870 (695 B): getter; cache pointer server.dll:0x126fcd8, initialiser server.dll:0x010fc0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Slardar_Amplify_Damage);
ENTITY_CLASS_GETTER(CDAC_Ability_Slardar_Amplify_Damage, CBaseEntity)

extern datamap_t g_CDAC_Ability_ChaosKnight_Chaos_Bolt_DataDescMap; // src: server.dll:0x11434e0; guess: name (the class's m_DataMap)
// src: str "chaos_knight_chaos_bolt" / "CDAC_Ability_ChaosKnight_Chaos_Bolt"; info static server.dll:0x129faf8, schema binding server.dll:0x11444d0, data description map server.dll:0x11434e0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_ChaosKnight_Chaos_Bolt, CDAC_Ability, "chaos_knight_chaos_bolt", "CDAC_Ability_ChaosKnight_Chaos_Bolt",
                            &SchemaClassBindingStorage<CDAC_Ability_ChaosKnight_Chaos_Bolt>::s_Binding, &g_CDAC_Ability_ChaosKnight_Chaos_Bolt_DataDescMap);
// src: server.dll:0x0ecb20 (695 B): getter; cache pointer server.dll:0x126fce0, initialiser server.dll:0x011010 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_ChaosKnight_Chaos_Bolt);
ENTITY_CLASS_GETTER(CDAC_Ability_ChaosKnight_Chaos_Bolt, CBaseEntity)

extern datamap_t g_CDAC_Ability_Puck_IllusoryOrb_DataDescMap; // src: server.dll:0x1143458; guess: name (the class's m_DataMap)
// src: str "puck_illusory_orb" / "CDAC_Ability_Puck_IllusoryOrb"; info static server.dll:0x129fac0, schema binding server.dll:0x1144540, data description map server.dll:0x1143458
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Puck_IllusoryOrb, CDAC_Ability, "puck_illusory_orb", "CDAC_Ability_Puck_IllusoryOrb",
                            &SchemaClassBindingStorage<CDAC_Ability_Puck_IllusoryOrb>::s_Binding, &g_CDAC_Ability_Puck_IllusoryOrb_DataDescMap);
// src: server.dll:0x0eda80 (695 B): getter; cache pointer server.dll:0x126fce8, initialiser server.dll:0x011060 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Puck_IllusoryOrb);
ENTITY_CLASS_GETTER(CDAC_Ability_Puck_IllusoryOrb, CBaseEntity)

extern datamap_t g_CDAC_Ability_Alchemist_AcidSpray_DataDescMap; // src: server.dll:0x1143410; guess: name (the class's m_DataMap)
// src: str "alchemist_acid_spray" / "CDAC_Ability_Alchemist_AcidSpray"; info static server.dll:0x129fa88, schema binding server.dll:0x11445b0, data description map server.dll:0x1143410
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Alchemist_AcidSpray, CDAC_Ability, "alchemist_acid_spray", "CDAC_Ability_Alchemist_AcidSpray",
                            &SchemaClassBindingStorage<CDAC_Ability_Alchemist_AcidSpray>::s_Binding, &g_CDAC_Ability_Alchemist_AcidSpray_DataDescMap);
// src: server.dll:0x0eec70 (695 B): getter; cache pointer server.dll:0x126fcf0, initialiser server.dll:0x0110b0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Alchemist_AcidSpray);
ENTITY_CLASS_GETTER(CDAC_Ability_Alchemist_AcidSpray, CBaseEntity)

extern datamap_t g_CDAC_Ability_KeeperOfTheLight_Illuminate_DataDescMap; // src: server.dll:0x1143308; guess: name (the class's m_DataMap)
// src: str "keeper_of_the_light_illuminate" / "CDAC_Ability_KeeperOfTheLight_Illuminate"; info static server.dll:0x129fa50, schema binding server.dll:0x1144620, data description map server.dll:0x1143308
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_KeeperOfTheLight_Illuminate, CDAC_Ability, "keeper_of_the_light_illuminate", "CDAC_Ability_KeeperOfTheLight_Illuminate",
                            &SchemaClassBindingStorage<CDAC_Ability_KeeperOfTheLight_Illuminate>::s_Binding, &g_CDAC_Ability_KeeperOfTheLight_Illuminate_DataDescMap);
// src: server.dll:0x0f00c0 (695 B): getter; cache pointer server.dll:0x126fcf8, initialiser server.dll:0x011100 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_KeeperOfTheLight_Illuminate);
ENTITY_CLASS_GETTER(CDAC_Ability_KeeperOfTheLight_Illuminate, CBaseEntity)

extern datamap_t g_CDAC_Axe_BerserkersCall_DataDescMap; // src: server.dll:0x11432c0; guess: name (the class's m_DataMap)
// src: str "axe_berserkers_call" / "CDAC_Axe_BerserkersCall"; info static server.dll:0x129fa18, schema binding server.dll:0x1144690, data description map server.dll:0x11432c0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Axe_BerserkersCall, CDAC_Ability, "axe_berserkers_call", "CDAC_Axe_BerserkersCall",
                            &SchemaClassBindingStorage<CDAC_Axe_BerserkersCall>::s_Binding, &g_CDAC_Axe_BerserkersCall_DataDescMap);
// src: server.dll:0x0f1910 (695 B): getter; cache pointer server.dll:0x126fd00, initialiser server.dll:0x011150 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Axe_BerserkersCall);
ENTITY_CLASS_GETTER(CDAC_Axe_BerserkersCall, CBaseEntity)

extern datamap_t g_CDAC_Mirana_Arrow_DataDescMap; // src: server.dll:0x1143218; guess: name (the class's m_DataMap)
// src: str "mirana_arrow" / "CDAC_Mirana_Arrow"; info static server.dll:0x129f9e0, schema binding server.dll:0x1144700, data description map server.dll:0x1143218
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Mirana_Arrow, CDAC_Ability, "mirana_arrow", "CDAC_Mirana_Arrow",
                            &SchemaClassBindingStorage<CDAC_Mirana_Arrow>::s_Binding, &g_CDAC_Mirana_Arrow_DataDescMap);
// src: server.dll:0x0f29a0 (695 B): getter; cache pointer server.dll:0x126fd08, initialiser server.dll:0x0111a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Mirana_Arrow);
ENTITY_CLASS_GETTER(CDAC_Mirana_Arrow, CBaseEntity)

extern datamap_t g_CDAC_Ability_Tidehunter_Ravage_DataDescMap; // src: server.dll:0x11431d0; guess: name (the class's m_DataMap)
// src: str "tidehunter_ravage" / "CDAC_Ability_Tidehunter_Ravage"; info static server.dll:0x129f9a8, schema binding server.dll:0x1144770, data description map server.dll:0x11431d0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Tidehunter_Ravage, CDAC_Ability, "tidehunter_ravage", "CDAC_Ability_Tidehunter_Ravage",
                            &SchemaClassBindingStorage<CDAC_Ability_Tidehunter_Ravage>::s_Binding, &g_CDAC_Ability_Tidehunter_Ravage_DataDescMap);
// src: server.dll:0x0f4300 (695 B): getter; cache pointer server.dll:0x126fd10, initialiser server.dll:0x0111f0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Tidehunter_Ravage);
ENTITY_CLASS_GETTER(CDAC_Ability_Tidehunter_Ravage, CBaseEntity)

extern datamap_t g_CDAC_Ability_Razor_PlasmaField_DataDescMap; // src: server.dll:0x1143188; guess: name (the class's m_DataMap)
// src: str "razor_plasma_field" / "CDAC_Ability_Razor_PlasmaField"; info static server.dll:0x129f970, schema binding server.dll:0x11447e0, data description map server.dll:0x1143188
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Razor_PlasmaField, CDAC_Ability, "razor_plasma_field", "CDAC_Ability_Razor_PlasmaField",
                            &SchemaClassBindingStorage<CDAC_Ability_Razor_PlasmaField>::s_Binding, &g_CDAC_Ability_Razor_PlasmaField_DataDescMap);
// src: server.dll:0x0f5f20 (695 B): getter; cache pointer server.dll:0x126fd18, initialiser server.dll:0x011240 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Razor_PlasmaField);
ENTITY_CLASS_GETTER(CDAC_Ability_Razor_PlasmaField, CBaseEntity)

extern datamap_t g_CDAC_Ability_ShadowFiend_Requiem_DataDescMap; // src: server.dll:0x1143120; guess: name (the class's m_DataMap)
// src: str "shadow_fiend_requiem" / "CDAC_Ability_ShadowFiend_Requiem"; info static server.dll:0x129f938, schema binding server.dll:0x1144850, data description map server.dll:0x1143120
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_ShadowFiend_Requiem, CDAC_Ability, "shadow_fiend_requiem", "CDAC_Ability_ShadowFiend_Requiem",
                            &SchemaClassBindingStorage<CDAC_Ability_ShadowFiend_Requiem>::s_Binding, &g_CDAC_Ability_ShadowFiend_Requiem_DataDescMap);
// src: server.dll:0x0f7430 (695 B): getter; cache pointer server.dll:0x126fd20, initialiser server.dll:0x011290 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_ShadowFiend_Requiem);
ENTITY_CLASS_GETTER(CDAC_Ability_ShadowFiend_Requiem, CBaseEntity)

extern datamap_t g_CDAC_Ability_Drow_Trueshot_Aura_DataDescMap; // src: server.dll:0x11430d8; guess: name (the class's m_DataMap)
// src: str "drow_ranger_trueshot_aura" / "CDAC_Ability_Drow_Trueshot_Aura"; info static server.dll:0x129f900, schema binding server.dll:0x11448c0, data description map server.dll:0x11430d8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Drow_Trueshot_Aura, CDAC_Ability, "drow_ranger_trueshot_aura", "CDAC_Ability_Drow_Trueshot_Aura",
                            &SchemaClassBindingStorage<CDAC_Ability_Drow_Trueshot_Aura>::s_Binding, &g_CDAC_Ability_Drow_Trueshot_Aura_DataDescMap);
// src: server.dll:0x0f8b40 (695 B): getter; cache pointer server.dll:0x126fd28, initialiser server.dll:0x0112e0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Drow_Trueshot_Aura);
ENTITY_CLASS_GETTER(CDAC_Ability_Drow_Trueshot_Aura, CBaseEntity)

extern datamap_t g_CDAC_Ability_Puck_PhaseShift_DataDescMap; // src: server.dll:0x1143090; guess: name (the class's m_DataMap)
// src: str "puck_phase_shift" / "CDAC_Ability_Puck_PhaseShift"; info static server.dll:0x129f8c8, schema binding server.dll:0x1144930, data description map server.dll:0x1143090
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Puck_PhaseShift, CDAC_Ability, "puck_phase_shift", "CDAC_Ability_Puck_PhaseShift",
                            &SchemaClassBindingStorage<CDAC_Ability_Puck_PhaseShift>::s_Binding, &g_CDAC_Ability_Puck_PhaseShift_DataDescMap);
// src: server.dll:0x0f9320 (695 B): getter; cache pointer server.dll:0x126fd30, initialiser server.dll:0x011330 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Puck_PhaseShift);
ENTITY_CLASS_GETTER(CDAC_Ability_Puck_PhaseShift, CBaseEntity)

extern datamap_t g_CDAC_Ability_Viper_Corrosive_Skin_DataDescMap; // src: server.dll:0x1143048; guess: name (the class's m_DataMap)
// src: str "viper_corrosive_skin" / "CDAC_Ability_Viper_Corrosive_Skin"; info static server.dll:0x129f890, schema binding server.dll:0x11449a0, data description map server.dll:0x1143048
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Viper_Corrosive_Skin, CDAC_Ability, "viper_corrosive_skin", "CDAC_Ability_Viper_Corrosive_Skin",
                            &SchemaClassBindingStorage<CDAC_Ability_Viper_Corrosive_Skin>::s_Binding, &g_CDAC_Ability_Viper_Corrosive_Skin_DataDescMap);
// src: server.dll:0x0f9d80 (695 B): getter; cache pointer server.dll:0x126fd38, initialiser server.dll:0x011380 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Viper_Corrosive_Skin);
ENTITY_CLASS_GETTER(CDAC_Ability_Viper_Corrosive_Skin, CBaseEntity)

extern datamap_t g_CDAC_Ability_AntiMage_ManaBreak_DataDescMap; // src: server.dll:0x1143000; guess: name (the class's m_DataMap)
// src: str "antimage_mana_break" / "CDAC_Ability_AntiMage_ManaBreak"; info static server.dll:0x129f858, schema binding server.dll:0x1144a10, data description map server.dll:0x1143000
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_AntiMage_ManaBreak, CDAC_Ability, "antimage_mana_break", "CDAC_Ability_AntiMage_ManaBreak",
                            &SchemaClassBindingStorage<CDAC_Ability_AntiMage_ManaBreak>::s_Binding, &g_CDAC_Ability_AntiMage_ManaBreak_DataDescMap);
// src: server.dll:0x0fa730 (695 B): getter; cache pointer server.dll:0x126fd40, initialiser server.dll:0x0113d0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_AntiMage_ManaBreak);
ENTITY_CLASS_GETTER(CDAC_Ability_AntiMage_ManaBreak, CBaseEntity)

extern datamap_t g_CDAC_Ability_Luna_MoonGlaive_DataDescMap; // src: server.dll:0x1142ec0; guess: name (the class's m_DataMap)
// src: str "luna_moon_glaive" / "CDAC_Ability_Luna_MoonGlaive"; info static server.dll:0x129f820, schema binding server.dll:0x1144a80, data description map server.dll:0x1142ec0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Luna_MoonGlaive, CDAC_Ability, "luna_moon_glaive", "CDAC_Ability_Luna_MoonGlaive",
                            &SchemaClassBindingStorage<CDAC_Ability_Luna_MoonGlaive>::s_Binding, &g_CDAC_Ability_Luna_MoonGlaive_DataDescMap);
// src: server.dll:0x0fb460 (695 B): getter; cache pointer server.dll:0x126fd48, initialiser server.dll:0x011420 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Luna_MoonGlaive);
ENTITY_CLASS_GETTER(CDAC_Ability_Luna_MoonGlaive, CBaseEntity)

extern datamap_t g_CDAC_Ability_WitchDoctor_ParalyzingCask_DataDescMap; // src: server.dll:0x1142d10; guess: name (the class's m_DataMap)
// src: str "witch_doctor_paralyzing_cask" / "CDAC_Ability_WitchDoctor_ParalyzingCask"; info static server.dll:0x129f778, schema binding server.dll:0x1144bd0, data description map server.dll:0x1142d10
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_WitchDoctor_ParalyzingCask, CDAC_Ability, "witch_doctor_paralyzing_cask", "CDAC_Ability_WitchDoctor_ParalyzingCask",
                            &SchemaClassBindingStorage<CDAC_Ability_WitchDoctor_ParalyzingCask>::s_Binding, &g_CDAC_Ability_WitchDoctor_ParalyzingCask_DataDescMap);
// src: server.dll:0x0ffe90 (695 B): getter; cache pointer server.dll:0x126fd60, initialiser server.dll:0x011850 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_WitchDoctor_ParalyzingCask);
ENTITY_CLASS_GETTER(CDAC_Ability_WitchDoctor_ParalyzingCask, CBaseEntity)

extern datamap_t g_CDAC_Ability_BountyHunter_ShurikenToss_DataDescMap; // src: server.dll:0x1142cc8; guess: name (the class's m_DataMap)
// src: str "bounty_hunter_shuriken_toss" / "CDAC_Ability_BountyHunter_ShurikenToss"; info static server.dll:0x129f740, schema binding server.dll:0x1144c40, data description map server.dll:0x1142cc8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_BountyHunter_ShurikenToss, CDAC_Ability, "bounty_hunter_shuriken_toss", "CDAC_Ability_BountyHunter_ShurikenToss",
                            &SchemaClassBindingStorage<CDAC_Ability_BountyHunter_ShurikenToss>::s_Binding, &g_CDAC_Ability_BountyHunter_ShurikenToss_DataDescMap);
// src: server.dll:0x1023a0 (695 B): getter; cache pointer server.dll:0x126fd68, initialiser server.dll:0x0118a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_BountyHunter_ShurikenToss);
ENTITY_CLASS_GETTER(CDAC_Ability_BountyHunter_ShurikenToss, CBaseEntity)

extern datamap_t g_CDAC_Ability_SandKing_BurrowStrike_DataDescMap; // src: server.dll:0x1142c60; guess: name (the class's m_DataMap)
// src: str "sandking_burrowstrike" / "CDAC_Ability_SandKing_BurrowStrike"; info static server.dll:0x129f708, schema binding server.dll:0x1144cb0, data description map server.dll:0x1142c60
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_SandKing_BurrowStrike, CDAC_Ability, "sandking_burrowstrike", "CDAC_Ability_SandKing_BurrowStrike",
                            &SchemaClassBindingStorage<CDAC_Ability_SandKing_BurrowStrike>::s_Binding, &g_CDAC_Ability_SandKing_BurrowStrike_DataDescMap);
// src: server.dll:0x102e40 (695 B): getter; cache pointer server.dll:0x126fd70, initialiser server.dll:0x0118f0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_SandKing_BurrowStrike);
ENTITY_CLASS_GETTER(CDAC_Ability_SandKing_BurrowStrike, CBaseEntity)

extern datamap_t g_CDAC_Juggernaut_BladeFury_DataDescMap; // src: server.dll:0x1142c18; guess: name (the class's m_DataMap)
// src: str "juggernaut_blade_fury" / "CDAC_Juggernaut_BladeFury"; info static server.dll:0x129f6d0, schema binding server.dll:0x1144d20, data description map server.dll:0x1142c18
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Juggernaut_BladeFury, CDAC_Ability, "juggernaut_blade_fury", "CDAC_Juggernaut_BladeFury",
                            &SchemaClassBindingStorage<CDAC_Juggernaut_BladeFury>::s_Binding, &g_CDAC_Juggernaut_BladeFury_DataDescMap);
// src: server.dll:0x105b70 (695 B): getter; cache pointer server.dll:0x126fd78, initialiser server.dll:0x011940 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Juggernaut_BladeFury);
ENTITY_CLASS_GETTER(CDAC_Juggernaut_BladeFury, CBaseEntity)

extern datamap_t g_CDAC_QueenOfPain_ScreamOfPain_DataDescMap; // src: server.dll:0x1142bd0; guess: name (the class's m_DataMap)
// src: str "queenofpain_scream_of_pain" / "CDAC_QueenOfPain_ScreamOfPain"; info static server.dll:0x129f698, schema binding server.dll:0x1144d90, data description map server.dll:0x1142bd0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_QueenOfPain_ScreamOfPain, CDAC_Ability, "queenofpain_scream_of_pain", "CDAC_QueenOfPain_ScreamOfPain",
                            &SchemaClassBindingStorage<CDAC_QueenOfPain_ScreamOfPain>::s_Binding, &g_CDAC_QueenOfPain_ScreamOfPain_DataDescMap);
// src: server.dll:0x1070b0 (695 B): getter; cache pointer server.dll:0x126fd80, initialiser server.dll:0x011990 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_QueenOfPain_ScreamOfPain);
ENTITY_CLASS_GETTER(CDAC_QueenOfPain_ScreamOfPain, CBaseEntity)

extern datamap_t g_CDAC_Ogre_Magi_Bloodlust_DataDescMap; // src: server.dll:0x1142b88; guess: name (the class's m_DataMap)
// src: str "ogre_magi_bloodlust" / "CDAC_Ogre_Magi_Bloodlust"; info static server.dll:0x129f660, schema binding server.dll:0x1144e00, data description map server.dll:0x1142b88
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ogre_Magi_Bloodlust, CDAC_Ability, "ogre_magi_bloodlust", "CDAC_Ogre_Magi_Bloodlust",
                            &SchemaClassBindingStorage<CDAC_Ogre_Magi_Bloodlust>::s_Binding, &g_CDAC_Ogre_Magi_Bloodlust_DataDescMap);
// src: server.dll:0x107bc0 (695 B): getter; cache pointer server.dll:0x126fd88, initialiser server.dll:0x0119e0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ogre_Magi_Bloodlust);
ENTITY_CLASS_GETTER(CDAC_Ogre_Magi_Bloodlust, CBaseEntity)

extern datamap_t g_CDAC_Ability_Pudge_Pound_DataDescMap; // src: server.dll:0x1142b40; guess: name (the class's m_DataMap)
// src: str "pudge_pound" / "CDAC_Ability_Pudge_Pound"; info static server.dll:0x129f628, schema binding server.dll:0x1144e70, data description map server.dll:0x1142b40
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Pudge_Pound, CDAC_Ability, "pudge_pound", "CDAC_Ability_Pudge_Pound",
                            &SchemaClassBindingStorage<CDAC_Ability_Pudge_Pound>::s_Binding, &g_CDAC_Ability_Pudge_Pound_DataDescMap);
// src: server.dll:0x1090c0 (695 B): getter; cache pointer server.dll:0x126fd90, initialiser server.dll:0x011a30 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Pudge_Pound);
ENTITY_CLASS_GETTER(CDAC_Ability_Pudge_Pound, CBaseEntity)

extern datamap_t g_CDAC_Pudge_MeatHook_DataDescMap; // src: server.dll:0x1142af8; guess: name (the class's m_DataMap)
// src: str "pudge_meathook" / "CDAC_Pudge_MeatHook"; info static server.dll:0x129f5f0, schema binding server.dll:0x1144ee0, data description map server.dll:0x1142af8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Pudge_MeatHook, CDAC_Ability, "pudge_meathook", "CDAC_Pudge_MeatHook",
                            &SchemaClassBindingStorage<CDAC_Pudge_MeatHook>::s_Binding, &g_CDAC_Pudge_MeatHook_DataDescMap);
// src: server.dll:0x1093a0 (695 B): getter; cache pointer server.dll:0x126fd98, initialiser server.dll:0x011a80 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Pudge_MeatHook);
ENTITY_CLASS_GETTER(CDAC_Pudge_MeatHook, CBaseEntity)

extern datamap_t g_CDAC_Timbersaw_WhirlingDeath_DataDescMap; // src: server.dll:0x1142ab0; guess: name (the class's m_DataMap)
// src: str "timbersaw_whirling_death" / "CDAC_Timbersaw_WhirlingDeath"; info static server.dll:0x129f5b8, schema binding server.dll:0x1144f50, data description map server.dll:0x1142ab0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Timbersaw_WhirlingDeath, CDAC_Ability, "timbersaw_whirling_death", "CDAC_Timbersaw_WhirlingDeath",
                            &SchemaClassBindingStorage<CDAC_Timbersaw_WhirlingDeath>::s_Binding, &g_CDAC_Timbersaw_WhirlingDeath_DataDescMap);
// src: server.dll:0x10c080 (695 B): getter; cache pointer server.dll:0x126fda0, initialiser server.dll:0x011ad0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Timbersaw_WhirlingDeath);
ENTITY_CLASS_GETTER(CDAC_Timbersaw_WhirlingDeath, CBaseEntity)

extern datamap_t g_CDAC_Necrophos_DeathPulse_DataDescMap; // src: server.dll:0x1142a68; guess: name (the class's m_DataMap)
// src: str "necrophos_death_pulse" / "CDAC_Necrophos_DeathPulse"; info static server.dll:0x129f580, schema binding server.dll:0x1144fc0, data description map server.dll:0x1142a68
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Necrophos_DeathPulse, CDAC_Ability, "necrophos_death_pulse", "CDAC_Necrophos_DeathPulse",
                            &SchemaClassBindingStorage<CDAC_Necrophos_DeathPulse>::s_Binding, &g_CDAC_Necrophos_DeathPulse_DataDescMap);
// src: server.dll:0x10cac0 (695 B): getter; cache pointer server.dll:0x126fda8, initialiser server.dll:0x011b20 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Necrophos_DeathPulse);
ENTITY_CLASS_GETTER(CDAC_Necrophos_DeathPulse, CBaseEntity)

extern datamap_t g_CDAC_Clockwerk_BatteryAssault_DataDescMap; // src: server.dll:0x1142a20; guess: name (the class's m_DataMap)
// src: str "clockwerk_battery_assault" / "CDAC_Clockwerk_BatteryAssault"; info static server.dll:0x129f548, schema binding server.dll:0x1145030, data description map server.dll:0x1142a20
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Clockwerk_BatteryAssault, CDAC_Ability, "clockwerk_battery_assault", "CDAC_Clockwerk_BatteryAssault",
                            &SchemaClassBindingStorage<CDAC_Clockwerk_BatteryAssault>::s_Binding, &g_CDAC_Clockwerk_BatteryAssault_DataDescMap);
// src: server.dll:0x10d8d0 (695 B): getter; cache pointer server.dll:0x126fdb0, initialiser server.dll:0x011b70 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Clockwerk_BatteryAssault);
ENTITY_CLASS_GETTER(CDAC_Clockwerk_BatteryAssault, CBaseEntity)

extern datamap_t g_CDAC_Enigma_MidnightPulse_DataDescMap; // src: server.dll:0x11429d8; guess: name (the class's m_DataMap)
// src: str "enigma_midnight_pulse" / "CDAC_Enigma_MidnightPulse"; info static server.dll:0x129f510, schema binding server.dll:0x11450a0, data description map server.dll:0x11429d8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Enigma_MidnightPulse, CDAC_Ability, "enigma_midnight_pulse", "CDAC_Enigma_MidnightPulse",
                            &SchemaClassBindingStorage<CDAC_Enigma_MidnightPulse>::s_Binding, &g_CDAC_Enigma_MidnightPulse_DataDescMap);
// src: server.dll:0x10eca0 (695 B): getter; cache pointer server.dll:0x126fdb8, initialiser server.dll:0x011bc0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Enigma_MidnightPulse);
ENTITY_CLASS_GETTER(CDAC_Enigma_MidnightPulse, CBaseEntity)

extern datamap_t g_CDAC_Ability_Medusa_StoneGaze_DataDescMap; // src: server.dll:0x1142990; guess: name (the class's m_DataMap)
// src: str "medusa_stone_gaze" / "CDAC_Ability_Medusa_StoneGaze"; info static server.dll:0x129f4d8, schema binding server.dll:0x1145110, data description map server.dll:0x1142990
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Medusa_StoneGaze, CDAC_Ability, "medusa_stone_gaze", "CDAC_Ability_Medusa_StoneGaze",
                            &SchemaClassBindingStorage<CDAC_Ability_Medusa_StoneGaze>::s_Binding, &g_CDAC_Ability_Medusa_StoneGaze_DataDescMap);
// src: server.dll:0x110260 (695 B): getter; cache pointer server.dll:0x126fdc0, initialiser server.dll:0x011c10 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Medusa_StoneGaze);
ENTITY_CLASS_GETTER(CDAC_Ability_Medusa_StoneGaze, CBaseEntity)

extern datamap_t g_CDAC_Ability_Treant_LeechSeed_DataDescMap; // src: server.dll:0x1142948; guess: name (the class's m_DataMap)
// src: str "treant_leech_seed" / "CDAC_Ability_Treant_LeechSeed"; info static server.dll:0x129f4a0, schema binding server.dll:0x1145180, data description map server.dll:0x1142948
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Treant_LeechSeed, CDAC_Ability, "treant_leech_seed", "CDAC_Ability_Treant_LeechSeed",
                            &SchemaClassBindingStorage<CDAC_Ability_Treant_LeechSeed>::s_Binding, &g_CDAC_Ability_Treant_LeechSeed_DataDescMap);
// src: server.dll:0x113480 (695 B): getter; cache pointer server.dll:0x126fdc8, initialiser server.dll:0x011c60 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Treant_LeechSeed);
ENTITY_CLASS_GETTER(CDAC_Ability_Treant_LeechSeed, CBaseEntity)

extern datamap_t g_CDAC_Ability_Tusk_WalrusPunch_DataDescMap; // src: server.dll:0x1142900; guess: name (the class's m_DataMap)
// src: str "tusk_walrus_punch" / "CDAC_Ability_Tusk_WalrusPunch"; info static server.dll:0x129f468, schema binding server.dll:0x11451f0, data description map server.dll:0x1142900
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Tusk_WalrusPunch, CDAC_Ability, "tusk_walrus_punch", "CDAC_Ability_Tusk_WalrusPunch",
                            &SchemaClassBindingStorage<CDAC_Ability_Tusk_WalrusPunch>::s_Binding, &g_CDAC_Ability_Tusk_WalrusPunch_DataDescMap);
// src: server.dll:0x115c30 (695 B): getter; cache pointer server.dll:0x126fdd0, initialiser server.dll:0x011cb0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Tusk_WalrusPunch);
ENTITY_CLASS_GETTER(CDAC_Ability_Tusk_WalrusPunch, CBaseEntity)

extern datamap_t g_CDAC_Ability_Omniknight_Purification_DataDescMap; // src: server.dll:0x11428b8; guess: name (the class's m_DataMap)
// src: str "omniknight_purification" / "CDAC_Ability_Omniknight_Purification"; info static server.dll:0x129f430, schema binding server.dll:0x1145260, data description map server.dll:0x11428b8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Omniknight_Purification, CDAC_Ability, "omniknight_purification", "CDAC_Ability_Omniknight_Purification",
                            &SchemaClassBindingStorage<CDAC_Ability_Omniknight_Purification>::s_Binding, &g_CDAC_Ability_Omniknight_Purification_DataDescMap);
// src: server.dll:0x1185d0 (695 B): getter; cache pointer server.dll:0x126fdd8, initialiser server.dll:0x011d00 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Omniknight_Purification);
ENTITY_CLASS_GETTER(CDAC_Ability_Omniknight_Purification, CBaseEntity)

extern datamap_t g_CDAC_Ability_LoneDruid_SpiritBear_Entangle_DataDescMap; // src: server.dll:0x1142870; guess: name (the class's m_DataMap)
// src: str "lone_druid_spirit_bear_entangle" / "CDAC_Ability_LoneDruid_SpiritBear_Entangle"; info static server.dll:0x129f3f8, schema binding server.dll:0x11452d0, data description map server.dll:0x1142870
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_LoneDruid_SpiritBear_Entangle, CDAC_Ability, "lone_druid_spirit_bear_entangle", "CDAC_Ability_LoneDruid_SpiritBear_Entangle",
                            &SchemaClassBindingStorage<CDAC_Ability_LoneDruid_SpiritBear_Entangle>::s_Binding, &g_CDAC_Ability_LoneDruid_SpiritBear_Entangle_DataDescMap);
// src: server.dll:0x119670 (695 B): getter; cache pointer server.dll:0x126fde0, initialiser server.dll:0x011d50 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_LoneDruid_SpiritBear_Entangle);
ENTITY_CLASS_GETTER(CDAC_Ability_LoneDruid_SpiritBear_Entangle, CBaseEntity)

extern datamap_t g_CDAC_DoomBringer_Doom_DataDescMap; // src: server.dll:0x1142828; guess: name (the class's m_DataMap)
// src: str "doom_bringer_doom" / "CDAC_DoomBringer_Doom"; info static server.dll:0x129f3c0, schema binding server.dll:0x1145340, data description map server.dll:0x1142828
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_DoomBringer_Doom, CDAC_Ability, "doom_bringer_doom", "CDAC_DoomBringer_Doom",
                            &SchemaClassBindingStorage<CDAC_DoomBringer_Doom>::s_Binding, &g_CDAC_DoomBringer_Doom_DataDescMap);
// src: server.dll:0x11a810 (695 B): getter; cache pointer server.dll:0x126fde8, initialiser server.dll:0x011da0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_DoomBringer_Doom);
ENTITY_CLASS_GETTER(CDAC_DoomBringer_Doom, CBaseEntity)

extern datamap_t g_CDAC_Venomancer_PlagueWard_DataDescMap; // src: server.dll:0x11427e0; guess: name (the class's m_DataMap)
// src: str "venomancer_plague_ward" / "CDAC_Venomancer_PlagueWard"; info static server.dll:0x129f388, schema binding server.dll:0x11453b0, data description map server.dll:0x11427e0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Venomancer_PlagueWard, CDAC_Ability, "venomancer_plague_ward", "CDAC_Venomancer_PlagueWard",
                            &SchemaClassBindingStorage<CDAC_Venomancer_PlagueWard>::s_Binding, &g_CDAC_Venomancer_PlagueWard_DataDescMap);
// src: server.dll:0x11b470 (695 B): getter; cache pointer server.dll:0x126fdf0, initialiser server.dll:0x011df0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Venomancer_PlagueWard);
ENTITY_CLASS_GETTER(CDAC_Venomancer_PlagueWard, CBaseEntity)

extern datamap_t g_CDAC_Ability_Venomancer_VenomousGale_DataDescMap; // src: server.dll:0x1142778; guess: name (the class's m_DataMap)
// src: str "venomancer_venomous_gale" / "CDAC_Ability_Venomancer_VenomousGale"; info static server.dll:0x129f350, schema binding server.dll:0x1145420, data description map server.dll:0x1142778
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Venomancer_VenomousGale, CDAC_Ability, "venomancer_venomous_gale", "CDAC_Ability_Venomancer_VenomousGale",
                            &SchemaClassBindingStorage<CDAC_Ability_Venomancer_VenomousGale>::s_Binding, &g_CDAC_Ability_Venomancer_VenomousGale_DataDescMap);
// src: server.dll:0x11c060 (695 B): getter; cache pointer server.dll:0x126fdf8, initialiser server.dll:0x011e40 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Venomancer_VenomousGale);
ENTITY_CLASS_GETTER(CDAC_Ability_Venomancer_VenomousGale, CBaseEntity)

extern datamap_t g_CDAC_Ability_Venomancer_PoisonSting_DataDescMap; // src: server.dll:0x1142730; guess: name (the class's m_DataMap)
// src: str "venomancer_poison_sting" / "CDAC_Ability_Venomancer_PoisonSting"; info static server.dll:0x129f318, schema binding server.dll:0x1145490, data description map server.dll:0x1142730
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Venomancer_PoisonSting, CDAC_Ability, "venomancer_poison_sting", "CDAC_Ability_Venomancer_PoisonSting",
                            &SchemaClassBindingStorage<CDAC_Ability_Venomancer_PoisonSting>::s_Binding, &g_CDAC_Ability_Venomancer_PoisonSting_DataDescMap);
// src: server.dll:0x11dd10 (695 B): getter; cache pointer server.dll:0x126fe00, initialiser server.dll:0x011e90 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Venomancer_PoisonSting);
ENTITY_CLASS_GETTER(CDAC_Ability_Venomancer_PoisonSting, CBaseEntity)

extern datamap_t g_CDAC_NaturesProphet_Summon_DataDescMap; // src: server.dll:0x11426e8; guess: name (the class's m_DataMap)
// src: str "natures_prophet_summon_tree" / "CDAC_NaturesProphet_Summon"; info static server.dll:0x129f2e0, schema binding server.dll:0x1145500, data description map server.dll:0x11426e8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_NaturesProphet_Summon, CDAC_Ability, "natures_prophet_summon_tree", "CDAC_NaturesProphet_Summon",
                            &SchemaClassBindingStorage<CDAC_NaturesProphet_Summon>::s_Binding, &g_CDAC_NaturesProphet_Summon_DataDescMap);
// src: server.dll:0x11e3a0 (695 B): getter; cache pointer server.dll:0x126fe08, initialiser server.dll:0x011ee0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_NaturesProphet_Summon);
ENTITY_CLASS_GETTER(CDAC_NaturesProphet_Summon, CBaseEntity)

extern datamap_t g_CDAC_LoneDruid_SummonBear_DataDescMap; // src: server.dll:0x11426a0; guess: name (the class's m_DataMap)
// src: str "lone_druid_summon_bear" / "CDAC_LoneDruid_SummonBear"; info static server.dll:0x129f2a8, schema binding server.dll:0x1145570, data description map server.dll:0x11426a0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_LoneDruid_SummonBear, CDAC_Ability, "lone_druid_summon_bear", "CDAC_LoneDruid_SummonBear",
                            &SchemaClassBindingStorage<CDAC_LoneDruid_SummonBear>::s_Binding, &g_CDAC_LoneDruid_SummonBear_DataDescMap);
// src: server.dll:0x11f1c0 (695 B): getter; cache pointer server.dll:0x126fe10, initialiser server.dll:0x011f30 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_LoneDruid_SummonBear);
ENTITY_CLASS_GETTER(CDAC_LoneDruid_SummonBear, CBaseEntity)

extern datamap_t g_CDAC_Lycan_WolfSpawnAndShift_DataDescMap; // src: server.dll:0x1142658; guess: name (the class's m_DataMap)
// src: str "lycan_wolf_spawn_shift" / "CDAC_Lycan_WolfSpawnAndShift"; info static server.dll:0x129f270, schema binding server.dll:0x11455e0, data description map server.dll:0x1142658
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Lycan_WolfSpawnAndShift, CDAC_Ability, "lycan_wolf_spawn_shift", "CDAC_Lycan_WolfSpawnAndShift",
                            &SchemaClassBindingStorage<CDAC_Lycan_WolfSpawnAndShift>::s_Binding, &g_CDAC_Lycan_WolfSpawnAndShift_DataDescMap);
// src: server.dll:0x1200f0 (695 B): getter; cache pointer server.dll:0x126fe18, initialiser server.dll:0x011f80 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Lycan_WolfSpawnAndShift);
ENTITY_CLASS_GETTER(CDAC_Lycan_WolfSpawnAndShift, CBaseEntity)

extern datamap_t g_CDAC_TechiesBomb_DataDescMap; // src: server.dll:0x1142610; guess: name (the class's m_DataMap)
// src: str "techies_bomb" / "CDAC_TechiesBomb"; info static server.dll:0x129f238, schema binding server.dll:0x1145650, data description map server.dll:0x1142610
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_TechiesBomb, CDAC_Ability, "techies_bomb", "CDAC_TechiesBomb",
                            &SchemaClassBindingStorage<CDAC_TechiesBomb>::s_Binding, &g_CDAC_TechiesBomb_DataDescMap);
// src: server.dll:0x1214f0 (695 B): getter; cache pointer server.dll:0x126fe20, initialiser server.dll:0x011fd0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_TechiesBomb);
ENTITY_CLASS_GETTER(CDAC_TechiesBomb, CBaseEntity)

extern datamap_t g_CDAC_Ability_Windrunner_Powershot_DataDescMap; // src: server.dll:0x1142548; guess: name (the class's m_DataMap)
// src: str "windrunner_powershot" / "CDAC_Ability_Windrunner_Powershot"; info static server.dll:0x129f200, schema binding server.dll:0x11456c0, data description map server.dll:0x1142548
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Windrunner_Powershot, CDAC_Ability, "windrunner_powershot", "CDAC_Ability_Windrunner_Powershot",
                            &SchemaClassBindingStorage<CDAC_Ability_Windrunner_Powershot>::s_Binding, &g_CDAC_Ability_Windrunner_Powershot_DataDescMap);
// src: server.dll:0x122ba0 (695 B): getter; cache pointer server.dll:0x126fe28, initialiser server.dll:0x012020 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Windrunner_Powershot);
ENTITY_CLASS_GETTER(CDAC_Ability_Windrunner_Powershot, CBaseEntity)

extern datamap_t g_CDAC_Ability_Disruptor_StaticStorm_DataDescMap; // src: server.dll:0x1142500; guess: name (the class's m_DataMap)
// src: str "disruptor_static_storm" / "CDAC_Ability_Disruptor_StaticStorm"; info static server.dll:0x129f1c8, schema binding server.dll:0x1145730, data description map server.dll:0x1142500
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Disruptor_StaticStorm, CDAC_Ability, "disruptor_static_storm", "CDAC_Ability_Disruptor_StaticStorm",
                            &SchemaClassBindingStorage<CDAC_Ability_Disruptor_StaticStorm>::s_Binding, &g_CDAC_Ability_Disruptor_StaticStorm_DataDescMap);
// src: server.dll:0x1246f0 (695 B): getter; cache pointer server.dll:0x126fe30, initialiser server.dll:0x012070 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Disruptor_StaticStorm);
ENTITY_CLASS_GETTER(CDAC_Ability_Disruptor_StaticStorm, CBaseEntity)

extern datamap_t g_CDAC_Ability_Lina_LagunaBlade_DataDescMap; // src: server.dll:0x11424b8; guess: name (the class's m_DataMap)
// src: str "lina_laguna_blade" / "CDAC_Ability_Lina_LagunaBlade"; info static server.dll:0x129f190, schema binding server.dll:0x11457a0, data description map server.dll:0x11424b8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Lina_LagunaBlade, CDAC_Ability, "lina_laguna_blade", "CDAC_Ability_Lina_LagunaBlade",
                            &SchemaClassBindingStorage<CDAC_Ability_Lina_LagunaBlade>::s_Binding, &g_CDAC_Ability_Lina_LagunaBlade_DataDescMap);
// src: server.dll:0x1257d0 (695 B): getter; cache pointer server.dll:0x126fe38, initialiser server.dll:0x0120c0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Lina_LagunaBlade);
ENTITY_CLASS_GETTER(CDAC_Ability_Lina_LagunaBlade, CBaseEntity)

extern datamap_t g_CDAC_Ability_Abaddon_AphoticShield_DataDescMap; // src: server.dll:0x1142470; guess: name (the class's m_DataMap)
// src: str "abaddon_aphotic_shield" / "CDAC_Ability_Abaddon_AphoticShield"; info static server.dll:0x129f158, schema binding server.dll:0x1145810, data description map server.dll:0x1142470
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Abaddon_AphoticShield, CDAC_Ability, "abaddon_aphotic_shield", "CDAC_Ability_Abaddon_AphoticShield",
                            &SchemaClassBindingStorage<CDAC_Ability_Abaddon_AphoticShield>::s_Binding, &g_CDAC_Ability_Abaddon_AphoticShield_DataDescMap);
// src: server.dll:0x126940 (695 B): getter; cache pointer server.dll:0x126fe40, initialiser server.dll:0x012110 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Abaddon_AphoticShield);
ENTITY_CLASS_GETTER(CDAC_Ability_Abaddon_AphoticShield, CBaseEntity)

extern datamap_t g_CDAC_Ability_Kunkka_GhostShip_DataDescMap; // src: server.dll:0x1142368; guess: name (the class's m_DataMap)
// src: str "kunkka_ghostship" / "CDAC_Ability_Kunkka_GhostShip"; info static server.dll:0x129f120, schema binding server.dll:0x1145880, data description map server.dll:0x1142368
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Kunkka_GhostShip, CDAC_Ability, "kunkka_ghostship", "CDAC_Ability_Kunkka_GhostShip",
                            &SchemaClassBindingStorage<CDAC_Ability_Kunkka_GhostShip>::s_Binding, &g_CDAC_Ability_Kunkka_GhostShip_DataDescMap);
// src: server.dll:0x127de0 (695 B): getter; cache pointer server.dll:0x126fe48, initialiser server.dll:0x012160 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Kunkka_GhostShip);
ENTITY_CLASS_GETTER(CDAC_Ability_Kunkka_GhostShip, CBaseEntity)

extern datamap_t g_CDAC_Ability_ShadowShamanVoodoo_DataDescMap; // src: server.dll:0x1142300; guess: name (the class's m_DataMap)
// src: str "shadow_shaman_voodoo" / "CDAC_Ability_ShadowShamanVoodoo"; info static server.dll:0x129f0e8, schema binding server.dll:0x11458f0, data description map server.dll:0x1142300
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_ShadowShamanVoodoo, CDAC_Ability, "shadow_shaman_voodoo", "CDAC_Ability_ShadowShamanVoodoo",
                            &SchemaClassBindingStorage<CDAC_Ability_ShadowShamanVoodoo>::s_Binding, &g_CDAC_Ability_ShadowShamanVoodoo_DataDescMap);
// src: server.dll:0x129f00 (695 B): getter; cache pointer server.dll:0x126fe50, initialiser server.dll:0x0121b0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_ShadowShamanVoodoo);
ENTITY_CLASS_GETTER(CDAC_Ability_ShadowShamanVoodoo, CBaseEntity)

extern datamap_t g_CDAC_Ability_CrystalMaiden_BrillianceAura_DataDescMap; // src: server.dll:0x11422b8; guess: name (the class's m_DataMap)
// src: str "crystal_maiden_brilliance_aura" / "CDAC_Ability_CrystalMaiden_BrillianceAura"; info static server.dll:0x129f0b0, schema binding server.dll:0x1145960, data description map server.dll:0x11422b8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_CrystalMaiden_BrillianceAura, CDAC_Ability, "crystal_maiden_brilliance_aura", "CDAC_Ability_CrystalMaiden_BrillianceAura",
                            &SchemaClassBindingStorage<CDAC_Ability_CrystalMaiden_BrillianceAura>::s_Binding, &g_CDAC_Ability_CrystalMaiden_BrillianceAura_DataDescMap);
// src: server.dll:0x12a890 (695 B): getter; cache pointer server.dll:0x126fe58, initialiser server.dll:0x012200 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_CrystalMaiden_BrillianceAura);
ENTITY_CLASS_GETTER(CDAC_Ability_CrystalMaiden_BrillianceAura, CBaseEntity)

extern datamap_t g_CDAC_Ability_Beastmaster_WildAxes_DataDescMap; // src: server.dll:0x1142270; guess: name (the class's m_DataMap)
// src: str "beastmaster_wild_axes" / "CDAC_Ability_Beastmaster_WildAxes"; info static server.dll:0x129f078, schema binding server.dll:0x11459d0, data description map server.dll:0x1142270
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Beastmaster_WildAxes, CDAC_Ability, "beastmaster_wild_axes", "CDAC_Ability_Beastmaster_WildAxes",
                            &SchemaClassBindingStorage<CDAC_Ability_Beastmaster_WildAxes>::s_Binding, &g_CDAC_Ability_Beastmaster_WildAxes_DataDescMap);
// src: server.dll:0x12af90 (695 B): getter; cache pointer server.dll:0x126fe60, initialiser server.dll:0x012250 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Beastmaster_WildAxes);
ENTITY_CLASS_GETTER(CDAC_Ability_Beastmaster_WildAxes, CBaseEntity)

extern datamap_t g_CDAC_Ability_Sven_GodsStrength_DataDescMap; // src: server.dll:0x1142228; guess: name (the class's m_DataMap)
// src: str "sven_gods_strength" / "CDAC_Ability_Sven_GodsStrength"; info static server.dll:0x129f040, schema binding server.dll:0x1145a40, data description map server.dll:0x1142228
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Sven_GodsStrength, CDAC_Ability, "sven_gods_strength", "CDAC_Ability_Sven_GodsStrength",
                            &SchemaClassBindingStorage<CDAC_Ability_Sven_GodsStrength>::s_Binding, &g_CDAC_Ability_Sven_GodsStrength_DataDescMap);
// src: server.dll:0x12d190 (695 B): getter; cache pointer server.dll:0x126fe68, initialiser server.dll:0x0122a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Sven_GodsStrength);
ENTITY_CLASS_GETTER(CDAC_Ability_Sven_GodsStrength, CBaseEntity)

extern datamap_t g_CDAC_Ability_Sven_Cleave_DataDescMap; // src: server.dll:0x11421e0; guess: name (the class's m_DataMap)
// src: str "sven_cleave" / "CDAC_Ability_Sven_Cleave"; info static server.dll:0x129f008, schema binding server.dll:0x1145ab0, data description map server.dll:0x11421e0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Sven_Cleave, CDAC_Ability, "sven_cleave", "CDAC_Ability_Sven_Cleave",
                            &SchemaClassBindingStorage<CDAC_Ability_Sven_Cleave>::s_Binding, &g_CDAC_Ability_Sven_Cleave_DataDescMap);
// src: server.dll:0x12de80 (695 B): getter; cache pointer server.dll:0x126fe70, initialiser server.dll:0x0122f0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Sven_Cleave);
ENTITY_CLASS_GETTER(CDAC_Ability_Sven_Cleave, CBaseEntity)

extern datamap_t g_CDAC_Ability_Lifestealer_Feast_DataDescMap; // src: server.dll:0x1142198; guess: name (the class's m_DataMap)
// src: str "life_stealer_feast" / "CDAC_Ability_Lifestealer_Feast"; info static server.dll:0x129efd0, schema binding server.dll:0x1145b20, data description map server.dll:0x1142198
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Lifestealer_Feast, CDAC_Ability, "life_stealer_feast", "CDAC_Ability_Lifestealer_Feast",
                            &SchemaClassBindingStorage<CDAC_Ability_Lifestealer_Feast>::s_Binding, &g_CDAC_Ability_Lifestealer_Feast_DataDescMap);
// src: server.dll:0x12e610 (695 B): getter; cache pointer server.dll:0x126fe78, initialiser server.dll:0x012340 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Lifestealer_Feast);
ENTITY_CLASS_GETTER(CDAC_Ability_Lifestealer_Feast, CBaseEntity)

extern datamap_t g_CDAC_Ability_Sven_Great_Cleave_DataDescMap; // src: server.dll:0x1142150; guess: name (the class's m_DataMap)
// src: str "sven_great_cleave" / "CDAC_Ability_Sven_Great_Cleave"; info static server.dll:0x129ef98, schema binding server.dll:0x1145b90, data description map server.dll:0x1142150
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Sven_Great_Cleave, CDAC_Ability, "sven_great_cleave", "CDAC_Ability_Sven_Great_Cleave",
                            &SchemaClassBindingStorage<CDAC_Ability_Sven_Great_Cleave>::s_Binding, &g_CDAC_Ability_Sven_Great_Cleave_DataDescMap);
// src: server.dll:0x12edb0 (695 B): getter; cache pointer server.dll:0x126fe80, initialiser server.dll:0x012390 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Sven_Great_Cleave);
ENTITY_CLASS_GETTER(CDAC_Ability_Sven_Great_Cleave, CBaseEntity)

extern datamap_t g_CDAC_Ability_Warlock_Shadow_Word_DataDescMap; // src: server.dll:0x1142108; guess: name (the class's m_DataMap)
// src: str "warlock_shadow_word" / "CDAC_Ability_Warlock_Shadow_Word"; info static server.dll:0x129ef60, schema binding server.dll:0x1145c00, data description map server.dll:0x1142108
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Warlock_Shadow_Word, CDAC_Ability, "warlock_shadow_word", "CDAC_Ability_Warlock_Shadow_Word",
                            &SchemaClassBindingStorage<CDAC_Ability_Warlock_Shadow_Word>::s_Binding, &g_CDAC_Ability_Warlock_Shadow_Word_DataDescMap);
// src: server.dll:0x12f580 (695 B): getter; cache pointer server.dll:0x126fe88, initialiser server.dll:0x0123e0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Warlock_Shadow_Word);
ENTITY_CLASS_GETTER(CDAC_Ability_Warlock_Shadow_Word, CBaseEntity)

extern datamap_t g_CDAC_Ability_Bloodseeker_BloodRage_DataDescMap; // src: server.dll:0x11420c0; guess: name (the class's m_DataMap)
// src: str "bloodseeker_blood_rage" / "CDAC_Ability_Bloodseeker_BloodRage"; info static server.dll:0x129ef28, schema binding server.dll:0x1145c70, data description map server.dll:0x11420c0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Bloodseeker_BloodRage, CDAC_Ability, "bloodseeker_blood_rage", "CDAC_Ability_Bloodseeker_BloodRage",
                            &SchemaClassBindingStorage<CDAC_Ability_Bloodseeker_BloodRage>::s_Binding, &g_CDAC_Ability_Bloodseeker_BloodRage_DataDescMap);
// src: server.dll:0x130f20 (695 B): getter; cache pointer server.dll:0x126fe90, initialiser server.dll:0x012430 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Bloodseeker_BloodRage);
ENTITY_CLASS_GETTER(CDAC_Ability_Bloodseeker_BloodRage, CBaseEntity)

extern datamap_t g_CDAC_ArcWarden_MagneticField_DataDescMap; // src: server.dll:0x1142078; guess: name (the class's m_DataMap)
// src: str "arc_warden_magnetic_field" / "CDAC_ArcWarden_MagneticField"; info static server.dll:0x129eef0, schema binding server.dll:0x1145ce0, data description map server.dll:0x1142078
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_ArcWarden_MagneticField, CDAC_Ability, "arc_warden_magnetic_field", "CDAC_ArcWarden_MagneticField",
                            &SchemaClassBindingStorage<CDAC_ArcWarden_MagneticField>::s_Binding, &g_CDAC_ArcWarden_MagneticField_DataDescMap);
// src: server.dll:0x131d20 (695 B): getter; cache pointer server.dll:0x126fe98, initialiser server.dll:0x012480 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_ArcWarden_MagneticField);
ENTITY_CLASS_GETTER(CDAC_ArcWarden_MagneticField, CBaseEntity)

extern datamap_t g_CDAC_ArcWarden_TempestDouble_DataDescMap; // src: server.dll:0x1142010; guess: name (the class's m_DataMap)
// src: str "arc_warden_tempest_double" / "CDAC_ArcWarden_TempestDouble"; info static server.dll:0x129eeb8, schema binding server.dll:0x1145d50, data description map server.dll:0x1142010
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_ArcWarden_TempestDouble, CDAC_Ability, "arc_warden_tempest_double", "CDAC_ArcWarden_TempestDouble",
                            &SchemaClassBindingStorage<CDAC_ArcWarden_TempestDouble>::s_Binding, &g_CDAC_ArcWarden_TempestDouble_DataDescMap);
// src: server.dll:0x133190 (695 B): getter; cache pointer server.dll:0x126fea0, initialiser server.dll:0x0124d0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_ArcWarden_TempestDouble);
ENTITY_CLASS_GETTER(CDAC_ArcWarden_TempestDouble, CBaseEntity)

extern datamap_t g_CDAC_ArcWarden_TempestDouble_NoItems_DataDescMap; // src: server.dll:0x1141fc8; guess: name (the class's m_DataMap)
// src: str "arc_warden_tempest_double_no_items" / "CDAC_ArcWarden_TempestDouble_NoItems"; info static server.dll:0x129ee80, schema binding server.dll:0x1145dc0, data description map server.dll:0x1141fc8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_ArcWarden_TempestDouble_NoItems, CDAC_Ability, "arc_warden_tempest_double_no_items", "CDAC_ArcWarden_TempestDouble_NoItems",
                            &SchemaClassBindingStorage<CDAC_ArcWarden_TempestDouble_NoItems>::s_Binding, &g_CDAC_ArcWarden_TempestDouble_NoItems_DataDescMap);
// src: server.dll:0x135090 (695 B): getter; cache pointer server.dll:0x126fea8, initialiser server.dll:0x012520 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_ArcWarden_TempestDouble_NoItems);
ENTITY_CLASS_GETTER(CDAC_ArcWarden_TempestDouble_NoItems, CBaseEntity)

extern datamap_t g_CDAC_Ability_SandKing_CausticFinale_DataDescMap; // src: server.dll:0x1141f80; guess: name (the class's m_DataMap)
// src: str "sandking_caustic_finale" / "CDAC_Ability_SandKing_CausticFinale"; info static server.dll:0x129ee48, schema binding server.dll:0x1145e30, data description map server.dll:0x1141f80
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_SandKing_CausticFinale, CDAC_Ability, "sandking_caustic_finale", "CDAC_Ability_SandKing_CausticFinale",
                            &SchemaClassBindingStorage<CDAC_Ability_SandKing_CausticFinale>::s_Binding, &g_CDAC_Ability_SandKing_CausticFinale_DataDescMap);
// src: server.dll:0x1361e0 (695 B): getter; cache pointer server.dll:0x126feb0, initialiser server.dll:0x012570 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_SandKing_CausticFinale);
ENTITY_CLASS_GETTER(CDAC_Ability_SandKing_CausticFinale, CBaseEntity)

extern datamap_t g_CDAC_Ability_Medusa_SplitShot_DataDescMap; // src: server.dll:0x1141f38; guess: name (the class's m_DataMap)
// src: str "medusa_split_shot" / "CDAC_Ability_Medusa_SplitShot"; info static server.dll:0x129ee10, schema binding server.dll:0x1145ea0, data description map server.dll:0x1141f38
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Medusa_SplitShot, CDAC_Ability, "medusa_split_shot", "CDAC_Ability_Medusa_SplitShot",
                            &SchemaClassBindingStorage<CDAC_Ability_Medusa_SplitShot>::s_Binding, &g_CDAC_Ability_Medusa_SplitShot_DataDescMap);
// src: server.dll:0x137890 (695 B): getter; cache pointer server.dll:0x126feb8, initialiser server.dll:0x0125c0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Medusa_SplitShot);
ENTITY_CLASS_GETTER(CDAC_Ability_Medusa_SplitShot, CBaseEntity)

extern datamap_t g_CDAC_Ability_BlackDragon_SplashAttack_DataDescMap; // src: server.dll:0x1141ef0; guess: name (the class's m_DataMap)
// src: str "black_dragon_splash_attack" / "CDAC_Ability_BlackDragon_SplashAttack"; info static server.dll:0x129edd8, schema binding server.dll:0x1145f10, data description map server.dll:0x1141ef0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_BlackDragon_SplashAttack, CDAC_Ability, "black_dragon_splash_attack", "CDAC_Ability_BlackDragon_SplashAttack",
                            &SchemaClassBindingStorage<CDAC_Ability_BlackDragon_SplashAttack>::s_Binding, &g_CDAC_Ability_BlackDragon_SplashAttack_DataDescMap);
// src: server.dll:0x138770 (695 B): getter; cache pointer server.dll:0x126fec0, initialiser server.dll:0x012610 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_BlackDragon_SplashAttack);
ENTITY_CLASS_GETTER(CDAC_Ability_BlackDragon_SplashAttack, CBaseEntity)

extern datamap_t g_CDAC_Ability_Roshan_SpellImmune_DataDescMap; // src: server.dll:0x1141ea8; guess: name (the class's m_DataMap)
// src: str "roshan_spell_immune" / "CDAC_Ability_Roshan_SpellImmune"; info static server.dll:0x129eda0, schema binding server.dll:0x1145f80, data description map server.dll:0x1141ea8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Roshan_SpellImmune, CDAC_Ability, "roshan_spell_immune", "CDAC_Ability_Roshan_SpellImmune",
                            &SchemaClassBindingStorage<CDAC_Ability_Roshan_SpellImmune>::s_Binding, &g_CDAC_Ability_Roshan_SpellImmune_DataDescMap);
// src: server.dll:0x138e30 (695 B): getter; cache pointer server.dll:0x126fec8, initialiser server.dll:0x012660 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Roshan_SpellImmune);
ENTITY_CLASS_GETTER(CDAC_Ability_Roshan_SpellImmune, CBaseEntity)

extern datamap_t g_CDAC_Thunder_Lizard_Bloodlust_DataDescMap; // src: server.dll:0x1141e60; guess: name (the class's m_DataMap)
// src: str "thunder_lizard_bloodlust" / "CDAC_Thunder_Lizard_Bloodlust"; info static server.dll:0x129ed68, schema binding server.dll:0x1145ff0, data description map server.dll:0x1141e60
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Thunder_Lizard_Bloodlust, CDAC_Ability, "thunder_lizard_bloodlust", "CDAC_Thunder_Lizard_Bloodlust",
                            &SchemaClassBindingStorage<CDAC_Thunder_Lizard_Bloodlust>::s_Binding, &g_CDAC_Thunder_Lizard_Bloodlust_DataDescMap);
// src: server.dll:0x139560 (695 B): getter; cache pointer server.dll:0x126fed0, initialiser server.dll:0x0126b0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Thunder_Lizard_Bloodlust);
ENTITY_CLASS_GETTER(CDAC_Thunder_Lizard_Bloodlust, CBaseEntity)

extern datamap_t g_CDAC_Ability_FacelessVoid_TimeWalk_DataDescMap; // src: server.dll:0x1141e18; guess: name (the class's m_DataMap)
// src: str "faceless_void_time_walk" / "CDAC_Ability_FacelessVoid_TimeWalk"; info static server.dll:0x129ed30, schema binding server.dll:0x1146060, data description map server.dll:0x1141e18
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_FacelessVoid_TimeWalk, CDAC_Ability, "faceless_void_time_walk", "CDAC_Ability_FacelessVoid_TimeWalk",
                            &SchemaClassBindingStorage<CDAC_Ability_FacelessVoid_TimeWalk>::s_Binding, &g_CDAC_Ability_FacelessVoid_TimeWalk_DataDescMap);
// src: server.dll:0x13b2e0 (695 B): getter; cache pointer server.dll:0x126fed8, initialiser server.dll:0x012700 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_FacelessVoid_TimeWalk);
ENTITY_CLASS_GETTER(CDAC_Ability_FacelessVoid_TimeWalk, CBaseEntity)

extern datamap_t g_CDAC_Ability_FacelessVoid_Chronocube_DataDescMap; // src: server.dll:0x1141db0; guess: name (the class's m_DataMap)
// src: str "faceless_void_chronocube" / "CDAC_Ability_FacelessVoid_Chronocube"; info static server.dll:0x129ecf8, schema binding server.dll:0x11460d0, data description map server.dll:0x1141db0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_FacelessVoid_Chronocube, CDAC_Ability, "faceless_void_chronocube", "CDAC_Ability_FacelessVoid_Chronocube",
                            &SchemaClassBindingStorage<CDAC_Ability_FacelessVoid_Chronocube>::s_Binding, &g_CDAC_Ability_FacelessVoid_Chronocube_DataDescMap);
// src: server.dll:0x13c480 (695 B): getter; cache pointer server.dll:0x126fee0, initialiser server.dll:0x012750 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_FacelessVoid_Chronocube);
ENTITY_CLASS_GETTER(CDAC_Ability_FacelessVoid_Chronocube, CBaseEntity)

extern datamap_t g_CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake_DataDescMap; // src: server.dll:0x1141d68; guess: name (the class's m_DataMap)
// src: str "legion_commander_will_of_the_bullsnake" / "CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake"; info static server.dll:0x129ecc0, schema binding server.dll:0x1146140, data description map server.dll:0x1141d68
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake, CDAC_Ability, "legion_commander_will_of_the_bullsnake", "CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake",
                            &SchemaClassBindingStorage<CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake>::s_Binding, &g_CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake_DataDescMap);
// src: server.dll:0x13e0b0 (695 B): getter; cache pointer server.dll:0x126fee8, initialiser server.dll:0x0127a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake);
ENTITY_CLASS_GETTER(CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake, CBaseEntity)

extern datamap_t g_CDAC_Ability_Legion_Commander_Duel_DataDescMap; // src: server.dll:0x1141d20; guess: name (the class's m_DataMap)
// src: str "legion_commander_duel" / "CDAC_Ability_Legion_Commander_Duel"; info static server.dll:0x129ec88, schema binding server.dll:0x11461b0, data description map server.dll:0x1141d20
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Legion_Commander_Duel, CDAC_Ability, "legion_commander_duel", "CDAC_Ability_Legion_Commander_Duel",
                            &SchemaClassBindingStorage<CDAC_Ability_Legion_Commander_Duel>::s_Binding, &g_CDAC_Ability_Legion_Commander_Duel_DataDescMap);
// src: server.dll:0x13e6f0 (695 B): getter; cache pointer server.dll:0x126fef0, initialiser server.dll:0x0127f0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Legion_Commander_Duel);
ENTITY_CLASS_GETTER(CDAC_Ability_Legion_Commander_Duel, CBaseEntity)

extern datamap_t g_CDAC_Ability_Nyx_Assassin_SpikedCarapace_DataDescMap; // src: server.dll:0x1141cd8; guess: name (the class's m_DataMap)
// src: str "nyx_assassin_spiked_carapace" / "CDAC_Ability_Nyx_Assassin_SpikedCarapace"; info static server.dll:0x129ec50, schema binding server.dll:0x1146220, data description map server.dll:0x1141cd8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Nyx_Assassin_SpikedCarapace, CDAC_Ability, "nyx_assassin_spiked_carapace", "CDAC_Ability_Nyx_Assassin_SpikedCarapace",
                            &SchemaClassBindingStorage<CDAC_Ability_Nyx_Assassin_SpikedCarapace>::s_Binding, &g_CDAC_Ability_Nyx_Assassin_SpikedCarapace_DataDescMap);
// src: server.dll:0x1429b0 (695 B): getter; cache pointer server.dll:0x126fef8, initialiser server.dll:0x012840 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Nyx_Assassin_SpikedCarapace);
ENTITY_CLASS_GETTER(CDAC_Ability_Nyx_Assassin_SpikedCarapace, CBaseEntity)

extern datamap_t g_CDAC_Ability_Nyx_Assassin_Vendetta_DataDescMap; // src: server.dll:0x1141c90; guess: name (the class's m_DataMap)
// src: str "nyx_assassin_vendetta" / "CDAC_Ability_Nyx_Assassin_Vendetta"; info static server.dll:0x129ec18, schema binding server.dll:0x1146290, data description map server.dll:0x1141c90
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Nyx_Assassin_Vendetta, CDAC_Ability, "nyx_assassin_vendetta", "CDAC_Ability_Nyx_Assassin_Vendetta",
                            &SchemaClassBindingStorage<CDAC_Ability_Nyx_Assassin_Vendetta>::s_Binding, &g_CDAC_Ability_Nyx_Assassin_Vendetta_DataDescMap);
// src: server.dll:0x143970 (695 B): getter; cache pointer server.dll:0x126ff00, initialiser server.dll:0x012890 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Nyx_Assassin_Vendetta);
ENTITY_CLASS_GETTER(CDAC_Ability_Nyx_Assassin_Vendetta, CBaseEntity)

extern datamap_t g_CDAC_Ability_Weaver_Shukuchi_DataDescMap; // src: server.dll:0x1141bc0; guess: name (the class's m_DataMap)
// src: str "weaver_shukuchi" / "CDAC_Ability_Weaver_Shukuchi"; info static server.dll:0x129ebe0, schema binding server.dll:0x1146300, data description map server.dll:0x1141bc0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Weaver_Shukuchi, CDAC_Ability, "weaver_shukuchi", "CDAC_Ability_Weaver_Shukuchi",
                            &SchemaClassBindingStorage<CDAC_Ability_Weaver_Shukuchi>::s_Binding, &g_CDAC_Ability_Weaver_Shukuchi_DataDescMap);
// src: server.dll:0x144690 (695 B): getter; cache pointer server.dll:0x126ff08, initialiser server.dll:0x0128e0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Weaver_Shukuchi);
ENTITY_CLASS_GETTER(CDAC_Ability_Weaver_Shukuchi, CBaseEntity)

extern datamap_t g_CDAC_Ability_Broodmother_Spin_Web_DataDescMap; // src: server.dll:0x1141b78; guess: name (the class's m_DataMap)
// src: str "broodmother_spin_web" / "CDAC_Ability_Broodmother_Spin_Web"; info static server.dll:0x129eba8, schema binding server.dll:0x1146370, data description map server.dll:0x1141b78
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Broodmother_Spin_Web, CDAC_Ability, "broodmother_spin_web", "CDAC_Ability_Broodmother_Spin_Web",
                            &SchemaClassBindingStorage<CDAC_Ability_Broodmother_Spin_Web>::s_Binding, &g_CDAC_Ability_Broodmother_Spin_Web_DataDescMap);
// src: server.dll:0x148130 (695 B): getter; cache pointer server.dll:0x126ff10, initialiser server.dll:0x012930 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Broodmother_Spin_Web);
ENTITY_CLASS_GETTER(CDAC_Ability_Broodmother_Spin_Web, CBaseEntity)

extern datamap_t g_CDAC_Ability_Broodmother_Spawn_Spiderlings_DataDescMap; // src: server.dll:0x1141b30; guess: name (the class's m_DataMap)
// src: str "broodmother_spawn_spiderlings" / "CDAC_Ability_Broodmother_Spawn_Spiderlings"; info static server.dll:0x129eb70, schema binding server.dll:0x11463e0, data description map server.dll:0x1141b30
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Broodmother_Spawn_Spiderlings, CDAC_Ability, "broodmother_spawn_spiderlings", "CDAC_Ability_Broodmother_Spawn_Spiderlings",
                            &SchemaClassBindingStorage<CDAC_Ability_Broodmother_Spawn_Spiderlings>::s_Binding, &g_CDAC_Ability_Broodmother_Spawn_Spiderlings_DataDescMap);
// src: server.dll:0x148f30 (695 B): getter; cache pointer server.dll:0x126ff18, initialiser server.dll:0x012980 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Broodmother_Spawn_Spiderlings);
ENTITY_CLASS_GETTER(CDAC_Ability_Broodmother_Spawn_Spiderlings, CBaseEntity)

extern datamap_t g_CDAC_Enigma_Primordial_Bonus_DataDescMap; // src: server.dll:0x1141ae8; guess: name (the class's m_DataMap)
// src: str "enigma_primordial_bonus" / "CDAC_Enigma_Primordial_Bonus"; info static server.dll:0x129eb38, schema binding server.dll:0x1146450, data description map server.dll:0x1141ae8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Enigma_Primordial_Bonus, CDAC_Ability, "enigma_primordial_bonus", "CDAC_Enigma_Primordial_Bonus",
                            &SchemaClassBindingStorage<CDAC_Enigma_Primordial_Bonus>::s_Binding, &g_CDAC_Enigma_Primordial_Bonus_DataDescMap);
// src: server.dll:0x14b1a0 (695 B): getter; cache pointer server.dll:0x126ff20, initialiser server.dll:0x0129d0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Enigma_Primordial_Bonus);
ENTITY_CLASS_GETTER(CDAC_Enigma_Primordial_Bonus, CBaseEntity)

extern datamap_t g_CDAC_Gyrocopter_Deadeye_Bonus_DataDescMap; // src: server.dll:0x1141aa0; guess: name (the class's m_DataMap)
// src: str "gyrocopter_deadeye_bonus" / "CDAC_Gyrocopter_Deadeye_Bonus"; info static server.dll:0x129eb00, schema binding server.dll:0x11464c0, data description map server.dll:0x1141aa0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Gyrocopter_Deadeye_Bonus, CDAC_Ability, "gyrocopter_deadeye_bonus", "CDAC_Gyrocopter_Deadeye_Bonus",
                            &SchemaClassBindingStorage<CDAC_Gyrocopter_Deadeye_Bonus>::s_Binding, &g_CDAC_Gyrocopter_Deadeye_Bonus_DataDescMap);
// src: server.dll:0x14b5c0 (695 B): getter; cache pointer server.dll:0x126ff28, initialiser server.dll:0x012a20 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Gyrocopter_Deadeye_Bonus);
ENTITY_CLASS_GETTER(CDAC_Gyrocopter_Deadeye_Bonus, CBaseEntity)

extern datamap_t g_CDAC_FacelessVoid_Assassin_Bonus_DataDescMap; // src: server.dll:0x1141a58; guess: name (the class's m_DataMap)
// src: str "faceless_void_assassin_bonus" / "CDAC_FacelessVoid_Assassin_Bonus"; info static server.dll:0x129eac8, schema binding server.dll:0x1146530, data description map server.dll:0x1141a58
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_FacelessVoid_Assassin_Bonus, CDAC_Ability, "faceless_void_assassin_bonus", "CDAC_FacelessVoid_Assassin_Bonus",
                            &SchemaClassBindingStorage<CDAC_FacelessVoid_Assassin_Bonus>::s_Binding, &g_CDAC_FacelessVoid_Assassin_Bonus_DataDescMap);
// src: server.dll:0x14be50 (695 B): getter; cache pointer server.dll:0x126ff30, initialiser server.dll:0x012a70 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_FacelessVoid_Assassin_Bonus);
ENTITY_CLASS_GETTER(CDAC_FacelessVoid_Assassin_Bonus, CBaseEntity)

extern datamap_t g_CDAC_Lich_Mage_Bonus_DataDescMap; // src: server.dll:0x1141a10; guess: name (the class's m_DataMap)
// src: str "lich_mage_bonus" / "CDAC_Lich_Mage_Bonus"; info static server.dll:0x129ea90, schema binding server.dll:0x11465a0, data description map server.dll:0x1141a10
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Lich_Mage_Bonus, CDAC_Ability, "lich_mage_bonus", "CDAC_Lich_Mage_Bonus",
                            &SchemaClassBindingStorage<CDAC_Lich_Mage_Bonus>::s_Binding, &g_CDAC_Lich_Mage_Bonus_DataDescMap);
// src: server.dll:0x14c570 (695 B): getter; cache pointer server.dll:0x126ff38, initialiser server.dll:0x012ac0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Lich_Mage_Bonus);
ENTITY_CLASS_GETTER(CDAC_Lich_Mage_Bonus, CBaseEntity)

extern datamap_t g_CDAC_Medusa_Hunter_Bonus_DataDescMap; // src: server.dll:0x11419c8; guess: name (the class's m_DataMap)
// src: str "medusa_hunter_bonus" / "CDAC_Medusa_Hunter_Bonus"; info static server.dll:0x129ea58, schema binding server.dll:0x1146610, data description map server.dll:0x11419c8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Medusa_Hunter_Bonus, CDAC_Ability, "medusa_hunter_bonus", "CDAC_Medusa_Hunter_Bonus",
                            &SchemaClassBindingStorage<CDAC_Medusa_Hunter_Bonus>::s_Binding, &g_CDAC_Medusa_Hunter_Bonus_DataDescMap);
// src: server.dll:0x14c910 (695 B): getter; cache pointer server.dll:0x126ff40, initialiser server.dll:0x012b10 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Medusa_Hunter_Bonus);
ENTITY_CLASS_GETTER(CDAC_Medusa_Hunter_Bonus, CBaseEntity)

extern datamap_t g_CDAC_Techies_Inventor_Bonus_DataDescMap; // src: server.dll:0x1141980; guess: name (the class's m_DataMap)
// src: str "techies_inventor_bonus" / "CDAC_Techies_Inventor_Bonus"; info static server.dll:0x129ea20, schema binding server.dll:0x1146680, data description map server.dll:0x1141980
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Techies_Inventor_Bonus, CDAC_Ability, "techies_inventor_bonus", "CDAC_Techies_Inventor_Bonus",
                            &SchemaClassBindingStorage<CDAC_Techies_Inventor_Bonus>::s_Binding, &g_CDAC_Techies_Inventor_Bonus_DataDescMap);
// src: server.dll:0x14cfb0 (695 B): getter; cache pointer server.dll:0x126ff48, initialiser server.dll:0x012b60 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Techies_Inventor_Bonus);
ENTITY_CLASS_GETTER(CDAC_Techies_Inventor_Bonus, CBaseEntity)

extern datamap_t g_CDAC_VoidSpirit_Spirit_Bonus_DataDescMap; // src: server.dll:0x1141938; guess: name (the class's m_DataMap)
// src: str "void_spirit_spirit_bonus" / "CDAC_VoidSpirit_Spirit_Bonus"; info static server.dll:0x129e9e8, schema binding server.dll:0x11466f0, data description map server.dll:0x1141938
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_VoidSpirit_Spirit_Bonus, CDAC_Ability, "void_spirit_spirit_bonus", "CDAC_VoidSpirit_Spirit_Bonus",
                            &SchemaClassBindingStorage<CDAC_VoidSpirit_Spirit_Bonus>::s_Binding, &g_CDAC_VoidSpirit_Spirit_Bonus_DataDescMap);
// src: server.dll:0x14d2c0 (695 B): getter; cache pointer server.dll:0x126ff50, initialiser server.dll:0x012bb0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_VoidSpirit_Spirit_Bonus);
ENTITY_CLASS_GETTER(CDAC_VoidSpirit_Spirit_Bonus, CBaseEntity)

extern datamap_t g_CDAC_Warlord_Troll_Bonus_DataDescMap; // src: server.dll:0x11418f0; guess: name (the class's m_DataMap)
// src: str "troll_warlord_troll_bonus" / "CDAC_Warlord_Troll_Bonus"; info static server.dll:0x129e9b0, schema binding server.dll:0x1146760, data description map server.dll:0x11418f0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Warlord_Troll_Bonus, CDAC_Ability, "troll_warlord_troll_bonus", "CDAC_Warlord_Troll_Bonus",
                            &SchemaClassBindingStorage<CDAC_Warlord_Troll_Bonus>::s_Binding, &g_CDAC_Warlord_Troll_Bonus_DataDescMap);
// src: server.dll:0x14d5d0 (695 B): getter; cache pointer server.dll:0x126ff58, initialiser server.dll:0x012c00 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Warlord_Troll_Bonus);
ENTITY_CLASS_GETTER(CDAC_Warlord_Troll_Bonus, CBaseEntity)

extern datamap_t g_CDAC_Disruptor_Warlock_Bonus_DataDescMap; // src: server.dll:0x11418a8; guess: name (the class's m_DataMap)
// src: str "disruptor_warlock_bonus" / "CDAC_Disruptor_Warlock_Bonus"; info static server.dll:0x129e978, schema binding server.dll:0x11467d0, data description map server.dll:0x11418a8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Disruptor_Warlock_Bonus, CDAC_Ability, "disruptor_warlock_bonus", "CDAC_Disruptor_Warlock_Bonus",
                            &SchemaClassBindingStorage<CDAC_Disruptor_Warlock_Bonus>::s_Binding, &g_CDAC_Disruptor_Warlock_Bonus_DataDescMap);
// src: server.dll:0x14df30 (695 B): getter; cache pointer server.dll:0x126ff60, initialiser server.dll:0x012c50 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Disruptor_Warlock_Bonus);
ENTITY_CLASS_GETTER(CDAC_Disruptor_Warlock_Bonus, CBaseEntity)

extern datamap_t g_CDAC_Sven_Knight_Bonus_DataDescMap; // src: server.dll:0x1141860; guess: name (the class's m_DataMap)
// src: str "sven_knight_bonus" / "CDAC_Sven_Knight_Bonus"; info static server.dll:0x129e940, schema binding server.dll:0x1146840, data description map server.dll:0x1141860
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Sven_Knight_Bonus, CDAC_Ability, "sven_knight_bonus", "CDAC_Sven_Knight_Bonus",
                            &SchemaClassBindingStorage<CDAC_Sven_Knight_Bonus>::s_Binding, &g_CDAC_Sven_Knight_Bonus_DataDescMap);
// src: server.dll:0x14e240 (695 B): getter; cache pointer server.dll:0x126ff68, initialiser server.dll:0x012ca0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Sven_Knight_Bonus);
ENTITY_CLASS_GETTER(CDAC_Sven_Knight_Bonus, CBaseEntity)

extern datamap_t g_CDAC_Ability_Hobgen_Firebomb_DataDescMap; // src: server.dll:0x1141818; guess: name (the class's m_DataMap)
// src: str "hobgen_firebomb" / "CDAC_Ability_Hobgen_Firebomb"; info static server.dll:0x129e908, schema binding server.dll:0x11468b0, data description map server.dll:0x1141818
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Hobgen_Firebomb, CDAC_Ability, "hobgen_firebomb", "CDAC_Ability_Hobgen_Firebomb",
                            &SchemaClassBindingStorage<CDAC_Ability_Hobgen_Firebomb>::s_Binding, &g_CDAC_Ability_Hobgen_Firebomb_DataDescMap);
// src: server.dll:0x14f490 (695 B): getter; cache pointer server.dll:0x126ff70, initialiser server.dll:0x012cf0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Hobgen_Firebomb);
ENTITY_CLASS_GETTER(CDAC_Ability_Hobgen_Firebomb, CBaseEntity)

extern datamap_t g_CDAC_Ability_Wisp_Tether_DataDescMap; // src: server.dll:0x11417b0; guess: name (the class's m_DataMap)
// src: str "wisp_tether" / "CDAC_Ability_Wisp_Tether"; info static server.dll:0x129e8d0, schema binding server.dll:0x1146920, data description map server.dll:0x11417b0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Wisp_Tether, CDAC_Ability, "wisp_tether", "CDAC_Ability_Wisp_Tether",
                            &SchemaClassBindingStorage<CDAC_Ability_Wisp_Tether>::s_Binding, &g_CDAC_Ability_Wisp_Tether_DataDescMap);
// src: server.dll:0x1503a0 (695 B): getter; cache pointer server.dll:0x126ff78, initialiser server.dll:0x012d40 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Wisp_Tether);
ENTITY_CLASS_GETTER(CDAC_Ability_Wisp_Tether, CBaseEntity)

extern datamap_t g_CDAC_Ability_Wisp_Relocate_DataDescMap; // src: server.dll:0x1141768; guess: name (the class's m_DataMap)
// src: str "wisp_relocate" / "CDAC_Ability_Wisp_Relocate"; info static server.dll:0x129e898, schema binding server.dll:0x1146990, data description map server.dll:0x1141768
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Wisp_Relocate, CDAC_Ability, "wisp_relocate", "CDAC_Ability_Wisp_Relocate",
                            &SchemaClassBindingStorage<CDAC_Ability_Wisp_Relocate>::s_Binding, &g_CDAC_Ability_Wisp_Relocate_DataDescMap);
// src: server.dll:0x152f70 (695 B): getter; cache pointer server.dll:0x126ff80, initialiser server.dll:0x012d90 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Wisp_Relocate);
ENTITY_CLASS_GETTER(CDAC_Ability_Wisp_Relocate, CBaseEntity)

extern datamap_t g_CDAC_Ability_Magnus_Empower_DataDescMap; // src: server.dll:0x1141720; guess: name (the class's m_DataMap)
// src: str "magnataur_empower" / "CDAC_Ability_Magnus_Empower"; info static server.dll:0x129e860, schema binding server.dll:0x1146a00, data description map server.dll:0x1141720
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Magnus_Empower, CDAC_Ability, "magnataur_empower", "CDAC_Ability_Magnus_Empower",
                            &SchemaClassBindingStorage<CDAC_Ability_Magnus_Empower>::s_Binding, &g_CDAC_Ability_Magnus_Empower_DataDescMap);
// src: server.dll:0x156000 (695 B): getter; cache pointer server.dll:0x126ff88, initialiser server.dll:0x012de0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Magnus_Empower);
ENTITY_CLASS_GETTER(CDAC_Ability_Magnus_Empower, CBaseEntity)

extern datamap_t g_CDAC_Ability_Shadow_Demon_Demonic_Purge_DataDescMap; // src: server.dll:0x11416d8; guess: name (the class's m_DataMap)
// src: str "shadow_demon_demonic_purge" / "CDAC_Ability_Shadow_Demon_Demonic_Purge"; info static server.dll:0x129e828, schema binding server.dll:0x1146a70, data description map server.dll:0x11416d8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Shadow_Demon_Demonic_Purge, CDAC_Ability, "shadow_demon_demonic_purge", "CDAC_Ability_Shadow_Demon_Demonic_Purge",
                            &SchemaClassBindingStorage<CDAC_Ability_Shadow_Demon_Demonic_Purge>::s_Binding, &g_CDAC_Ability_Shadow_Demon_Demonic_Purge_DataDescMap);
// src: server.dll:0x157000 (695 B): getter; cache pointer server.dll:0x126ff90, initialiser server.dll:0x012e30 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Shadow_Demon_Demonic_Purge);
ENTITY_CLASS_GETTER(CDAC_Ability_Shadow_Demon_Demonic_Purge, CBaseEntity)

extern datamap_t g_CDAC_Ability_Bristleback_QuillSpray_DataDescMap; // src: server.dll:0x1141690; guess: name (the class's m_DataMap)
// src: str "bristleback_quill_spray" / "CDAC_Ability_Bristleback_QuillSpray"; info static server.dll:0x129e7f0, schema binding server.dll:0x1146ae0, data description map server.dll:0x1141690
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Bristleback_QuillSpray, CDAC_Ability, "bristleback_quill_spray", "CDAC_Ability_Bristleback_QuillSpray",
                            &SchemaClassBindingStorage<CDAC_Ability_Bristleback_QuillSpray>::s_Binding, &g_CDAC_Ability_Bristleback_QuillSpray_DataDescMap);
// src: server.dll:0x158ff0 (695 B): getter; cache pointer server.dll:0x126ff98, initialiser server.dll:0x012e80 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Bristleback_QuillSpray);
ENTITY_CLASS_GETTER(CDAC_Ability_Bristleback_QuillSpray, CBaseEntity)

extern datamap_t g_CDAC_Ability_Dazzle_ShadowWave_DataDescMap; // src: server.dll:0x11415e8; guess: name (the class's m_DataMap)
// src: str "dazzle_shadow_wave" / "CDAC_Ability_Dazzle_ShadowWave"; info static server.dll:0x129e7b8, schema binding server.dll:0x1146b50, data description map server.dll:0x11415e8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Dazzle_ShadowWave, CDAC_Ability, "dazzle_shadow_wave", "CDAC_Ability_Dazzle_ShadowWave",
                            &SchemaClassBindingStorage<CDAC_Ability_Dazzle_ShadowWave>::s_Binding, &g_CDAC_Ability_Dazzle_ShadowWave_DataDescMap);
// src: server.dll:0x15a620 (695 B): getter; cache pointer server.dll:0x126ffa0, initialiser server.dll:0x012ed0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Dazzle_ShadowWave);
ENTITY_CLASS_GETTER(CDAC_Ability_Dazzle_ShadowWave, CBaseEntity)

extern datamap_t g_CDAC_Ability_CrystalMaiden_Frostbite_DataDescMap; // src: server.dll:0x11415a0; guess: name (the class's m_DataMap)
// src: str "crystal_maiden_frostbite" / "CDAC_Ability_CrystalMaiden_Frostbite"; info static server.dll:0x129e780, schema binding server.dll:0x1146bc0, data description map server.dll:0x11415a0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_CrystalMaiden_Frostbite, CDAC_Ability, "crystal_maiden_frostbite", "CDAC_Ability_CrystalMaiden_Frostbite",
                            &SchemaClassBindingStorage<CDAC_Ability_CrystalMaiden_Frostbite>::s_Binding, &g_CDAC_Ability_CrystalMaiden_Frostbite_DataDescMap);
// src: server.dll:0x15cd90 (695 B): getter; cache pointer server.dll:0x126ffa8, initialiser server.dll:0x012f20 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_CrystalMaiden_Frostbite);
ENTITY_CLASS_GETTER(CDAC_Ability_CrystalMaiden_Frostbite, CBaseEntity)

extern datamap_t g_CDAC_Ability_Storm_Spirit_Ball_Lightning_DataDescMap; // src: server.dll:0x11414f0; guess: name (the class's m_DataMap)
// src: str "storm_spirit_ball_lightning" / "CDAC_Ability_Storm_Spirit_Ball_Lightning"; info static server.dll:0x129e748, schema binding server.dll:0x1146c30, data description map server.dll:0x11414f0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Storm_Spirit_Ball_Lightning, CDAC_Ability, "storm_spirit_ball_lightning", "CDAC_Ability_Storm_Spirit_Ball_Lightning",
                            &SchemaClassBindingStorage<CDAC_Ability_Storm_Spirit_Ball_Lightning>::s_Binding, &g_CDAC_Ability_Storm_Spirit_Ball_Lightning_DataDescMap);
// src: server.dll:0x15da00 (695 B): getter; cache pointer server.dll:0x126ffb0, initialiser server.dll:0x012f70 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Storm_Spirit_Ball_Lightning);
ENTITY_CLASS_GETTER(CDAC_Ability_Storm_Spirit_Ball_Lightning, CBaseEntity)

extern datamap_t g_CDAC_Ability_EmberSpirit_SleightOfFist_DataDescMap; // src: server.dll:0x1141420; guess: name (the class's m_DataMap)
// src: str "ember_spirit_sleight_of_fist" / "CDAC_Ability_EmberSpirit_SleightOfFist"; info static server.dll:0x129e710, schema binding server.dll:0x1146ca0, data description map server.dll:0x1141420
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_EmberSpirit_SleightOfFist, CDAC_Ability, "ember_spirit_sleight_of_fist", "CDAC_Ability_EmberSpirit_SleightOfFist",
                            &SchemaClassBindingStorage<CDAC_Ability_EmberSpirit_SleightOfFist>::s_Binding, &g_CDAC_Ability_EmberSpirit_SleightOfFist_DataDescMap);
// src: server.dll:0x15f530 (695 B): getter; cache pointer server.dll:0x126ffb8, initialiser server.dll:0x012fc0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_EmberSpirit_SleightOfFist);
ENTITY_CLASS_GETTER(CDAC_Ability_EmberSpirit_SleightOfFist, CBaseEntity)

extern datamap_t g_CDAC_Ability_Earth_Spirit_Geomagnetic_Grip_DataDescMap; // src: server.dll:0x1141390; guess: name (the class's m_DataMap)
// src: str "earth_spirit_geomagnetic_grip" / "CDAC_Ability_Earth_Spirit_Geomagnetic_Grip"; info static server.dll:0x129e6d8, schema binding server.dll:0x1146d10, data description map server.dll:0x1141390
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Earth_Spirit_Geomagnetic_Grip, CDAC_Ability, "earth_spirit_geomagnetic_grip", "CDAC_Ability_Earth_Spirit_Geomagnetic_Grip",
                            &SchemaClassBindingStorage<CDAC_Ability_Earth_Spirit_Geomagnetic_Grip>::s_Binding, &g_CDAC_Ability_Earth_Spirit_Geomagnetic_Grip_DataDescMap);
// src: server.dll:0x1625b0 (695 B): getter; cache pointer server.dll:0x126ffc0, initialiser server.dll:0x013010 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Earth_Spirit_Geomagnetic_Grip);
ENTITY_CLASS_GETTER(CDAC_Ability_Earth_Spirit_Geomagnetic_Grip, CBaseEntity)

extern datamap_t g_CDAC_Ability_VoidSpirit_Dissimilate_DataDescMap; // src: server.dll:0x1141348; guess: name (the class's m_DataMap)
// src: str "void_spirit_dissimilate" / "CDAC_Ability_VoidSpirit_Dissimilate"; info static server.dll:0x129e6a0, schema binding server.dll:0x1146d80, data description map server.dll:0x1141348
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_VoidSpirit_Dissimilate, CDAC_Ability, "void_spirit_dissimilate", "CDAC_Ability_VoidSpirit_Dissimilate",
                            &SchemaClassBindingStorage<CDAC_Ability_VoidSpirit_Dissimilate>::s_Binding, &g_CDAC_Ability_VoidSpirit_Dissimilate_DataDescMap);
// src: server.dll:0x163e00 (695 B): getter; cache pointer server.dll:0x126ffc8, initialiser server.dll:0x013060 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_VoidSpirit_Dissimilate);
ENTITY_CLASS_GETTER(CDAC_Ability_VoidSpirit_Dissimilate, CBaseEntity)

extern datamap_t g_CDAC_Ability_GrannyLizard_ShotgunBlast_DataDescMap; // src: server.dll:0x11412e0; guess: name (the class's m_DataMap)
// src: str "granny_lizard_shotgun_blast" / "CDAC_Ability_GrannyLizard_ShotgunBlast"; info static server.dll:0x129e668, schema binding server.dll:0x1146df0, data description map server.dll:0x11412e0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_GrannyLizard_ShotgunBlast, CDAC_Ability, "granny_lizard_shotgun_blast", "CDAC_Ability_GrannyLizard_ShotgunBlast",
                            &SchemaClassBindingStorage<CDAC_Ability_GrannyLizard_ShotgunBlast>::s_Binding, &g_CDAC_Ability_GrannyLizard_ShotgunBlast_DataDescMap);
// src: server.dll:0x166fb0 (695 B): getter; cache pointer server.dll:0x126ffd0, initialiser server.dll:0x0130b0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_GrannyLizard_ShotgunBlast);
ENTITY_CLASS_GETTER(CDAC_Ability_GrannyLizard_ShotgunBlast, CBaseEntity)

extern datamap_t g_CDAC_Ability_GrannyLizard_Bazooka_DataDescMap; // src: server.dll:0x1141298; guess: name (the class's m_DataMap)
// src: str "granny_lizard_bazooka" / "CDAC_Ability_GrannyLizard_Bazooka"; info static server.dll:0x129e630, schema binding server.dll:0x1146e60, data description map server.dll:0x1141298
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_GrannyLizard_Bazooka, CDAC_Ability, "granny_lizard_bazooka", "CDAC_Ability_GrannyLizard_Bazooka",
                            &SchemaClassBindingStorage<CDAC_Ability_GrannyLizard_Bazooka>::s_Binding, &g_CDAC_Ability_GrannyLizard_Bazooka_DataDescMap);
// src: server.dll:0x168c70 (695 B): getter; cache pointer server.dll:0x126ffd8, initialiser server.dll:0x013100 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_GrannyLizard_Bazooka);
ENTITY_CLASS_GETTER(CDAC_Ability_GrannyLizard_Bazooka, CBaseEntity)

extern datamap_t g_CDAC_Ability_LegionCommander_ChampionBonus_DataDescMap; // src: server.dll:0x1141250; guess: name (the class's m_DataMap)
// src: str "legion_commander_champion_bonus" / "CDAC_Ability_LegionCommander_ChampionBonus"; info static server.dll:0x129e5f8, schema binding server.dll:0x1146ed0, data description map server.dll:0x1141250
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_LegionCommander_ChampionBonus, CDAC_Ability, "legion_commander_champion_bonus", "CDAC_Ability_LegionCommander_ChampionBonus",
                            &SchemaClassBindingStorage<CDAC_Ability_LegionCommander_ChampionBonus>::s_Binding, &g_CDAC_Ability_LegionCommander_ChampionBonus_DataDescMap);
// src: server.dll:0x16ba40 (695 B): getter; cache pointer server.dll:0x126ffe0, initialiser server.dll:0x013150 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_LegionCommander_ChampionBonus);
ENTITY_CLASS_GETTER(CDAC_Ability_LegionCommander_ChampionBonus, CBaseEntity)

extern datamap_t g_CDAC_Ability_EmberSpirit_Element_DataDescMap; // src: server.dll:0x1141208; guess: name (the class's m_DataMap)
// src: str "ember_spirit_element" / "CDAC_Ability_EmberSpirit_Element"; info static server.dll:0x129e5c0, schema binding server.dll:0x1146f40, data description map server.dll:0x1141208
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_EmberSpirit_Element, CDAC_Ability, "ember_spirit_element", "CDAC_Ability_EmberSpirit_Element",
                            &SchemaClassBindingStorage<CDAC_Ability_EmberSpirit_Element>::s_Binding, &g_CDAC_Ability_EmberSpirit_Element_DataDescMap);
// src: server.dll:0x16bd20 (695 B): getter; cache pointer server.dll:0x126ffe8, initialiser server.dll:0x0131a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_EmberSpirit_Element);
ENTITY_CLASS_GETTER(CDAC_Ability_EmberSpirit_Element, CBaseEntity)

extern datamap_t g_CDAC_Ability_VoidSpirit_Element_DataDescMap; // src: server.dll:0x11411c0; guess: name (the class's m_DataMap)
// src: str "void_spirit_element" / "CDAC_Ability_VoidSpirit_Element"; info static server.dll:0x129e588, schema binding server.dll:0x1146fb0, data description map server.dll:0x11411c0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_VoidSpirit_Element, CDAC_Ability, "void_spirit_element", "CDAC_Ability_VoidSpirit_Element",
                            &SchemaClassBindingStorage<CDAC_Ability_VoidSpirit_Element>::s_Binding, &g_CDAC_Ability_VoidSpirit_Element_DataDescMap);
// src: server.dll:0x16bff0 (695 B): getter; cache pointer server.dll:0x126fff0, initialiser server.dll:0x0131f0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_VoidSpirit_Element);
ENTITY_CLASS_GETTER(CDAC_Ability_VoidSpirit_Element, CBaseEntity)

extern datamap_t g_CDAC_Ability_StormSpirit_Element_DataDescMap; // src: server.dll:0x1141178; guess: name (the class's m_DataMap)
// src: str "storm_spirit_element" / "CDAC_Ability_StormSpirit_Element"; info static server.dll:0x129e550, schema binding server.dll:0x1147020, data description map server.dll:0x1141178
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_StormSpirit_Element, CDAC_Ability, "storm_spirit_element", "CDAC_Ability_StormSpirit_Element",
                            &SchemaClassBindingStorage<CDAC_Ability_StormSpirit_Element>::s_Binding, &g_CDAC_Ability_StormSpirit_Element_DataDescMap);
// src: server.dll:0x16c2c0 (695 B): getter; cache pointer server.dll:0x126fff8, initialiser server.dll:0x013240 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_StormSpirit_Element);
ENTITY_CLASS_GETTER(CDAC_Ability_StormSpirit_Element, CBaseEntity)

extern datamap_t g_CDAC_Ability_EarthSpirit_Element_DataDescMap; // src: server.dll:0x1141130; guess: name (the class's m_DataMap)
// src: str "earth_spirit_element" / "CDAC_Ability_EarthSpirit_Element"; info static server.dll:0x129e518, schema binding server.dll:0x1147090, data description map server.dll:0x1141130
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_EarthSpirit_Element, CDAC_Ability, "earth_spirit_element", "CDAC_Ability_EarthSpirit_Element",
                            &SchemaClassBindingStorage<CDAC_Ability_EarthSpirit_Element>::s_Binding, &g_CDAC_Ability_EarthSpirit_Element_DataDescMap);
// src: server.dll:0x16c590 (695 B): getter; cache pointer server.dll:0x1270000, initialiser server.dll:0x013290 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_EarthSpirit_Element);
ENTITY_CLASS_GETTER(CDAC_Ability_EarthSpirit_Element, CBaseEntity)

extern datamap_t g_CDAC_Ability_LegionCommander_Element_DataDescMap; // src: server.dll:0x11410e8; guess: name (the class's m_DataMap)
// src: str "legion_commander_element" / "CDAC_Ability_LegionCommander_Element"; info static server.dll:0x129e4e0, schema binding server.dll:0x1147100, data description map server.dll:0x11410e8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_LegionCommander_Element, CDAC_Ability, "legion_commander_element", "CDAC_Ability_LegionCommander_Element",
                            &SchemaClassBindingStorage<CDAC_Ability_LegionCommander_Element>::s_Binding, &g_CDAC_Ability_LegionCommander_Element_DataDescMap);
// src: server.dll:0x16c860 (695 B): getter; cache pointer server.dll:0x1270008, initialiser server.dll:0x0132e0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_LegionCommander_Element);
ENTITY_CLASS_GETTER(CDAC_Ability_LegionCommander_Element, CBaseEntity)

extern datamap_t g_CDAC_Ability_Axe_Culling_Blade_DataDescMap; // src: server.dll:0x11410a0; guess: name (the class's m_DataMap)
// src: str "axe_culling_blade" / "CDAC_Ability_Axe_Culling_Blade"; info static server.dll:0x129e4a8, schema binding server.dll:0x1147170, data description map server.dll:0x11410a0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Axe_Culling_Blade, CDAC_Ability, "axe_culling_blade", "CDAC_Ability_Axe_Culling_Blade",
                            &SchemaClassBindingStorage<CDAC_Ability_Axe_Culling_Blade>::s_Binding, &g_CDAC_Ability_Axe_Culling_Blade_DataDescMap);
// src: server.dll:0x16cb30 (695 B): getter; cache pointer server.dll:0x1270010, initialiser server.dll:0x013330 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Axe_Culling_Blade);
ENTITY_CLASS_GETTER(CDAC_Ability_Axe_Culling_Blade, CBaseEntity)

extern datamap_t g_CDAC_Ability_Axe_CounterHelix_DataDescMap; // src: server.dll:0x1141058; guess: name (the class's m_DataMap)
// src: str "axe_counter_helix" / "CDAC_Ability_Axe_CounterHelix"; info static server.dll:0x129e470, schema binding server.dll:0x11471e0, data description map server.dll:0x1141058
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Axe_CounterHelix, CDAC_Ability, "axe_counter_helix", "CDAC_Ability_Axe_CounterHelix",
                            &SchemaClassBindingStorage<CDAC_Ability_Axe_CounterHelix>::s_Binding, &g_CDAC_Ability_Axe_CounterHelix_DataDescMap);
// src: server.dll:0x16d6e0 (695 B): getter; cache pointer server.dll:0x1270018, initialiser server.dll:0x013380 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Axe_CounterHelix);
ENTITY_CLASS_GETTER(CDAC_Ability_Axe_CounterHelix, CBaseEntity)

extern datamap_t g_CDAC_ShadowShaman_MassSerpentWard_DataDescMap; // src: server.dll:0x1141010; guess: name (the class's m_DataMap)
// src: str "shadow_shaman_mass_serpent_ward" / "CDAC_ShadowShaman_MassSerpentWard"; info static server.dll:0x129e438, schema binding server.dll:0x1147250, data description map server.dll:0x1141010
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_ShadowShaman_MassSerpentWard, CDAC_Ability, "shadow_shaman_mass_serpent_ward", "CDAC_ShadowShaman_MassSerpentWard",
                            &SchemaClassBindingStorage<CDAC_ShadowShaman_MassSerpentWard>::s_Binding, &g_CDAC_ShadowShaman_MassSerpentWard_DataDescMap);
// src: server.dll:0x16e290 (695 B): getter; cache pointer server.dll:0x1270020, initialiser server.dll:0x0133d0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_ShadowShaman_MassSerpentWard);
ENTITY_CLASS_GETTER(CDAC_ShadowShaman_MassSerpentWard, CBaseEntity)

extern datamap_t g_CDAC_Ability_Windrunner_Shackleshot_DataDescMap; // src: server.dll:0x1140f80; guess: name (the class's m_DataMap)
// src: str "windrunner_shackleshot" / "CDAC_Ability_Windrunner_Shackleshot"; info static server.dll:0x129e400, schema binding server.dll:0x11472c0, data description map server.dll:0x1140f80
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Windrunner_Shackleshot, CDAC_Ability, "windrunner_shackleshot", "CDAC_Ability_Windrunner_Shackleshot",
                            &SchemaClassBindingStorage<CDAC_Ability_Windrunner_Shackleshot>::s_Binding, &g_CDAC_Ability_Windrunner_Shackleshot_DataDescMap);
// src: server.dll:0x16fb60 (695 B): getter; cache pointer server.dll:0x1270028, initialiser server.dll:0x013420 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Windrunner_Shackleshot);
ENTITY_CLASS_GETTER(CDAC_Ability_Windrunner_Shackleshot, CBaseEntity)

extern datamap_t g_CDAC_Ability_Razor_StaticLink_DataDescMap; // src: server.dll:0x1140f38; guess: name (the class's m_DataMap)
// src: str "razor_3star" / "CDAC_Ability_Razor_StaticLink"; info static server.dll:0x129e3c8, schema binding server.dll:0x1147330, data description map server.dll:0x1140f38
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Razor_StaticLink, CDAC_Ability, "razor_3star", "CDAC_Ability_Razor_StaticLink",
                            &SchemaClassBindingStorage<CDAC_Ability_Razor_StaticLink>::s_Binding, &g_CDAC_Ability_Razor_StaticLink_DataDescMap);
// src: server.dll:0x171370 (695 B): getter; cache pointer server.dll:0x1270030, initialiser server.dll:0x013470 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Razor_StaticLink);
ENTITY_CLASS_GETTER(CDAC_Ability_Razor_StaticLink, CBaseEntity)

extern datamap_t g_CDAC_Ability_CrystalMaiden_3star_DataDescMap; // src: server.dll:0x1140ef0; guess: name (the class's m_DataMap)
// src: str "crystal_maiden_3star" / "CDAC_Ability_CrystalMaiden_3star"; info static server.dll:0x129e390, schema binding server.dll:0x11473a0, data description map server.dll:0x1140ef0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_CrystalMaiden_3star, CDAC_Ability, "crystal_maiden_3star", "CDAC_Ability_CrystalMaiden_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_CrystalMaiden_3star>::s_Binding, &g_CDAC_Ability_CrystalMaiden_3star_DataDescMap);
// src: server.dll:0x171fd0 (695 B): getter; cache pointer server.dll:0x1270038, initialiser server.dll:0x0134c0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_CrystalMaiden_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_CrystalMaiden_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_Terrorblade_3star_DataDescMap; // src: server.dll:0x1140ea8; guess: name (the class's m_DataMap)
// src: str "terrorblade_3star" / "CDAC_Ability_Terrorblade_3star"; info static server.dll:0x129e358, schema binding server.dll:0x1147410, data description map server.dll:0x1140ea8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Terrorblade_3star, CDAC_Ability, "terrorblade_3star", "CDAC_Ability_Terrorblade_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_Terrorblade_3star>::s_Binding, &g_CDAC_Ability_Terrorblade_3star_DataDescMap);
// src: server.dll:0x172550 (695 B): getter; cache pointer server.dll:0x1270040, initialiser server.dll:0x013510 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Terrorblade_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_Terrorblade_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_Tiny_3star_DataDescMap; // src: server.dll:0x1140e60; guess: name (the class's m_DataMap)
// src: str "tiny_3star" / "CDAC_Ability_Tiny_3star"; info static server.dll:0x129e320, schema binding server.dll:0x1147480, data description map server.dll:0x1140e60
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Tiny_3star, CDAC_Ability, "tiny_3star", "CDAC_Ability_Tiny_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_Tiny_3star>::s_Binding, &g_CDAC_Ability_Tiny_3star_DataDescMap);
// src: server.dll:0x172ec0 (695 B): getter; cache pointer server.dll:0x1270048, initialiser server.dll:0x013560 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Tiny_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_Tiny_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_Luna_Eclipse_DataDescMap; // src: server.dll:0x1140e18; guess: name (the class's m_DataMap)
// src: str "luna_3star" / "CDAC_Ability_Luna_Eclipse"; info static server.dll:0x129e2e8, schema binding server.dll:0x11474f0, data description map server.dll:0x1140e18
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Luna_Eclipse, CDAC_Ability, "luna_3star", "CDAC_Ability_Luna_Eclipse",
                            &SchemaClassBindingStorage<CDAC_Ability_Luna_Eclipse>::s_Binding, &g_CDAC_Ability_Luna_Eclipse_DataDescMap);
// src: server.dll:0x1736f0 (695 B): getter; cache pointer server.dll:0x1270050, initialiser server.dll:0x0135b0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Luna_Eclipse);
ENTITY_CLASS_GETTER(CDAC_Ability_Luna_Eclipse, CBaseEntity)

extern datamap_t g_CDAC_Ability_Dazzle_3star_DataDescMap; // src: server.dll:0x1140dd0; guess: name (the class's m_DataMap)
// src: str "dazzle_3star" / "CDAC_Ability_Dazzle_3star"; info static server.dll:0x129e2b0, schema binding server.dll:0x1147560, data description map server.dll:0x1140dd0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Dazzle_3star, CDAC_Ability, "dazzle_3star", "CDAC_Ability_Dazzle_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_Dazzle_3star>::s_Binding, &g_CDAC_Ability_Dazzle_3star_DataDescMap);
// src: server.dll:0x175730 (695 B): getter; cache pointer server.dll:0x1270058, initialiser server.dll:0x013600 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Dazzle_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_Dazzle_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_Broodmother_3star_DataDescMap; // src: server.dll:0x1140d88; guess: name (the class's m_DataMap)
// src: str "broodmother_3star" / "CDAC_Ability_Broodmother_3star"; info static server.dll:0x129e278, schema binding server.dll:0x11475d0, data description map server.dll:0x1140d88
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Broodmother_3star, CDAC_Ability, "broodmother_3star", "CDAC_Ability_Broodmother_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_Broodmother_3star>::s_Binding, &g_CDAC_Ability_Broodmother_3star_DataDescMap);
// src: server.dll:0x176500 (695 B): getter; cache pointer server.dll:0x1270060, initialiser server.dll:0x013650 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Broodmother_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_Broodmother_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_Pudge_3star_DataDescMap; // src: server.dll:0x1140d40; guess: name (the class's m_DataMap)
// src: str "pudge_3star" / "CDAC_Ability_Pudge_3star"; info static server.dll:0x129e240, schema binding server.dll:0x1147640, data description map server.dll:0x1140d40
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Pudge_3star, CDAC_Ability, "pudge_3star", "CDAC_Ability_Pudge_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_Pudge_3star>::s_Binding, &g_CDAC_Ability_Pudge_3star_DataDescMap);
// src: server.dll:0x176eb0 (695 B): getter; cache pointer server.dll:0x1270068, initialiser server.dll:0x0136a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Pudge_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_Pudge_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_Viper_3star_DataDescMap; // src: server.dll:0x1140cd8; guess: name (the class's m_DataMap)
// src: str "viper_3star" / "CDAC_Ability_Viper_3star"; info static server.dll:0x129e208, schema binding server.dll:0x11476b0, data description map server.dll:0x1140cd8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Viper_3star, CDAC_Ability, "viper_3star", "CDAC_Ability_Viper_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_Viper_3star>::s_Binding, &g_CDAC_Ability_Viper_3star_DataDescMap);
// src: server.dll:0x177ae0 (695 B): getter; cache pointer server.dll:0x1270070, initialiser server.dll:0x0136f0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Viper_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_Viper_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_Beastmaster_3star_DataDescMap; // src: server.dll:0x1140c90; guess: name (the class's m_DataMap)
// src: str "beastmaster_3star" / "CDAC_Ability_Beastmaster_3star"; info static server.dll:0x129e1d0, schema binding server.dll:0x1147720, data description map server.dll:0x1140c90
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Beastmaster_3star, CDAC_Ability, "beastmaster_3star", "CDAC_Ability_Beastmaster_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_Beastmaster_3star>::s_Binding, &g_CDAC_Ability_Beastmaster_3star_DataDescMap);
// src: server.dll:0x178e10 (695 B): getter; cache pointer server.dll:0x1270078, initialiser server.dll:0x013740 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Beastmaster_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_Beastmaster_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_Juggernaut_3star_DataDescMap; // src: server.dll:0x1140c48; guess: name (the class's m_DataMap)
// src: str "juggernaut_3star" / "CDAC_Ability_Juggernaut_3star"; info static server.dll:0x129e198, schema binding server.dll:0x1147790, data description map server.dll:0x1140c48
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Juggernaut_3star, CDAC_Ability, "juggernaut_3star", "CDAC_Ability_Juggernaut_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_Juggernaut_3star>::s_Binding, &g_CDAC_Ability_Juggernaut_3star_DataDescMap);
// src: server.dll:0x179310 (695 B): getter; cache pointer server.dll:0x1270080, initialiser server.dll:0x013790 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Juggernaut_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_Juggernaut_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_QueenofPain_3star_DataDescMap; // src: server.dll:0x1140c00; guess: name (the class's m_DataMap)
// src: str "queenofpain_3star" / "CDAC_Ability_QueenofPain_3star"; info static server.dll:0x129e160, schema binding server.dll:0x1147800, data description map server.dll:0x1140c00
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_QueenofPain_3star, CDAC_Ability, "queenofpain_3star", "CDAC_Ability_QueenofPain_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_QueenofPain_3star>::s_Binding, &g_CDAC_Ability_QueenofPain_3star_DataDescMap);
// src: server.dll:0x1798a0 (695 B): getter; cache pointer server.dll:0x1270088, initialiser server.dll:0x0137e0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_QueenofPain_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_QueenofPain_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_DrowRanger_FrostArrow_DataDescMap; // src: server.dll:0x1140bb8; guess: name (the class's m_DataMap)
// src: str "drow_ranger_3star" / "CDAC_Ability_DrowRanger_FrostArrow"; info static server.dll:0x129e128, schema binding server.dll:0x1147870, data description map server.dll:0x1140bb8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_DrowRanger_FrostArrow, CDAC_Ability, "drow_ranger_3star", "CDAC_Ability_DrowRanger_FrostArrow",
                            &SchemaClassBindingStorage<CDAC_Ability_DrowRanger_FrostArrow>::s_Binding, &g_CDAC_Ability_DrowRanger_FrostArrow_DataDescMap);
// src: server.dll:0x179ec0 (695 B): getter; cache pointer server.dll:0x1270090, initialiser server.dll:0x013830 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_DrowRanger_FrostArrow);
ENTITY_CLASS_GETTER(CDAC_Ability_DrowRanger_FrostArrow, CBaseEntity)

extern datamap_t g_CDAC_Ability_Abaddon_Frostmourne_DataDescMap; // src: server.dll:0x1140b70; guess: name (the class's m_DataMap)
// src: str "abaddon_3star" / "CDAC_Ability_Abaddon_Frostmourne"; info static server.dll:0x129e0f0, schema binding server.dll:0x11478e0, data description map server.dll:0x1140b70
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Abaddon_Frostmourne, CDAC_Ability, "abaddon_3star", "CDAC_Ability_Abaddon_Frostmourne",
                            &SchemaClassBindingStorage<CDAC_Ability_Abaddon_Frostmourne>::s_Binding, &g_CDAC_Ability_Abaddon_Frostmourne_DataDescMap);
// src: server.dll:0x17a6c0 (695 B): getter; cache pointer server.dll:0x1270098, initialiser server.dll:0x013880 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Abaddon_Frostmourne);
ENTITY_CLASS_GETTER(CDAC_Ability_Abaddon_Frostmourne, CBaseEntity)

extern datamap_t g_CDAC_Ability_Morphling_Champion_DataDescMap; // src: server.dll:0x1140b28; guess: name (the class's m_DataMap)
// src: str "morphling_3star" / "CDAC_Ability_Morphling_Champion"; info static server.dll:0x129e0b8, schema binding server.dll:0x1147950, data description map server.dll:0x1140b28
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Morphling_Champion, CDAC_Ability, "morphling_3star", "CDAC_Ability_Morphling_Champion",
                            &SchemaClassBindingStorage<CDAC_Ability_Morphling_Champion>::s_Binding, &g_CDAC_Ability_Morphling_Champion_DataDescMap);
// src: server.dll:0x17af80 (695 B): getter; cache pointer server.dll:0x12700a0, initialiser server.dll:0x0138d0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Morphling_Champion);
ENTITY_CLASS_GETTER(CDAC_Ability_Morphling_Champion, CBaseEntity)

extern datamap_t g_CDAC_Ability_Shadow_Fiend_3star_DataDescMap; // src: server.dll:0x1140ae0; guess: name (the class's m_DataMap)
// src: str "shadow_fiend_3star" / "CDAC_Ability_Shadow_Fiend_3star"; info static server.dll:0x129e080, schema binding server.dll:0x11479c0, data description map server.dll:0x1140ae0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Shadow_Fiend_3star, CDAC_Ability, "shadow_fiend_3star", "CDAC_Ability_Shadow_Fiend_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_Shadow_Fiend_3star>::s_Binding, &g_CDAC_Ability_Shadow_Fiend_3star_DataDescMap);
// src: server.dll:0x17b8c0 (695 B): getter; cache pointer server.dll:0x12700a8, initialiser server.dll:0x013920 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Shadow_Fiend_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_Shadow_Fiend_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_Magnus_3star_DataDescMap; // src: server.dll:0x1140a78; guess: name (the class's m_DataMap)
// src: str "magnataur_3star" / "CDAC_Ability_Magnus_3star"; info static server.dll:0x129e048, schema binding server.dll:0x1147a30, data description map server.dll:0x1140a78
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Magnus_3star, CDAC_Ability, "magnataur_3star", "CDAC_Ability_Magnus_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_Magnus_3star>::s_Binding, &g_CDAC_Ability_Magnus_3star_DataDescMap);
// src: server.dll:0x17bc20 (695 B): getter; cache pointer server.dll:0x12700b0, initialiser server.dll:0x013970 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Magnus_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_Magnus_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_StormSpirit_Overload_DataDescMap; // src: server.dll:0x1140a30; guess: name (the class's m_DataMap)
// src: str "storm_spirit_3star" / "CDAC_Ability_StormSpirit_Overload"; info static server.dll:0x129e010, schema binding server.dll:0x1147aa0, data description map server.dll:0x1140a30
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_StormSpirit_Overload, CDAC_Ability, "storm_spirit_3star", "CDAC_Ability_StormSpirit_Overload",
                            &SchemaClassBindingStorage<CDAC_Ability_StormSpirit_Overload>::s_Binding, &g_CDAC_Ability_StormSpirit_Overload_DataDescMap);
// src: server.dll:0x17cab0 (695 B): getter; cache pointer server.dll:0x12700b8, initialiser server.dll:0x0139c0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_StormSpirit_Overload);
ENTITY_CLASS_GETTER(CDAC_Ability_StormSpirit_Overload, CBaseEntity)

extern datamap_t g_CDAC_Ability_Lifestealer_Rage_DataDescMap; // src: server.dll:0x11409e8; guess: name (the class's m_DataMap)
// src: str "life_stealer_3star" / "CDAC_Ability_Lifestealer_Rage"; info static server.dll:0x129dfd8, schema binding server.dll:0x1147b10, data description map server.dll:0x11409e8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Lifestealer_Rage, CDAC_Ability, "life_stealer_3star", "CDAC_Ability_Lifestealer_Rage",
                            &SchemaClassBindingStorage<CDAC_Ability_Lifestealer_Rage>::s_Binding, &g_CDAC_Ability_Lifestealer_Rage_DataDescMap);
// src: server.dll:0x17dd00 (695 B): getter; cache pointer server.dll:0x12700c0, initialiser server.dll:0x013a10 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Lifestealer_Rage);
ENTITY_CLASS_GETTER(CDAC_Ability_Lifestealer_Rage, CBaseEntity)

extern datamap_t g_CDAC_Ability_Barricade_Aura_DataDescMap; // src: server.dll:0x1148490; guess: name (the class's m_DataMap)
// src: str "barricade_aura_new" / "CDAC_Ability_Barricade_Aura"; info static server.dll:0x12a0330, schema binding server.dll:0x1148080, data description map server.dll:0x1148490
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Barricade_Aura, CDAC_Ability, "barricade_aura_new", "CDAC_Ability_Barricade_Aura",
                            &SchemaClassBindingStorage<CDAC_Ability_Barricade_Aura>::s_Binding, &g_CDAC_Ability_Barricade_Aura_DataDescMap);
// src: server.dll:0x225d40 (695 B): getter; cache pointer server.dll:0x12706d8, initialiser server.dll:0x018300 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Barricade_Aura);
ENTITY_CLASS_GETTER(CDAC_Ability_Barricade_Aura, CBaseEntity)

extern datamap_t g_CDAC_Ability_Barricade_Aura_Rot1_DataDescMap; // src: server.dll:0x1148448; guess: name (the class's m_DataMap)
// src: str "barricade_aura_rot1" / "CDAC_Ability_Barricade_Aura_Rot1"; info static server.dll:0x12a02f8, schema binding server.dll:0x11480f0, data description map server.dll:0x1148448
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Barricade_Aura_Rot1, CDAC_Ability, "barricade_aura_rot1", "CDAC_Ability_Barricade_Aura_Rot1",
                            &SchemaClassBindingStorage<CDAC_Ability_Barricade_Aura_Rot1>::s_Binding, &g_CDAC_Ability_Barricade_Aura_Rot1_DataDescMap);
// src: server.dll:0x227260 (695 B): getter; cache pointer server.dll:0x1270768, initialiser server.dll:0x018350 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Barricade_Aura_Rot1);
ENTITY_CLASS_GETTER(CDAC_Ability_Barricade_Aura_Rot1, CBaseEntity)

extern datamap_t g_CDAC_Ability_Tombstone_Raise_Zombies_Old_DataDescMap; // src: server.dll:0x114aeb8; guess: name (the class's m_DataMap)
// src: str "tombstone_raise_zombies" / "CDAC_Ability_Tombstone_Raise_Zombies_Old"; info static server.dll:0x12a24e8, schema binding server.dll:0x114a040, data description map server.dll:0x114aeb8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Tombstone_Raise_Zombies_Old, CDAC_Ability, "tombstone_raise_zombies", "CDAC_Ability_Tombstone_Raise_Zombies_Old",
                            &SchemaClassBindingStorage<CDAC_Ability_Tombstone_Raise_Zombies_Old>::s_Binding, &g_CDAC_Ability_Tombstone_Raise_Zombies_Old_DataDescMap);
// src: server.dll:0x24f470 (695 B): getter; cache pointer server.dll:0x1272658, initialiser server.dll:0x026350 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Tombstone_Raise_Zombies_Old);
ENTITY_CLASS_GETTER(CDAC_Ability_Tombstone_Raise_Zombies_Old, CBaseEntity)

extern datamap_t g_CDAC_Ability_Barricade_Aura_Old_DataDescMap; // src: server.dll:0x114ae70; guess: name (the class's m_DataMap)
// src: str "barricade_aura" / "CDAC_Ability_Barricade_Aura_Old"; info static server.dll:0x12a24b0, schema binding server.dll:0x114a0b0, data description map server.dll:0x114ae70
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Barricade_Aura_Old, CDAC_Ability, "barricade_aura", "CDAC_Ability_Barricade_Aura_Old",
                            &SchemaClassBindingStorage<CDAC_Ability_Barricade_Aura_Old>::s_Binding, &g_CDAC_Ability_Barricade_Aura_Old_DataDescMap);
// src: server.dll:0x250120 (695 B): getter; cache pointer server.dll:0x12726e8, initialiser server.dll:0x0263a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Barricade_Aura_Old);
ENTITY_CLASS_GETTER(CDAC_Ability_Barricade_Aura_Old, CBaseEntity)

extern datamap_t g_CDAC_TargetDummyTauntOld_DataDescMap; // src: server.dll:0x114ae28; guess: name (the class's m_DataMap)
// src: str "target_dummy_taunt" / "CDAC_TargetDummyTauntOld"; info static server.dll:0x12a2478, schema binding server.dll:0x114a120, data description map server.dll:0x114ae28
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_TargetDummyTauntOld, CDAC_Ability, "target_dummy_taunt", "CDAC_TargetDummyTauntOld",
                            &SchemaClassBindingStorage<CDAC_TargetDummyTauntOld>::s_Binding, &g_CDAC_TargetDummyTauntOld_DataDescMap);
// src: server.dll:0x251010 (695 B): getter; cache pointer server.dll:0x1272778, initialiser server.dll:0x0263f0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_TargetDummyTauntOld);
ENTITY_CLASS_GETTER(CDAC_TargetDummyTauntOld, CBaseEntity)

extern datamap_t g_CDAC_Ability_HealingWard_HealingAura_Old_DataDescMap; // src: server.dll:0x114ade0; guess: name (the class's m_DataMap)
// src: str "healing_ward_healing_aura" / "CDAC_Ability_HealingWard_HealingAura_Old"; info static server.dll:0x12a2440, schema binding server.dll:0x114a190, data description map server.dll:0x114ade0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_HealingWard_HealingAura_Old, CDAC_Ability, "healing_ward_healing_aura", "CDAC_Ability_HealingWard_HealingAura_Old",
                            &SchemaClassBindingStorage<CDAC_Ability_HealingWard_HealingAura_Old>::s_Binding, &g_CDAC_Ability_HealingWard_HealingAura_Old_DataDescMap);
// src: server.dll:0x251a20 (695 B): getter; cache pointer server.dll:0x1272808, initialiser server.dll:0x026440 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_HealingWard_HealingAura_Old);
ENTITY_CLASS_GETTER(CDAC_Ability_HealingWard_HealingAura_Old, CBaseEntity)

extern datamap_t g_CDAC_Ability_HealingWard_HealingAura_DataDescMap; // src: server.dll:0x114cb48; guess: name (the class's m_DataMap)
// src: str "healing_ward_healing_aura_new" / "CDAC_Ability_HealingWard_HealingAura"; info static server.dll:0x12a3d68, schema binding server.dll:0x114bda0, data description map server.dll:0x114cb48
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_HealingWard_HealingAura, CDAC_Ability, "healing_ward_healing_aura_new", "CDAC_Ability_HealingWard_HealingAura",
                            &SchemaClassBindingStorage<CDAC_Ability_HealingWard_HealingAura>::s_Binding, &g_CDAC_Ability_HealingWard_HealingAura_DataDescMap);
// src: server.dll:0x26ce10 (695 B): getter; cache pointer server.dll:0x1273348, initialiser server.dll:0x02ac70 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_HealingWard_HealingAura);
ENTITY_CLASS_GETTER(CDAC_Ability_HealingWard_HealingAura, CBaseEntity)

extern datamap_t g_CDAC_MangoTree_MangoThrow_DataDescMap; // src: server.dll:0x114c830; guess: name (the class's m_DataMap)
// src: str "mango_tree_mango_throw" / "CDAC_MangoTree_MangoThrow"; info static server.dll:0x12a3708, schema binding server.dll:0x114c200, data description map server.dll:0x114c830
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_MangoTree_MangoThrow, CDAC_Ability, "mango_tree_mango_throw", "CDAC_MangoTree_MangoThrow",
                            &SchemaClassBindingStorage<CDAC_MangoTree_MangoThrow>::s_Binding, &g_CDAC_MangoTree_MangoThrow_DataDescMap);
// src: server.dll:0x275610 (695 B): getter; cache pointer server.dll:0x12738e8, initialiser server.dll:0x02d290 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_MangoTree_MangoThrow);
ENTITY_CLASS_GETTER(CDAC_MangoTree_MangoThrow, CBaseEntity)

extern datamap_t g_CDAC_TargetDummyTaunt_DataDescMap; // src: server.dll:0x114d498; guess: name (the class's m_DataMap)
// src: str "target_dummy_taunt_new" / "CDAC_TargetDummyTaunt"; info static server.dll:0x12a4098, schema binding server.dll:0x114d370, data description map server.dll:0x114d498
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_TargetDummyTaunt, CDAC_Ability, "target_dummy_taunt_new", "CDAC_TargetDummyTaunt",
                            &SchemaClassBindingStorage<CDAC_TargetDummyTaunt>::s_Binding, &g_CDAC_TargetDummyTaunt_DataDescMap);
// src: server.dll:0x290a60 (695 B): getter; cache pointer server.dll:0x1273df0, initialiser server.dll:0x033820 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_TargetDummyTaunt);
ENTITY_CLASS_GETTER(CDAC_TargetDummyTaunt, CBaseEntity)

extern datamap_t g_CDAC_Ability_Tombstone_Raise_Zombies_DataDescMap; // src: server.dll:0x114d450; guess: name (the class's m_DataMap)
// src: str "tombstone_raise_zombies_new" / "CDAC_Ability_Tombstone_Raise_Zombies"; info static server.dll:0x12a3ff8, schema binding server.dll:0x114d3e0, data description map server.dll:0x114d450
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Tombstone_Raise_Zombies, CDAC_Ability, "tombstone_raise_zombies_new", "CDAC_Ability_Tombstone_Raise_Zombies",
                            &SchemaClassBindingStorage<CDAC_Ability_Tombstone_Raise_Zombies>::s_Binding, &g_CDAC_Ability_Tombstone_Raise_Zombies_DataDescMap);
// src: server.dll:0x2921b0 (695 B): getter; cache pointer server.dll:0x1273df8, initialiser server.dll:0x033c30 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Tombstone_Raise_Zombies);
ENTITY_CLASS_GETTER(CDAC_Ability_Tombstone_Raise_Zombies, CBaseEntity)

extern datamap_t g_CDAC_NPC_AssassinBase_DataDescMap; // src: server.dll:0x114de78; guess: name (the class's m_DataMap)
// src: str "dac_npc_assassin" / "CDAC_NPC_AssassinBase"; info static server.dll:0x12a4c88, schema binding server.dll:0x114dd00, data description map server.dll:0x114de78
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_NPC_AssassinBase, CDAC_NPC, "dac_npc_assassin", "CDAC_NPC_AssassinBase",
                            &SchemaClassBindingStorage<CDAC_NPC_AssassinBase>::s_Binding, &g_CDAC_NPC_AssassinBase_DataDescMap);
// src: server.dll:0x2c7d90 (695 B): getter; cache pointer server.dll:0x1274118, initialiser server.dll:0x038620 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_NPC_AssassinBase);
ENTITY_CLASS_GETTER(CDAC_NPC_AssassinBase, CBaseEntity)

extern datamap_t g_CDAC_NPC_Bloodseeker_DataDescMap; // src: server.dll:0x114de40; guess: name (the class's m_DataMap)
// src: str "dac_npc_bloodseeker" / "CDAC_NPC_Bloodseeker"; info static server.dll:0x12a4c50, schema binding server.dll:0x114dc90, data description map server.dll:0x114de40
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_NPC_Bloodseeker, CDAC_NPC, "dac_npc_bloodseeker", "CDAC_NPC_Bloodseeker",
                            &SchemaClassBindingStorage<CDAC_NPC_Bloodseeker>::s_Binding, &g_CDAC_NPC_Bloodseeker_DataDescMap);
// src: server.dll:0x2c8fd0 (695 B): getter; cache pointer server.dll:0x12741a8, initialiser server.dll:0x038670 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_NPC_Bloodseeker);
ENTITY_CLASS_GETTER(CDAC_NPC_Bloodseeker, CBaseEntity)

extern datamap_t g_CDAC_NPC_ArcWarden_DataDescMap; // src: server.dll:0x114dde8; guess: name (the class's m_DataMap)
// src: str "dac_npc_arc_warden" / "CDAC_NPC_ArcWarden"; info static server.dll:0x12a4c18, schema binding server.dll:0x114dd70, data description map server.dll:0x114dde8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_NPC_ArcWarden, CDAC_NPC, "dac_npc_arc_warden", "CDAC_NPC_ArcWarden",
                            &SchemaClassBindingStorage<CDAC_NPC_ArcWarden>::s_Binding, &g_CDAC_NPC_ArcWarden_DataDescMap);
// src: server.dll:0x2c96a0 (695 B): getter; cache pointer server.dll:0x1274238, initialiser server.dll:0x0386c0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_NPC_ArcWarden);
ENTITY_CLASS_GETTER(CDAC_NPC_ArcWarden, CBaseEntity)

extern datamap_t g_CDAC_Ability_VengefulSpirit_WaveOfTerror_DataDescMap; // src: server.dll:0x114f060; guess: name (the class's m_DataMap)
// src: str "vengefulspirit_wave_of_terror" / "CDAC_Ability_VengefulSpirit_WaveOfTerror"; info static server.dll:0x12a6b40, schema binding server.dll:0x114f9b0, data description map server.dll:0x114f060
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_VengefulSpirit_WaveOfTerror, CDAC_Ability, "vengefulspirit_wave_of_terror", "CDAC_Ability_VengefulSpirit_WaveOfTerror",
                            &SchemaClassBindingStorage<CDAC_Ability_VengefulSpirit_WaveOfTerror>::s_Binding, &g_CDAC_Ability_VengefulSpirit_WaveOfTerror_DataDescMap);
// src: server.dll:0x2f45b0 (695 B): getter; cache pointer server.dll:0x1274448, initialiser server.dll:0x03bdd0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_VengefulSpirit_WaveOfTerror);
ENTITY_CLASS_GETTER(CDAC_Ability_VengefulSpirit_WaveOfTerror, CBaseEntity)

extern datamap_t g_CDAC_Ability_VengefulSpirit_3star_DataDescMap; // src: server.dll:0x114f028; guess: name (the class's m_DataMap)
// src: str "vengefulspirit_3star" / "CDAC_Ability_VengefulSpirit_3star"; info static server.dll:0x12a6b08, schema binding server.dll:0x114fa20, data description map server.dll:0x114f028
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_VengefulSpirit_3star, CDAC_Ability, "vengefulspirit_3star", "CDAC_Ability_VengefulSpirit_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_VengefulSpirit_3star>::s_Binding, &g_CDAC_Ability_VengefulSpirit_3star_DataDescMap);
// src: server.dll:0x2f5720 (695 B): getter; cache pointer server.dll:0x1274538, initialiser server.dll:0x03be20 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_VengefulSpirit_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_VengefulSpirit_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_DeathProphet_Exorcism_DataDescMap; // src: server.dll:0x114efe0; guess: name (the class's m_DataMap)
// src: str "death_prophet_exorcism" / "CDAC_Ability_DeathProphet_Exorcism"; info static server.dll:0x12a6ad0, schema binding server.dll:0x114fa90, data description map server.dll:0x114efe0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_DeathProphet_Exorcism, CDAC_Ability, "death_prophet_exorcism", "CDAC_Ability_DeathProphet_Exorcism",
                            &SchemaClassBindingStorage<CDAC_Ability_DeathProphet_Exorcism>::s_Binding, &g_CDAC_Ability_DeathProphet_Exorcism_DataDescMap);
// src: server.dll:0x2f5f70 (695 B): getter; cache pointer server.dll:0x12745c8, initialiser server.dll:0x03be70 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_DeathProphet_Exorcism);
ENTITY_CLASS_GETTER(CDAC_Ability_DeathProphet_Exorcism, CBaseEntity)

extern datamap_t g_CDAC_Ability_SpiritBreaker_ChargeOfDarkness_DataDescMap; // src: server.dll:0x114ed28; guess: name (the class's m_DataMap)
// src: str "spirit_breaker_charge_of_darkness" / "CDAC_Ability_SpiritBreaker_ChargeOfDarkness"; info static server.dll:0x12a6a98, schema binding server.dll:0x114fb00, data description map server.dll:0x114ed28
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_SpiritBreaker_ChargeOfDarkness, CDAC_Ability, "spirit_breaker_charge_of_darkness", "CDAC_Ability_SpiritBreaker_ChargeOfDarkness",
                            &SchemaClassBindingStorage<CDAC_Ability_SpiritBreaker_ChargeOfDarkness>::s_Binding, &g_CDAC_Ability_SpiritBreaker_ChargeOfDarkness_DataDescMap);
// src: server.dll:0x2f8fe0 (695 B): getter; cache pointer server.dll:0x1274658, initialiser server.dll:0x03bec0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_SpiritBreaker_ChargeOfDarkness);
ENTITY_CLASS_GETTER(CDAC_Ability_SpiritBreaker_ChargeOfDarkness, CBaseEntity)

extern datamap_t g_CDAC_Ability_SpiritBreaker_3star_DataDescMap; // src: server.dll:0x114ecf0; guess: name (the class's m_DataMap)
// src: str "spirit_breaker_3star" / "CDAC_Ability_SpiritBreaker_3star"; info static server.dll:0x12a6a60, schema binding server.dll:0x114fb70, data description map server.dll:0x114ecf0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_SpiritBreaker_3star, CDAC_Ability, "spirit_breaker_3star", "CDAC_Ability_SpiritBreaker_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_SpiritBreaker_3star>::s_Binding, &g_CDAC_Ability_SpiritBreaker_3star_DataDescMap);
// src: server.dll:0x2fd010 (695 B): getter; cache pointer server.dll:0x12746e8, initialiser server.dll:0x03bf10 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_SpiritBreaker_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_SpiritBreaker_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_Meepo_Poof_DataDescMap; // src: server.dll:0x114ec88; guess: name (the class's m_DataMap)
// src: str "meepo_poof" / "CDAC_Ability_Meepo_Poof"; info static server.dll:0x12a6a28, schema binding server.dll:0x114fbe0, data description map server.dll:0x114ec88
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Meepo_Poof, CDAC_Ability, "meepo_poof", "CDAC_Ability_Meepo_Poof",
                            &SchemaClassBindingStorage<CDAC_Ability_Meepo_Poof>::s_Binding, &g_CDAC_Ability_Meepo_Poof_DataDescMap);
// src: server.dll:0x2fd7f0 (695 B): getter; cache pointer server.dll:0x1274838, initialiser server.dll:0x03bf60 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Meepo_Poof);
ENTITY_CLASS_GETTER(CDAC_Ability_Meepo_Poof, CBaseEntity)

extern datamap_t g_CDAC_Ability_Meepo_DividedWeStand_DataDescMap; // src: server.dll:0x114ec30; guess: name (the class's m_DataMap)
// src: str "meepo_divided_we_stand" / "CDAC_Ability_Meepo_DividedWeStand"; info static server.dll:0x12a69f0, schema binding server.dll:0x114fc50, data description map server.dll:0x114ec30
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Meepo_DividedWeStand, CDAC_Ability, "meepo_divided_we_stand", "CDAC_Ability_Meepo_DividedWeStand",
                            &SchemaClassBindingStorage<CDAC_Ability_Meepo_DividedWeStand>::s_Binding, &g_CDAC_Ability_Meepo_DividedWeStand_DataDescMap);
// src: server.dll:0x300020 (695 B): getter; cache pointer server.dll:0x12748c8, initialiser server.dll:0x03bfb0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Meepo_DividedWeStand);
ENTITY_CLASS_GETTER(CDAC_Ability_Meepo_DividedWeStand, CBaseEntity)

extern datamap_t g_CDAC_Ability_WraithKing_WraithfireBlast_DataDescMap; // src: server.dll:0x114ebb8; guess: name (the class's m_DataMap)
// src: str "wraith_king_wraithfire_blast" / "CDAC_Ability_WraithKing_WraithfireBlast"; info static server.dll:0x12a69b8, schema binding server.dll:0x114fcc0, data description map server.dll:0x114ebb8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_WraithKing_WraithfireBlast, CDAC_Ability, "wraith_king_wraithfire_blast", "CDAC_Ability_WraithKing_WraithfireBlast",
                            &SchemaClassBindingStorage<CDAC_Ability_WraithKing_WraithfireBlast>::s_Binding, &g_CDAC_Ability_WraithKing_WraithfireBlast_DataDescMap);
// src: server.dll:0x301710 (695 B): getter; cache pointer server.dll:0x1274958, initialiser server.dll:0x03c000 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_WraithKing_WraithfireBlast);
ENTITY_CLASS_GETTER(CDAC_Ability_WraithKing_WraithfireBlast, CBaseEntity)

extern datamap_t g_CDAC_Ability_WraithKing_RaiseDead_DataDescMap; // src: server.dll:0x114eb80; guess: name (the class's m_DataMap)
// src: str "wraith_king_raise_dead" / "CDAC_Ability_WraithKing_RaiseDead"; info static server.dll:0x12a6980, schema binding server.dll:0x114fd30, data description map server.dll:0x114eb80
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_WraithKing_RaiseDead, CDAC_Ability, "wraith_king_raise_dead", "CDAC_Ability_WraithKing_RaiseDead",
                            &SchemaClassBindingStorage<CDAC_Ability_WraithKing_RaiseDead>::s_Binding, &g_CDAC_Ability_WraithKing_RaiseDead_DataDescMap);
// src: server.dll:0x302cd0 (695 B): getter; cache pointer server.dll:0x12749e8, initialiser server.dll:0x03c050 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_WraithKing_RaiseDead);
ENTITY_CLASS_GETTER(CDAC_Ability_WraithKing_RaiseDead, CBaseEntity)

extern datamap_t g_CDAC_Ability_Rubick_FadeBolt_DataDescMap; // src: server.dll:0x114eb28; guess: name (the class's m_DataMap)
// src: str "rubick_fade_bolt" / "CDAC_Ability_Rubick_FadeBolt"; info static server.dll:0x12a6948, schema binding server.dll:0x114fda0, data description map server.dll:0x114eb28
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Rubick_FadeBolt, CDAC_Ability, "rubick_fade_bolt", "CDAC_Ability_Rubick_FadeBolt",
                            &SchemaClassBindingStorage<CDAC_Ability_Rubick_FadeBolt>::s_Binding, &g_CDAC_Ability_Rubick_FadeBolt_DataDescMap);
// src: server.dll:0x302fa0 (695 B): getter; cache pointer server.dll:0x1274a78, initialiser server.dll:0x03c0a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Rubick_FadeBolt);
ENTITY_CLASS_GETTER(CDAC_Ability_Rubick_FadeBolt, CBaseEntity)

extern datamap_t g_CDAC_Ability_Rubick_SpellSteal_DataDescMap; // src: server.dll:0x114eaf0; guess: name (the class's m_DataMap)
// src: str "rubick_spell_steal" / "CDAC_Ability_Rubick_SpellSteal"; info static server.dll:0x12a6910, schema binding server.dll:0x114fe10, data description map server.dll:0x114eaf0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Rubick_SpellSteal, CDAC_Ability, "rubick_spell_steal", "CDAC_Ability_Rubick_SpellSteal",
                            &SchemaClassBindingStorage<CDAC_Ability_Rubick_SpellSteal>::s_Binding, &g_CDAC_Ability_Rubick_SpellSteal_DataDescMap);
// src: server.dll:0x304590 (695 B): getter; cache pointer server.dll:0x1274b08, initialiser server.dll:0x03c0f0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Rubick_SpellSteal);
ENTITY_CLASS_GETTER(CDAC_Ability_Rubick_SpellSteal, CBaseEntity)

extern datamap_t g_CDAC_Ability_Lich_FrostShield_DataDescMap; // src: server.dll:0x114ea98; guess: name (the class's m_DataMap)
// src: str "lich_frost_shield" / "CDAC_Ability_Lich_FrostShield"; info static server.dll:0x12a68d8, schema binding server.dll:0x114fe80, data description map server.dll:0x114ea98
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Lich_FrostShield, CDAC_Ability, "lich_frost_shield", "CDAC_Ability_Lich_FrostShield",
                            &SchemaClassBindingStorage<CDAC_Ability_Lich_FrostShield>::s_Binding, &g_CDAC_Ability_Lich_FrostShield_DataDescMap);
// src: server.dll:0x305b50 (695 B): getter; cache pointer server.dll:0x1274b98, initialiser server.dll:0x03c140 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Lich_FrostShield);
ENTITY_CLASS_GETTER(CDAC_Ability_Lich_FrostShield, CBaseEntity)

extern datamap_t g_CDAC_Ability_Pangolier_ShieldCrash_DataDescMap; // src: server.dll:0x114ea60; guess: name (the class's m_DataMap)
// src: str "pangolier_shield_crash" / "CDAC_Ability_Pangolier_ShieldCrash"; info static server.dll:0x12a68a0, schema binding server.dll:0x114fef0, data description map server.dll:0x114ea60
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Pangolier_ShieldCrash, CDAC_Ability, "pangolier_shield_crash", "CDAC_Ability_Pangolier_ShieldCrash",
                            &SchemaClassBindingStorage<CDAC_Ability_Pangolier_ShieldCrash>::s_Binding, &g_CDAC_Ability_Pangolier_ShieldCrash_DataDescMap);
// src: server.dll:0x307740 (695 B): getter; cache pointer server.dll:0x1274c28, initialiser server.dll:0x03c190 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Pangolier_ShieldCrash);
ENTITY_CLASS_GETTER(CDAC_Ability_Pangolier_ShieldCrash, CBaseEntity)

extern datamap_t g_CDAC_Ability_Spectre_SpectralDagger_DataDescMap; // src: server.dll:0x114e970; guess: name (the class's m_DataMap)
// src: str "spectre_spectral_dagger" / "CDAC_Ability_Spectre_SpectralDagger"; info static server.dll:0x12a6868, schema binding server.dll:0x114ff60, data description map server.dll:0x114e970
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Spectre_SpectralDagger, CDAC_Ability, "spectre_spectral_dagger", "CDAC_Ability_Spectre_SpectralDagger",
                            &SchemaClassBindingStorage<CDAC_Ability_Spectre_SpectralDagger>::s_Binding, &g_CDAC_Ability_Spectre_SpectralDagger_DataDescMap);
// src: server.dll:0x309a40 (695 B): getter; cache pointer server.dll:0x1274dd8, initialiser server.dll:0x03c1e0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Spectre_SpectralDagger);
ENTITY_CLASS_GETTER(CDAC_Ability_Spectre_SpectralDagger, CBaseEntity)

extern datamap_t g_CDAC_Ability_Spectre_3star_DataDescMap; // src: server.dll:0x114e8f8; guess: name (the class's m_DataMap)
// src: str "spectre_3star" / "CDAC_Ability_Spectre_3star"; info static server.dll:0x12a6830, schema binding server.dll:0x114ffd0, data description map server.dll:0x114e8f8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Spectre_3star, CDAC_Ability, "spectre_3star", "CDAC_Ability_Spectre_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_Spectre_3star>::s_Binding, &g_CDAC_Ability_Spectre_3star_DataDescMap);
// src: server.dll:0x30bf00 (695 B): getter; cache pointer server.dll:0x1274e68, initialiser server.dll:0x03c230 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Spectre_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_Spectre_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_Enchantress_3star_DataDescMap; // src: server.dll:0x114e8c0; guess: name (the class's m_DataMap)
// src: str "enchantress_3star" / "CDAC_Ability_Enchantress_3star"; info static server.dll:0x12a67f8, schema binding server.dll:0x1150040, data description map server.dll:0x114e8c0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Enchantress_3star, CDAC_Ability, "enchantress_3star", "CDAC_Ability_Enchantress_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_Enchantress_3star>::s_Binding, &g_CDAC_Ability_Enchantress_3star_DataDescMap);
// src: server.dll:0x30d380 (695 B): getter; cache pointer server.dll:0x1274ef8, initialiser server.dll:0x03c280 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Enchantress_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_Enchantress_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_BountyHunter_3star_DataDescMap; // src: server.dll:0x114e868; guess: name (the class's m_DataMap)
// src: str "bounty_hunter_3star" / "CDAC_Ability_BountyHunter_3star"; info static server.dll:0x12a67c0, schema binding server.dll:0x11500b0, data description map server.dll:0x114e868
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_BountyHunter_3star, CDAC_Ability, "bounty_hunter_3star", "CDAC_Ability_BountyHunter_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_BountyHunter_3star>::s_Binding, &g_CDAC_Ability_BountyHunter_3star_DataDescMap);
// src: server.dll:0x30e070 (695 B): getter; cache pointer server.dll:0x1274f88, initialiser server.dll:0x03c2d0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_BountyHunter_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_BountyHunter_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_Kunkka_3star_DataDescMap; // src: server.dll:0x114e830; guess: name (the class's m_DataMap)
// src: str "kunkka_3star" / "CDAC_Ability_Kunkka_3star"; info static server.dll:0x12a6788, schema binding server.dll:0x1150120, data description map server.dll:0x114e830
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Kunkka_3star, CDAC_Ability, "kunkka_3star", "CDAC_Ability_Kunkka_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_Kunkka_3star>::s_Binding, &g_CDAC_Ability_Kunkka_3star_DataDescMap);
// src: server.dll:0x30e9e0 (695 B): getter; cache pointer server.dll:0x1275018, initialiser server.dll:0x03c320 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Kunkka_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_Kunkka_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_Alchemist_3star_DataDescMap; // src: server.dll:0x114e7d8; guess: name (the class's m_DataMap)
// src: str "alchemist_3star" / "CDAC_Ability_Alchemist_3star"; info static server.dll:0x12a6750, schema binding server.dll:0x1150190, data description map server.dll:0x114e7d8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Alchemist_3star, CDAC_Ability, "alchemist_3star", "CDAC_Ability_Alchemist_3star",
                            &SchemaClassBindingStorage<CDAC_Ability_Alchemist_3star>::s_Binding, &g_CDAC_Ability_Alchemist_3star_DataDescMap);
// src: server.dll:0x30fa20 (695 B): getter; cache pointer server.dll:0x12750a8, initialiser server.dll:0x03c370 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Alchemist_3star);
ENTITY_CLASS_GETTER(CDAC_Ability_Alchemist_3star, CBaseEntity)

extern datamap_t g_CDAC_Ability_WildAlliance_Crit_DataDescMap; // src: server.dll:0x114e7a0; guess: name (the class's m_DataMap)
// src: str "wild_alliance_crit" / "CDAC_Ability_WildAlliance_Crit"; info static server.dll:0x12a6718, schema binding server.dll:0x1150200, data description map server.dll:0x114e7a0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_WildAlliance_Crit, CDAC_Ability, "wild_alliance_crit", "CDAC_Ability_WildAlliance_Crit",
                            &SchemaClassBindingStorage<CDAC_Ability_WildAlliance_Crit>::s_Binding, &g_CDAC_Ability_WildAlliance_Crit_DataDescMap);
// src: server.dll:0x3107e0 (695 B): getter; cache pointer server.dll:0x1275138, initialiser server.dll:0x03c3c0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_Crit);
ENTITY_CLASS_GETTER(CDAC_Ability_WildAlliance_Crit, CBaseEntity)

extern datamap_t g_CDAC_Ability_WildAlliance_Evasion_DataDescMap; // src: server.dll:0x114e748; guess: name (the class's m_DataMap)
// src: str "wild_alliance_evasion" / "CDAC_Ability_WildAlliance_Evasion"; info static server.dll:0x12a66e0, schema binding server.dll:0x1150270, data description map server.dll:0x114e748
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_WildAlliance_Evasion, CDAC_Ability, "wild_alliance_evasion", "CDAC_Ability_WildAlliance_Evasion",
                            &SchemaClassBindingStorage<CDAC_Ability_WildAlliance_Evasion>::s_Binding, &g_CDAC_Ability_WildAlliance_Evasion_DataDescMap);
// src: server.dll:0x310e80 (695 B): getter; cache pointer server.dll:0x12751c8, initialiser server.dll:0x03c410 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_Evasion);
ENTITY_CLASS_GETTER(CDAC_Ability_WildAlliance_Evasion, CBaseEntity)

extern datamap_t g_CDAC_Ability_WildAlliance_Enchantress_DataDescMap; // src: server.dll:0x114e710; guess: name (the class's m_DataMap)
// src: str "enchantress_wild_alliance_bonus" / "CDAC_Ability_WildAlliance_Enchantress"; info static server.dll:0x12a66a8, schema binding server.dll:0x11502e0, data description map server.dll:0x114e710
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_WildAlliance_Enchantress, CDAC_Ability, "enchantress_wild_alliance_bonus", "CDAC_Ability_WildAlliance_Enchantress",
                            &SchemaClassBindingStorage<CDAC_Ability_WildAlliance_Enchantress>::s_Binding, &g_CDAC_Ability_WildAlliance_Enchantress_DataDescMap);
// src: server.dll:0x3114a0 (695 B): getter; cache pointer server.dll:0x1275708, initialiser server.dll:0x03c460 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_Enchantress);
ENTITY_CLASS_GETTER(CDAC_Ability_WildAlliance_Enchantress, CBaseEntity)

extern datamap_t g_CDAC_Ability_WildAlliance_Magnus_DataDescMap; // src: server.dll:0x114e6b8; guess: name (the class's m_DataMap)
// src: str "magnus_wild_alliance_bonus" / "CDAC_Ability_WildAlliance_Magnus"; info static server.dll:0x12a6670, schema binding server.dll:0x1150350, data description map server.dll:0x114e6b8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_WildAlliance_Magnus, CDAC_Ability, "magnus_wild_alliance_bonus", "CDAC_Ability_WildAlliance_Magnus",
                            &SchemaClassBindingStorage<CDAC_Ability_WildAlliance_Magnus>::s_Binding, &g_CDAC_Ability_WildAlliance_Magnus_DataDescMap);
// src: server.dll:0x311820 (695 B): getter; cache pointer server.dll:0x1275798, initialiser server.dll:0x03c4b0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_Magnus);
ENTITY_CLASS_GETTER(CDAC_Ability_WildAlliance_Magnus, CBaseEntity)

extern datamap_t g_CDAC_Ability_WildAlliance_TreantProtector_DataDescMap; // src: server.dll:0x114e680; guess: name (the class's m_DataMap)
// src: str "treant_protector_wild_alliance_bonus" / "CDAC_Ability_WildAlliance_TreantProtector"; info static server.dll:0x12a6638, schema binding server.dll:0x11503c0, data description map server.dll:0x114e680
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_WildAlliance_TreantProtector, CDAC_Ability, "treant_protector_wild_alliance_bonus", "CDAC_Ability_WildAlliance_TreantProtector",
                            &SchemaClassBindingStorage<CDAC_Ability_WildAlliance_TreantProtector>::s_Binding, &g_CDAC_Ability_WildAlliance_TreantProtector_DataDescMap);
// src: server.dll:0x312540 (695 B): getter; cache pointer server.dll:0x12757a0, initialiser server.dll:0x03c500 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_TreantProtector);
ENTITY_CLASS_GETTER(CDAC_Ability_WildAlliance_TreantProtector, CBaseEntity)

extern datamap_t g_CDAC_Ability_WildAlliance_Beastmaster_DataDescMap; // src: server.dll:0x114e628; guess: name (the class's m_DataMap)
// src: str "beastmaster_wild_alliance_bonus" / "CDAC_Ability_WildAlliance_Beastmaster"; info static server.dll:0x12a6600, schema binding server.dll:0x1150430, data description map server.dll:0x114e628
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_WildAlliance_Beastmaster, CDAC_Ability, "beastmaster_wild_alliance_bonus", "CDAC_Ability_WildAlliance_Beastmaster",
                            &SchemaClassBindingStorage<CDAC_Ability_WildAlliance_Beastmaster>::s_Binding, &g_CDAC_Ability_WildAlliance_Beastmaster_DataDescMap);
// src: server.dll:0x312c50 (695 B): getter; cache pointer server.dll:0x12757a8, initialiser server.dll:0x03c550 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_Beastmaster);
ENTITY_CLASS_GETTER(CDAC_Ability_WildAlliance_Beastmaster, CBaseEntity)

extern datamap_t g_CDAC_Ability_WildAlliance_LoneDruid_DataDescMap; // src: server.dll:0x114e5f0; guess: name (the class's m_DataMap)
// src: str "lone_druid_wild_alliance_bonus" / "CDAC_Ability_WildAlliance_LoneDruid"; info static server.dll:0x12a65c8, schema binding server.dll:0x11504a0, data description map server.dll:0x114e5f0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_WildAlliance_LoneDruid, CDAC_Ability, "lone_druid_wild_alliance_bonus", "CDAC_Ability_WildAlliance_LoneDruid",
                            &SchemaClassBindingStorage<CDAC_Ability_WildAlliance_LoneDruid>::s_Binding, &g_CDAC_Ability_WildAlliance_LoneDruid_DataDescMap);
// src: server.dll:0x313680 (695 B): getter; cache pointer server.dll:0x12757b0, initialiser server.dll:0x03c5a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_LoneDruid);
ENTITY_CLASS_GETTER(CDAC_Ability_WildAlliance_LoneDruid, CBaseEntity)

extern datamap_t g_CDAC_Ability_WildAlliance_NaturesProphet_DataDescMap; // src: server.dll:0x114e598; guess: name (the class's m_DataMap)
// src: str "natures_prophet_wild_alliance_bonus" / "CDAC_Ability_WildAlliance_NaturesProphet"; info static server.dll:0x12a6590, schema binding server.dll:0x1150510, data description map server.dll:0x114e598
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_WildAlliance_NaturesProphet, CDAC_Ability, "natures_prophet_wild_alliance_bonus", "CDAC_Ability_WildAlliance_NaturesProphet",
                            &SchemaClassBindingStorage<CDAC_Ability_WildAlliance_NaturesProphet>::s_Binding, &g_CDAC_Ability_WildAlliance_NaturesProphet_DataDescMap);
// src: server.dll:0x314140 (695 B): getter; cache pointer server.dll:0x12757b8, initialiser server.dll:0x03c5f0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_NaturesProphet);
ENTITY_CLASS_GETTER(CDAC_Ability_WildAlliance_NaturesProphet, CBaseEntity)

extern datamap_t g_CDAC_Ability_WildAlliance_SplashAttack_DataDescMap; // src: server.dll:0x114e560; guess: name (the class's m_DataMap)
// src: str "wild_alliance_splash_attack" / "CDAC_Ability_WildAlliance_SplashAttack"; info static server.dll:0x12a6558, schema binding server.dll:0x1150580, data description map server.dll:0x114e560
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_WildAlliance_SplashAttack, CDAC_Ability, "wild_alliance_splash_attack", "CDAC_Ability_WildAlliance_SplashAttack",
                            &SchemaClassBindingStorage<CDAC_Ability_WildAlliance_SplashAttack>::s_Binding, &g_CDAC_Ability_WildAlliance_SplashAttack_DataDescMap);
// src: server.dll:0x314700 (695 B): getter; cache pointer server.dll:0x12757c0, initialiser server.dll:0x03c640 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_WildAlliance_SplashAttack);
ENTITY_CLASS_GETTER(CDAC_Ability_WildAlliance_SplashAttack, CBaseEntity)

extern datamap_t g_CDAC_Ability_Cinderwall_Aura_DataDescMap; // src: server.dll:0x114e4c0; guess: name (the class's m_DataMap)
// src: str "cinderwall_aura" / "CDAC_Ability_Cinderwall_Aura"; info static server.dll:0x12a5808, schema binding server.dll:0x1150660, data description map server.dll:0x114e4c0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Cinderwall_Aura, CDAC_Ability, "cinderwall_aura", "CDAC_Ability_Cinderwall_Aura",
                            &SchemaClassBindingStorage<CDAC_Ability_Cinderwall_Aura>::s_Binding, &g_CDAC_Ability_Cinderwall_Aura_DataDescMap);
// src: server.dll:0x353ed0 (695 B): getter; cache pointer server.dll:0x12758a8, initialiser server.dll:0x045c80 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Cinderwall_Aura);
ENTITY_CLASS_GETTER(CDAC_Ability_Cinderwall_Aura, CBaseEntity)

extern datamap_t g_CDAC_Ability_Anessix_Passive_DataDescMap; // src: server.dll:0x114e430; guess: name (the class's m_DataMap)
// src: str "anessix_passive" / "CDAC_Ability_Anessix_Passive"; info static server.dll:0x12a56f0, schema binding server.dll:0x11506d0, data description map server.dll:0x114e430
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Anessix_Passive, CDAC_Ability, "anessix_passive", "CDAC_Ability_Anessix_Passive",
                            &SchemaClassBindingStorage<CDAC_Ability_Anessix_Passive>::s_Binding, &g_CDAC_Ability_Anessix_Passive_DataDescMap);
// src: server.dll:0x354b80 (695 B): getter; cache pointer server.dll:0x1275cf8, initialiser server.dll:0x048430 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Anessix_Passive);
ENTITY_CLASS_GETTER(CDAC_Ability_Anessix_Passive, CBaseEntity)

extern datamap_t g_CDAC_Ability_DemonWarriorProtect_DataDescMap; // src: server.dll:0x114e3f8; guess: name (the class's m_DataMap)
// src: str "demon_warrior_protect" / "CDAC_Ability_DemonWarriorProtect"; info static server.dll:0x12a56b8, schema binding server.dll:0x1150740, data description map server.dll:0x114e3f8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_DemonWarriorProtect, CDAC_Ability, "demon_warrior_protect", "CDAC_Ability_DemonWarriorProtect",
                            &SchemaClassBindingStorage<CDAC_Ability_DemonWarriorProtect>::s_Binding, &g_CDAC_Ability_DemonWarriorProtect_DataDescMap);
// src: server.dll:0x3563f0 (695 B): getter; cache pointer server.dll:0x1275d88, initialiser server.dll:0x048480 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_DemonWarriorProtect);
ENTITY_CLASS_GETTER(CDAC_Ability_DemonWarriorProtect, CBaseEntity)

extern datamap_t g_CDAC_Ability_DemonWarriorBash_DataDescMap; // src: server.dll:0x114e3a0; guess: name (the class's m_DataMap)
// src: str "demon_warrior_bash" / "CDAC_Ability_DemonWarriorBash"; info static server.dll:0x12a5680, schema binding server.dll:0x11507b0, data description map server.dll:0x114e3a0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_DemonWarriorBash, CDAC_Ability, "demon_warrior_bash", "CDAC_Ability_DemonWarriorBash",
                            &SchemaClassBindingStorage<CDAC_Ability_DemonWarriorBash>::s_Binding, &g_CDAC_Ability_DemonWarriorBash_DataDescMap);
// src: server.dll:0x3579c0 (695 B): getter; cache pointer server.dll:0x1275e18, initialiser server.dll:0x0484d0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_DemonWarriorBash);
ENTITY_CLASS_GETTER(CDAC_Ability_DemonWarriorBash, CBaseEntity)

extern datamap_t g_CDAC_Ability_AnessixArcherPassive_DataDescMap; // src: server.dll:0x114e368; guess: name (the class's m_DataMap)
// src: str "anessix_companion_archer_passive" / "CDAC_Ability_AnessixArcherPassive"; info static server.dll:0x12a5648, schema binding server.dll:0x1150820, data description map server.dll:0x114e368
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_AnessixArcherPassive, CDAC_Ability, "anessix_companion_archer_passive", "CDAC_Ability_AnessixArcherPassive",
                            &SchemaClassBindingStorage<CDAC_Ability_AnessixArcherPassive>::s_Binding, &g_CDAC_Ability_AnessixArcherPassive_DataDescMap);
// src: server.dll:0x358750 (695 B): getter; cache pointer server.dll:0x1275ea8, initialiser server.dll:0x048520 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_AnessixArcherPassive);
ENTITY_CLASS_GETTER(CDAC_Ability_AnessixArcherPassive, CBaseEntity)

extern datamap_t g_CDAC_Ability_Hobgen_Passive_DataDescMap; // src: server.dll:0x11513a0; guess: name (the class's m_DataMap)
// src: str "hobgen_passive" / "CDAC_Ability_Hobgen_Passive"; info static server.dll:0x12a71c8, schema binding server.dll:0x1150c10, data description map server.dll:0x11513a0
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Hobgen_Passive, CDAC_Ability, "hobgen_passive", "CDAC_Ability_Hobgen_Passive",
                            &SchemaClassBindingStorage<CDAC_Ability_Hobgen_Passive>::s_Binding, &g_CDAC_Ability_Hobgen_Passive_DataDescMap);
// src: server.dll:0x389c80 (695 B): getter; cache pointer server.dll:0x1276538, initialiser server.dll:0x04dfc0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Hobgen_Passive);
ENTITY_CLASS_GETTER(CDAC_Ability_Hobgen_Passive, CBaseEntity)

extern datamap_t g_CDAC_Ability_Jull_Passive_DataDescMap; // src: server.dll:0x11511e8; guess: name (the class's m_DataMap)
// src: str "jull_passive" / "CDAC_Ability_Jull_Passive"; info static server.dll:0x12a6e88, schema binding server.dll:0x1150e40, data description map server.dll:0x11511e8
IMPLEMENT_ENTITY_CLASS_INFO(CDAC_Ability_Jull_Passive, CDAC_Ability, "jull_passive", "CDAC_Ability_Jull_Passive",
                            &SchemaClassBindingStorage<CDAC_Ability_Jull_Passive>::s_Binding, &g_CDAC_Ability_Jull_Passive_DataDescMap);
// src: server.dll:0x394900 (695 B): getter; cache pointer server.dll:0x1276868, initialiser server.dll:0x050450 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CDAC_Ability_Jull_Passive);
ENTITY_CLASS_GETTER(CDAC_Ability_Jull_Passive, CBaseEntity)

extern datamap_t g_CEnvCubemap_DataDescMap; // src: server.dll:0x1155008; guess: name (the class's m_DataMap)
// src: str "env_cubemap" / "CEnvCubemap"; info static server.dll:0x12a7a80, schema binding server.dll:0x11516e0, data description map server.dll:0x1155008
IMPLEMENT_ENTITY_CLASS_INFO(CEnvCubemap, CBaseEntity, "env_cubemap", "CEnvCubemap",
                            &SchemaClassBindingStorage<CEnvCubemap>::s_Binding, &g_CEnvCubemap_DataDescMap);
extern datamap_t g_CEnvCubemapBox_DataDescMap; // src: server.dll:0x11546e8; guess: name (the class's m_DataMap)
// src: str "env_cubemap_box" / "CEnvCubemapBox"; info static server.dll:0x12a7a48, schema binding server.dll:0x1151670, data description map server.dll:0x11546e8
IMPLEMENT_ENTITY_CLASS_INFO(CEnvCubemapBox, CEnvCubemap, "env_cubemap_box", "CEnvCubemapBox",
                            &SchemaClassBindingStorage<CEnvCubemapBox>::s_Binding, &g_CEnvCubemapBox_DataDescMap);
// src: server.dll:0x3b2d70 (695 B): getter; cache pointer server.dll:0x12775c8, initialiser server.dll:0x0520c0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvCubemapBox);
ENTITY_CLASS_GETTER(CEnvCubemapBox, CBaseEntity)

extern datamap_t g_CInfoWorldLayer_DataDescMap; // src: server.dll:0x1159bd0; guess: name (the class's m_DataMap)
// src: str "info_world_layer" / "CInfoWorldLayer"; info static server.dll:0x12a82a8, schema binding server.dll:0x1156ec0, data description map server.dll:0x1159bd0
IMPLEMENT_ENTITY_CLASS_INFO(CInfoWorldLayer, CBaseEntity, "info_world_layer", "CInfoWorldLayer",
                            &SchemaClassBindingStorage<CInfoWorldLayer>::s_Binding, &g_CInfoWorldLayer_DataDescMap);
// src: server.dll:0x3cd3b0 (560 B): getter; cache pointer server.dll:0x1277bb0, initialiser server.dll:0x053eb0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CInfoWorldLayer);
ENTITY_CLASS_GETTER(CInfoWorldLayer, CInfoWorldLayer)

extern datamap_t g_CFogController_DataDescMap; // src: server.dll:0x115ae10; guess: name (the class's m_DataMap)
// src: str "env_fog_controller" / "CFogController"; info static server.dll:0x12a84a0, schema binding server.dll:0x1159fc0, data description map server.dll:0x115ae10
IMPLEMENT_ENTITY_CLASS_INFO(CFogController, CBaseEntity, "env_fog_controller", "CFogController",
                            &SchemaClassBindingStorage<CFogController>::s_Binding, &g_CFogController_DataDescMap);
// src: server.dll:0x3d5a00 (560 B): getter; cache pointer server.dll:0x1277b90, initialiser server.dll:0x053a30 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CFogController);
ENTITY_CLASS_GETTER(CFogController, CBaseEntity)

extern datamap_t g_CPlayerResource_DataDescMap; // src: server.dll:0x11cc190; guess: name (the class's m_DataMap)
// src: str "player_manager" / "CPlayerResource"; info static server.dll:0x12ad418, schema binding server.dll:0x1169a10, data description map server.dll:0x11cc190
IMPLEMENT_ENTITY_CLASS_INFO(CPlayerResource, CBaseEntity, "player_manager", "CPlayerResource",
                            &SchemaClassBindingStorage<CPlayerResource>::s_Binding, &g_CPlayerResource_DataDescMap);
// src: server.dll:0x443d00 (560 B): getter; cache pointer server.dll:0x127a7b0, initialiser server.dll:0x05d1a0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPlayerResource);
ENTITY_CLASS_GETTER(CPlayerResource, CBaseEntity)

extern datamap_t g_CPointTemplate_DataDescMap; // src: server.dll:0x11cc0e8; guess: name (the class's m_DataMap)
// src: str "point_template" / "CPointTemplate"; info static server.dll:0x12ad048, schema binding server.dll:0x1169af0, data description map server.dll:0x11cc0e8
IMPLEMENT_ENTITY_CLASS_INFO(CPointTemplate, CLogicalEntity, "point_template", "CPointTemplate",
                            &SchemaClassBindingStorage<CPointTemplate>::s_Binding, &g_CPointTemplate_DataDescMap);
// src: server.dll:0x444460 (560 B): getter; cache pointer server.dll:0x127a7c0, initialiser server.dll:0x05d410 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPointTemplate);
ENTITY_CLASS_GETTER(CPointTemplate, CPointTemplate)

extern datamap_t g_CTeam_DataDescMap; // src: server.dll:0x116f580; guess: name (the class's m_DataMap)
// src: str "team_manager" / "CTeam"; info static server.dll:0x12afd60, schema binding server.dll:0x116e060, data description map server.dll:0x116f580
IMPLEMENT_ENTITY_CLASS_INFO(CTeam, CBaseEntity, "team_manager", "CTeam",
                            &SchemaClassBindingStorage<CTeam>::s_Binding, &g_CTeam_DataDescMap);
// src: server.dll:0x447c10 (560 B): getter; cache pointer server.dll:0x127a818, initialiser server.dll:0x05e5e0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CTeam);
ENTITY_CLASS_GETTER(CTeam, CBaseEntity)

extern datamap_t g_CBaseFlexAlias_funCBaseFlex_DataDescMap; // src: server.dll:0x1194988; guess: name (the class's m_DataMap)
// src: str "funCBaseFlex" / "CBaseFlexAlias_funCBaseFlex"; info static server.dll:0x12b5628, schema binding server.dll:0x118d4e0, data description map server.dll:0x1194988
IMPLEMENT_ENTITY_CLASS_INFO(CBaseFlexAlias_funCBaseFlex, CBaseFlex, "funCBaseFlex", "CBaseFlexAlias_funCBaseFlex",
                            &SchemaClassBindingStorage<CBaseFlexAlias_funCBaseFlex>::s_Binding, &g_CBaseFlexAlias_funCBaseFlex_DataDescMap);
// src: server.dll:0x7e6ba0 (560 B): getter; cache pointer server.dll:0x127c528, initialiser server.dll:0x0672f0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CBaseFlexAlias_funCBaseFlex);
ENTITY_CLASS_GETTER(CBaseFlexAlias_funCBaseFlex, CBaseFlex)

extern datamap_t g_CGenericFlexCyclerAlias_cycler_DataDescMap; // src: server.dll:0x119daf0; guess: name (the class's m_DataMap)
// src: str "cycler" / "CGenericFlexCyclerAlias_cycler"; info static server.dll:0x12b5a18, schema binding server.dll:0x119bf10, data description map server.dll:0x119daf0
IMPLEMENT_ENTITY_CLASS_INFO(CGenericFlexCyclerAlias_cycler, CGenericFlexCycler, "cycler", "CGenericFlexCyclerAlias_cycler",
                            &SchemaClassBindingStorage<CGenericFlexCyclerAlias_cycler>::s_Binding, &g_CGenericFlexCyclerAlias_cycler_DataDescMap);
// src: server.dll:0x83cf70 (560 B): getter; cache pointer server.dll:0x127eac8, initialiser server.dll:0x06d990 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CGenericFlexCyclerAlias_cycler);
ENTITY_CLASS_GETTER(CGenericFlexCyclerAlias_cycler, CBaseFlex)

extern datamap_t g_CLightSpotAlias_light_glspot_DataDescMap; // src: server.dll:0x11b3250; guess: name (the class's m_DataMap)
// src: str "light_glspot" / "CLightSpotAlias_light_glspot"; info static server.dll:0x12b7128, schema binding server.dll:0x11a7480, data description map server.dll:0x11b3250
IMPLEMENT_ENTITY_CLASS_INFO(CLightSpotAlias_light_glspot, CLightSpot, "light_glspot", "CLightSpotAlias_light_glspot",
                            &SchemaClassBindingStorage<CLightSpotAlias_light_glspot>::s_Binding, &g_CLightSpotAlias_light_glspot_DataDescMap);
// src: server.dll:0x876480 (695 B): getter; cache pointer server.dll:0x127fc78, initialiser server.dll:0x070f80 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CLightSpotAlias_light_glspot);
ENTITY_CLASS_GETTER(CLightSpotAlias_light_glspot, CBaseEntity)

extern datamap_t g_CMarkupVolumeTagged_Group_DataDescMap; // src: server.dll:0x11a93d0; guess: name (the class's m_DataMap)
// src: str "markup_group" / "CMarkupVolumeTagged_Group"; info static server.dll:0x12b6780, schema binding server.dll:0x11a7f70, data description map server.dll:0x11a93d0
IMPLEMENT_ENTITY_CLASS_INFO(CMarkupVolumeTagged_Group, CMarkupVolumeTagged, "markup_group", "CMarkupVolumeTagged_Group",
                            &SchemaClassBindingStorage<CMarkupVolumeTagged_Group>::s_Binding, &g_CMarkupVolumeTagged_Group_DataDescMap);
// src: server.dll:0x88b170 (695 B): getter; cache pointer server.dll:0x1281708, initialiser server.dll:0x075430 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CMarkupVolumeTagged_Group);
ENTITY_CLASS_GETTER(CMarkupVolumeTagged_Group, CMarkupVolumeTagged)

extern datamap_t g_CMarkupVolumeTagged_Nav_DataDescMap; // src: server.dll:0x11a9188; guess: name (the class's m_DataMap)
// src: str "func_nav_markup" / "CMarkupVolumeTagged_Nav"; info static server.dll:0x12b67b8, schema binding server.dll:0x11a7fe0, data description map server.dll:0x11a9188
IMPLEMENT_ENTITY_CLASS_INFO(CMarkupVolumeTagged_Nav, CMarkupVolumeTagged, "func_nav_markup", "CMarkupVolumeTagged_Nav",
                            &SchemaClassBindingStorage<CMarkupVolumeTagged_Nav>::s_Binding, &g_CMarkupVolumeTagged_Nav_DataDescMap);
// src: server.dll:0x88b440 (695 B): getter; cache pointer server.dll:0x1281798, initialiser server.dll:0x075480 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CMarkupVolumeTagged_Nav);
ENTITY_CLASS_GETTER(CMarkupVolumeTagged_Nav, CMarkupVolumeTagged)

extern datamap_t g_CMarkupVolumeTagged_NavL4D_DataDescMap; // src: server.dll:0x11a9150; guess: name (the class's m_DataMap)
// src: str "func_l4d_nav_markup" / "CMarkupVolumeTagged_NavL4D"; info static server.dll:0x12b6710, schema binding server.dll:0x11a81a0, data description map server.dll:0x11a9150
IMPLEMENT_ENTITY_CLASS_INFO(CMarkupVolumeTagged_NavL4D, CMarkupVolumeTagged, "func_l4d_nav_markup", "CMarkupVolumeTagged_NavL4D",
                            &SchemaClassBindingStorage<CMarkupVolumeTagged_NavL4D>::s_Binding, &g_CMarkupVolumeTagged_NavL4D_DataDescMap);
// src: server.dll:0x88b710 (695 B): getter; cache pointer server.dll:0x1281828, initialiser server.dll:0x0754d0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CMarkupVolumeTagged_NavL4D);
ENTITY_CLASS_GETTER(CMarkupVolumeTagged_NavL4D, CMarkupVolumeTagged)

extern datamap_t g_CMarkupVolumeTagged_NavHLVR_DataDescMap; // src: server.dll:0x11a91c0; guess: name (the class's m_DataMap)
// src: str "func_hlvr_nav_markup" / "CMarkupVolumeTagged_NavHLVR"; info static server.dll:0x12b66d8, schema binding server.dll:0x11a8130, data description map server.dll:0x11a91c0
IMPLEMENT_ENTITY_CLASS_INFO(CMarkupVolumeTagged_NavHLVR, CMarkupVolumeTagged, "func_hlvr_nav_markup", "CMarkupVolumeTagged_NavHLVR",
                            &SchemaClassBindingStorage<CMarkupVolumeTagged_NavHLVR>::s_Binding, &g_CMarkupVolumeTagged_NavHLVR_DataDescMap);
// src: server.dll:0x88b9e0 (695 B): getter; cache pointer server.dll:0x12818b8, initialiser server.dll:0x075520 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CMarkupVolumeTagged_NavHLVR);
ENTITY_CLASS_GETTER(CMarkupVolumeTagged_NavHLVR, CMarkupVolumeTagged)

extern datamap_t g_CPhysHingeAlias_phys_hinge_local_DataDescMap; // src: server.dll:0x11b7670; guess: name (the class's m_DataMap)
// src: str "phys_hinge_local" / "CPhysHingeAlias_phys_hinge_local"; info static server.dll:0x12b8830, schema binding server.dll:0x11bffb0, data description map server.dll:0x11b7670
IMPLEMENT_ENTITY_CLASS_INFO(CPhysHingeAlias_phys_hinge_local, CPhysHinge, "phys_hinge_local", "CPhysHingeAlias_phys_hinge_local",
                            &SchemaClassBindingStorage<CPhysHingeAlias_phys_hinge_local>::s_Binding, &g_CPhysHingeAlias_phys_hinge_local_DataDescMap);
// src: server.dll:0x8a6dd0 (560 B): getter; cache pointer server.dll:0x1282718, initialiser server.dll:0x079670 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPhysHingeAlias_phys_hinge_local);
ENTITY_CLASS_GETTER(CPhysHingeAlias_phys_hinge_local, CBaseEntity)

extern datamap_t g_CPointHMDAnchorOverride_DataDescMap; // src: server.dll:0x11c2c80; guess: name (the class's m_DataMap)
// src: str "point_vr_anchor_override" / "CPointHMDAnchorOverride"; info static server.dll:0x12b8be0, schema binding server.dll:0x11c08e0, data description map server.dll:0x11c2c80
IMPLEMENT_ENTITY_CLASS_INFO(CPointHMDAnchorOverride, CPointHMDAnchor, "point_vr_anchor_override", "CPointHMDAnchorOverride",
                            &SchemaClassBindingStorage<CPointHMDAnchorOverride>::s_Binding, &g_CPointHMDAnchorOverride_DataDescMap);
// src: server.dll:0x8fec80 (695 B): getter; cache pointer server.dll:0x1283748, initialiser server.dll:0x07cbd0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CPointHMDAnchorOverride);
ENTITY_CLASS_GETTER(CPointHMDAnchorOverride, CBaseEntity)

extern datamap_t g_CRopeKeyframeAlias_move_rope_DataDescMap; // src: server.dll:0x11cca00; guess: name (the class's m_DataMap)
// src: str "move_rope" / "CRopeKeyframeAlias_move_rope"; info static server.dll:0x12b9668, schema binding server.dll:0x11cc970, data description map server.dll:0x11cca00
IMPLEMENT_ENTITY_CLASS_INFO(CRopeKeyframeAlias_move_rope, CRopeKeyframe, "move_rope", "CRopeKeyframeAlias_move_rope",
                            &SchemaClassBindingStorage<CRopeKeyframeAlias_move_rope>::s_Binding, &g_CRopeKeyframeAlias_move_rope_DataDescMap);
// src: server.dll:0x92ff80 (560 B): getter; cache pointer server.dll:0x1286168, initialiser server.dll:0x0801f0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CRopeKeyframeAlias_move_rope);
ENTITY_CLASS_GETTER(CRopeKeyframeAlias_move_rope, CBaseModelEntity)

extern datamap_t g_CSceneEntityAlias_logic_choreographed_scene_DataDescMap; // src: server.dll:0x11de560; guess: name (the class's m_DataMap)
// src: str "logic_choreographed_scene" / "CSceneEntityAlias_logic_choreographed_scene"; info static server.dll:0x12bb090, schema binding server.dll:0x11d6480, data description map server.dll:0x11de560
IMPLEMENT_ENTITY_CLASS_INFO(CSceneEntityAlias_logic_choreographed_scene, CSceneEntity, "logic_choreographed_scene", "CSceneEntityAlias_logic_choreographed_scene",
                            &SchemaClassBindingStorage<CSceneEntityAlias_logic_choreographed_scene>::s_Binding, &g_CSceneEntityAlias_logic_choreographed_scene_DataDescMap);
// src: server.dll:0x936fe0 (560 B): getter; cache pointer server.dll:0x12861f8, initialiser server.dll:0x080750 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CSceneEntityAlias_logic_choreographed_scene);
ENTITY_CLASS_GETTER(CSceneEntityAlias_logic_choreographed_scene, CSceneEntity)

extern datamap_t g_CSoundEventEntityAlias_snd_event_point_DataDescMap; // src: server.dll:0x11d75d0; guess: name (the class's m_DataMap)
// src: str "snd_event_point" / "CSoundEventEntityAlias_snd_event_point"; info static server.dll:0x12ba878, schema binding server.dll:0x11d6800, data description map server.dll:0x11d75d0
IMPLEMENT_ENTITY_CLASS_INFO(CSoundEventEntityAlias_snd_event_point, CSoundEventEntity, "snd_event_point", "CSoundEventEntityAlias_snd_event_point",
                            &SchemaClassBindingStorage<CSoundEventEntityAlias_snd_event_point>::s_Binding, &g_CSoundEventEntityAlias_snd_event_point_DataDescMap);
// src: server.dll:0x95a2d0 (695 B): getter; cache pointer server.dll:0x1286be8, initialiser server.dll:0x083c10 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CSoundEventEntityAlias_snd_event_point);
ENTITY_CLASS_GETTER(CSoundEventEntityAlias_snd_event_point, CBaseEntity)

extern datamap_t g_CSoundEventAABBEntity_DataDescMap; // src: server.dll:0x11d7950; guess: name (the class's m_DataMap)
// src: str "snd_event_alignedbox" / "CSoundEventAABBEntity"; info static server.dll:0x12ba808, schema binding server.dll:0x11d6950, data description map server.dll:0x11d7950
IMPLEMENT_ENTITY_CLASS_INFO(CSoundEventAABBEntity, CSoundEventEntity, "snd_event_alignedbox", "CSoundEventAABBEntity",
                            &SchemaClassBindingStorage<CSoundEventAABBEntity>::s_Binding, &g_CSoundEventAABBEntity_DataDescMap);
// src: server.dll:0x95c280 (695 B): getter; cache pointer server.dll:0x1286c78, initialiser server.dll:0x083c80 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CSoundEventAABBEntity);
ENTITY_CLASS_GETTER(CSoundEventAABBEntity, CBaseEntity)

extern datamap_t g_CEnvSoundscapeProxyAlias_snd_soundscape_proxy_DataDescMap; // src: server.dll:0x11d6ce0; guess: name (the class's m_DataMap)
// src: str "snd_soundscape_proxy" / "CEnvSoundscapeProxyAlias_snd_soundscape_proxy"; info static server.dll:0x12ba760, schema binding server.dll:0x11d69c0, data description map server.dll:0x11d6ce0
IMPLEMENT_ENTITY_CLASS_INFO(CEnvSoundscapeProxyAlias_snd_soundscape_proxy, CEnvSoundscapeProxy, "snd_soundscape_proxy", "CEnvSoundscapeProxyAlias_snd_soundscape_proxy",
                            &SchemaClassBindingStorage<CEnvSoundscapeProxyAlias_snd_soundscape_proxy>::s_Binding, &g_CEnvSoundscapeProxyAlias_snd_soundscape_proxy_DataDescMap);
// src: server.dll:0x95d080 (695 B): getter; cache pointer server.dll:0x1286d98, initialiser server.dll:0x084050 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvSoundscapeProxyAlias_snd_soundscape_proxy);
ENTITY_CLASS_GETTER(CEnvSoundscapeProxyAlias_snd_soundscape_proxy, CBaseEntity)

extern datamap_t g_CEnvSoundscapeAlias_snd_soundscape_DataDescMap; // src: server.dll:0x11d6d28; guess: name (the class's m_DataMap)
// src: str "snd_soundscape" / "CEnvSoundscapeAlias_snd_soundscape"; info static server.dll:0x12ba728, schema binding server.dll:0x11d6b80, data description map server.dll:0x11d6d28
IMPLEMENT_ENTITY_CLASS_INFO(CEnvSoundscapeAlias_snd_soundscape, CEnvSoundscape, "snd_soundscape", "CEnvSoundscapeAlias_snd_soundscape",
                            &SchemaClassBindingStorage<CEnvSoundscapeAlias_snd_soundscape>::s_Binding, &g_CEnvSoundscapeAlias_snd_soundscape_DataDescMap);
// src: server.dll:0x95d720 (560 B): getter; cache pointer server.dll:0x1286e28, initialiser server.dll:0x0840c0 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvSoundscapeAlias_snd_soundscape);
ENTITY_CLASS_GETTER(CEnvSoundscapeAlias_snd_soundscape, CBaseEntity)

extern datamap_t g_CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable_DataDescMap; // src: server.dll:0x11d6c10; guess: name (the class's m_DataMap)
// src: str "snd_soundscape_triggerable" / "CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable"; info static server.dll:0x12ba6b8, schema binding server.dll:0x11d6aa0, data description map server.dll:0x11d6c10
IMPLEMENT_ENTITY_CLASS_INFO(CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable, CEnvSoundscapeTriggerable, "snd_soundscape_triggerable", "CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable",
                            &SchemaClassBindingStorage<CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable>::s_Binding, &g_CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable_DataDescMap);
// src: server.dll:0x95ed00 (695 B): getter; cache pointer server.dll:0x1286eb8, initialiser server.dll:0x084130 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable);
ENTITY_CLASS_GETTER(CEnvSoundscapeTriggerableAlias_snd_soundscape_triggerable, CBaseEntity)

extern datamap_t g_CSpriteAlias_env_glow_DataDescMap; // src: server.dll:0x11e90b8; guess: name (the class's m_DataMap)
// src: str "env_glow" / "CSpriteAlias_env_glow"; info static server.dll:0x12bd588, schema binding server.dll:0x11e14a0, data description map server.dll:0x11e90b8
IMPLEMENT_ENTITY_CLASS_INFO(CSpriteAlias_env_glow, CSprite, "env_glow", "CSpriteAlias_env_glow",
                            &SchemaClassBindingStorage<CSpriteAlias_env_glow>::s_Binding, &g_CSpriteAlias_env_glow_DataDescMap);
// src: server.dll:0x965b50 (560 B): getter; cache pointer server.dll:0x1287068, initialiser server.dll:0x084640 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CSpriteAlias_env_glow);
ENTITY_CLASS_GETTER(CSpriteAlias_env_glow, CBaseModelEntity)

extern datamap_t g_CVRHandModelOverride_DataDescMap; // src: server.dll:0x11e2170; guess: name (the class's m_DataMap)
// src: str "vr_hand_model_override" / "CVRHandModelOverride"; info static server.dll:0x12bbe58, schema binding server.dll:0x11e20e0, data description map server.dll:0x11e2170
IMPLEMENT_ENTITY_CLASS_INFO(CVRHandModelOverride, CBaseVRHandAttachment, "vr_hand_model_override", "CVRHandModelOverride",
                            &SchemaClassBindingStorage<CVRHandModelOverride>::s_Binding, &g_CVRHandModelOverride_DataDescMap);
// src: server.dll:0x98cfb0 (695 B): getter; cache pointer server.dll:0x1288598, initialiser server.dll:0x087d50 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CVRHandModelOverride);
ENTITY_CLASS_GETTER(CVRHandModelOverride, CBaseAnimating)

extern datamap_t g_CBaseAttributableItem_DataDescMap; // src: server.dll:0x11eb280; guess: name (the class's m_DataMap)
// src: str "CBaseAttributableItem" (no designer name); info static server.dll:0x12bd730, schema binding server.dll:0x11eaff0, data description map server.dll:0x11eb280
IMPLEMENT_ENTITY_CLASS_INFO(CBaseAttributableItem, CEconEntity, nullptr, "CBaseAttributableItem",
                            &SchemaClassBindingStorage<CBaseAttributableItem>::s_Binding, &g_CBaseAttributableItem_DataDescMap);
// src: server.dll:0x9da8f0 (681 B): getter; cache pointer server.dll:0x12888a8, initialiser server.dll:0x088270 (21 B, entity_class_instances_server.cpp)
DECLARE_ENTITY_CLASS(CBaseAttributableItem);
ENTITY_CLASS_GETTER(CBaseAttributableItem, CBaseFlex)

} // namespace ServerEntityClassInit
