// Per-class LoadSpecialValues of the CDAC_Ability_* / CDAC_Item_* classes (server.dll): the base class LoadSpecialValues
// (FUN_<rva>, unrecovered), then for each special value the ability KeyValues (virtual slot 0x830) is queried by name
// (murmur hash, seed 0x31415926) and the result assigned to the field at the given offset. Class names are from RTTI;
// the special value names are the strings the function hashes (src: str).

#include <cstdint>

struct KeyValues;
struct SpecialValueKey { uint32_t hash; const char* name; };
extern bool g_bStringTokenRegistration;
uint32_t MurmurHash2(const char* s, uint32_t seed);
extern "C" __declspec(dllimport) void RegisterStringToken(uint32_t h, const char* s, int, bool);
const void* FindSpecialValue(KeyValues* kv, const SpecialValueKey* key, int* outIndex);

void FUN_0020ede0(void* dst, const void* src);
void FUN_0020f080(void* dst, const void* src);
void FUN_0020f210(void* dst, const void* src);

static const void* LookupSpecial(KeyValues* kv, const char* name)
{
	uint32_t h = MurmurHash2(name, 0x31415926);
	if (g_bStringTokenRegistration) RegisterStringToken(h, name, 0, true);
	int idx = -1;
	SpecialValueKey key;
	key.hash = h;
	key.name = name;
	return FindSpecialValue(kv, &key, &idx);
}

// src: RTTI CDAC_LoneDruid_SummonBear
class CDAC_LoneDruid_SummonBear;
void FUN_000c9570(CDAC_LoneDruid_SummonBear* self, void* arg);
class CDAC_LoneDruid_SummonBear { public: void LoadSpecialValues(void* arg); };
static KeyValues* GetAbilityKeyValues(CDAC_LoneDruid_SummonBear* self) { using Fn = KeyValues* (*)(CDAC_LoneDruid_SummonBear*); void** vtbl = *reinterpret_cast<void***>(self); return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self); }
static void* FieldAt(CDAC_LoneDruid_SummonBear* self, uintptr_t off) { return reinterpret_cast<char*>(self) + off; }
void CDAC_LoneDruid_SummonBear::LoadSpecialValues(void* arg)
{
	if (KeyValues* kv = GetAbilityKeyValues(this)) {
		if (const void* v = LookupSpecial(kv, "summonID"))
			FUN_0020f210(FieldAt(this, 0x538), v);
	}
	FUN_000c9570(this, arg);
}

// src: RTTI CDAC_ArcWarden_TempestDouble
class CDAC_ArcWarden_TempestDouble;
void FUN_000c9570(CDAC_ArcWarden_TempestDouble* self, void* arg);
class CDAC_ArcWarden_TempestDouble { public: void LoadSpecialValues(void* arg); };
static KeyValues* GetAbilityKeyValues(CDAC_ArcWarden_TempestDouble* self) { using Fn = KeyValues* (*)(CDAC_ArcWarden_TempestDouble*); void** vtbl = *reinterpret_cast<void***>(self); return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self); }
static void* FieldAt(CDAC_ArcWarden_TempestDouble* self, uintptr_t off) { return reinterpret_cast<char*>(self) + off; }
void CDAC_ArcWarden_TempestDouble::LoadSpecialValues(void* arg)
{
	if (KeyValues* kv = GetAbilityKeyValues(this)) {
		if (const void* v = LookupSpecial(kv, "clone_dmg_reduction"))
			FUN_0020f210(FieldAt(this, 0x538), v);
	}
	FUN_000c9570(this, arg);
}

// src: RTTI CDAC_Ability_Axe_Culling_Blade
class CDAC_Ability_Axe_Culling_Blade;
void FUN_000c9570(CDAC_Ability_Axe_Culling_Blade* self);
class CDAC_Ability_Axe_Culling_Blade { public: void LoadSpecialValues(); };
static KeyValues* GetAbilityKeyValues(CDAC_Ability_Axe_Culling_Blade* self) { using Fn = KeyValues* (*)(CDAC_Ability_Axe_Culling_Blade*); void** vtbl = *reinterpret_cast<void***>(self); return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self); }
static void* FieldAt(CDAC_Ability_Axe_Culling_Blade* self, uintptr_t off) { return reinterpret_cast<char*>(self) + off; }
void CDAC_Ability_Axe_Culling_Blade::LoadSpecialValues()
{
	FUN_000c9570(this);
	if (KeyValues* kv = GetAbilityKeyValues(this)) {
		if (const void* v = LookupSpecial(kv, "target_percent_health_threshold"))
			FUN_0020f210(FieldAt(this, 0x538), v);
	}
}

// src: RTTI CDAC_Item_VoidStoneOld
class CDAC_Item_VoidStoneOld;
void FUN_002208a0(CDAC_Item_VoidStoneOld* self);
class CDAC_Item_VoidStoneOld { public: void LoadSpecialValues(); };
static KeyValues* GetAbilityKeyValues(CDAC_Item_VoidStoneOld* self) { using Fn = KeyValues* (*)(CDAC_Item_VoidStoneOld*); void** vtbl = *reinterpret_cast<void***>(self); return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self); }
static void* FieldAt(CDAC_Item_VoidStoneOld* self, uintptr_t off) { return reinterpret_cast<char*>(self) + off; }
void CDAC_Item_VoidStoneOld::LoadSpecialValues()
{
	FUN_002208a0(this);
	if (KeyValues* kv = GetAbilityKeyValues(this)) {
		if (const void* v = LookupSpecial(kv, "mana_gain"))
			FUN_0020f210(FieldAt(this, 0x578), v);
	}
}

// src: RTTI CDAC_Item_OctarineFragment
class CDAC_Item_OctarineFragment;
void FUN_002208a0(CDAC_Item_OctarineFragment* self);
class CDAC_Item_OctarineFragment { public: void LoadSpecialValues(); };
static KeyValues* GetAbilityKeyValues(CDAC_Item_OctarineFragment* self) { using Fn = KeyValues* (*)(CDAC_Item_OctarineFragment*); void** vtbl = *reinterpret_cast<void***>(self); return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self); }
static void* FieldAt(CDAC_Item_OctarineFragment* self, uintptr_t off) { return reinterpret_cast<char*>(self) + off; }
void CDAC_Item_OctarineFragment::LoadSpecialValues()
{
	FUN_002208a0(this);
	if (KeyValues* kv = GetAbilityKeyValues(this)) {
		if (const void* v = LookupSpecial(kv, "cooldown_percentage"))
			FUN_0020f210(FieldAt(this, 0x578), v);
	}
}

// src: RTTI CDAC_Item_VitalityBoosterOld
class CDAC_Item_VitalityBoosterOld;
void FUN_002208a0(CDAC_Item_VitalityBoosterOld* self);
class CDAC_Item_VitalityBoosterOld { public: void LoadSpecialValues(); };
static KeyValues* GetAbilityKeyValues(CDAC_Item_VitalityBoosterOld* self) { using Fn = KeyValues* (*)(CDAC_Item_VitalityBoosterOld*); void** vtbl = *reinterpret_cast<void***>(self); return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self); }
static void* FieldAt(CDAC_Item_VitalityBoosterOld* self, uintptr_t off) { return reinterpret_cast<char*>(self) + off; }
void CDAC_Item_VitalityBoosterOld::LoadSpecialValues()
{
	FUN_002208a0(this);
	if (KeyValues* kv = GetAbilityKeyValues(this)) {
		if (const void* v = LookupSpecial(kv, "health_bonus"))
			FUN_0020f210(FieldAt(this, 0x578), v);
	}
}

// src: RTTI CDAC_Item_Cloak
class CDAC_Item_Cloak;
void FUN_002208a0(CDAC_Item_Cloak* self);
class CDAC_Item_Cloak { public: void LoadSpecialValues(); };
static KeyValues* GetAbilityKeyValues(CDAC_Item_Cloak* self) { using Fn = KeyValues* (*)(CDAC_Item_Cloak*); void** vtbl = *reinterpret_cast<void***>(self); return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self); }
static void* FieldAt(CDAC_Item_Cloak* self, uintptr_t off) { return reinterpret_cast<char*>(self) + off; }
void CDAC_Item_Cloak::LoadSpecialValues()
{
	FUN_002208a0(this);
	if (KeyValues* kv = GetAbilityKeyValues(this)) {
		if (const void* v = LookupSpecial(kv, "bonus_magical_resistance"))
			FUN_0020f210(FieldAt(this, 0x578), v);
	}
}

// src: RTTI CDAC_Item_BladeMailOld
class CDAC_Item_BladeMailOld;
void FUN_002208a0(CDAC_Item_BladeMailOld* self);
class CDAC_Item_BladeMailOld { public: void LoadSpecialValues(); };
static KeyValues* GetAbilityKeyValues(CDAC_Item_BladeMailOld* self) { using Fn = KeyValues* (*)(CDAC_Item_BladeMailOld*); void** vtbl = *reinterpret_cast<void***>(self); return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self); }
static void* FieldAt(CDAC_Item_BladeMailOld* self, uintptr_t off) { return reinterpret_cast<char*>(self) + off; }
void CDAC_Item_BladeMailOld::LoadSpecialValues()
{
	FUN_002208a0(this);
	if (KeyValues* kv = GetAbilityKeyValues(this)) {
		if (const void* v = LookupSpecial(kv, "damage_taken_reflect_percentage"))
			FUN_0020f210(FieldAt(this, 0x578), v);
	}
}

// src: RTTI CDAC_Item_ChainMail_Old
class CDAC_Item_ChainMail_Old;
void FUN_002208a0(CDAC_Item_ChainMail_Old* self);
class CDAC_Item_ChainMail_Old { public: void LoadSpecialValues(); };
static KeyValues* GetAbilityKeyValues(CDAC_Item_ChainMail_Old* self) { using Fn = KeyValues* (*)(CDAC_Item_ChainMail_Old*); void** vtbl = *reinterpret_cast<void***>(self); return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self); }
static void* FieldAt(CDAC_Item_ChainMail_Old* self, uintptr_t off) { return reinterpret_cast<char*>(self) + off; }
void CDAC_Item_ChainMail_Old::LoadSpecialValues()
{
	FUN_002208a0(this);
	if (KeyValues* kv = GetAbilityKeyValues(this)) {
		if (const void* v = LookupSpecial(kv, "bonus_armor"))
			FUN_0020f210(FieldAt(this, 0x578), v);
	}
}

// src: RTTI CDAC_Item_GlovesOfHasteOld
class CDAC_Item_GlovesOfHasteOld;
void FUN_002208a0(CDAC_Item_GlovesOfHasteOld* self);
class CDAC_Item_GlovesOfHasteOld { public: void LoadSpecialValues(); };
static KeyValues* GetAbilityKeyValues(CDAC_Item_GlovesOfHasteOld* self) { using Fn = KeyValues* (*)(CDAC_Item_GlovesOfHasteOld*); void** vtbl = *reinterpret_cast<void***>(self); return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self); }
static void* FieldAt(CDAC_Item_GlovesOfHasteOld* self, uintptr_t off) { return reinterpret_cast<char*>(self) + off; }
void CDAC_Item_GlovesOfHasteOld::LoadSpecialValues()
{
	FUN_002208a0(this);
	if (KeyValues* kv = GetAbilityKeyValues(this)) {
		if (const void* v = LookupSpecial(kv, "attack_speed"))
			FUN_0020f210(FieldAt(this, 0x578), v);
	}
}

// src: RTTI CDAC_Ability_Tombstone_Raise_Zombies_Old
class CDAC_Ability_Tombstone_Raise_Zombies_Old;
void FUN_000c9570(CDAC_Ability_Tombstone_Raise_Zombies_Old* self, void* arg);
class CDAC_Ability_Tombstone_Raise_Zombies_Old { public: void LoadSpecialValues(void* arg); };
static KeyValues* GetAbilityKeyValues(CDAC_Ability_Tombstone_Raise_Zombies_Old* self) { using Fn = KeyValues* (*)(CDAC_Ability_Tombstone_Raise_Zombies_Old*); void** vtbl = *reinterpret_cast<void***>(self); return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self); }
static void* FieldAt(CDAC_Ability_Tombstone_Raise_Zombies_Old* self, uintptr_t off) { return reinterpret_cast<char*>(self) + off; }
void CDAC_Ability_Tombstone_Raise_Zombies_Old::LoadSpecialValues(void* arg)
{
	if (KeyValues* kv = GetAbilityKeyValues(this)) {
		if (const void* v = LookupSpecial(kv, "range"))
			FUN_0020f210(FieldAt(this, 0x538), v);
	}
	FUN_000c9570(this, arg);
}

// src: RTTI CDAC_Item_HypeHarvester
class CDAC_Item_HypeHarvester;
void FUN_002208a0(CDAC_Item_HypeHarvester* self);
class CDAC_Item_HypeHarvester { public: void LoadSpecialValues(); };
static KeyValues* GetAbilityKeyValues(CDAC_Item_HypeHarvester* self) { using Fn = KeyValues* (*)(CDAC_Item_HypeHarvester*); void** vtbl = *reinterpret_cast<void***>(self); return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self); }
static void* FieldAt(CDAC_Item_HypeHarvester* self, uintptr_t off) { return reinterpret_cast<char*>(self) + off; }
void CDAC_Item_HypeHarvester::LoadSpecialValues()
{
	FUN_002208a0(this);
	if (KeyValues* kv = GetAbilityKeyValues(this)) {
		if (const void* v = LookupSpecial(kv, "hype_per_kill"))
			FUN_0020f210(FieldAt(this, 0x578), v);
	}
}

// src: RTTI CDAC_Item_TankBuster
class CDAC_Item_TankBuster;
void FUN_002208a0(CDAC_Item_TankBuster* self);
class CDAC_Item_TankBuster { public: void LoadSpecialValues(); };
static KeyValues* GetAbilityKeyValues(CDAC_Item_TankBuster* self) { using Fn = KeyValues* (*)(CDAC_Item_TankBuster*); void** vtbl = *reinterpret_cast<void***>(self); return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self); }
static void* FieldAt(CDAC_Item_TankBuster* self, uintptr_t off) { return reinterpret_cast<char*>(self) + off; }
void CDAC_Item_TankBuster::LoadSpecialValues()
{
	FUN_002208a0(this);
	if (KeyValues* kv = GetAbilityKeyValues(this)) {
		if (const void* v = LookupSpecial(kv, "max_health_percent_as_damage"))
			FUN_0020f080(FieldAt(this, 0x578), v);
	}
}

// src: RTTI CDAC_Item_AnessixsGift
class CDAC_Item_AnessixsGift;
void FUN_002208a0(CDAC_Item_AnessixsGift* self);
class CDAC_Item_AnessixsGift { public: void LoadSpecialValues(); };
static KeyValues* GetAbilityKeyValues(CDAC_Item_AnessixsGift* self) { using Fn = KeyValues* (*)(CDAC_Item_AnessixsGift*); void** vtbl = *reinterpret_cast<void***>(self); return reinterpret_cast<Fn>(vtbl[0x830 / sizeof(void*)])(self); }
static void* FieldAt(CDAC_Item_AnessixsGift* self, uintptr_t off) { return reinterpret_cast<char*>(self) + off; }
void CDAC_Item_AnessixsGift::LoadSpecialValues()
{
	FUN_002208a0(this);
	if (KeyValues* kv = GetAbilityKeyValues(this)) {
		if (const void* v = LookupSpecial(kv, "add_synergy_on_equip"))
			FUN_0020ede0(FieldAt(this, 0x578), v);
	}
}

