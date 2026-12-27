#pragma once
// ============================================================================================================
// CDAC_Modifier modifier-function handlers (server.dll, build 552): parameter block, result type, schema enums,
// entity-handle lookups and the helpers the handlers share.
// Owner: worker i2 (integration wave 2026-11-28). Worker i3 includes it from the CDAC_Modifier virtual-slot
// sources; append declarations, never change an existing one without re-verifying every source that includes it
// (grep work/src for "dac_modifier_events.h").
// Built from the held drafts work/cal/w215/modifier_events_draft.h + work/cal/w216/modifier_events_draft_ext.h with
// the corrections of work/notes/dac-vtable-and-type-map.md section 2 (CModifierParams +0x00 = ability handle,
// vecKeywords element = EUnitKeyword) and the owner's ruling on guessed names (work/notes/guessed-names.md).
// Game recipe: --toolset 14.29 --profile valve -- /Ob3 /d2OptimizeMagicStatics- /fp:fast
// ============================================================================================================
// src: schema CModifierParams (server.dll schema binding 0x113f170, sizeof 0xb0), schema enums modifierfunction
//      (0x113f750), modifierstate, DACDamageFlag_t, DAMAGE_TYPES; RTTI .?AVCGameEntitySystem@@ / .?AVCDAC_NPC@@;
//      schema CBaseEntity::m_bIsDACNPC (+0x20b); str "EUnitKeyword_%s" (server.dll:0x230640).
// Handler signature (all members; CDAC_Modifier +0xc8 holds one pointer to member per modifierfunction value,
// entry = +0xc8 + 8 * modifierfunction; dispatcher server.dll:0x2a5700):
//     CModifierFunctionResult Handler(const CModifierParams& params);
// rcx = this, rdx = hidden result, r8 = &params. Handlers of MODIFIER_PROPERTY_KEYWORD_CHANGE append to
// params.vecKeywords (the table holds one signature for all functions).

#include <stddef.h>
#include <stdint.h>
#include "../../../include/source2/server_entities.h"
#include "../../../include/source2/dac_modifier.h"

// ---- Entity handle lookups (w184 header with the w193 identity/instance split; with w184's one-step
//      EntityListInstance server.dll 0x340e20 is one register off). The lookup chain is __forceinline: shipped code
//      expands it at every call site. ----
inline const CConcreteEntityListView* GameEntityList()
{
    return reinterpret_cast<const CConcreteEntityListView*>(&g_pGameEntitySystem->m_EntityList);
}

// Entry index in entity-system form: ENT_ENTRY_MASK for an invalid handle (CEntityHandle::GetEntryIndex).
inline int EntitySystemEntryIndex(const CBaseHandle& h)
{
    if (!h.IsValid())
        return CBaseHandle::ENT_ENTRY_MASK;
    return h.m_Index & CBaseHandle::ENT_ENTRY_MASK;
}

// Lookup of a handle in an entity list (512 CEntityIdentity per chunk); the identity must still carry the handle.
// forceinline: expanded at every call site in shipped code (server.dll 0x167970, 0x108190, 0x12a7b0; 0x2526b0 twice)
__forceinline CEntityIdentity* EntityListIdentity(const CConcreteEntityListView* pList, const CBaseHandle& hEnt)
{
    if (hEnt.m_Index > 0xFFFFFFFDu)
        return nullptr;
    int i = EntitySystemEntryIndex(hEnt);
    CEntityIdentity* pChunk = pList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != hEnt.m_Index)
        return nullptr;
    return pIdentity;
}

// forceinline: expanded at every call site in shipped code (server.dll 0x340e20, 0x283a40, 0x1312d0)
__forceinline CBaseEntity* EntityListInstance(const CConcreteEntityListView* pList, const CBaseHandle& hEnt)
{
    CEntityIdentity* pIdentity = EntityListIdentity(pList, hEnt);
    return pIdentity ? pIdentity->m_pInstance : nullptr;
}

// Handle lookup through g_pEntityList (server.dll:0x1298900): modifier handles (CDAC_Modifier m_hParent, m_hCaster)
// and the handles in CModifierParams.
// forceinline: expanded at every call site in shipped code (server.dll 0x12a7b0, 0x144580 twice)
__forceinline CBaseEntity* EntityFromHandle(const CBaseHandle& h)
{
    return EntityListInstance(g_pEntityList, h);
}

// CGameEntitySystem lookup of an entity-system handle (taken by value).
// forceinline: expanded at every call site in shipped code (server.dll 0x167970, 0x108190; 0x2526b0 twice)
__forceinline CBaseEntity* GameEntityInstance(CBaseHandle hEnt)
{
    return EntityListInstance(GameEntityList(), hEnt);
}

// Handle lookup through g_pGameEntitySystem: networked handle -> entity-system handle (entry index, serial number).
// forceinline: expanded at every call site in shipped code (server.dll 0x167970, 0x108190; 0x2526b0 twice)
__forceinline CBaseEntity* GameEntityFromHandle(const CBaseHandle& h)
{
    return GameEntityInstance(CBaseHandle(EntitySystemEntryIndex(h) | ((int)h.GetSerialNumber() << CBaseHandle::NUM_SERIAL_NUM_SHIFT_BITS)));
}

// CBaseEntity::m_bIsDACNPC marks CDAC_NPC instances (schema +0x20b).
// Written as two early returns: shipped code selects the pointer with cmovne where the result is used as a
// value (server.dll 0x357ca0, 0x167970) and branches straight to the failure path where the caller tests it
// (`if (pParent && pParent->IsAlive())`, server.dll 0x34f760, 0x142810); this one form gives both.
// forceinline: expanded at every call site in shipped code (server.dll 0x34f760 twice, 0x357ca0)
__forceinline CDAC_NPC* ToDACNPC(CBaseEntity* pEntity)
{
    if (pEntity == nullptr)
        return nullptr;
    if (pEntity->m_bIsDACNPC)
        return static_cast<CDAC_NPC*>(pEntity);
    return nullptr;
}

// Owner of an ability (CBaseEntity::m_hOwnerEntity) as a DAC unit.
// forceinline: expanded at every call site in shipped code (server.dll 0x167970, 0x108190; 0x2526b0 twice)
__forceinline CDAC_NPC* GetAbilityCaster(const CDAC_Ability* pAbility)
{
    return ToDACNPC(GameEntityFromHandle(pAbility->m_hOwnerEntity));
}

// CDAC_Modifier::m_hParent / m_hCaster / m_hAbility (dac_modifier.h, CHandle<CBaseEntity>).
// forceinline: expanded at every call site in shipped code (server.dll 0x12a7b0, 0x144580 twice)
__forceinline CDAC_NPC* GetModifierParent(const CDAC_Modifier* pModifier)
{
    return ToDACNPC(EntityFromHandle(pModifier->m_hParent));
}

// forceinline: expanded at every call site in shipped code (server.dll 0x144580 twice)
__forceinline CDAC_NPC* GetModifierCaster(const CDAC_Modifier* pModifier)
{
    return ToDACNPC(EntityFromHandle(pModifier->m_hCaster));
}

// Read-once handle lookup through g_pEntityList (same as LookupEntity in work/src/server.dll/include/
// w185_dac_entity_lookup_read.h, which cannot be included next to this header). The handle value is read ONCE into
// a local and the identity's m_EHandle is compared with that local (SDK CBaseEntityList::LookupEntity style). Needed
// where a lookup follows a call: 0x397d80 (parent lookup after FUN_2bfec0) keeps the identity in rax only with this
// form; the split form above gives rcx.
// forceinline: expanded at every call site in shipped code (server.dll 0x162450 twice, 0x397d80 twice)
__forceinline CBaseEntity* LookupEntity(const CBaseHandle& hEnt)
{
    uint32_t nHandle = hEnt.m_Index;
    if (nHandle > 0xFFFFFFFDu)
        return nullptr;
    int i = EntitySystemEntryIndex(hEnt);
    CEntityIdentity* pChunk = g_pEntityList->m_pChunks[i / 512];
    if (!pChunk)
        return nullptr;
    CEntityIdentity* pIdentity = &pChunk[i % 512];
    if (!pIdentity || pIdentity->m_EHandle != nHandle)
        return nullptr;
    return pIdentity->m_pInstance;
}

// forceinline: same expansion as LookupEntity (shipped expands every modifier handle lookup)
__forceinline CDAC_NPC* LookupModifierParent(const CDAC_Modifier* pModifier)
{
    return ToDACNPC(LookupEntity(pModifier->m_hParent));
}

// forceinline: same expansion as LookupEntity (shipped expands every modifier handle lookup)
__forceinline CDAC_NPC* LookupModifierCaster(const CDAC_Modifier* pModifier)
{
    return ToDACNPC(LookupEntity(pModifier->m_hCaster));
}

// The ability of a modifier (CDAC_Modifier::m_hAbility, +0x5c) as CDAC_Ability: dynamic_cast behind a null test
// (same as GetModifierAbility in work/src/server.dll/include/w189_dac_modifier_calls_w184.h).
// src: RTTI .?AVCDAC_Ability@@ / .?AVCBaseEntity@@ (__RTDynamicCast type descriptors)
// forceinline: expanded at every call site in shipped code (server.dll 0x0e35f0, 0x1689b0 twice), like the lookups it uses.
__forceinline CDAC_Ability* GetModifierAbility(const CDAC_Modifier* pModifier)
{
    CBaseEntity* pEntity = EntityFromHandle(pModifier->m_hAbility);
    if (!pEntity)
        return nullptr;
    return dynamic_cast<CDAC_Ability*>(pEntity);
}

// Read-once variant: two m_hAbility lookups around a dynamic_cast keep the shipped handle register only with the
// read-once lookup (server.dll 0x162450, 0x1689b0).
// forceinline: expanded at every call site in shipped code (server.dll 0x162450 twice, 0x1689b0 twice)
__forceinline CDAC_Ability* LookupModifierAbility(const CDAC_Modifier* pModifier)
{
    CBaseEntity* pEntity = LookupEntity(pModifier->m_hAbility);
    if (!pEntity)
        return nullptr;
    return dynamic_cast<CDAC_Ability*>(pEntity);
}

// ---- schema enum modifierfunction (server.dll 0x113f750; values verbatim from work/schemas/server.dll.json) ----
// src: schema enum modifierfunction
enum modifierfunction {
    MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE = 0,
    MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE_TARGET = 1,
    MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE_PROC = 2,
    MODIFIER_PROPERTY_PREATTACK_BONUS_DAMAGE_POST_CRIT = 3,
    MODIFIER_PROPERTY_BASEATTACK_BONUSDAMAGE = 4,
    MODIFIER_PROPERTY_PROCATTACK_BONUS_DAMAGE_PHYSICAL = 5,
    MODIFIER_PROPERTY_PROCATTACK_BONUS_DAMAGE_MAGICAL = 6,
    MODIFIER_PROPERTY_PROCATTACK_BONUS_DAMAGE_PURE = 7,
    MODIFIER_PROPERTY_PROCATTACK_FEEDBACK = 8,
    MODIFIER_PROPERTY_OVERRIDE_ATTACK_DAMAGE = 9,
    MODIFIER_PROPERTY_PRE_ATTACK = 10,
    MODIFIER_PROPERTY_INVISIBILITY_LEVEL = 11,
    MODIFIER_PROPERTY_INVISIBILITY_ATTACK_BEHAVIOR_EXCEPTION = 12,
    MODIFIER_PROPERTY_PERSISTENT_INVISIBILITY = 13,
    MODIFIER_PROPERTY_MOVESPEED_BONUS_CONSTANT = 14,
    MODIFIER_PROPERTY_MOVESPEED_BASE_OVERRIDE = 15,
    MODIFIER_PROPERTY_MOVESPEED_BONUS_PERCENTAGE = 16,
    MODIFIER_PROPERTY_MOVESPEED_BONUS_PERCENTAGE_UNIQUE = 17,
    MODIFIER_PROPERTY_MOVESPEED_BONUS_PERCENTAGE_UNIQUE_2 = 18,
    MODIFIER_PROPERTY_MOVESPEED_BONUS_UNIQUE = 19,
    MODIFIER_PROPERTY_MOVESPEED_BONUS_UNIQUE_2 = 20,
    MODIFIER_PROPERTY_MOVESPEED_BONUS_CONSTANT_UNIQUE = 21,
    MODIFIER_PROPERTY_MOVESPEED_BONUS_CONSTANT_UNIQUE_2 = 22,
    MODIFIER_PROPERTY_MOVESPEED_ABSOLUTE = 23,
    MODIFIER_PROPERTY_MOVESPEED_ABSOLUTE_MIN = 24,
    MODIFIER_PROPERTY_MOVESPEED_ABSOLUTE_MAX = 25,
    MODIFIER_PROPERTY_IGNORE_MOVESPEED_LIMIT = 26,
    MODIFIER_PROPERTY_MOVESPEED_LIMIT = 27,
    MODIFIER_PROPERTY_ATTACKSPEED_BASE_OVERRIDE = 28,
    MODIFIER_PROPERTY_FIXED_ATTACK_RATE = 29,
    MODIFIER_PROPERTY_ATTACKSPEED_BONUS_CONSTANT = 30,
    MODIFIER_PROPERTY_COOLDOWN_REDUCTION_CONSTANT = 31,
    MODIFIER_PROPERTY_BASE_ATTACK_TIME_CONSTANT = 32,
    MODIFIER_PROPERTY_ATTACK_POINT_CONSTANT = 33,
    MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE = 34,
    MODIFIER_PROPERTY_DAMAGEOUTGOING_PERCENTAGE_ILLUSION = 35,
    MODIFIER_PROPERTY_TOTALDAMAGEOUTGOING_PERCENTAGE = 36,
    MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE = 37,
    MODIFIER_PROPERTY_SPELL_AMPLIFY_PERCENTAGE_UNIQUE = 38,
    MODIFIER_PROPERTY_HP_REGEN_AMPLIFY_PERCENTAGE_SOURCE = 39,
    MODIFIER_PROPERTY_HP_REGEN_AMPLIFY_PERCENTAGE = 40,
    MODIFIER_PROPERTY_MP_REGEN_AMPLIFY_PERCENTAGE = 41,
    MODIFIER_PROPERTY_MP_RESTORE_AMPLIFY_PERCENTAGE = 42,
    MODIFIER_PROPERTY_MP_FROM_DAMAGE_INCOMING_AMPLIFY_PERCENTAGE = 43,
    MODIFIER_PROPERTY_MP_FROM_DAMAGE_OUTGOING_AMPLIFY_PERCENTAGE = 44,
    MODIFIER_PROPERTY_BASEDAMAGEOUTGOING_PERCENTAGE = 45,
    MODIFIER_PROPERTY_BASEDAMAGEOUTGOING_PERCENTAGE_UNIQUE = 46,
    MODIFIER_PROPERTY_INCOMING_DAMAGE_PERCENTAGE = 47,
    MODIFIER_PROPERTY_INCOMING_PHYSICAL_DAMAGE_PERCENTAGE = 48,
    MODIFIER_PROPERTY_INCOMING_PHYSICAL_DAMAGE_CONSTANT = 49,
    MODIFIER_PROPERTY_INCOMING_SPELL_DAMAGE_CONSTANT = 50,
    MODIFIER_PROPERTY_EVASION_CONSTANT = 51,
    MODIFIER_PROPERTY_NEGATIVE_EVASION_CONSTANT = 52,
    MODIFIER_PROPERTY_STATUS_RESISTANCE = 53,
    MODIFIER_PROPERTY_STATUS_RESISTANCE_STACKING = 54,
    MODIFIER_PROPERTY_STATUS_RESISTANCE_CASTER = 55,
    MODIFIER_PROPERTY_AVOID_DAMAGE = 56,
    MODIFIER_PROPERTY_AVOID_SPELL = 57,
    MODIFIER_PROPERTY_MISS_PERCENTAGE = 58,
    MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS = 59,
    MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS_UNIQUE = 60,
    MODIFIER_PROPERTY_PHYSICAL_ARMOR_BONUS_UNIQUE_ACTIVE = 61,
    MODIFIER_PROPERTY_IGNORE_PHYSICAL_ARMOR = 62,
    MODIFIER_PROPERTY_MAGICAL_RESISTANCE_DIRECT_MODIFICATION = 63,
    MODIFIER_PROPERTY_MAGICAL_RESISTANCE_BONUS = 64,
    MODIFIER_PROPERTY_MAGICAL_RESISTANCE_DECREPIFY_UNIQUE = 65,
    MODIFIER_PROPERTY_BASE_MANA_REGEN = 66,
    MODIFIER_PROPERTY_MANA_REGEN_CONSTANT = 67,
    MODIFIER_PROPERTY_MANA_REGEN_CONSTANT_UNIQUE = 68,
    MODIFIER_PROPERTY_MANA_REGEN_TOTAL_PERCENTAGE = 69,
    MODIFIER_PROPERTY_HEALTH_REGEN_CONSTANT = 70,
    MODIFIER_PROPERTY_HEALTH_REGEN_PERCENTAGE = 71,
    MODIFIER_PROPERTY_HEALTH_REGEN_PERCENTAGE_UNIQUE = 72,
    MODIFIER_PROPERTY_HEALTH_BONUS = 73,
    MODIFIER_PROPERTY_MANA_BONUS = 74,
    MODIFIER_PROPERTY_EXTRA_STRENGTH_BONUS = 75,
    MODIFIER_PROPERTY_EXTRA_HEALTH_BONUS = 76,
    MODIFIER_PROPERTY_EXTRA_MANA_BONUS = 77,
    MODIFIER_PROPERTY_EXTRA_HEALTH_PERCENTAGE = 78,
    MODIFIER_PROPERTY_STATS_STRENGTH_BONUS = 79,
    MODIFIER_PROPERTY_STATS_AGILITY_BONUS = 80,
    MODIFIER_PROPERTY_STATS_INTELLECT_BONUS = 81,
    MODIFIER_PROPERTY_CAST_RANGE_BONUS = 82,
    MODIFIER_PROPERTY_CAST_RANGE_BONUS_TARGET = 83,
    MODIFIER_PROPERTY_CAST_RANGE_BONUS_STACKING = 84,
    MODIFIER_PROPERTY_ATTACK_RANGE_BASE_OVERRIDE = 85,
    MODIFIER_PROPERTY_ATTACK_RANGE_BONUS = 86,
    MODIFIER_PROPERTY_ATTACK_RANGE_BONUS_UNIQUE = 87,
    MODIFIER_PROPERTY_ATTACK_RANGE_BONUS_PERCENTAGE = 88,
    MODIFIER_PROPERTY_MAX_ATTACK_RANGE = 89,
    MODIFIER_PROPERTY_PROJECTILE_SPEED_BONUS = 90,
    MODIFIER_PROPERTY_PROJECTILE_NAME = 91,
    MODIFIER_PROPERTY_REINCARNATION = 92,
    MODIFIER_PROPERTY_RESPAWNTIME = 93,
    MODIFIER_PROPERTY_RESPAWNTIME_PERCENTAGE = 94,
    MODIFIER_PROPERTY_RESPAWNTIME_STACKING = 95,
    MODIFIER_PROPERTY_COOLDOWN_PERCENTAGE = 96,
    MODIFIER_PROPERTY_COOLDOWN_PERCENTAGE_STACKING = 97,
    MODIFIER_PROPERTY_CASTTIME_PERCENTAGE = 98,
    MODIFIER_PROPERTY_MANACOST_PERCENTAGE = 99,
    MODIFIER_PROPERTY_MANACOST_PERCENTAGE_STACKING = 100,
    MODIFIER_PROPERTY_DEATHGOLDCOST = 101,
    MODIFIER_PROPERTY_EXP_RATE_BOOST = 102,
    MODIFIER_PROPERTY_PREATTACK_CRITICALSTRIKE = 103,
    MODIFIER_PROPERTY_PREATTACK_TARGET_CRITICALSTRIKE = 104,
    MODIFIER_PROPERTY_MAGICAL_CONSTANT_BLOCK = 105,
    MODIFIER_PROPERTY_PHYSICAL_CONSTANT_BLOCK = 106,
    MODIFIER_PROPERTY_PHYSICAL_CONSTANT_BLOCK_SPECIAL = 107,
    MODIFIER_PROPERTY_TOTAL_CONSTANT_BLOCK_UNAVOIDABLE_PRE_ARMOR = 108,
    MODIFIER_PROPERTY_TOTAL_CONSTANT_BLOCK = 109,
    MODIFIER_PROPERTY_OVERRIDE_ANIMATION = 110,
    MODIFIER_PROPERTY_OVERRIDE_ANIMATION_WEIGHT = 111,
    MODIFIER_PROPERTY_OVERRIDE_ANIMATION_RATE = 112,
    MODIFIER_PROPERTY_ABSORB_SPELL = 113,
    MODIFIER_PROPERTY_REFLECT_SPELL = 114,
    MODIFIER_PROPERTY_DISABLE_AUTOATTACK = 115,
    MODIFIER_PROPERTY_BONUS_DAY_VISION = 116,
    MODIFIER_PROPERTY_BONUS_NIGHT_VISION = 117,
    MODIFIER_PROPERTY_BONUS_NIGHT_VISION_UNIQUE = 118,
    MODIFIER_PROPERTY_BONUS_VISION_PERCENTAGE = 119,
    MODIFIER_PROPERTY_FIXED_DAY_VISION = 120,
    MODIFIER_PROPERTY_FIXED_NIGHT_VISION = 121,
    MODIFIER_PROPERTY_MIN_HEALTH = 122,
    MODIFIER_PROPERTY_ABSOLUTE_NO_DAMAGE_PHYSICAL = 123,
    MODIFIER_PROPERTY_ABSOLUTE_NO_DAMAGE_MAGICAL = 124,
    MODIFIER_PROPERTY_ABSOLUTE_NO_DAMAGE_PURE = 125,
    MODIFIER_PROPERTY_IS_ILLUSION = 126,
    MODIFIER_PROPERTY_ILLUSION_LABEL = 127,
    MODIFIER_PROPERTY_SUPER_ILLUSION = 128,
    MODIFIER_PROPERTY_SUPER_ILLUSION_WITH_ULTIMATE = 129,
    MODIFIER_PROPERTY_TURN_RATE_PERCENTAGE = 130,
    MODIFIER_PROPERTY_TURN_RATE_OVERRIDE = 131,
    MODIFIER_PROPERTY_DISABLE_HEALING = 132,
    MODIFIER_PROPERTY_ALWAYS_ALLOW_ATTACK = 133,
    MODIFIER_PROPERTY_OVERRIDE_ATTACK_MAGICAL = 134,
    MODIFIER_PROPERTY_UNIT_STATS_NEEDS_REFRESH = 135,
    MODIFIER_PROPERTY_BOUNTY_CREEP_MULTIPLIER = 136,
    MODIFIER_PROPERTY_BOUNTY_OTHER_MULTIPLIER = 137,
    MODIFIER_PROPERTY_UNIT_DISALLOW_UPGRADING = 138,
    MODIFIER_PROPERTY_DODGE_PROJECTILE = 139,
    MODIFIER_PROPERTY_TOTAL_HEALING_PERCENTAGE_BONUS = 140,
    MODIFIER_PROPERTY_MANA_REDUCTION_AMPLIFY_PERCENTAGE = 141,
    MODIFIER_PROPERTY_MANA_GENERATED_BY_OUTGOING_ATTACKS_PERCENTAGE = 142,
    MODIFIER_PROPERTY_HYPE_GENERATION_PERCENTAGE = 143,
    MODIFIER_EVENT_ON_SPELL_TARGET_READY = 144,
    MODIFIER_EVENT_ON_ATTACK_RECORD = 145,
    MODIFIER_EVENT_ON_ATTACK_START = 146,
    MODIFIER_EVENT_ON_ATTACK = 147,
    MODIFIER_EVENT_ON_ATTACK_LANDED = 148,
    MODIFIER_EVENT_ON_ATTACK_FAIL = 149,
    MODIFIER_EVENT_ON_ATTACK_ALLIED = 150,
    MODIFIER_EVENT_ON_PROJECTILE_DODGE = 151,
    MODIFIER_EVENT_ON_ORDER = 152,
    MODIFIER_EVENT_ON_UNIT_MOVED = 153,
    MODIFIER_EVENT_ON_ABILITY_START = 154,
    MODIFIER_EVENT_ON_ABILITY_EXECUTED = 155,
    MODIFIER_EVENT_ON_ABILITY_FULLY_CAST = 156,
    MODIFIER_EVENT_ON_BREAK_INVISIBILITY = 157,
    MODIFIER_EVENT_ON_ABILITY_END_CHANNEL = 158,
    MODIFIER_EVENT_ON_PROCESS_UPGRADE = 159,
    MODIFIER_EVENT_ON_REFRESH = 160,
    MODIFIER_EVENT_ON_TAKEDAMAGE = 161,
    MODIFIER_EVENT_ON_STATE_CHANGED = 162,
    MODIFIER_EVENT_ON_ORB_EFFECT = 163,
    MODIFIER_EVENT_ON_PROCESS_CLEAVE = 164,
    MODIFIER_EVENT_ON_DAMAGE_CALCULATED = 165,
    MODIFIER_EVENT_ON_ATTACKED = 166,
    MODIFIER_EVENT_ON_DEATH = 167,
    MODIFIER_EVENT_ON_RESPAWN = 168,
    MODIFIER_EVENT_ON_SPENT_MANA = 169,
    MODIFIER_EVENT_ON_TELEPORTING = 170,
    MODIFIER_EVENT_ON_TELEPORTED = 171,
    MODIFIER_EVENT_ON_SET_LOCATION = 172,
    MODIFIER_EVENT_ON_HEALTH_GAINED = 173,
    MODIFIER_EVENT_ON_MANA_GAINED = 174,
    MODIFIER_EVENT_ON_MANA_GAINED_WHEN_DAMAGED = 175,
    MODIFIER_EVENT_ON_MANA_GAINED_WHEN_DEALING_DAMAGE = 176,
    MODIFIER_EVENT_ON_TAKEDAMAGE_KILLCREDIT = 177,
    MODIFIER_EVENT_ON_HERO_KILLED = 178,
    MODIFIER_EVENT_ON_HEAL_RECEIVED = 179,
    MODIFIER_EVENT_ON_BUILDING_KILLED = 180,
    MODIFIER_EVENT_ON_MODEL_CHANGED = 181,
    MODIFIER_EVENT_ON_MODIFIER_ADDED = 182,
    MODIFIER_EVENT_ON_DELTA_SLAM_UNIT_HIT = 183,
    MODIFIER_EVENT_ON_DELTA_SLAM_FINISHED = 184,
    MODIFIER_EVENT_ON_ASSASSIN_LANDED = 185,
    MODIFIER_EVENT_ON_RESURRECTION = 186,
    MODIFIER_PROPERTY_TOOLTIP = 187,
    MODIFIER_PROPERTY_MODEL_CHANGE = 188,
    MODIFIER_PROPERTY_MODEL_SCALE = 189,
    MODIFIER_PROPERTY_IS_SCEPTER = 190,
    MODIFIER_PROPERTY_TRANSLATE_ACTIVITY_MODIFIERS = 191,
    MODIFIER_PROPERTY_TRANSLATE_ATTACK_SOUND = 192,
    MODIFIER_PROPERTY_LIFETIME_FRACTION = 193,
    MODIFIER_PROPERTY_PROVIDES_FOW_POSITION = 194,
    MODIFIER_PROPERTY_SPELLS_REQUIRE_HP = 195,
    MODIFIER_PROPERTY_FORCE_DRAW_MINIMAP = 196,
    MODIFIER_PROPERTY_DISABLE_TURNING = 197,
    MODIFIER_PROPERTY_IGNORE_CAST_ANGLE = 198,
    MODIFIER_PROPERTY_CHANGE_ABILITY_VALUE = 199,
    MODIFIER_PROPERTY_ABILITY_LAYOUT = 200,
    MODIFIER_EVENT_ON_DOMINATED = 201,
    MODIFIER_PROPERTY_TEMPEST_DOUBLE = 202,
    MODIFIER_PROPERTY_PRESERVE_PARTICLES_ON_MODEL_CHANGE = 203,
    MODIFIER_EVENT_ON_ATTACK_FINISHED = 204,
    MODIFIER_PROPERTY_IGNORE_COOLDOWN = 205,
    MODIFIER_PROPERTY_CAN_ATTACK_TREES = 206,
    MODIFIER_PROPERTY_VISUAL_Z_DELTA = 207,
    MODIFIER_PROPERTY_INCOMING_DAMAGE_ILLUSION = 208,
    MODIFIER_PROPERTY_DONT_GIVE_VISION_OF_ATTACKER = 209,
    MODIFIER_PROPERTY_TOOLTIP2 = 210,
    MODIFIER_EVENT_ON_ATTACK_RECORD_DESTROY = 211,
    MODIFIER_EVENT_ON_PROJECTILE_OBSTRUCTION_HIT = 212,
    MODIFIER_PROPERTY_SUPPRESS_TELEPORT = 213,
    MODIFIER_PROPERTY_FORCE_ATTACK_TARGET = 214,
    MODIFIER_PROPERTY_MODIFY_MOTION = 215,
    MODIFIER_EVENT_ON_COMBAT_START = 216,
    MODIFIER_EVENT_ON_COMBAT_PROVISIONALLY_END = 217,
    MODIFIER_EVENT_ON_COMBAT_END = 218,
    MODIFIER_EVENT_ON_UNIT_SUMMONED = 219,
    MODIFIER_EVENT_ON_BEFORE_TAKING_DAMAGE = 220,
    MODIFIER_EVENT_ON_TAKEDAMAGE_ALWAYS = 221,
    MODIFIER_EVENT_ON_EVADE = 222,
    MODIFIER_PROPERTY_BEST_TARGET = 223,
    MODIFIER_PROPERTY_KEYWORD_CHANGE = 224,
    MODIFIER_EVENT_ON_VALIDATE_TARGET_REPORT_INVALID = 225,
    MODIFIER_EVENT_ON_EXCESS_DAMAGE = 226,
    MODIFIER_EVENT_ON_ABILITY_PRE_CAST = 227,
    MODIFIER_PROPERTY_COOLDOWN_TICKDOWN_MULTIPLIER = 228,
    MODIFIER_PROPERTY_MP_GAIN_FROM_ABILITY = 229,
    MODIFIER_PROPERTY_BONUS_MAX_MP_GAIN_FROM_ATTACK = 230,
    MODIFIER_EVENT_ON_HEALTH_REGENED = 231,
    MODIFIER_PROPERTY_PREATTACK_CRITICALSTRIKE_FLAT = 232,
    MODIFIER_PROPERTY_POST_TARGET_SELECT_OVERRIDE = 233,
    MODIFIER_EVENT_ON_UNDERLORD_POWER_CHANGED = 234,
    MODIFIER_PROPERTY_ALWAYS_BONUS_DAMAGE_PURE = 235,
    MODIFIER_PROPERTY_BONUS_BURN_DAMAGE_PERCENTAGE = 236,
    MODIFIER_PROPERTY_BYPASSES_HEALING_RESTRICTIONS = 237,
    MODIFIER_PROPERTY_HOLDS_CELL_ON_DEATH = 238,
    MODIFIER_FUNCTION_LAST = 239,
    MODIFIER_FUNCTION_INVALID = 255,
};

// ---- schema enum modifierstate (bit numbers of CDAC_NPC::m_nUnitState64, server_entities.h; e.g. 0x34f850 tests
//      bit 26 MODIFIER_STATE_PASSIVES_DISABLED, its OnCreated 0x34f340 bit 39 MODIFIER_STATE_DEMON_DISABLED) ----
// src: schema enum modifierstate
enum modifierstate {
    MODIFIER_STATE_ROOTED = 0,
    MODIFIER_STATE_DISARMED = 1,
    MODIFIER_STATE_ATTACK_IMMUNE = 2,
    MODIFIER_STATE_SILENCED = 3,
    MODIFIER_STATE_MUTED = 4,
    MODIFIER_STATE_STUNNED = 5,
    MODIFIER_STATE_HEXED = 6,
    MODIFIER_STATE_INVISIBLE = 7,
    MODIFIER_STATE_INVULNERABLE = 8,
    MODIFIER_STATE_MAGIC_IMMUNE = 9,
    MODIFIER_STATE_PROVIDES_VISION = 10,
    MODIFIER_STATE_NIGHTMARED = 11,
    MODIFIER_STATE_BLOCK_DISABLED = 12,
    MODIFIER_STATE_EVADE_DISABLED = 13,
    MODIFIER_STATE_UNSELECTABLE = 14,
    MODIFIER_STATE_CANNOT_TARGET_ENEMIES = 15,
    MODIFIER_STATE_CANNOT_MISS = 16,
    MODIFIER_STATE_SPECIALLY_DENIABLE = 17,
    MODIFIER_STATE_FROZEN = 18,
    MODIFIER_STATE_COMMAND_RESTRICTED = 19,
    MODIFIER_STATE_NOT_ON_MINIMAP = 20,
    MODIFIER_STATE_LOW_ATTACK_PRIORITY = 21,
    MODIFIER_STATE_FLYING = 22,
    MODIFIER_STATE_NO_UNIT_COLLISION = 23,
    MODIFIER_STATE_NO_TEAM_MOVE_TO = 24,
    MODIFIER_STATE_NO_TEAM_SELECT = 25,
    MODIFIER_STATE_PASSIVES_DISABLED = 26,
    MODIFIER_STATE_DOMINATED = 27,
    MODIFIER_STATE_BLIND = 28,
    MODIFIER_STATE_OUT_OF_GAME = 29,
    MODIFIER_STATE_FAKE_ALLY = 30,
    MODIFIER_STATE_FLYING_FOR_PATHING_PURPOSES_ONLY = 31,
    MODIFIER_STATE_TRUESIGHT_IMMUNE = 32,
    MODIFIER_STATE_UNTARGETABLE = 33,
    MODIFIER_STATE_IGNORING_MOVE_AND_ATTACK_ORDERS = 34,
    MODIFIER_STATE_ALLOW_PATHING_TROUGH_TREES = 35,
    MODIFIER_STATE_NOT_ON_MINIMAP_FOR_ENEMIES = 36,
    MODIFIER_STATE_UNSLOWABLE = 37,
    MODIFIER_STATE_TETHERED = 38,
    MODIFIER_STATE_DEMON_DISABLED = 39,
    MODIFIER_STATE_DEMON_DISABLED_IMMUNITY = 40,
    MODIFIER_STATE_PREVENT_ROUND_END = 41,
    MODIFIER_STATE_NO_ROUND_DAMAGE = 42,
    MODIFIER_STATE_ON_FIRE = 43,
    MODIFIER_STATE_NO_PATHFINDING_CELL_RESERVATION = 44,
    MODIFIER_STATE_NO_HEALTH_BAR = 45,
    MODIFIER_STATE_NO_HYPE_DRAIN = 46,
    MODIFIER_STATE_PREVENT_TEAM_WIPE = 47,
    MODIFIER_STATE_LAST = 48,
};

// ---- schema enum DACDamageFlag_t (bits of CModifierParams::nDamageflags) ----
// src: schema enum DACDamageFlag_t
enum DACDamageFlag_t {
    DAC_DAMAGE_FLAG_NONE = 0x0,
    DAC_DAMAGE_FLAG_IGNORES_MAGIC_ARMOR = 0x1,
    DAC_DAMAGE_FLAG_IGNORES_PHYSICAL_ARMOR = 0x2,
    DAC_DAMAGE_FLAG_BYPASSES_INVULNERABILITY = 0x4,
    DAC_DAMAGE_FLAG_BYPASSES_BLOCK = 0x8,
    DAC_DAMAGE_FLAG_REFLECTION = 0x10,
    DAC_DAMAGE_FLAG_HPLOSS = 0x20,
    DAC_DAMAGE_FLAG_NON_LETHAL = 0x80,
    DAC_DAMAGE_FLAG_NO_DAMAGE_MULTIPLIERS = 0x200,
    DAC_DAMAGE_FLAG_NO_SPELL_AMPLIFICATION = 0x400,
    DAC_DAMAGE_FLAG_NO_SPELL_LIFESTEAL = 0x1000,
    DAC_DAMAGE_FLAG_PROPERTY_FIRE = 0x2000,
    DAC_DAMAGE_FLAG_NO_MANA_GAIN = 0x4000,
    DAC_DAMAGE_FLAG_CANNOT_DEFER = 0x8000,
    DAC_DAMAGE_FLAG_NO_MANA_GAIN_DEFENDER = 0x10000,
};

// ---- schema enum DAMAGE_TYPES (values verbatim from work/schemas/server.dll.json) ----
// src: schema enum DAMAGE_TYPES
enum DAMAGE_TYPES {
    DAMAGE_TYPE_NONE = 0,
    DAMAGE_TYPE_PHYSICAL = 1,
    DAMAGE_TYPE_MAGICAL = 2,
    DAMAGE_TYPE_PURE = 4,
    DAMAGE_TYPE_HP_REMOVAL = 8,
    DAMAGE_TYPE_ALL = 7,
};

// ---- Unit keyword: protobuf enum EUnitKeyword of dac_gamemessages.proto (values verbatim from the generated
//      work/protos/gen/dac_gamemessages.pb.h, including the proto's own spelling "EUnitKEyword_MegaWarrior").
//      Written with the fixed type `: int` (the generated enum's underlying type; compatible with the opaque
//      `enum EUnitKeyword : int;` of w202_dac_talent.h). Do not include the generated .pb.h in the same TU.
//      Handler evidence for the element type of CModifierParams::vecKeywords: CDAC_Modifier_Morphling_Champion
//      (server.dll 0x17b390) appends 50 = EUnitKeyword_Champion, CDAC_Modifier_Anessix_EnthrallSpawn (0x34f610)
//      appends 2 = EUnitKeyword_Demon. ----
// src: protobuf enum EUnitKeyword (dac_gamemessages.proto); str "EUnitKeyword_%s" (server.dll:0x230640 builds the
//      enumerator name from a keyword string and returns its value)
// The enum itself comes from the generated header (work/protos/gen): every unit that includes this header is compiled
// with the protobuf include paths `/Iwork/protos/gen /Iwork/vendor/protobuf-3.5.1/src`.
#include "dac_gamemessages.pb.h"

// ---- schema class CModifierParams (sizeof 0xb0). Types from the schema type ids: 0x0a float, 0x0c bool,
//      0x06 int32, 0x04 int16 (iRecord; same id as CDAC_Modifier::m_iAuraSearchTeam), 0x38 Activity,
//      0x2d CHandle, 0x0d Vector. Class key: schema-registered C-prefixed class (Valve convention), the same key
//      as the verified handler symbols (`AEBVCModifierParams@@`); no RTTI exists to say otherwise.
//      Inline constructor in server.dll:0x2bfd50 (stack block, dispatcher 0x2a5700): -1 into the four handles and
//      +0x00, -1 into nActivity, members zeroed one by one (default member initializers, not a memset).
//      The initialisers below are exactly the members that constructor stores (server.dll:0x2b0ab3..0x2b0b22 and
//      mac552 0x56c522..0x56c5d2 store the same set); the others are left uninitialised by the shipped code. ----
// src: schema CModifierParams
class CModifierParams {
public:
    CHandle<CDAC_Ability> hAbility;    // +0x00 guess: name. Not in the schema; type from the inline ctor (stores -1 as for
                                       //        every handle) and two handler uses: server.dll 0x14e710 looks it up and
                                       //        compares the ability name "sven_gods_strength", 0x352190 calls
                                       //        CDAC_Ability::IsPassive on it (work/notes/dac-vtable-and-type-map.md 2.2)
    float fDamage = 0.0f;                     // +0x04
    float fOriginalDamage = 0.0f;             // +0x08
    int32_t nActivity = -1;                 // +0x0c (schema type Activity; ctor stores -1 = ACT_INVALID)
    bool bTooltip = false;                     // +0x10
    bool bIsKillingBlow;               // +0x11
    int32_t nTooltipParam = 0;             // +0x14
    bool bIgnoreInvis = false;                 // +0x18
    bool bNoCooldown = false;                  // +0x19
    bool bIgnoreArmor;                 // +0x1a
    bool bReincarnate = false;                 // +0x1b
    bool bDoNotConsume = false;                // +0x1c
    float fDistance = 0.0f;                   // +0x20
    float fGain;                       // +0x24
    float fAttackTimeRemaining;        // +0x28
    int32_t m_nIssuerPlayerIndex;      // +0x2c
    CBaseHandle inflictor;             // +0x30
    int32_t nDamageType;               // +0x34
    int32_t nDamageflags = 0;              // +0x38
    int32_t nDamageCategory = 0;           // +0x3c
    int32_t iFailType;                 // +0x40
    int16_t iRecord;                   // +0x44 (schema type id 0x04 = int16; index into CDAC_AttackRecordManager::m_AttackRecords)
    int32_t nCost = 0;                     // +0x48
    int32_t nOrdertype = 0;                // +0x4c
    Vector vOldLoc;                    // +0x50
    Vector vNewLoc;                    // +0x5c
    bool bCraniumBasherTested = false;         // +0x68
    bool bMKBTested = false;                   // +0x69
    bool bHeartRegenApplied = false;           // +0x6a
    bool bDiffusalApplied = false;             // +0x6b
    bool bChainLightningConsidered = false;    // +0x6c
    bool bSuppressDamage = false;              // +0x6d
    bool bRangedAttack = false;                // +0x6e
    bool bProcessProcs;                // +0x6f
    bool bProjectileIsFromIllusion = false;    // +0x70
    int32_t nPlayerids_stick = 0;          // +0x74
    int32_t nPreviousPower;            // +0x78
    int32_t nCurrentPower;             // +0x7c
    CUtlVector<EUnitKeyword> vecKeywords; // +0x80 schema field (no type id); element type: guess EUnitKeyword (see the enum:
                                          //        handlers append EUnitKeyword_Champion / _Demon and keywords parsed by
                                          //        FUN_230640); the shipped AddToTail is the 4-byte instantiation
                                          //        server.dll:0x9bbd0 (ICF-shared with CUtlVector<unsigned int>)
    CBaseHandle hattacker;             // +0x98
    CBaseHandle htarget;               // +0x9c
    CBaseHandle hunit;                 // +0xa0
    // Schema sizeof is 0xb0: the 12 bytes after hunit are neither schema fields nor initialised by the inline ctor,
    // and no handler reads them; nothing is declared there (no code copies or allocates a CModifierParams here).
};
static_assert(offsetof(CModifierParams, fDamage) == 0x04, "fDamage");
static_assert(offsetof(CModifierParams, inflictor) == 0x30, "inflictor");
static_assert(offsetof(CModifierParams, iRecord) == 0x44, "iRecord");
static_assert(offsetof(CModifierParams, vOldLoc) == 0x50, "vOldLoc");
static_assert(offsetof(CModifierParams, bProjectileIsFromIllusion) == 0x70, "bProjectileIsFromIllusion");
static_assert(offsetof(CModifierParams, vecKeywords) == 0x80, "vecKeywords");
static_assert(offsetof(CModifierParams, hattacker) == 0x98, "hattacker");
static_assert(offsetof(CModifierParams, hunit) == 0xa0, "hunit");

// ---- Result of a modifier-function handler (16 bytes).
// guess: name CModifierFunctionResult (owner ruling 2026-11-28: guessed names allowed). No RTTI (no vtable), not
//        schema-registered, no string in server.dll / client.dll / host.dll / engine2 / vscript / schemasystem /
//        tier0 (work/notes/dac-vtable-and-type-map.md 2.1). The name follows the neighbouring real names (schema enum
//        modifierfunction, schema class CModifierParams). Class key `struct`: the held drafts were verified with it
//        (mangling letter U); members are public, it is a plain value type.
// Layout from 480 producers and ~160 consumer sites (w196): +0 tag (1 = number, 2 = string), +4 float, +8 string
// pointer (nullptr for numbers). Built only through the two converting constructors (`return 0.0f;`,
// `return "sound";`): consumers add/max lane +4 for properties, TRANSLATE_ATTACK_SOUND / PROJECTILE_NAME read +8.
struct CModifierFunctionResult {
    int32_t m_nType;          // +0x00 guess: 1 = float value, 2 = string
    float m_flValue;          // +0x04 guess: numeric result
    const char* m_pszValue;   // +0x08 guess: string result (TRANSLATE_ATTACK_SOUND, PROJECTILE_NAME)
    CModifierFunctionResult(float flValue) : m_nType(1), m_flValue(flValue), m_pszValue(nullptr) {}
    CModifierFunctionResult(const char* pszValue) : m_nType(2), m_flValue(0.0f), m_pszValue(pszValue) {}
};
static_assert(sizeof(CModifierFunctionResult) == 16, "CModifierFunctionResult size");

// ---- CUtlVector::Find / Remove / FindAndRemove: public SDK tier1/utlvector.h members that the shared
//      work/include/source2/tier1/utlvector.h does not declare yet (REQUEST to its owner in
//      work/notes/shared-header-changes.md). Free-function form until the shared class gains the members;
//      `UtlVectorFind(v, x)` then becomes `v.Find(x)` with the same body. ----
// src: public SDK CUtlVector<T,A>::Find (server.dll 0x2345f0, 0x34e030 expand it inline)
template <class T, class A>
inline int UtlVectorFind(const CUtlVector<T, A>& vec, const T& src)
{
    for (int i = 0; i < vec.Count(); ++i) {
        if (vec[i] == src)
            return i;
    }
    return -1;
}

// src: public SDK CUtlVector<T,A>::Remove (destruct, shift left, shrink; server.dll 0x1386c0 expands it inline)
template <class T, class A>
inline void UtlVectorRemove(CUtlVector<T, A>& vec, int elem)
{
    Destruct(&vec.Element(elem));
    vec.ShiftElementsLeft(elem);
    --vec.m_Size;
}

// src: public SDK CUtlVector<T,A>::FindAndRemove
template <class T, class A>
inline bool UtlVectorFindAndRemove(CUtlVector<T, A>& vec, const T& src)
{
    int elem = UtlVectorFind(vec, src);
    if (elem != -1) {
        UtlVectorRemove(vec, elem);
        return true;
    }
    return false;
}

// ---- Modifier-state test on a unit.
// guess: inline CDAC_NPC accessor taking the state (cf. Dota CDOTA_BaseNPC state queries) that the shared
//        server_entities.h does not declare. Shipped code tests the state as a materialised bool (`shr rax,N; test
//        al,1`, server.dll 0x34f850 bit 26; `shr rax,0x27; and al,1` in 0x34f340), the shape of an inline accessor;
//        a direct `x & (1 << N)` in the handler compiles to `bt`. ----
// src: schema CDAC_NPC::m_nUnitState64 (+0x450), schema enum modifierstate
inline bool HasModifierState(const CDAC_NPC* pUnit, modifierstate eState)
{
    return (pUnit->m_nUnitState64 & (1LL << eState)) != 0;
}

// ---- vstdlib random helpers used by the handlers ----
// src: imp vstdlib.dll!RandomInt / RandomFloat (exported unmangled, so C linkage; cf. include/w192_dac_kv_modifier.h)
extern "C" __declspec(dllimport) int RandomInt(int iMinVal, int iMaxVal);
extern "C" __declspec(dllimport) float RandomFloat(float flMinVal, float flMaxVal);

// guess: percentage roll helper (Dota exposes the same as the Lua global RollPercentage). Shipped code reads the chance
//        before the RandomInt call (server.dll 0x121320 keeps it in ebx across the call), i.e. it is an argument
//        evaluated ahead of the call; `RandomInt(1, 100) <= m_nChance` written inline loads it after the call.
inline bool RollPercentage(int nChance)
{
    return RandomInt(1, 100) <= nChance;
}

// ---- Per-level synergy value lookup (form of w215's 0x347730 draft): no value for an empty list; the index is the
//      synergy level - 1 clamped to the last entry, a negative index reads the first entry. ----
// guess: inline helper of the synergy modifiers (expanded in every per-level handler, e.g. server.dll 0x333ed0)
inline int32_t GetSynergyLevelValue(const CUtlVector<int32_t>& vecValues, int32_t nLevel)
{
    int32_t nIndex = nLevel - 1;
    if (vecValues.Count() == 0)
        return 0;
    nIndex = (nIndex < vecValues.Count() - 1) ? nIndex : (vecValues.Count() - 1);
    if (nIndex < 0)
        return vecValues[0];
    return vecValues[nIndex];
}

// Float per-level values (same lookup; 0.0f for an empty list; server.dll 0x340100 reads "tick_rate" with it).
// guess: inline helper of the synergy modifiers, as the int form above
inline float GetSynergyLevelValue(const CUtlVector<float>& vecValues, int32_t nLevel)
{
    int32_t nIndex = nLevel - 1;
    if (vecValues.Count() == 0)
        return 0.0f;
    nIndex = (nIndex < vecValues.Count() - 1) ? nIndex : (vecValues.Count() - 1);
    if (nIndex < 0)
        return vecValues[0];
    return vecValues[nIndex];
}

// ---- Open callees shared by several handlers (names unknown) ----
// server.dll:0x2b1cd0: CDAC_NPC test (reads the unit's modifier manager, +0x440); returns bool.
bool FUN_2b1cd0(CDAC_NPC* pUnit);
// server.dll:0x2bce50 (72 B + chunks): unit update called on a CDAC_NPC (checks m_iHealth > 0 first).
void FUN_2bce50(CDAC_NPC* pUnit);
// server.dll:0x2b65f0: deals flDamage from pAttacker to pVictim for pAbility (the three ints' names are unknown;
// same declaration as work/src/server.dll/include/w189_dac_modifier_decls.h).
void FUN_2b65f0(CDAC_NPC* pAttacker, CDAC_NPC* pVictim, CDAC_Ability* pAbility, float flDamage, int nArg4, int nArg5, int nArg6);
// server.dll:0x2b6880 (guess: name): heals pUnit by flAmount for pAbility (the two bools' names are unknown; same declaration as
// work/src/server.dll/include/w185_dac_modifier_heal.h).
// Third parameter is a CBaseEntity* (guess: name pInflictor): mac552 server 0x56dbf0 (str "Heal >10k! Unit %d, healer %d, ...")
// reads its entity identity for a handle and converts it with dynamic_cast<CDAC_Ability*> from CBaseEntity (helper
// 0x350310); lifesteal handlers pass the attacked unit, heal ticks pass the ability.
void DAC_HealUnit(CDAC_NPC* pUnit, float flAmount, CBaseEntity* pInflictor, bool bArg4, bool bArg5, CDAC_NPC* pHealer);
// server.dll:0x2bfec0 (205 B + chunks): finds the named talent of the unit's player through CDACGameRules (team byte
// +0x23f selects the player); null when the unit is null or the player does not have it (w192). The result is a
// CDAC_Talent (server.dll:0x394c00 reads its KeyValues at +0x58; class in work/include/source2/server_dac_talent.h).
class CDAC_Talent;
CDAC_Talent* FUN_2bfec0(CDAC_NPC* pUnit, const char* pszTalentName);

// src: Source SDK public/mathlib/mathlib.h fpmin / fpmax (float clamps compile to minss/maxss only in this form)
inline float fpmin(float a, float b) { return (a < b) ? a : b; }
inline float fpmax(float a, float b) { return (a > b) ? a : b; }
