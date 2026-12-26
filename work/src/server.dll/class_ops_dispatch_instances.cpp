// Per-class factory/ops dispatchers of module server.dll (op 2 new, 3 delete, 4 placement new, 5 destruct, 6 virtual slot 0).
// The class and its direct base are named from the RTTI of the vtable each dispatcher stores; the base constructor is the
// unrecovered FUN_<rva> shared by that base. Slot 0 and the destructor are the only virtuals the dispatcher uses.

#include <new>

class IMemAlloc
{
public:
	virtual void* Alloc_Debug(size_t nSize, const char* pFileName, int nLine) = 0;
	virtual void* Alloc(size_t nSize) = 0;
};

extern "C" __declspec(dllimport) IMemAlloc* g_pMemAlloc;

inline void* __CRTDECL operator new(size_t nSize)
{
	return g_pMemAlloc->Alloc(nSize);
}

enum ClassOp_t
{
	CLASSOP_NEW = 2,
	CLASSOP_DELETE = 3,
	CLASSOP_PLACEMENT_NEW = 4,
	CLASSOP_DESTRUCT = 5,
	CLASSOP_RUN = 6,
};

// src: RTTI IHandleEntity
class IHandleEntity
{
public:
	IHandleEntity();
	virtual void* Unk_0();
	virtual ~IHandleEntity();
};

// src: RTTI CEntityInstance
class CEntityInstance : public IHandleEntity
{
public:
	CEntityInstance();
	virtual void* Unk_0();
	virtual ~CEntityInstance();
};

// src: RTTI CGameEntity
class CGameEntity : public CEntityInstance
{
public:
	CGameEntity();
	virtual void* Unk_0();
	virtual ~CGameEntity();
};

// src: RTTI CBaseEntity (base constructor FUN_007cfa00)
class CBaseEntity : public CGameEntity
{
public:
	CBaseEntity();
	virtual void* Unk_0();
	virtual ~CBaseEntity();
};

// src: RTTI CDAC_Ability (base constructor FUN_000c9360)
class CDAC_Ability : public CBaseEntity
{
public:
	CDAC_Ability();
	virtual void* Unk_0();
	virtual ~CDAC_Ability();
};

// src: RTTI CDAC_Ability_Slark_Essence_Shift
class CDAC_Ability_Slark_Essence_Shift : public CDAC_Ability
{
public:
	CDAC_Ability_Slark_Essence_Shift() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Slark_Essence_Shift();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_PhantomAssassin_CoupdeGrace
class CDAC_Ability_PhantomAssassin_CoupdeGrace : public CDAC_Ability
{
public:
	CDAC_Ability_PhantomAssassin_CoupdeGrace() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_PhantomAssassin_CoupdeGrace();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_DragonKnight_ElderDragonForm
class CDAC_Ability_DragonKnight_ElderDragonForm : public CDAC_Ability
{
public:
	CDAC_Ability_DragonKnight_ElderDragonForm() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_DragonKnight_ElderDragonForm();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_TrollWarlord_Fervor
class CDAC_Ability_TrollWarlord_Fervor : public CDAC_Ability
{
public:
	CDAC_Ability_TrollWarlord_Fervor() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_TrollWarlord_Fervor();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Drow_Trueshot_Aura
class CDAC_Ability_Drow_Trueshot_Aura : public CDAC_Ability
{
public:
	CDAC_Ability_Drow_Trueshot_Aura() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Drow_Trueshot_Aura();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Puck_PhaseShift
class CDAC_Ability_Puck_PhaseShift : public CDAC_Ability
{
public:
	CDAC_Ability_Puck_PhaseShift() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Puck_PhaseShift();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_AntiMage_ManaBreak
class CDAC_Ability_AntiMage_ManaBreak : public CDAC_Ability
{
public:
	CDAC_Ability_AntiMage_ManaBreak() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_AntiMage_ManaBreak();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Pudge_Pound
class CDAC_Ability_Pudge_Pound : public CDAC_Ability
{
public:
	CDAC_Ability_Pudge_Pound() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Pudge_Pound();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Tusk_WalrusPunch
class CDAC_Ability_Tusk_WalrusPunch : public CDAC_Ability
{
public:
	CDAC_Ability_Tusk_WalrusPunch() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Tusk_WalrusPunch();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_LoneDruid_SpiritBear_Entangle
class CDAC_Ability_LoneDruid_SpiritBear_Entangle : public CDAC_Ability
{
public:
	CDAC_Ability_LoneDruid_SpiritBear_Entangle() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_LoneDruid_SpiritBear_Entangle();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Venomancer_PoisonSting
class CDAC_Ability_Venomancer_PoisonSting : public CDAC_Ability
{
public:
	CDAC_Ability_Venomancer_PoisonSting() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Venomancer_PoisonSting();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_CrystalMaiden_BrillianceAura
class CDAC_Ability_CrystalMaiden_BrillianceAura : public CDAC_Ability
{
public:
	CDAC_Ability_CrystalMaiden_BrillianceAura() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_CrystalMaiden_BrillianceAura();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Sven_Cleave
class CDAC_Ability_Sven_Cleave : public CDAC_Ability
{
public:
	CDAC_Ability_Sven_Cleave() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Sven_Cleave();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Lifestealer_Feast
class CDAC_Ability_Lifestealer_Feast : public CDAC_Ability
{
public:
	CDAC_Ability_Lifestealer_Feast() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Lifestealer_Feast();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Sven_Great_Cleave
class CDAC_Ability_Sven_Great_Cleave : public CDAC_Ability
{
public:
	CDAC_Ability_Sven_Great_Cleave() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Sven_Great_Cleave();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Bloodseeker_BloodRage
class CDAC_Ability_Bloodseeker_BloodRage : public CDAC_Ability
{
public:
	CDAC_Ability_Bloodseeker_BloodRage() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Bloodseeker_BloodRage();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_SandKing_CausticFinale
class CDAC_Ability_SandKing_CausticFinale : public CDAC_Ability
{
public:
	CDAC_Ability_SandKing_CausticFinale() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_SandKing_CausticFinale();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Medusa_SplitShot
class CDAC_Ability_Medusa_SplitShot : public CDAC_Ability
{
public:
	CDAC_Ability_Medusa_SplitShot() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Medusa_SplitShot();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_BlackDragon_SplashAttack
class CDAC_Ability_BlackDragon_SplashAttack : public CDAC_Ability
{
public:
	CDAC_Ability_BlackDragon_SplashAttack() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_BlackDragon_SplashAttack();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_FacelessVoid_TimeWalk
class CDAC_Ability_FacelessVoid_TimeWalk : public CDAC_Ability
{
public:
	CDAC_Ability_FacelessVoid_TimeWalk() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_FacelessVoid_TimeWalk();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake
class CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake : public CDAC_Ability
{
public:
	CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Nyx_Assassin_Vendetta
class CDAC_Ability_Nyx_Assassin_Vendetta : public CDAC_Ability
{
public:
	CDAC_Ability_Nyx_Assassin_Vendetta() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Nyx_Assassin_Vendetta();
	char unk8[0x530];
};

// src: RTTI CDAC_Enigma_Primordial_Bonus
class CDAC_Enigma_Primordial_Bonus : public CDAC_Ability
{
public:
	CDAC_Enigma_Primordial_Bonus() {};
	virtual void* Unk_0();
	virtual ~CDAC_Enigma_Primordial_Bonus();
	char unk8[0x530];
};

// src: RTTI CDAC_Gyrocopter_Deadeye_Bonus
class CDAC_Gyrocopter_Deadeye_Bonus : public CDAC_Ability
{
public:
	CDAC_Gyrocopter_Deadeye_Bonus() {};
	virtual void* Unk_0();
	virtual ~CDAC_Gyrocopter_Deadeye_Bonus();
	char unk8[0x530];
};

// src: RTTI CDAC_FacelessVoid_Assassin_Bonus
class CDAC_FacelessVoid_Assassin_Bonus : public CDAC_Ability
{
public:
	CDAC_FacelessVoid_Assassin_Bonus() {};
	virtual void* Unk_0();
	virtual ~CDAC_FacelessVoid_Assassin_Bonus();
	char unk8[0x530];
};

// src: RTTI CDAC_Lich_Mage_Bonus
class CDAC_Lich_Mage_Bonus : public CDAC_Ability
{
public:
	CDAC_Lich_Mage_Bonus() {};
	virtual void* Unk_0();
	virtual ~CDAC_Lich_Mage_Bonus();
	char unk8[0x530];
};

// src: RTTI CDAC_Medusa_Hunter_Bonus
class CDAC_Medusa_Hunter_Bonus : public CDAC_Ability
{
public:
	CDAC_Medusa_Hunter_Bonus() {};
	virtual void* Unk_0();
	virtual ~CDAC_Medusa_Hunter_Bonus();
	char unk8[0x530];
};

// src: RTTI CDAC_Techies_Inventor_Bonus
class CDAC_Techies_Inventor_Bonus : public CDAC_Ability
{
public:
	CDAC_Techies_Inventor_Bonus() {};
	virtual void* Unk_0();
	virtual ~CDAC_Techies_Inventor_Bonus();
	char unk8[0x530];
};

// src: RTTI CDAC_VoidSpirit_Spirit_Bonus
class CDAC_VoidSpirit_Spirit_Bonus : public CDAC_Ability
{
public:
	CDAC_VoidSpirit_Spirit_Bonus() {};
	virtual void* Unk_0();
	virtual ~CDAC_VoidSpirit_Spirit_Bonus();
	char unk8[0x530];
};

// src: RTTI CDAC_Warlord_Troll_Bonus
class CDAC_Warlord_Troll_Bonus : public CDAC_Ability
{
public:
	CDAC_Warlord_Troll_Bonus() {};
	virtual void* Unk_0();
	virtual ~CDAC_Warlord_Troll_Bonus();
	char unk8[0x530];
};

// src: RTTI CDAC_Disruptor_Warlock_Bonus
class CDAC_Disruptor_Warlock_Bonus : public CDAC_Ability
{
public:
	CDAC_Disruptor_Warlock_Bonus() {};
	virtual void* Unk_0();
	virtual ~CDAC_Disruptor_Warlock_Bonus();
	char unk8[0x530];
};

// src: RTTI CDAC_Sven_Knight_Bonus
class CDAC_Sven_Knight_Bonus : public CDAC_Ability
{
public:
	CDAC_Sven_Knight_Bonus() {};
	virtual void* Unk_0();
	virtual ~CDAC_Sven_Knight_Bonus();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_LegionCommander_ChampionBonus
class CDAC_Ability_LegionCommander_ChampionBonus : public CDAC_Ability
{
public:
	CDAC_Ability_LegionCommander_ChampionBonus() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_LegionCommander_ChampionBonus();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_EmberSpirit_Element
class CDAC_Ability_EmberSpirit_Element : public CDAC_Ability
{
public:
	CDAC_Ability_EmberSpirit_Element() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_EmberSpirit_Element();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_VoidSpirit_Element
class CDAC_Ability_VoidSpirit_Element : public CDAC_Ability
{
public:
	CDAC_Ability_VoidSpirit_Element() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_VoidSpirit_Element();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_StormSpirit_Element
class CDAC_Ability_StormSpirit_Element : public CDAC_Ability
{
public:
	CDAC_Ability_StormSpirit_Element() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_StormSpirit_Element();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_EarthSpirit_Element
class CDAC_Ability_EarthSpirit_Element : public CDAC_Ability
{
public:
	CDAC_Ability_EarthSpirit_Element() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_EarthSpirit_Element();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_LegionCommander_Element
class CDAC_Ability_LegionCommander_Element : public CDAC_Ability
{
public:
	CDAC_Ability_LegionCommander_Element() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_LegionCommander_Element();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Axe_CounterHelix
class CDAC_Ability_Axe_CounterHelix : public CDAC_Ability
{
public:
	CDAC_Ability_Axe_CounterHelix() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Axe_CounterHelix();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Razor_StaticLink
class CDAC_Ability_Razor_StaticLink : public CDAC_Ability
{
public:
	CDAC_Ability_Razor_StaticLink() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Razor_StaticLink();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_CrystalMaiden_3star
class CDAC_Ability_CrystalMaiden_3star : public CDAC_Ability
{
public:
	CDAC_Ability_CrystalMaiden_3star() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_CrystalMaiden_3star();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Tiny_3star
class CDAC_Ability_Tiny_3star : public CDAC_Ability
{
public:
	CDAC_Ability_Tiny_3star() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Tiny_3star();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Dazzle_3star
class CDAC_Ability_Dazzle_3star : public CDAC_Ability
{
public:
	CDAC_Ability_Dazzle_3star() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Dazzle_3star();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Broodmother_3star
class CDAC_Ability_Broodmother_3star : public CDAC_Ability
{
public:
	CDAC_Ability_Broodmother_3star() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Broodmother_3star();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Pudge_3star
class CDAC_Ability_Pudge_3star : public CDAC_Ability
{
public:
	CDAC_Ability_Pudge_3star() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Pudge_3star();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Beastmaster_3star
class CDAC_Ability_Beastmaster_3star : public CDAC_Ability
{
public:
	CDAC_Ability_Beastmaster_3star() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Beastmaster_3star();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Juggernaut_3star
class CDAC_Ability_Juggernaut_3star : public CDAC_Ability
{
public:
	CDAC_Ability_Juggernaut_3star() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Juggernaut_3star();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_QueenofPain_3star
class CDAC_Ability_QueenofPain_3star : public CDAC_Ability
{
public:
	CDAC_Ability_QueenofPain_3star() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_QueenofPain_3star();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_DrowRanger_FrostArrow
class CDAC_Ability_DrowRanger_FrostArrow : public CDAC_Ability
{
public:
	CDAC_Ability_DrowRanger_FrostArrow() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_DrowRanger_FrostArrow();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Abaddon_Frostmourne
class CDAC_Ability_Abaddon_Frostmourne : public CDAC_Ability
{
public:
	CDAC_Ability_Abaddon_Frostmourne() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Abaddon_Frostmourne();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Morphling_Champion
class CDAC_Ability_Morphling_Champion : public CDAC_Ability
{
public:
	CDAC_Ability_Morphling_Champion() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Morphling_Champion();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Shadow_Fiend_3star
class CDAC_Ability_Shadow_Fiend_3star : public CDAC_Ability
{
public:
	CDAC_Ability_Shadow_Fiend_3star() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Shadow_Fiend_3star();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_StormSpirit_Overload
class CDAC_Ability_StormSpirit_Overload : public CDAC_Ability
{
public:
	CDAC_Ability_StormSpirit_Overload() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_StormSpirit_Overload();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Barricade_Aura
class CDAC_Ability_Barricade_Aura : public CDAC_Ability
{
public:
	CDAC_Ability_Barricade_Aura() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Barricade_Aura();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Barricade_Aura_Rot1
class CDAC_Ability_Barricade_Aura_Rot1 : public CDAC_Ability
{
public:
	CDAC_Ability_Barricade_Aura_Rot1() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Barricade_Aura_Rot1();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_HealingWard_HealingAura
class CDAC_Ability_HealingWard_HealingAura : public CDAC_Ability
{
public:
	CDAC_Ability_HealingWard_HealingAura() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_HealingWard_HealingAura();
	char unk8[0x530];
};

// src: RTTI CDAC_NPC (base constructor FUN_002aee10)
class CDAC_NPC : public CBaseEntity
{
public:
	CDAC_NPC();
	virtual void* Unk_0();
	virtual ~CDAC_NPC();
};

// src: RTTI CDAC_NPC_ArcWarden
class CDAC_NPC_ArcWarden : public CDAC_NPC
{
public:
	CDAC_NPC_ArcWarden() {};
	virtual void* Unk_0();
	virtual ~CDAC_NPC_ArcWarden();
	char unk8[0x898];
};

// src: RTTI CDAC_Ability_VengefulSpirit_3star
class CDAC_Ability_VengefulSpirit_3star : public CDAC_Ability
{
public:
	CDAC_Ability_VengefulSpirit_3star() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_VengefulSpirit_3star();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_SpiritBreaker_3star
class CDAC_Ability_SpiritBreaker_3star : public CDAC_Ability
{
public:
	CDAC_Ability_SpiritBreaker_3star() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_SpiritBreaker_3star();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Meepo_DividedWeStand
class CDAC_Ability_Meepo_DividedWeStand : public CDAC_Ability
{
public:
	CDAC_Ability_Meepo_DividedWeStand() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Meepo_DividedWeStand();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_WraithKing_RaiseDead
class CDAC_Ability_WraithKing_RaiseDead : public CDAC_Ability
{
public:
	CDAC_Ability_WraithKing_RaiseDead() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_WraithKing_RaiseDead();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Rubick_SpellSteal
class CDAC_Ability_Rubick_SpellSteal : public CDAC_Ability
{
public:
	CDAC_Ability_Rubick_SpellSteal() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Rubick_SpellSteal();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Enchantress_3star
class CDAC_Ability_Enchantress_3star : public CDAC_Ability
{
public:
	CDAC_Ability_Enchantress_3star() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Enchantress_3star();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_BountyHunter_3star
class CDAC_Ability_BountyHunter_3star : public CDAC_Ability
{
public:
	CDAC_Ability_BountyHunter_3star() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_BountyHunter_3star();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Kunkka_3star
class CDAC_Ability_Kunkka_3star : public CDAC_Ability
{
public:
	CDAC_Ability_Kunkka_3star() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Kunkka_3star();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Alchemist_3star
class CDAC_Ability_Alchemist_3star : public CDAC_Ability
{
public:
	CDAC_Ability_Alchemist_3star() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Alchemist_3star();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_WildAlliance_Crit
class CDAC_Ability_WildAlliance_Crit : public CDAC_Ability
{
public:
	CDAC_Ability_WildAlliance_Crit() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_WildAlliance_Crit();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_WildAlliance_Evasion
class CDAC_Ability_WildAlliance_Evasion : public CDAC_Ability
{
public:
	CDAC_Ability_WildAlliance_Evasion() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_WildAlliance_Evasion();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_WildAlliance_Enchantress
class CDAC_Ability_WildAlliance_Enchantress : public CDAC_Ability
{
public:
	CDAC_Ability_WildAlliance_Enchantress() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_WildAlliance_Enchantress();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_WildAlliance_Magnus
class CDAC_Ability_WildAlliance_Magnus : public CDAC_Ability
{
public:
	CDAC_Ability_WildAlliance_Magnus() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_WildAlliance_Magnus();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_WildAlliance_TreantProtector
class CDAC_Ability_WildAlliance_TreantProtector : public CDAC_Ability
{
public:
	CDAC_Ability_WildAlliance_TreantProtector() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_WildAlliance_TreantProtector();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_WildAlliance_Beastmaster
class CDAC_Ability_WildAlliance_Beastmaster : public CDAC_Ability
{
public:
	CDAC_Ability_WildAlliance_Beastmaster() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_WildAlliance_Beastmaster();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_WildAlliance_LoneDruid
class CDAC_Ability_WildAlliance_LoneDruid : public CDAC_Ability
{
public:
	CDAC_Ability_WildAlliance_LoneDruid() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_WildAlliance_LoneDruid();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_WildAlliance_NaturesProphet
class CDAC_Ability_WildAlliance_NaturesProphet : public CDAC_Ability
{
public:
	CDAC_Ability_WildAlliance_NaturesProphet() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_WildAlliance_NaturesProphet();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_WildAlliance_SplashAttack
class CDAC_Ability_WildAlliance_SplashAttack : public CDAC_Ability
{
public:
	CDAC_Ability_WildAlliance_SplashAttack() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_WildAlliance_SplashAttack();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_DemonWarriorProtect
class CDAC_Ability_DemonWarriorProtect : public CDAC_Ability
{
public:
	CDAC_Ability_DemonWarriorProtect() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_DemonWarriorProtect();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_DemonWarriorBash
class CDAC_Ability_DemonWarriorBash : public CDAC_Ability
{
public:
	CDAC_Ability_DemonWarriorBash() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_DemonWarriorBash();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_AnessixArcherPassive
class CDAC_Ability_AnessixArcherPassive : public CDAC_Ability
{
public:
	CDAC_Ability_AnessixArcherPassive() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_AnessixArcherPassive();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Underlord (base constructor FUN_000c9360)
class CDAC_Ability_Underlord : public CDAC_Ability
{
public:
	CDAC_Ability_Underlord() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Underlord();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Enno_EscapeArtist
class CDAC_Ability_Enno_EscapeArtist : public CDAC_Ability_Underlord
{
public:
	CDAC_Ability_Enno_EscapeArtist() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Enno_EscapeArtist();
};

// src: RTTI CDAC_Ability_Enno_Steal
class CDAC_Ability_Enno_Steal : public CDAC_Ability_Underlord
{
public:
	CDAC_Ability_Enno_Steal() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Enno_Steal();
};

// src: RTTI CDAC_Ability_Hobgen_Passive
class CDAC_Ability_Hobgen_Passive : public CDAC_Ability
{
public:
	CDAC_Ability_Hobgen_Passive() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Hobgen_Passive();
	char unk8[0x530];
};

// src: RTTI CDAC_Ability_Jull_Passive
class CDAC_Ability_Jull_Passive : public CDAC_Ability
{
public:
	CDAC_Ability_Jull_Passive() {};
	virtual void* Unk_0();
	virtual ~CDAC_Ability_Jull_Passive();
	char unk8[0x530];
};

// src: RTTI CPointEntity (base constructor FUN_007cfa00)
class CPointEntity : public CBaseEntity
{
public:
	CPointEntity() {};
	virtual void* Unk_0();
	virtual ~CPointEntity();
	char unk8[0x438];
};

// src: RTTI CInfoTarget
class CInfoTarget : public CPointEntity
{
public:
	CInfoTarget() {};
	virtual void* Unk_0();
	virtual ~CInfoTarget();
};

// src: RTTI CInfoParticleTarget
class CInfoParticleTarget : public CPointEntity
{
public:
	CInfoParticleTarget() {};
	virtual void* Unk_0();
	virtual ~CInfoParticleTarget();
};

// src: RTTI CBaseModelEntity (base constructor FUN_00703570)
class CBaseModelEntity : public CBaseEntity
{
public:
	CBaseModelEntity();
	virtual void* Unk_0();
	virtual ~CBaseModelEntity();
};

// src: RTTI CLightEntity (base constructor FUN_00703570)
class CLightEntity : public CBaseModelEntity
{
public:
	CLightEntity() {};
	virtual void* Unk_0();
	virtual ~CLightEntity();
	char unk8[0x638];
};

// src: RTTI CLightSpotEntity
class CLightSpotEntity : public CLightEntity
{
public:
	CLightSpotEntity() {};
	virtual void* Unk_0();
	virtual ~CLightSpotEntity();
};

// src: RTTI CLightOrthoEntity
class CLightOrthoEntity : public CLightEntity
{
public:
	CLightOrthoEntity() {};
	virtual void* Unk_0();
	virtual ~CLightOrthoEntity();
};

// src: RTTI CLightDirectionalEntity (base constructor FUN_00703570)
class CLightDirectionalEntity : public CLightEntity
{
public:
	CLightDirectionalEntity() {};
	virtual void* Unk_0();
	virtual ~CLightDirectionalEntity();
};

// src: RTTI CLightEnvironmentEntity
class CLightEnvironmentEntity : public CLightDirectionalEntity
{
public:
	CLightEnvironmentEntity() {};
	virtual void* Unk_0();
	virtual ~CLightEnvironmentEntity();
};

// src: RTTI CGameRulesProxy
class CGameRulesProxy : public CBaseEntity
{
public:
	CGameRulesProxy() {};
	virtual void* Unk_0();
	virtual ~CGameRulesProxy();
	char unk8[0x438];
};

// src: RTTI CServerOnlyEntity (base constructor FUN_007cfa00)
class CServerOnlyEntity : public CBaseEntity
{
public:
	CServerOnlyEntity() {};
	virtual void* Unk_0();
	virtual ~CServerOnlyEntity();
	char unk8[0x438];
};

// src: RTTI CServerOnlyPointEntity
class CServerOnlyPointEntity : public CServerOnlyEntity
{
public:
	CServerOnlyPointEntity() {};
	virtual void* Unk_0();
	virtual ~CServerOnlyPointEntity();
};

// src: RTTI CLogicalEntity (base constructor FUN_007cfa00)
class CLogicalEntity : public CServerOnlyEntity
{
public:
	CLogicalEntity() {};
	virtual void* Unk_0();
	virtual ~CLogicalEntity();
};

// src: RTTI CModelPointEntity (base constructor FUN_00703570)
class CModelPointEntity : public CBaseModelEntity
{
public:
	CModelPointEntity() {};
	virtual void* Unk_0();
	virtual ~CModelPointEntity();
	char unk8[0x630];
};

// src: RTTI CEntityBlocker
class CEntityBlocker : public CBaseModelEntity
{
public:
	CEntityBlocker() {};
	virtual void* Unk_0();
	virtual ~CEntityBlocker();
	char unk8[0x630];
};

// src: RTTI CProjectedDecal
class CProjectedDecal : public CPointEntity
{
public:
	CProjectedDecal() {};
	virtual void* Unk_0();
	virtual ~CProjectedDecal();
	char unk440[0x8];
};

// src: RTTI CWorld
class CWorld : public CBaseModelEntity
{
public:
	CWorld() {};
	virtual void* Unk_0();
	virtual ~CWorld();
	char unk8[0x630];
};

// src: RTTI CFuncWall (base constructor FUN_00703570)
class CFuncWall : public CBaseModelEntity
{
public:
	CFuncWall() {};
	virtual void* Unk_0();
	virtual ~CFuncWall();
	char unk8[0x638];
};

// src: RTTI CFuncWallToggle
class CFuncWallToggle : public CFuncWall
{
public:
	CFuncWallToggle() {};
	virtual void* Unk_0();
	virtual ~CFuncWallToggle();
};

// src: RTTI CFuncVehicleClip
class CFuncVehicleClip : public CBaseModelEntity
{
public:
	CFuncVehicleClip() {};
	virtual void* Unk_0();
	virtual ~CFuncVehicleClip();
	char unk8[0x630];
};

// src: RTTI CFuncIllusionary
class CFuncIllusionary : public CBaseModelEntity
{
public:
	CFuncIllusionary() {};
	virtual void* Unk_0();
	virtual ~CFuncIllusionary();
	char unk8[0x630];
};

// src: RTTI CPointClientCommand
class CPointClientCommand : public CPointEntity
{
public:
	CPointClientCommand() {};
	virtual void* Unk_0();
	virtual ~CPointClientCommand();
};

// src: RTTI CPointServerCommand
class CPointServerCommand : public CPointEntity
{
public:
	CPointServerCommand() {};
	virtual void* Unk_0();
	virtual ~CPointServerCommand();
};

// src: RTTI CPointBroadcastClientCommand
class CPointBroadcastClientCommand : public CPointEntity
{
public:
	CPointBroadcastClientCommand() {};
	virtual void* Unk_0();
	virtual ~CPointBroadcastClientCommand();
};

// src: RTTI CSprite (base constructor FUN_00966d10)
class CSprite : public CBaseModelEntity
{
public:
	CSprite();
	virtual void* Unk_0();
	virtual ~CSprite();
};

// src: RTTI CCommentaryViewPosition
class CCommentaryViewPosition : public CSprite
{
public:
	CCommentaryViewPosition() {};
	virtual void* Unk_0();
	virtual ~CCommentaryViewPosition();
	char unk8[0x6a0];
};

// src: RTTI CTargetChangeGravity
class CTargetChangeGravity : public CPointEntity
{
public:
	CTargetChangeGravity() {};
	virtual void* Unk_0();
	virtual ~CTargetChangeGravity();
	char unk440[0x8];
};

// src: RTTI CInfoInstructorHintTarget
class CInfoInstructorHintTarget : public CPointEntity
{
public:
	CInfoInstructorHintTarget() {};
	virtual void* Unk_0();
	virtual ~CInfoInstructorHintTarget();
};

// src: RTTI CTextureToggle
class CTextureToggle : public CPointEntity
{
public:
	CTextureToggle() {};
	virtual void* Unk_0();
	virtual ~CTextureToggle();
};

// src: RTTI CEnvZoom
class CEnvZoom : public CPointEntity
{
public:
	CEnvZoom() {};
	virtual void* Unk_0();
	virtual ~CEnvZoom();
	char unk440[0x8];
};

// src: RTTI CEnvTilt
class CEnvTilt : public CPointEntity
{
public:
	CEnvTilt() {};
	virtual void* Unk_0();
	virtual ~CEnvTilt();
	char unk440[0x10];
};

// src: RTTI CShower
class CShower : public CPointEntity
{
public:
	CShower() {};
	virtual void* Unk_0();
	virtual ~CShower();
};

// src: RTTI CInfoIntermission
class CInfoIntermission : public CPointEntity
{
public:
	CInfoIntermission() {};
	virtual void* Unk_0();
	virtual ~CInfoIntermission();
};

// src: RTTI CPointEntityAlias_water_lod_control
class CPointEntityAlias_water_lod_control : public CPointEntity
{
public:
	CPointEntityAlias_water_lod_control() {};
	virtual void* Unk_0();
	virtual ~CPointEntityAlias_water_lod_control();
};

// src: RTTI CLogicNPCCounter (base constructor FUN_0087b6c0)
class CLogicNPCCounter : public CBaseEntity
{
public:
	CLogicNPCCounter();
	virtual void* Unk_0();
	virtual ~CLogicNPCCounter();
};

// src: RTTI CLogicNPCCounterAABB (base constructor FUN_0087b6c0)
class CLogicNPCCounterAABB : public CLogicNPCCounter
{
public:
	CLogicNPCCounterAABB() {};
	virtual void* Unk_0();
	virtual ~CLogicNPCCounterAABB();
	char unk8[0x7a8];
};

// src: RTTI CLogicNPCCounterOBB
class CLogicNPCCounterOBB : public CLogicNPCCounterAABB
{
public:
	CLogicNPCCounterOBB() {};
	virtual void* Unk_0();
	virtual ~CLogicNPCCounterOBB();
};

// src: RTTI CLogicScript
class CLogicScript : public CPointEntity
{
public:
	CLogicScript() {};
	virtual void* Unk_0();
	virtual ~CLogicScript();
};

// src: RTTI CLogicAutosave (base constructor FUN_007cfa00)
class CLogicAutosave : public CLogicalEntity
{
public:
	CLogicAutosave() {};
	virtual void* Unk_0();
	virtual ~CLogicAutosave();
	char unk440[0x10];
};

// src: RTTI CLogicActiveAutosave
class CLogicActiveAutosave : public CLogicAutosave
{
public:
	CLogicActiveAutosave() {};
	virtual void* Unk_0();
	virtual ~CLogicActiveAutosave();
	char unk450[0x10];
};

// src: RTTI CSimplePhysicsBrush
class CSimplePhysicsBrush : public CBaseModelEntity
{
public:
	CSimplePhysicsBrush() {};
	virtual void* Unk_0();
	virtual ~CSimplePhysicsBrush();
	char unk8[0x630];
};

// src: RTTI CBaseAnimating (base constructor FUN_006f1f50)
class CBaseAnimating : public CBaseModelEntity
{
public:
	CBaseAnimating();
	virtual void* Unk_0();
	virtual ~CBaseAnimating();
};

// src: RTTI CBaseProp (base constructor FUN_006f1f50)
class CBaseProp : public CBaseAnimating
{
public:
	CBaseProp() {};
	virtual void* Unk_0();
	virtual ~CBaseProp();
	char unk8[0x7d8];
};

// src: RTTI CSimplePhysicsProp
class CSimplePhysicsProp : public CBaseProp
{
public:
	CSimplePhysicsProp() {};
	virtual void* Unk_0();
	virtual ~CSimplePhysicsProp();
};

// src: RTTI CSprayCan
class CSprayCan : public CPointEntity
{
public:
	CSprayCan() {};
	virtual void* Unk_0();
	virtual ~CSprayCan();
};

// src: RTTI CStripWeapons
class CStripWeapons : public CPointEntity
{
public:
	CStripWeapons() {};
	virtual void* Unk_0();
	virtual ~CStripWeapons();
};

// src: RTTI CMovementSpeedMod
class CMovementSpeedMod : public CPointEntity
{
public:
	CMovementSpeedMod() {};
	virtual void* Unk_0();
	virtual ~CMovementSpeedMod();
};

// src: RTTI CEnableMotionFixup
class CEnableMotionFixup : public CBaseEntity
{
public:
	CEnableMotionFixup() {};
	virtual void* Unk_0();
	virtual ~CEnableMotionFixup();
	char unk8[0x438];
};

// src: RTTI CFuncPropRespawnZone
class CFuncPropRespawnZone : public CBaseEntity
{
public:
	CFuncPropRespawnZone() {};
	virtual void* Unk_0();
	virtual ~CFuncPropRespawnZone();
	char unk8[0x438];
};

// src: RTTI CSoundOpvarSetPointEntity (base constructor FUN_0094eb60)
class CSoundOpvarSetPointEntity : public CBaseEntity
{
public:
	CSoundOpvarSetPointEntity();
	virtual void* Unk_0();
	virtual ~CSoundOpvarSetPointEntity();
};

// src: RTTI CSoundOpvarSetAABBEntity (base constructor FUN_0094eb60)
class CSoundOpvarSetAABBEntity : public CSoundOpvarSetPointEntity
{
public:
	CSoundOpvarSetAABBEntity() {};
	virtual void* Unk_0();
	virtual ~CSoundOpvarSetAABBEntity();
	char unk8[0x590];
};

// src: RTTI CSoundOpvarSetOBBEntity
class CSoundOpvarSetOBBEntity : public CSoundOpvarSetAABBEntity
{
public:
	CSoundOpvarSetOBBEntity() {};
	virtual void* Unk_0();
	virtual ~CSoundOpvarSetOBBEntity();
};

// src: RTTI CSpriteAlias_env_glow
class CSpriteAlias_env_glow : public CSprite
{
public:
	CSpriteAlias_env_glow() {};
	virtual void* Unk_0();
	virtual ~CSpriteAlias_env_glow();
	char unk8[0x6a0];
};

// src: RTTI CNullEntity
class CNullEntity : public CBaseEntity
{
public:
	CNullEntity() {};
	virtual void* Unk_0();
	virtual ~CNullEntity();
	char unk8[0x438];
};

// src: RTTI CInfoLandmark
class CInfoLandmark : public CPointEntity
{
public:
	CInfoLandmark() {};
	virtual void* Unk_0();
	virtual ~CInfoLandmark();
};

// src: RTTI CInfoTeleportDestination
class CInfoTeleportDestination : public CPointEntity
{
public:
	CInfoTeleportDestination() {};
	virtual void* Unk_0();
	virtual ~CInfoTeleportDestination();
};

// src: RTTI CBaseToggle
class CBaseToggle : public CBaseModelEntity
{
public:
	CBaseToggle();
	virtual void* Unk_0();
	virtual ~CBaseToggle();
};

// src: RTTI CBaseTrigger (base constructor FUN_0096f050)
class CBaseTrigger : public CBaseToggle
{
public:
	CBaseTrigger();
	virtual void* Unk_0();
	virtual ~CBaseTrigger();
};

// src: RTTI CTriggerToggleSave
class CTriggerToggleSave : public CBaseTrigger
{
public:
	CTriggerToggleSave() {};
	virtual void* Unk_0();
	virtual ~CTriggerToggleSave();
	char unk8[0x7e0];
};

// src: RTTI CTriggerGravity
class CTriggerGravity : public CBaseTrigger
{
public:
	CTriggerGravity() {};
	virtual void* Unk_0();
	virtual ~CTriggerGravity();
	char unk8[0x7d8];
};

// src: RTTI CLogicProximity
class CLogicProximity : public CPointEntity
{
public:
	CLogicProximity() {};
	virtual void* Unk_0();
	virtual ~CLogicProximity();
};

// src: RTTI CTriggerPlayerMovement
class CTriggerPlayerMovement : public CBaseTrigger
{
public:
	CTriggerPlayerMovement() {};
	virtual void* Unk_0();
	virtual ~CTriggerPlayerMovement();
	char unk8[0x7d8];
};

// src: RTTI CServerRagdollTrigger
class CServerRagdollTrigger : public CBaseTrigger
{
public:
	CServerRagdollTrigger() {};
	virtual void* Unk_0();
	virtual ~CServerRagdollTrigger();
	char unk8[0x7d8];
};

// src: RTTI CInfoSpawnGroupLandmark
class CInfoSpawnGroupLandmark : public CPointEntity
{
public:
	CInfoSpawnGroupLandmark() {};
	virtual void* Unk_0();
	virtual ~CInfoSpawnGroupLandmark();
};

// src: RTTI CDevtestHierarchy2
class CDevtestHierarchy2 : public CBaseAnimating
{
public:
	CDevtestHierarchy2() {};
	virtual void* Unk_0();
	virtual ~CDevtestHierarchy2();
	char unk8[0x798];
};

// src: RTTI CBaseClientUIEntity
class CBaseClientUIEntity : public CBaseModelEntity
{
public:
	CBaseClientUIEntity();
	virtual void* Unk_0();
	virtual ~CBaseClientUIEntity();
};

// src: RTTI CPointClientUIWorldPanel (base constructor FUN_0009e450)
class CPointClientUIWorldPanel : public CBaseClientUIEntity
{
public:
	CPointClientUIWorldPanel();
	virtual void* Unk_0();
	virtual ~CPointClientUIWorldPanel();
};

// src: RTTI CPointClientUIWorldTextPanel
class CPointClientUIWorldTextPanel : public CPointClientUIWorldPanel
{
public:
	CPointClientUIWorldTextPanel() {};
	virtual void* Unk_0();
	virtual ~CPointClientUIWorldTextPanel();
	char unk8[0xa38];
};

// src: RTTI CBaseAnimatingOverlay
class CBaseAnimatingOverlay : public CBaseAnimating
{
public:
	CBaseAnimatingOverlay() {};
	virtual void* Unk_0();
	virtual ~CBaseAnimatingOverlay();
	char unk8[0x798];
};

// src: RTTI CBaseFlex (base constructor FUN_007e6de0)
class CBaseFlex : public CBaseAnimatingOverlay
{
public:
	CBaseFlex();
	virtual void* Unk_0();
	virtual ~CBaseFlex();
};

// src: RTTI CBaseCombatCharacter
class CBaseCombatCharacter : public CBaseFlex
{
public:
	CBaseCombatCharacter();
	virtual void* Unk_0();
	virtual ~CBaseCombatCharacter();
};

// src: RTTI CBasePlayer (base constructor FUN_008dddf0)
class CBasePlayer : public CBaseCombatCharacter
{
public:
	CBasePlayer();
	virtual void* Unk_0();
	virtual ~CBasePlayer();
};

// src: RTTI CDACPlayer
class CDACPlayer : public CBasePlayer
{
public:
	CDACPlayer() {};
	virtual void* Unk_0();
	virtual ~CDACPlayer();
	char unk8[0x1508];
};

// src: RTTI CDAC_NPC_Bloodseeker
class CDAC_NPC_Bloodseeker : public CDAC_NPC
{
public:
	CDAC_NPC_Bloodseeker() {};
	virtual void* Unk_0();
	virtual ~CDAC_NPC_Bloodseeker();
	char unk8[0x898];
};

// src: RTTI CTonemapController2 (base constructor FUN_003bfa90)
class CTonemapController2 : public CBaseEntity
{
public:
	CTonemapController2();
	virtual void* Unk_0();
	virtual ~CTonemapController2();
};

// src: RTTI CTonemapController2Alias_env_tonemap_controller2
class CTonemapController2Alias_env_tonemap_controller2 : public CTonemapController2
{
public:
	CTonemapController2Alias_env_tonemap_controller2() {};
	virtual void* Unk_0();
	virtual ~CTonemapController2Alias_env_tonemap_controller2();
	char unk8[0x458];
};

// src: RTTI CSpriteOriented
class CSpriteOriented : public CSprite
{
public:
	CSpriteOriented() {};
	virtual void* Unk_0();
	virtual ~CSpriteOriented();
	char unk8[0x6a0];
};

// src: RTTI CServerOnlyModelEntity
class CServerOnlyModelEntity : public CBaseModelEntity
{
public:
	CServerOnlyModelEntity() {};
	virtual void* Unk_0();
	virtual ~CServerOnlyModelEntity();
	char unk8[0x630];
};

// src: RTTI CRagdollMagnet
class CRagdollMagnet : public CPointEntity
{
public:
	CRagdollMagnet() {};
	virtual void* Unk_0();
	virtual ~CRagdollMagnet();
	char unk440[0x18];
};

// src: RTTI CInfoPlayerStart
class CInfoPlayerStart : public CPointEntity
{
public:
	CInfoPlayerStart() {};
	virtual void* Unk_0();
	virtual ~CInfoPlayerStart();
	char unk440[0x8];
};

// src: RTTI CPlayerResource
class CPlayerResource : public CBaseEntity
{
public:
	CPlayerResource() {};
	virtual void* Unk_0();
	virtual ~CPlayerResource();
	char unk8[0x730];
};

// src: RTTI CTriggerCallback
class CTriggerCallback : public CBaseTrigger
{
public:
	CTriggerCallback() {};
	virtual void* Unk_0();
	virtual ~CTriggerCallback();
	char unk8[0x7e0];
};

// src: RTTI CBaseFlexAlias_funCBaseFlex
class CBaseFlexAlias_funCBaseFlex : public CBaseFlex
{
public:
	CBaseFlexAlias_funCBaseFlex() {};
	virtual void* Unk_0();
	virtual ~CBaseFlexAlias_funCBaseFlex();
	char unk8[0x830];
};

// src: RTTI CHapticRelay
class CHapticRelay : public CLogicalEntity
{
public:
	CHapticRelay() {};
	virtual void* Unk_0();
	virtual ~CHapticRelay();
	char unk440[0x10];
};

// src: RTTI CWorldItem
class CWorldItem : public CBaseAnimating
{
public:
	CWorldItem() {};
	virtual void* Unk_0();
	virtual ~CWorldItem();
	char unk8[0x7a0];
};

// src: RTTI CRevertSaved
class CRevertSaved : public CModelPointEntity
{
public:
	CRevertSaved() {};
	virtual void* Unk_0();
	virtual ~CRevertSaved();
	char unk638[0x10];
};

// src: RTTI CSoundEventEntity (base constructor FUN_0095ac70)
class CSoundEventEntity : public CBaseEntity
{
public:
	CSoundEventEntity();
	virtual void* Unk_0();
	virtual ~CSoundEventEntity();
};

// src: RTTI CSoundEventEntityAlias_snd_event_point
class CSoundEventEntityAlias_snd_event_point : public CSoundEventEntity
{
public:
	CSoundEventEntityAlias_snd_event_point() {};
	virtual void* Unk_0();
	virtual ~CSoundEventEntityAlias_snd_event_point();
	char unk8[0x4e8];
};

// src: RTTI CSoundEventAABBEntity
class CSoundEventAABBEntity : public CSoundEventEntity
{
public:
	CSoundEventAABBEntity() {};
	virtual void* Unk_0();
	virtual ~CSoundEventAABBEntity();
	char unk8[0x500];
};

// src: RTTI CTriggerPush (base constructor FUN_0096f050)
class CTriggerPush : public CBaseTrigger
{
public:
	CTriggerPush() {};
	virtual void* Unk_0();
	virtual ~CTriggerPush();
	char unk8[0x7f0];
};

// src: RTTI CScriptTriggerPush
class CScriptTriggerPush : public CTriggerPush
{
public:
	CScriptTriggerPush() {};
	virtual void* Unk_0();
	virtual ~CScriptTriggerPush();
	char unk7f8[0x10];
};

// src: RTTI CTriggerSave
class CTriggerSave : public CBaseTrigger
{
public:
	CTriggerSave() {};
	virtual void* Unk_0();
	virtual ~CTriggerSave();
	char unk8[0x7e8];
};

// src: RTTI CDAC_Ability_Slark_Essence_Shift, FUN_0017ed20
void* FUN_0017ed20(int op, CDAC_Ability_Slark_Essence_Shift* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Slark_Essence_Shift;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Slark_Essence_Shift;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Slark_Essence_Shift();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_PhantomAssassin_CoupdeGrace, FUN_00180d70
void* FUN_00180d70(int op, CDAC_Ability_PhantomAssassin_CoupdeGrace* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_PhantomAssassin_CoupdeGrace;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_PhantomAssassin_CoupdeGrace;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_PhantomAssassin_CoupdeGrace();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_DragonKnight_ElderDragonForm, FUN_00180fc0
void* FUN_00180fc0(int op, CDAC_Ability_DragonKnight_ElderDragonForm* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_DragonKnight_ElderDragonForm;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_DragonKnight_ElderDragonForm;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_DragonKnight_ElderDragonForm();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_TrollWarlord_Fervor, FUN_00181690
void* FUN_00181690(int op, CDAC_Ability_TrollWarlord_Fervor* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_TrollWarlord_Fervor;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_TrollWarlord_Fervor;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_TrollWarlord_Fervor();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Drow_Trueshot_Aura, FUN_00183050
void* FUN_00183050(int op, CDAC_Ability_Drow_Trueshot_Aura* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Drow_Trueshot_Aura;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Drow_Trueshot_Aura;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Drow_Trueshot_Aura();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Puck_PhaseShift, FUN_00183110
void* FUN_00183110(int op, CDAC_Ability_Puck_PhaseShift* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Puck_PhaseShift;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Puck_PhaseShift;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Puck_PhaseShift();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_AntiMage_ManaBreak, FUN_001832e0
void* FUN_001832e0(int op, CDAC_Ability_AntiMage_ManaBreak* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_AntiMage_ManaBreak;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_AntiMage_ManaBreak;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_AntiMage_ManaBreak();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Pudge_Pound, FUN_00184a30
void* FUN_00184a30(int op, CDAC_Ability_Pudge_Pound* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Pudge_Pound;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Pudge_Pound;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Pudge_Pound();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Tusk_WalrusPunch, FUN_00185490
void* FUN_00185490(int op, CDAC_Ability_Tusk_WalrusPunch* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Tusk_WalrusPunch;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Tusk_WalrusPunch;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Tusk_WalrusPunch();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_LoneDruid_SpiritBear_Entangle, FUN_00185640
void* FUN_00185640(int op, CDAC_Ability_LoneDruid_SpiritBear_Entangle* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_LoneDruid_SpiritBear_Entangle;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_LoneDruid_SpiritBear_Entangle;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_LoneDruid_SpiritBear_Entangle();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Venomancer_PoisonSting, FUN_00185fe0
void* FUN_00185fe0(int op, CDAC_Ability_Venomancer_PoisonSting* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Venomancer_PoisonSting;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Venomancer_PoisonSting;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Venomancer_PoisonSting();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_CrystalMaiden_BrillianceAura, FUN_00187160
void* FUN_00187160(int op, CDAC_Ability_CrystalMaiden_BrillianceAura* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_CrystalMaiden_BrillianceAura;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_CrystalMaiden_BrillianceAura;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_CrystalMaiden_BrillianceAura();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Sven_Cleave, FUN_00187440
void* FUN_00187440(int op, CDAC_Ability_Sven_Cleave* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Sven_Cleave;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Sven_Cleave;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Sven_Cleave();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Lifestealer_Feast, FUN_00187500
void* FUN_00187500(int op, CDAC_Ability_Lifestealer_Feast* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Lifestealer_Feast;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Lifestealer_Feast;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Lifestealer_Feast();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Sven_Great_Cleave, FUN_001875c0
void* FUN_001875c0(int op, CDAC_Ability_Sven_Great_Cleave* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Sven_Great_Cleave;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Sven_Great_Cleave;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Sven_Great_Cleave();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Bloodseeker_BloodRage, FUN_001877b0
void* FUN_001877b0(int op, CDAC_Ability_Bloodseeker_BloodRage* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Bloodseeker_BloodRage;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Bloodseeker_BloodRage;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Bloodseeker_BloodRage();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_SandKing_CausticFinale, FUN_00187b40
void* FUN_00187b40(int op, CDAC_Ability_SandKing_CausticFinale* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_SandKing_CausticFinale;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_SandKing_CausticFinale;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_SandKing_CausticFinale();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Medusa_SplitShot, FUN_00187c00
void* FUN_00187c00(int op, CDAC_Ability_Medusa_SplitShot* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Medusa_SplitShot;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Medusa_SplitShot;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Medusa_SplitShot();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_BlackDragon_SplashAttack, FUN_00187cc0
void* FUN_00187cc0(int op, CDAC_Ability_BlackDragon_SplashAttack* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_BlackDragon_SplashAttack;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_BlackDragon_SplashAttack;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_BlackDragon_SplashAttack();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_FacelessVoid_TimeWalk, FUN_00187fa0
void* FUN_00187fa0(int op, CDAC_Ability_FacelessVoid_TimeWalk* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_FacelessVoid_TimeWalk;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_FacelessVoid_TimeWalk;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_FacelessVoid_TimeWalk();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake, FUN_00188250
void* FUN_00188250(int op, CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Legion_Commander_Will_Of_The_Bullsnake();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Nyx_Assassin_Vendetta, FUN_00188500
void* FUN_00188500(int op, CDAC_Ability_Nyx_Assassin_Vendetta* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Nyx_Assassin_Vendetta;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Nyx_Assassin_Vendetta;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Nyx_Assassin_Vendetta();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Enigma_Primordial_Bonus, FUN_00188ed0
void* FUN_00188ed0(int op, CDAC_Enigma_Primordial_Bonus* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Enigma_Primordial_Bonus;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Enigma_Primordial_Bonus;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Enigma_Primordial_Bonus();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Gyrocopter_Deadeye_Bonus, FUN_00188f90
void* FUN_00188f90(int op, CDAC_Gyrocopter_Deadeye_Bonus* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Gyrocopter_Deadeye_Bonus;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Gyrocopter_Deadeye_Bonus;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Gyrocopter_Deadeye_Bonus();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_FacelessVoid_Assassin_Bonus, FUN_00189050
void* FUN_00189050(int op, CDAC_FacelessVoid_Assassin_Bonus* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_FacelessVoid_Assassin_Bonus;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_FacelessVoid_Assassin_Bonus;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_FacelessVoid_Assassin_Bonus();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Lich_Mage_Bonus, FUN_00189110
void* FUN_00189110(int op, CDAC_Lich_Mage_Bonus* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Lich_Mage_Bonus;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Lich_Mage_Bonus;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Lich_Mage_Bonus();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Medusa_Hunter_Bonus, FUN_001891d0
void* FUN_001891d0(int op, CDAC_Medusa_Hunter_Bonus* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Medusa_Hunter_Bonus;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Medusa_Hunter_Bonus;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Medusa_Hunter_Bonus();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Techies_Inventor_Bonus, FUN_00189290
void* FUN_00189290(int op, CDAC_Techies_Inventor_Bonus* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Techies_Inventor_Bonus;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Techies_Inventor_Bonus;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Techies_Inventor_Bonus();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_VoidSpirit_Spirit_Bonus, FUN_00189350
void* FUN_00189350(int op, CDAC_VoidSpirit_Spirit_Bonus* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_VoidSpirit_Spirit_Bonus;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_VoidSpirit_Spirit_Bonus;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_VoidSpirit_Spirit_Bonus();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Warlord_Troll_Bonus, FUN_00189410
void* FUN_00189410(int op, CDAC_Warlord_Troll_Bonus* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Warlord_Troll_Bonus;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Warlord_Troll_Bonus;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Warlord_Troll_Bonus();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Disruptor_Warlock_Bonus, FUN_001894d0
void* FUN_001894d0(int op, CDAC_Disruptor_Warlock_Bonus* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Disruptor_Warlock_Bonus;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Disruptor_Warlock_Bonus;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Disruptor_Warlock_Bonus();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Sven_Knight_Bonus, FUN_00189590
void* FUN_00189590(int op, CDAC_Sven_Knight_Bonus* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Sven_Knight_Bonus;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Sven_Knight_Bonus;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Sven_Knight_Bonus();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_LegionCommander_ChampionBonus, FUN_0018b780
void* FUN_0018b780(int op, CDAC_Ability_LegionCommander_ChampionBonus* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_LegionCommander_ChampionBonus;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_LegionCommander_ChampionBonus;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_LegionCommander_ChampionBonus();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_EmberSpirit_Element, FUN_0018b840
void* FUN_0018b840(int op, CDAC_Ability_EmberSpirit_Element* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_EmberSpirit_Element;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_EmberSpirit_Element;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_EmberSpirit_Element();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_VoidSpirit_Element, FUN_0018b900
void* FUN_0018b900(int op, CDAC_Ability_VoidSpirit_Element* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_VoidSpirit_Element;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_VoidSpirit_Element;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_VoidSpirit_Element();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_StormSpirit_Element, FUN_0018b9c0
void* FUN_0018b9c0(int op, CDAC_Ability_StormSpirit_Element* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_StormSpirit_Element;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_StormSpirit_Element;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_StormSpirit_Element();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_EarthSpirit_Element, FUN_0018ba80
void* FUN_0018ba80(int op, CDAC_Ability_EarthSpirit_Element* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_EarthSpirit_Element;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_EarthSpirit_Element;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_EarthSpirit_Element();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_LegionCommander_Element, FUN_0018bb40
void* FUN_0018bb40(int op, CDAC_Ability_LegionCommander_Element* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_LegionCommander_Element;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_LegionCommander_Element;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_LegionCommander_Element();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Axe_CounterHelix, FUN_0018bce0
void* FUN_0018bce0(int op, CDAC_Ability_Axe_CounterHelix* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Axe_CounterHelix;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Axe_CounterHelix;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Axe_CounterHelix();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Razor_StaticLink, FUN_0018c030
void* FUN_0018c030(int op, CDAC_Ability_Razor_StaticLink* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Razor_StaticLink;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Razor_StaticLink;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Razor_StaticLink();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_CrystalMaiden_3star, FUN_0018c0f0
void* FUN_0018c0f0(int op, CDAC_Ability_CrystalMaiden_3star* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_CrystalMaiden_3star;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_CrystalMaiden_3star;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_CrystalMaiden_3star();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Tiny_3star, FUN_0018c2a0
void* FUN_0018c2a0(int op, CDAC_Ability_Tiny_3star* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Tiny_3star;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Tiny_3star;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Tiny_3star();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Dazzle_3star, FUN_0018c4a0
void* FUN_0018c4a0(int op, CDAC_Ability_Dazzle_3star* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Dazzle_3star;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Dazzle_3star;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Dazzle_3star();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Broodmother_3star, FUN_0018c560
void* FUN_0018c560(int op, CDAC_Ability_Broodmother_3star* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Broodmother_3star;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Broodmother_3star;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Broodmother_3star();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Pudge_3star, FUN_0018c620
void* FUN_0018c620(int op, CDAC_Ability_Pudge_3star* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Pudge_3star;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Pudge_3star;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Pudge_3star();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Beastmaster_3star, FUN_0018c930
void* FUN_0018c930(int op, CDAC_Ability_Beastmaster_3star* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Beastmaster_3star;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Beastmaster_3star;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Beastmaster_3star();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Juggernaut_3star, FUN_0018c9f0
void* FUN_0018c9f0(int op, CDAC_Ability_Juggernaut_3star* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Juggernaut_3star;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Juggernaut_3star;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Juggernaut_3star();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_QueenofPain_3star, FUN_0018cab0
void* FUN_0018cab0(int op, CDAC_Ability_QueenofPain_3star* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_QueenofPain_3star;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_QueenofPain_3star;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_QueenofPain_3star();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_DrowRanger_FrostArrow, FUN_0018cb70
void* FUN_0018cb70(int op, CDAC_Ability_DrowRanger_FrostArrow* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_DrowRanger_FrostArrow;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_DrowRanger_FrostArrow;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_DrowRanger_FrostArrow();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Abaddon_Frostmourne, FUN_0018cc30
void* FUN_0018cc30(int op, CDAC_Ability_Abaddon_Frostmourne* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Abaddon_Frostmourne;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Abaddon_Frostmourne;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Abaddon_Frostmourne();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Morphling_Champion, FUN_0018ccf0
void* FUN_0018ccf0(int op, CDAC_Ability_Morphling_Champion* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Morphling_Champion;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Morphling_Champion;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Morphling_Champion();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Shadow_Fiend_3star, FUN_0018cdb0
void* FUN_0018cdb0(int op, CDAC_Ability_Shadow_Fiend_3star* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Shadow_Fiend_3star;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Shadow_Fiend_3star;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Shadow_Fiend_3star();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_StormSpirit_Overload, FUN_0018d020
void* FUN_0018d020(int op, CDAC_Ability_StormSpirit_Overload* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_StormSpirit_Overload;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_StormSpirit_Overload;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_StormSpirit_Overload();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Barricade_Aura, FUN_00228050
void* FUN_00228050(int op, CDAC_Ability_Barricade_Aura* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Barricade_Aura;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Barricade_Aura;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Barricade_Aura();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Barricade_Aura_Rot1, FUN_00228110
void* FUN_00228110(int op, CDAC_Ability_Barricade_Aura_Rot1* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Barricade_Aura_Rot1;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Barricade_Aura_Rot1;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Barricade_Aura_Rot1();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_HealingWard_HealingAura, FUN_0026dab0
void* FUN_0026dab0(int op, CDAC_Ability_HealingWard_HealingAura* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_HealingWard_HealingAura;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_HealingWard_HealingAura;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_HealingWard_HealingAura();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_NPC_ArcWarden, FUN_002cb860
void* FUN_002cb860(int op, CDAC_NPC_ArcWarden* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_NPC_ArcWarden;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_NPC_ArcWarden;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_NPC_ArcWarden();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_VengefulSpirit_3star, FUN_00314b10
void* FUN_00314b10(int op, CDAC_Ability_VengefulSpirit_3star* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_VengefulSpirit_3star;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_VengefulSpirit_3star;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_VengefulSpirit_3star();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_SpiritBreaker_3star, FUN_00315d00
void* FUN_00315d00(int op, CDAC_Ability_SpiritBreaker_3star* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_SpiritBreaker_3star;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_SpiritBreaker_3star;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_SpiritBreaker_3star();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Meepo_DividedWeStand, FUN_00315f50
void* FUN_00315f50(int op, CDAC_Ability_Meepo_DividedWeStand* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Meepo_DividedWeStand;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Meepo_DividedWeStand;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Meepo_DividedWeStand();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_WraithKing_RaiseDead, FUN_00316270
void* FUN_00316270(int op, CDAC_Ability_WraithKing_RaiseDead* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_WraithKing_RaiseDead;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_WraithKing_RaiseDead;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_WraithKing_RaiseDead();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Rubick_SpellSteal, FUN_00316460
void* FUN_00316460(int op, CDAC_Ability_Rubick_SpellSteal* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Rubick_SpellSteal;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Rubick_SpellSteal;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Rubick_SpellSteal();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Enchantress_3star, FUN_00317230
void* FUN_00317230(int op, CDAC_Ability_Enchantress_3star* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Enchantress_3star;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Enchantress_3star;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Enchantress_3star();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_BountyHunter_3star, FUN_003172f0
void* FUN_003172f0(int op, CDAC_Ability_BountyHunter_3star* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_BountyHunter_3star;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_BountyHunter_3star;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_BountyHunter_3star();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Kunkka_3star, FUN_003173b0
void* FUN_003173b0(int op, CDAC_Ability_Kunkka_3star* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Kunkka_3star;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Kunkka_3star;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Kunkka_3star();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Alchemist_3star, FUN_00317470
void* FUN_00317470(int op, CDAC_Ability_Alchemist_3star* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Alchemist_3star;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Alchemist_3star;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Alchemist_3star();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_WildAlliance_Crit, FUN_00317530
void* FUN_00317530(int op, CDAC_Ability_WildAlliance_Crit* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_WildAlliance_Crit;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_WildAlliance_Crit;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_WildAlliance_Crit();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_WildAlliance_Evasion, FUN_003175f0
void* FUN_003175f0(int op, CDAC_Ability_WildAlliance_Evasion* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_WildAlliance_Evasion;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_WildAlliance_Evasion;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_WildAlliance_Evasion();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_WildAlliance_Enchantress, FUN_003176b0
void* FUN_003176b0(int op, CDAC_Ability_WildAlliance_Enchantress* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_WildAlliance_Enchantress;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_WildAlliance_Enchantress;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_WildAlliance_Enchantress();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_WildAlliance_Magnus, FUN_00317770
void* FUN_00317770(int op, CDAC_Ability_WildAlliance_Magnus* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_WildAlliance_Magnus;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_WildAlliance_Magnus;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_WildAlliance_Magnus();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_WildAlliance_TreantProtector, FUN_00317830
void* FUN_00317830(int op, CDAC_Ability_WildAlliance_TreantProtector* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_WildAlliance_TreantProtector;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_WildAlliance_TreantProtector;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_WildAlliance_TreantProtector();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_WildAlliance_Beastmaster, FUN_003178f0
void* FUN_003178f0(int op, CDAC_Ability_WildAlliance_Beastmaster* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_WildAlliance_Beastmaster;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_WildAlliance_Beastmaster;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_WildAlliance_Beastmaster();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_WildAlliance_LoneDruid, FUN_003179b0
void* FUN_003179b0(int op, CDAC_Ability_WildAlliance_LoneDruid* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_WildAlliance_LoneDruid;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_WildAlliance_LoneDruid;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_WildAlliance_LoneDruid();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_WildAlliance_NaturesProphet, FUN_00317a70
void* FUN_00317a70(int op, CDAC_Ability_WildAlliance_NaturesProphet* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_WildAlliance_NaturesProphet;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_WildAlliance_NaturesProphet;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_WildAlliance_NaturesProphet();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_WildAlliance_SplashAttack, FUN_00317b30
void* FUN_00317b30(int op, CDAC_Ability_WildAlliance_SplashAttack* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_WildAlliance_SplashAttack;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_WildAlliance_SplashAttack;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_WildAlliance_SplashAttack();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_DemonWarriorProtect, FUN_00362470
void* FUN_00362470(int op, CDAC_Ability_DemonWarriorProtect* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_DemonWarriorProtect;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_DemonWarriorProtect;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_DemonWarriorProtect();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_DemonWarriorBash, FUN_00362530
void* FUN_00362530(int op, CDAC_Ability_DemonWarriorBash* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_DemonWarriorBash;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_DemonWarriorBash;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_DemonWarriorBash();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_AnessixArcherPassive, FUN_003625f0
void* FUN_003625f0(int op, CDAC_Ability_AnessixArcherPassive* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_AnessixArcherPassive;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_AnessixArcherPassive;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_AnessixArcherPassive();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Enno_EscapeArtist, FUN_00389a30
void* FUN_00389a30(int op, CDAC_Ability_Enno_EscapeArtist* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Enno_EscapeArtist;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Enno_EscapeArtist;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Enno_EscapeArtist();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Enno_Steal, FUN_00389af0
void* FUN_00389af0(int op, CDAC_Ability_Enno_Steal* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Enno_Steal;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Enno_Steal;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Enno_Steal();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Hobgen_Passive, FUN_003940d0
void* FUN_003940d0(int op, CDAC_Ability_Hobgen_Passive* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Hobgen_Passive;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Hobgen_Passive;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Hobgen_Passive();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Jull_Passive, FUN_0039d360
void* FUN_0039d360(int op, CDAC_Ability_Jull_Passive* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Jull_Passive;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Jull_Passive;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Jull_Passive();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CInfoTarget, FUN_003ccaf0
void* FUN_003ccaf0(int op, CInfoTarget* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CInfoTarget;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CInfoTarget;
	case CLASSOP_DESTRUCT:
		pObj->~CInfoTarget();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CInfoParticleTarget, FUN_003ccbb0
void* FUN_003ccbb0(int op, CInfoParticleTarget* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CInfoParticleTarget;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CInfoParticleTarget;
	case CLASSOP_DESTRUCT:
		pObj->~CInfoParticleTarget();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CLightSpotEntity, FUN_003d1310
void* FUN_003d1310(int op, CLightSpotEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CLightSpotEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CLightSpotEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CLightSpotEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CLightOrthoEntity, FUN_003d13c0
void* FUN_003d13c0(int op, CLightOrthoEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CLightOrthoEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CLightOrthoEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CLightOrthoEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CLightDirectionalEntity, FUN_003d1470
void* FUN_003d1470(int op, CLightDirectionalEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CLightDirectionalEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CLightDirectionalEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CLightDirectionalEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CLightEnvironmentEntity, FUN_003d1520
void* FUN_003d1520(int op, CLightEnvironmentEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CLightEnvironmentEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CLightEnvironmentEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CLightEnvironmentEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CGameRulesProxy, FUN_003dcc70
void* FUN_003dcc70(int op, CGameRulesProxy* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CGameRulesProxy;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CGameRulesProxy;
	case CLASSOP_DESTRUCT:
		pObj->~CGameRulesProxy();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CServerOnlyEntity, FUN_0042e030
void* FUN_0042e030(int op, CServerOnlyEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CServerOnlyEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CServerOnlyEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CServerOnlyEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CServerOnlyPointEntity, FUN_0042e0e0
void* FUN_0042e0e0(int op, CServerOnlyPointEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CServerOnlyPointEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CServerOnlyPointEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CServerOnlyPointEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CLogicalEntity, FUN_0042e190
void* FUN_0042e190(int op, CLogicalEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CLogicalEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CLogicalEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CLogicalEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CModelPointEntity, FUN_004308c0
void* FUN_004308c0(int op, CModelPointEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CModelPointEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CModelPointEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CModelPointEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CEntityBlocker, FUN_00438af0
void* FUN_00438af0(int op, CEntityBlocker* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CEntityBlocker;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CEntityBlocker;
	case CLASSOP_DESTRUCT:
		pObj->~CEntityBlocker();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CProjectedDecal, FUN_007968d0
void* FUN_007968d0(int op, CProjectedDecal* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CProjectedDecal;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CProjectedDecal;
	case CLASSOP_DESTRUCT:
		pObj->~CProjectedDecal();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CWorld, FUN_00796980
void* FUN_00796980(int op, CWorld* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CWorld;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CWorld;
	case CLASSOP_DESTRUCT:
		pObj->~CWorld();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CFuncWall, FUN_007fb140
void* FUN_007fb140(int op, CFuncWall* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CFuncWall;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CFuncWall;
	case CLASSOP_DESTRUCT:
		pObj->~CFuncWall();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CFuncWallToggle, FUN_007fb1f0
void* FUN_007fb1f0(int op, CFuncWallToggle* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CFuncWallToggle;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CFuncWallToggle;
	case CLASSOP_DESTRUCT:
		pObj->~CFuncWallToggle();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CFuncVehicleClip, FUN_007fb2a0
void* FUN_007fb2a0(int op, CFuncVehicleClip* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CFuncVehicleClip;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CFuncVehicleClip;
	case CLASSOP_DESTRUCT:
		pObj->~CFuncVehicleClip();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CFuncIllusionary, FUN_007fb410
void* FUN_007fb410(int op, CFuncIllusionary* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CFuncIllusionary;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CFuncIllusionary;
	case CLASSOP_DESTRUCT:
		pObj->~CFuncIllusionary();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CPointClientCommand, FUN_00802440
void* FUN_00802440(int op, CPointClientCommand* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CPointClientCommand;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CPointClientCommand;
	case CLASSOP_DESTRUCT:
		pObj->~CPointClientCommand();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CPointServerCommand, FUN_008024f0
void* FUN_008024f0(int op, CPointServerCommand* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CPointServerCommand;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CPointServerCommand;
	case CLASSOP_DESTRUCT:
		pObj->~CPointServerCommand();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CPointBroadcastClientCommand, FUN_008025a0
void* FUN_008025a0(int op, CPointBroadcastClientCommand* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CPointBroadcastClientCommand;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CPointBroadcastClientCommand;
	case CLASSOP_DESTRUCT:
		pObj->~CPointBroadcastClientCommand();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CCommentaryViewPosition, FUN_008109e0
void* FUN_008109e0(int op, CCommentaryViewPosition* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CCommentaryViewPosition;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CCommentaryViewPosition;
	case CLASSOP_DESTRUCT:
		pObj->~CCommentaryViewPosition();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CTargetChangeGravity, FUN_008113c0
void* FUN_008113c0(int op, CTargetChangeGravity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CTargetChangeGravity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CTargetChangeGravity;
	case CLASSOP_DESTRUCT:
		pObj->~CTargetChangeGravity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CInfoInstructorHintTarget, FUN_00823110
void* FUN_00823110(int op, CInfoInstructorHintTarget* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CInfoInstructorHintTarget;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CInfoInstructorHintTarget;
	case CLASSOP_DESTRUCT:
		pObj->~CInfoInstructorHintTarget();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CTextureToggle, FUN_00829310
void* FUN_00829310(int op, CTextureToggle* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CTextureToggle;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CTextureToggle;
	case CLASSOP_DESTRUCT:
		pObj->~CTextureToggle();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CEnvZoom, FUN_00829e30
void* FUN_00829e30(int op, CEnvZoom* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CEnvZoom;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CEnvZoom;
	case CLASSOP_DESTRUCT:
		pObj->~CEnvZoom();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CEnvTilt, FUN_008344d0
void* FUN_008344d0(int op, CEnvTilt* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CEnvTilt;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CEnvTilt;
	case CLASSOP_DESTRUCT:
		pObj->~CEnvTilt();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CShower, FUN_008377c0
void* FUN_008377c0(int op, CShower* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CShower;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CShower;
	case CLASSOP_DESTRUCT:
		pObj->~CShower();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CInfoIntermission, FUN_0086ed10
void* FUN_0086ed10(int op, CInfoIntermission* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CInfoIntermission;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CInfoIntermission;
	case CLASSOP_DESTRUCT:
		pObj->~CInfoIntermission();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CPointEntityAlias_water_lod_control, FUN_00876760
void* FUN_00876760(int op, CPointEntityAlias_water_lod_control* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CPointEntityAlias_water_lod_control;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CPointEntityAlias_water_lod_control;
	case CLASSOP_DESTRUCT:
		pObj->~CPointEntityAlias_water_lod_control();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CLogicNPCCounterOBB, FUN_0087cd80
void* FUN_0087cd80(int op, CLogicNPCCounterOBB* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CLogicNPCCounterOBB;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CLogicNPCCounterOBB;
	case CLASSOP_DESTRUCT:
		pObj->~CLogicNPCCounterOBB();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CLogicScript, FUN_00889550
void* FUN_00889550(int op, CLogicScript* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CLogicScript;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CLogicScript;
	case CLASSOP_DESTRUCT:
		pObj->~CLogicScript();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CLogicAutosave, FUN_0088aa50
void* FUN_0088aa50(int op, CLogicAutosave* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CLogicAutosave;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CLogicAutosave;
	case CLASSOP_DESTRUCT:
		pObj->~CLogicAutosave();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CLogicActiveAutosave, FUN_0088ab00
void* FUN_0088ab00(int op, CLogicActiveAutosave* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CLogicActiveAutosave;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CLogicActiveAutosave;
	case CLASSOP_DESTRUCT:
		pObj->~CLogicActiveAutosave();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CSimplePhysicsBrush, FUN_008d83a0
void* FUN_008d83a0(int op, CSimplePhysicsBrush* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CSimplePhysicsBrush;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CSimplePhysicsBrush;
	case CLASSOP_DESTRUCT:
		pObj->~CSimplePhysicsBrush();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CSimplePhysicsProp, FUN_008d8460
void* FUN_008d8460(int op, CSimplePhysicsProp* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CSimplePhysicsProp;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CSimplePhysicsProp;
	case CLASSOP_DESTRUCT:
		pObj->~CSimplePhysicsProp();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CSprayCan, FUN_008f5c50
void* FUN_008f5c50(int op, CSprayCan* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CSprayCan;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CSprayCan;
	case CLASSOP_DESTRUCT:
		pObj->~CSprayCan();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CStripWeapons, FUN_008f5d10
void* FUN_008f5d10(int op, CStripWeapons* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CStripWeapons;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CStripWeapons;
	case CLASSOP_DESTRUCT:
		pObj->~CStripWeapons();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CMovementSpeedMod, FUN_008f5e70
void* FUN_008f5e70(int op, CMovementSpeedMod* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CMovementSpeedMod;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CMovementSpeedMod;
	case CLASSOP_DESTRUCT:
		pObj->~CMovementSpeedMod();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CEnableMotionFixup, FUN_0092b130
void* FUN_0092b130(int op, CEnableMotionFixup* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CEnableMotionFixup;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CEnableMotionFixup;
	case CLASSOP_DESTRUCT:
		pObj->~CEnableMotionFixup();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CFuncPropRespawnZone, FUN_0092b5e0
void* FUN_0092b5e0(int op, CFuncPropRespawnZone* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CFuncPropRespawnZone;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CFuncPropRespawnZone;
	case CLASSOP_DESTRUCT:
		pObj->~CFuncPropRespawnZone();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CSoundOpvarSetOBBEntity, FUN_00951a00
void* FUN_00951a00(int op, CSoundOpvarSetOBBEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CSoundOpvarSetOBBEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CSoundOpvarSetOBBEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CSoundOpvarSetOBBEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CSpriteAlias_env_glow, FUN_009689c0
void* FUN_009689c0(int op, CSpriteAlias_env_glow* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CSpriteAlias_env_glow;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CSpriteAlias_env_glow;
	case CLASSOP_DESTRUCT:
		pObj->~CSpriteAlias_env_glow();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CNullEntity, FUN_0096a0b0
void* FUN_0096a0b0(int op, CNullEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CNullEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CNullEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CNullEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CInfoLandmark, FUN_0096a230
void* FUN_0096a230(int op, CInfoLandmark* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CInfoLandmark;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CInfoLandmark;
	case CLASSOP_DESTRUCT:
		pObj->~CInfoLandmark();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CInfoTeleportDestination, FUN_009878f0
void* FUN_009878f0(int op, CInfoTeleportDestination* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CInfoTeleportDestination;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CInfoTeleportDestination;
	case CLASSOP_DESTRUCT:
		pObj->~CInfoTeleportDestination();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CTriggerToggleSave, FUN_009879b0
void* FUN_009879b0(int op, CTriggerToggleSave* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CTriggerToggleSave;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CTriggerToggleSave;
	case CLASSOP_DESTRUCT:
		pObj->~CTriggerToggleSave();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CTriggerGravity, FUN_00987b10
void* FUN_00987b10(int op, CTriggerGravity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CTriggerGravity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CTriggerGravity;
	case CLASSOP_DESTRUCT:
		pObj->~CTriggerGravity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CLogicProximity, FUN_00987ea0
void* FUN_00987ea0(int op, CLogicProximity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CLogicProximity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CLogicProximity;
	case CLASSOP_DESTRUCT:
		pObj->~CLogicProximity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CTriggerPlayerMovement, FUN_00988110
void* FUN_00988110(int op, CTriggerPlayerMovement* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CTriggerPlayerMovement;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CTriggerPlayerMovement;
	case CLASSOP_DESTRUCT:
		pObj->~CTriggerPlayerMovement();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CServerRagdollTrigger, FUN_009881c0
void* FUN_009881c0(int op, CServerRagdollTrigger* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CServerRagdollTrigger;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CServerRagdollTrigger;
	case CLASSOP_DESTRUCT:
		pObj->~CServerRagdollTrigger();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CInfoSpawnGroupLandmark, FUN_00a6c540
void* FUN_00a6c540(int op, CInfoSpawnGroupLandmark* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CInfoSpawnGroupLandmark;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CInfoSpawnGroupLandmark;
	case CLASSOP_DESTRUCT:
		pObj->~CInfoSpawnGroupLandmark();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDevtestHierarchy2, FUN_00a71940
void* FUN_00a71940(int op, CDevtestHierarchy2* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDevtestHierarchy2;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDevtestHierarchy2;
	case CLASSOP_DESTRUCT:
		pObj->~CDevtestHierarchy2();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CPointClientUIWorldTextPanel, FUN_000a04d0
void* FUN_000a04d0(int op, CPointClientUIWorldTextPanel* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CPointClientUIWorldTextPanel;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CPointClientUIWorldTextPanel;
	case CLASSOP_DESTRUCT:
		pObj->~CPointClientUIWorldTextPanel();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_Ability_Underlord, FUN_000b5170
void* FUN_000b5170(int op, CDAC_Ability_Underlord* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_Ability_Underlord;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_Ability_Underlord;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_Ability_Underlord();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDACPlayer, FUN_000b7f80
void* FUN_000b7f80(int op, CDACPlayer* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDACPlayer;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDACPlayer;
	case CLASSOP_DESTRUCT:
		pObj->~CDACPlayer();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CDAC_NPC_Bloodseeker, FUN_002cb7a0
void* FUN_002cb7a0(int op, CDAC_NPC_Bloodseeker* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CDAC_NPC_Bloodseeker;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CDAC_NPC_Bloodseeker;
	case CLASSOP_DESTRUCT:
		pObj->~CDAC_NPC_Bloodseeker();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CPointEntity, FUN_003aec90
void* FUN_003aec90(int op, CPointEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CPointEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CPointEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CPointEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CTonemapController2Alias_env_tonemap_controller2, FUN_003c08c0
void* FUN_003c08c0(int op, CTonemapController2Alias_env_tonemap_controller2* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CTonemapController2Alias_env_tonemap_controller2;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CTonemapController2Alias_env_tonemap_controller2;
	case CLASSOP_DESTRUCT:
		pObj->~CTonemapController2Alias_env_tonemap_controller2();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CLightEntity, FUN_003d11a0
void* FUN_003d11a0(int op, CLightEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CLightEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CLightEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CLightEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CSpriteOriented, FUN_003e11f0
void* FUN_003e11f0(int op, CSpriteOriented* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CSpriteOriented;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CSpriteOriented;
	case CLASSOP_DESTRUCT:
		pObj->~CSpriteOriented();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CBaseAnimatingOverlay, FUN_00426d60
void* FUN_00426d60(int op, CBaseAnimatingOverlay* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CBaseAnimatingOverlay;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CBaseAnimatingOverlay;
	case CLASSOP_DESTRUCT:
		pObj->~CBaseAnimatingOverlay();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CServerOnlyModelEntity, FUN_00430750
void* FUN_00430750(int op, CServerOnlyModelEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CServerOnlyModelEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CServerOnlyModelEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CServerOnlyModelEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CBaseProp, FUN_00430a90
void* FUN_00430a90(int op, CBaseProp* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CBaseProp;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CBaseProp;
	case CLASSOP_DESTRUCT:
		pObj->~CBaseProp();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CRagdollMagnet, FUN_00431580
void* FUN_00431580(int op, CRagdollMagnet* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CRagdollMagnet;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CRagdollMagnet;
	case CLASSOP_DESTRUCT:
		pObj->~CRagdollMagnet();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CInfoPlayerStart, FUN_004429c0
void* FUN_004429c0(int op, CInfoPlayerStart* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CInfoPlayerStart;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CInfoPlayerStart;
	case CLASSOP_DESTRUCT:
		pObj->~CInfoPlayerStart();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CPlayerResource, FUN_00443fc0
void* FUN_00443fc0(int op, CPlayerResource* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CPlayerResource;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CPlayerResource;
	case CLASSOP_DESTRUCT:
		pObj->~CPlayerResource();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CTriggerCallback, FUN_00449d30
void* FUN_00449d30(int op, CTriggerCallback* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CTriggerCallback;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CTriggerCallback;
	case CLASSOP_DESTRUCT:
		pObj->~CTriggerCallback();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CBaseFlexAlias_funCBaseFlex, FUN_007e9a90
void* FUN_007e9a90(int op, CBaseFlexAlias_funCBaseFlex* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CBaseFlexAlias_funCBaseFlex;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CBaseFlexAlias_funCBaseFlex;
	case CLASSOP_DESTRUCT:
		pObj->~CBaseFlexAlias_funCBaseFlex();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CHapticRelay, FUN_00811ba0
void* FUN_00811ba0(int op, CHapticRelay* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CHapticRelay;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CHapticRelay;
	case CLASSOP_DESTRUCT:
		pObj->~CHapticRelay();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CWorldItem, FUN_00874690
void* FUN_00874690(int op, CWorldItem* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CWorldItem;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CWorldItem;
	case CLASSOP_DESTRUCT:
		pObj->~CWorldItem();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CLogicNPCCounterAABB, FUN_0087cc90
void* FUN_0087cc90(int op, CLogicNPCCounterAABB* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CLogicNPCCounterAABB;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CLogicNPCCounterAABB;
	case CLASSOP_DESTRUCT:
		pObj->~CLogicNPCCounterAABB();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CRevertSaved, FUN_008f5dc0
void* FUN_008f5dc0(int op, CRevertSaved* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CRevertSaved;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CRevertSaved;
	case CLASSOP_DESTRUCT:
		pObj->~CRevertSaved();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CSoundOpvarSetAABBEntity, FUN_00951910
void* FUN_00951910(int op, CSoundOpvarSetAABBEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CSoundOpvarSetAABBEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CSoundOpvarSetAABBEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CSoundOpvarSetAABBEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CSoundEventEntityAlias_snd_event_point, FUN_0095cd90
void* FUN_0095cd90(int op, CSoundEventEntityAlias_snd_event_point* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CSoundEventEntityAlias_snd_event_point;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CSoundEventEntityAlias_snd_event_point;
	case CLASSOP_DESTRUCT:
		pObj->~CSoundEventEntityAlias_snd_event_point();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CSoundEventAABBEntity, FUN_0095ce50
void* FUN_0095ce50(int op, CSoundEventAABBEntity* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CSoundEventAABBEntity;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CSoundEventAABBEntity;
	case CLASSOP_DESTRUCT:
		pObj->~CSoundEventAABBEntity();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CTriggerPush, FUN_00987710
void* FUN_00987710(int op, CTriggerPush* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CTriggerPush;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CTriggerPush;
	case CLASSOP_DESTRUCT:
		pObj->~CTriggerPush();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CScriptTriggerPush, FUN_00987800
void* FUN_00987800(int op, CScriptTriggerPush* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CScriptTriggerPush;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CScriptTriggerPush;
	case CLASSOP_DESTRUCT:
		pObj->~CScriptTriggerPush();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

// src: RTTI CTriggerSave, FUN_00987a60
void* FUN_00987a60(int op, CTriggerSave* pObj)
{
	switch (op)
	{
	case CLASSOP_NEW:
		return new CTriggerSave;
	case CLASSOP_DELETE:
		delete pObj;
		return (void*)1;
	case CLASSOP_PLACEMENT_NEW:
		return ::new (pObj) CTriggerSave;
	case CLASSOP_DESTRUCT:
		pObj->~CTriggerSave();
		return (void*)1;
	case CLASSOP_RUN:
		return pObj->Unk_0();
	}
	return 0;
}

