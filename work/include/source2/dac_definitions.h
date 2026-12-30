#pragma once
// DAC game definition records (scripts/*.vdacdefs), as returned by the IDACGameManager finders (server_gamemodes.h).
// src: RTTI in host.dll (.?AVIDACGameDefinition@@, .?AUDACUnitDef@@, .?AUDACItemDef@@, .?AUDAC_SynergyData_t@@, ...);
//      layouts from the host.dll constructors and KV3 loaders, which name the key next to the member each one fills
//      (work/notes/dac-definition-loader-keys.md). Member names are the KV3 key names in Valve member style.
// The records are created by host.dll only; game code holds const pointers. Structs marked "leading members" are not
// complete: never allocate, copy or take sizeof of them.

#include <stddef.h>
#include <stdint.h>

#include "tier1/utlvector.h"
#include "tier1/utlstring.h"

struct KeyValues3;

// RTTI .?AVIDACGameDefinition@@ (host.dll); one slot: the deleting destructor.
class IDACGameDefinition {
public:
    virtual ~IDACGameDefinition();
    void RebindReferences() {} // guess: name (no-op base; overridden by DACItemDef, DACPuzzleDef, DAC_WaveData_t, DAC_BotPersonality_t)
};

// ---- DACUnitDef (RTTI .?AUDACUnitDef@@ : IDACGameDefinition, host.dll vtable 0x33cc78; sizeof 0x2f8 from the
//      allocation at host.dll:0x1c9941; constructor host.dll:0x1dce50; operator= host.dll:0x1dab70;
//      loader host.dll:0x1b1470 + chunk 0x1b1540). Complete layout through +0x2f8. ----
struct DACUnitDef : public IDACGameDefinition {
    // 4-byte RGBA color element (Color() zeroes the 32-bit word; host.dll:0x1e3600)
    struct HypeBarColor_t {
        uint8_t r, g, b, a;
        HypeBarColor_t() { *reinterpret_cast<int32_t*>(this) = 0; }
    };
    int32_t m_nID;                              // +0x008 key "id" hash 0x18be5e5f (host.dll:0x1b14d9); CDAC_NPC::m_nUnitID is the lookup key
    CUtlString m_strName;                       // +0x010 guess: name; the definition's own key name (loader's name argument, host.dll:0x1b14a4)
    int32_t m_nDraftTier;                       // +0x018 key "draftTier"
    int32_t m_nGoldCost;                        // +0x01c key "goldCost"
    CUtlString m_strDisplayName;                // +0x020 key "displayName"
    CUtlString m_strDotaUnitName;               // +0x028 key "dota_unit_name"
    CUtlString m_strTextureName;                // +0x030 key "texturename"
    CUtlVector<CUtlString> m_vecModel;          // +0x038 key "model" (string or per-level array, host.dll:0x1b1190)
    CUtlString m_strProjectileModel;            // +0x050 key "projectile_model"
    int32_t m_nProjectileSpeed;                 // +0x058 key "projectile_speed" (default 800)
    CUtlString m_strSoundSet;                   // +0x060 key "soundSet"
    CUtlVector<float> m_vecModelScale;          // +0x068 key "model_scale" (number or per-level array, host.dll:0x1b1020)
    float m_flModelScaleRandom;                 // +0x080 key "model_scale_random"
    bool m_bScaleOnlyBaseModel;                 // +0x084 key "scaleOnlyBaseModel"
    CUtlVectorFixed<int32_t, 4> m_vecKeywords;  // +0x088 key "keywords": the parsed "EUnitKeyword_%s" entries (host.dll:0x1b19a3)
    int32_t m_nBonusKeyword;                    // +0x09c key "bonus_keyword"
    CUtlVector<int32_t> m_vecHealth;            // +0x0a0 key "health" (per level)
    CUtlVector<int32_t> m_vecHealthRegen;       // +0x0b8 key "healthRegen"
    CUtlVector<int32_t> m_vecArmor;             // +0x0d0 key "armor"
    CUtlVector<int32_t> m_vecMagicResist;       // +0x0e8 key "magicResist"
    CUtlVector<int32_t> m_vecDamageMin;         // +0x100 key "damageMin"
    CUtlVector<int32_t> m_vecDamageMax;         // +0x118 key "damageMax"
    CUtlVector<float> m_vecManaRegen;           // +0x130 key "manaRegen"
    int32_t m_nAttackRange;                     // +0x148 key "attackRange"
    int32_t m_nMoveSpeed;                       // +0x14c key "movespeed"
    CUtlVector<float> m_vecAttackRate;          // +0x150 key "attackRate"
    CUtlVector<float> m_vecAttackAnimationPoint; // +0x168 key "attackAnimationPoint"
    CUtlVector<int32_t> m_vecMaxMana;           // +0x180 key "maxmana"
    int32_t m_nPowerLevel;                      // +0x198 key "powerLevel"
    CUtlVector<const char*> m_vecAbilities;      // +0x1a0 key "abilities" (8-byte pointer elements; host.dll:0x1dab70 calls CUtlVector<const char*>::operator= 0x1bc5c0)
    CUtlVector<const char*> m_vecExtraAbilities; // +0x1b8 key "extra_abilities"
    CUtlVector<const char*> m_vecPrecache;       // +0x1d0 key "precache"; "death_effect" and "ambient_effect" are appended too
    CUtlVector<const char*> m_vecHintWords;      // +0x1e8 key "hintWords"
    bool m_bDisableMovement;                    // +0x200 key "disable_movement"
    bool m_bDisableAttack;                      // +0x201 key "disable_attack"
    bool m_bDisableItems;                       // +0x202 key "disable_items"
    bool m_bNeutralCreep;                       // +0x203 key "neutral_creep"
    bool m_bIgnoreForRoundEnd;                  // +0x204 key "ignoreForRoundEnd"
    bool m_bIsBarricade;                        // +0x205 key "isBarricade"
    bool m_bIsPlaceable;                        // +0x206 key "isPlaceable"
    bool m_bIsUnderlord;                        // +0x207 key "isUnderlord"
    bool m_bIncreasesKillCounts;                // +0x208 key "increases_kill_counts"
    bool m_bDisableOutline;                     // +0x209 key "disable_outline"
    bool m_bUseConstantAnimationLayer;          // +0x20a key "useConstantAnimationLayer"
    CUtlVector<int32_t> m_vecPreventManaItems;  // +0x210 key "prevent_mana_items"
    CUtlVector<int32_t> m_vecHealthBarOffset;   // +0x228 key "healthBarOffset"
    bool m_bIgnoreMoveSpeedLimit;               // +0x240 key "ignore_ms_limit"
    int32_t m_nGlobalMeterEntity;               // +0x244 key "globalMeterEntity"
    CUtlString m_strAssassinModifier;           // +0x248 key "assassin_modifier" (default "modifier_assassin_leap")
    CUtlString m_strBaseClass;                  // +0x250 key "baseclass" (default "dac_npc")
    CUtlString m_strDeathModifier;              // +0x258 key "death_modifier"
    CUtlString m_strDeathEffect;                // +0x260 key "death_effect"
    CUtlString m_strAmbientEffect;              // +0x268 key "ambient_effect"
    int32_t m_nUnitCapCost;                     // +0x270 key "unitCapCost"
    int32_t m_nPlayerDamageOverride;            // +0x274 key "player_dmg_override" (default -1)
    bool m_bAIPassiveAbility;                   // +0x278 key "aiPassiveAbility"
    bool m_bAIIsMelee;                          // +0x279 key "aiIsMelee" (default: attackRange == 1)
    bool m_bAIAura;                             // +0x27a key "aiAura"
    CUtlVector<HypeBarColor_t> m_vecHypeBarBaseColor;  // +0x280 key "hypeBarBaseColor" (host.dll:0x1b30de)
    CUtlVector<HypeBarColor_t> m_vecHypeBarLightColor; // +0x298 key "hypeBarLightColor" (host.dll:0x1b33b9)
    CUtlVector<HypeBarColor_t> m_vecHypeBarDarkColor;  // +0x2b0 key "hypeBarDarkColor" (host.dll:0x1b3249)
    uint32_t m_unHypeBarColorStart;             // +0x2c8 key "hypeBarColorStart" (host.dll:0x1b303a)
    uint32_t m_unHypeBarColorEnd;               // +0x2cc key "hypeBarColorEnd" (host.dll:0x1b308c)
    // Nested "legendary" sub-object parsed at host.dll:0x1b35c5..0x1b37e3 (also required for SIB order in operator= 0x1dab70)
    struct Legendary_t {
        float m_flBonus;                        // +0x00 (+0x2d0) key "bonus" (host.dll:0x1b3617)
        int32_t m_nUnit;                        // +0x04 (+0x2d4) key "unit" (host.dll:0x1b3646)
        int32_t m_eSynergy;                     // +0x08 (+0x2d8) key "synergy" (host.dll:0x1b367e)
        CUtlString m_strDescription;            // +0x10 (+0x2e0) key "description" (host.dll:0x1b36e1)
        CUtlString m_strTitle;                  // +0x18 (+0x2e8) key "title" (host.dll:0x1b36b0)
    } m_Legendary;
    KeyValues3* m_pBeautifulCorner;             // +0x2f0 key "beautiful_corner"; the member found in the KV3 table is stored itself (host.dll:0x1b1cb0)

    DACUnitDef& operator=(const DACUnitDef& other); // src: host.dll:0x1dab70 (2442 B, 5 chunks)
};
static_assert(offsetof(DACUnitDef, m_vecHypeBarBaseColor) == 0x280, "DACUnitDef::m_vecHypeBarBaseColor");
static_assert(offsetof(DACUnitDef, m_unHypeBarColorStart) == 0x2c8, "DACUnitDef::m_unHypeBarColorStart");
static_assert(offsetof(DACUnitDef, m_Legendary) == 0x2d0, "DACUnitDef::m_Legendary");
static_assert(offsetof(DACUnitDef, m_pBeautifulCorner) == 0x2f0, "DACUnitDef::m_pBeautifulCorner");
static_assert(sizeof(DACUnitDef) == 0x2f8, "DACUnitDef size");
static_assert(offsetof(DACUnitDef, m_strName) == 0x10, "DACUnitDef::m_strName");
static_assert(offsetof(DACUnitDef, m_nGoldCost) == 0x1c, "DACUnitDef::m_nGoldCost");
static_assert(offsetof(DACUnitDef, m_strDotaUnitName) == 0x28, "DACUnitDef::m_strDotaUnitName");
static_assert(offsetof(DACUnitDef, m_vecModelScale) == 0x68, "DACUnitDef::m_vecModelScale");
static_assert(offsetof(DACUnitDef, m_vecKeywords) == 0x88, "DACUnitDef::m_vecKeywords");
static_assert(offsetof(DACUnitDef, m_nBonusKeyword) == 0x9c, "DACUnitDef::m_nBonusKeyword");
static_assert(offsetof(DACUnitDef, m_nAttackRange) == 0x148, "DACUnitDef::m_nAttackRange");
static_assert(offsetof(DACUnitDef, m_nPowerLevel) == 0x198, "DACUnitDef::m_nPowerLevel");
static_assert(offsetof(DACUnitDef, m_bDisableMovement) == 0x200, "DACUnitDef::m_bDisableMovement");
static_assert(offsetof(DACUnitDef, m_bIsUnderlord) == 0x207, "DACUnitDef::m_bIsUnderlord");
static_assert(offsetof(DACUnitDef, m_vecHealthBarOffset) == 0x228, "DACUnitDef::m_vecHealthBarOffset");
static_assert(offsetof(DACUnitDef, m_strAssassinModifier) == 0x248, "DACUnitDef::m_strAssassinModifier");
static_assert(offsetof(DACUnitDef, m_bAIAura) == 0x27a, "DACUnitDef::m_bAIAura");

// ---- DACTutorialDef_State (RTTI .?AUDACTutorialDef_State@@ : IDACGameDefinition). Leading members only, so the struct is
//      NOT complete: never allocate, copy or take sizeof of it. src: client.dll:0x1668e0 reads the KV3 member
//      "transitionEvents" from +0x10. guess: names (as in DACItemDef) ----
struct DACTutorialDef_State : public IDACGameDefinition {
    const char* m_pszName;  // src: str - client.dll:0x16779d passes this pointer to "State name: %s"
    KeyValues3* m_pKVData;  // +0x10
};
static_assert(offsetof(DACTutorialDef_State, m_pszName) == 0x08, "DACTutorialDef_State::m_pszName");
static_assert(offsetof(DACTutorialDef_State, m_pKVData) == 0x10, "DACTutorialDef_State::m_pKVData");

// ---- DAC_SynergyData_t (RTTI .?AUDAC_SynergyData_t@@ : IDACGameDefinition, host.dll vtable 0x33cc68; sizeof 0x1c8
//      from the deleting destructor host.dll:0x1dd250, operator= host.dll:0x1da6b0, and synergies.vdacdefs loader
//      host.dll:0x1b78f0). Complete layout through +0x1c8. ----
struct DAC_SynergyData_t : public IDACGameDefinition {
    int32_t m_nSynergyID;                // +0x08 guess: name; zeroed by the constructor, DAC_AbilityData_t keeps its id here
    int32_t m_eType;                     // +0x0c key "type", parsed with "ESynergyType_%s" (host.dll:0x1b7a2f)
    CUtlVector<int32_t> m_vecUnitCount;  // +0x10 key "levels" / "unitcount", one element appended per level
    int32_t m_nLevelCount;               // +0x28 guess: name; incremented after each parsed level (host.dll:0x1b7d4e)
    bool m_bAppliesToItems;              // +0x2c key "appliesToItems"
    bool m_bAppliesToUntargetableUnits;  // +0x2d key "applies_to_untargetable_units"
    KeyValues3* m_pKeyValues;            // +0x30 guess: name; the loader's KV3 argument (first store, host.dll:0x1b7910);
                                         //       the server Synergy OnCreated family reads per-level values from it
    CUtlString m_strKeywordName;         // +0x38 guess: class name used by keywordname (client.dll:0x21c0f7)
    CUtlVector<bool> m_vecAffectsAllAlliedUnits;                         // +0x040 key "affects_all_allied_units"
    CUtlVector<bool> m_vecAffectsAllAlliedSummonsOfKeywordAndAlliedHeroes; // +0x058 key "affects_all_allied_summons_of_keyword_and_allied_heroes"
    CUtlVector<bool> m_vecAffectsAllAlliesWithKeywordAndAllSummons;      // +0x070 key "affects_all_allies_with_keyword_and_all_summons"
    CUtlVector<bool> m_vecAffectsAllEnemyUnits;                          // +0x088 key "affects_all_enemy_units"
    CUtlVector<bool> m_vecAffectsAllAlliesWithKeyword;                   // +0x0a0 key "affects_all_allies_with_keyword"
    CUtlVector<bool> m_vecAffectsAllEnemiesWithKeyword;                  // +0x0b8 key "affects_all_enemies_with_keyword"
    CUtlVector<bool> m_vecAffectsRandomAllyWithKeyword;                  // +0x0d0 key "affects_random_ally_with_keyword"
    CUtlVector<bool> m_vecAffectsRandomAlly;                             // +0x0e8 key "affects_random_ally"
    CUtlVector<bool> m_vecAffectsRandomEnemy;                            // +0x100 key "affects_random_enemy"
    CUtlVector<int32_t> m_vecRandomCount;                                // +0x118 key "random_count"
    CUtlVector<bool> m_vecSynergiesAffectAllAllies;                      // +0x130 key "synergies_affect_all_allies"
    CUtlVector<int32_t> m_vecClampSynergiesToLevel;                      // +0x148 key "clamp_synergies_to_level"
    CUtlVector<uint32_t> m_vecLevelIDs;                                  // +0x160 key "id" (per-level IDs)
    CUtlVector<CUtlString> m_vecModifierNames;                           // +0x178 key "modifier_name"
    uint32_t m_unColor;                                                  // +0x190 key "color"
    CUtlVector<CUtlString> m_vecBaseModifiers;                           // +0x198 key "base_modifiers"
    CUtlVector<const char*> m_vecPrecache;                               // +0x1b0 key "precache"

    DAC_SynergyData_t& operator=(const DAC_SynergyData_t& other); // src: host.dll:0x1da6b0 (863 B, 2 chunks)
};
static_assert(offsetof(DAC_SynergyData_t, m_eType) == 0x0c, "DAC_SynergyData_t::m_eType");
static_assert(offsetof(DAC_SynergyData_t, m_vecUnitCount) == 0x10, "DAC_SynergyData_t::m_vecUnitCount");
static_assert(offsetof(DAC_SynergyData_t, m_nLevelCount) == 0x28, "DAC_SynergyData_t::m_nLevelCount");
static_assert(offsetof(DAC_SynergyData_t, m_bAppliesToUntargetableUnits) == 0x2d, "DAC_SynergyData_t::m_bAppliesToUntargetableUnits");
static_assert(offsetof(DAC_SynergyData_t, m_pKeyValues) == 0x30, "DAC_SynergyData_t::m_pKeyValues");
static_assert(offsetof(DAC_SynergyData_t, m_strKeywordName) == 0x38, "DAC_SynergyData_t::m_strKeywordName");
static_assert(offsetof(DAC_SynergyData_t, m_vecLevelIDs) == 0x160, "DAC_SynergyData_t::m_vecLevelIDs");
static_assert(offsetof(DAC_SynergyData_t, m_unColor) == 0x190, "DAC_SynergyData_t::m_unColor");
static_assert(offsetof(DAC_SynergyData_t, m_vecPrecache) == 0x1b0, "DAC_SynergyData_t::m_vecPrecache");
static_assert(sizeof(DAC_SynergyData_t) == 0x1c8, "DAC_SynergyData_t size");

// ---- DACItemDef (RTTI .?AUDACItemDef@@ : IDACGameDefinition, host.dll vtable 0x33cc08, deleting destructor
//      host.dll:0x1deeb0; loader host.dll:0x1b5d60 + chunk 0x1b5dda). Leading members only (+0x08..+0x30): the two
//      8-byte members at +0x38 / +0x40 have no key in the loader, so nothing after them is declared. Known further
//      offsets (work/notes/dac-definition-loader-keys.md): +0x48 bool "stealable", +0x50 KeyValues3* (the loader's
//      KV3 argument), +0x58.. per-level vectors, +0xe8 "tier", +0xf0.. flag bools. Strings are stored as the
//      pointers KeyValues3 returns, not as CUtlString. ----
// Strong 32-bit item ID (default-initialized to 0; src: host.dll:0x1dc9b8 inline DACItemDef ctor).
struct DACItemID_t {
    int32_t m_Value;
    DACItemID_t() : m_Value(0) {}
    explicit DACItemID_t(int32_t v) : m_Value(v) {}
    operator int32_t() const { return m_Value; }
};
static_assert(sizeof(DACItemID_t) == 4, "DACItemID_t size");

// src: protobuf enum EUnitKeyword (dac_gamemessages.proto); the shipped copy moves 4-byte elements (host.dll:0x1db620)
enum EUnitKeyword : int;

struct DACItemDef : public IDACGameDefinition {
    DACItemID_t m_nID;             // +0x08 key "id" hash 0x18be5e5f (host.dll:0x1b5dbd); CDAC_Item keeps it at +0x538
    int32_t m_eType;               // +0x0c key "type", parsed with "EDACItemType_%s"; -1 when missing (host.dll:0x1b6c41)
    const char* m_pszName;         // +0x10 guess: name; the definition's own key name (host.dll:0x1b5d89)
    const char* m_pszDisplayName;  // +0x18 key "displayName"
    const char* m_pszDescription;  // +0x20 key "description"
    const char* m_pszIcon;         // +0x28 key "icon"
    const char* m_pszUnitName;     // +0x30 key "unitName"
    // Members below (xp4, 2026-11-29): constructor host.dll:0x1dc9b8 (inline at the allocation of 0x140 bytes), the
    // loader's keys (work/notes/dac-definition-loader-keys.md) and the destructor host.dll:0x1deef0. Names are the KV3
    // keys in member spelling (guess: spelling); element types of the per-level vectors as the loader reads them.
    // src: assert text "!pItemDef->m_pUnitDef" (server.dll:0xdfcb28, CDACPlayerState::OnItemRemoved 0x3296a3 tests this
    //      pointer); compared with CDACUnitState::m_pUnitDef at server.dll:0x329584. The unit named by "unitName".
    const DACUnitDef* m_pUnitDef;  // +0x38 zeroed by the constructor
    // guess: names from the items.vdacdefs keys "unitCount" / "supportUnitCount" (the 8 bytes are zeroed together by
    //        the constructor; CDACPlayerState::OnItemRemoved removes at most this many placed units, 32-bit read at
    //        server.dll:0x32955e). The second int has no reader studied yet.
    int32_t m_nUnitCount;          // +0x40
    int32_t m_nSupportUnitCount;   // +0x44
    bool m_bStealable;             // +0x48 key "stealable" (constructor: true)
    KeyValues3* m_pKVData;         // +0x50 str "pItemDef->m_pKVData" (assert in CDACPlayerState::IterateGlobalItems, server.dll:0x3317bd); the loader's KV3 argument (server.dll:0x220c60 returns it)
    CUtlVector<int32_t> m_vecHealthBonus;        // +0x58 key "health_bonus"; int or float as the loader reads them (host.dll:0x1b5dda calls the float reader 0x1b1020 for "cooldown_percentage" only)
    CUtlVector<int32_t> m_vecAttackDamage;       // +0x70 key "attack_damage"
    CUtlVector<int32_t> m_vecAttackRange;        // +0x88 key "attack_range"
    CUtlVector<int32_t> m_vecBonusArmor;         // +0xa0 key "bonus_armor"
    CUtlVector<int32_t> m_vecAttackSpeed;        // +0xb8 key "attack_speed"
    CUtlVector<float> m_vecCooldownPercentage;   // +0xd0 key "cooldown_percentage"
    int32_t m_nTier;               // +0xe8 key "tier"
    int32_t m_nMaxAllowed;         // +0xec key "max_allowed" (constructor: -1)
    bool m_bCombinable;            // +0xf0 key "combinable" (constructor: true)
    bool m_bRequiresAbility;       // +0xf1 key "requires_ability"
    bool m_bMeleeOnly;             // +0xf2 key "melee_only"
    bool m_bRangedOnly;            // +0xf3 key "ranged_only"
    bool m_bDropsOnDeath;          // +0xf4 key "drops_on_death"; read by CDACGameRules::CheckQueueDropItemsFromRoundLoss (server.dll:0x1c367d)
    bool m_bHighlander;            // +0xf5 key "highlander"
    bool m_bAISkip;                // +0xf6 key "aiSkip"
    bool m_bAIRequiresAbility;     // +0xf7 key "aiRequiresAbility"
    bool m_bAIRequiresPassive;     // +0xf8 key "aiRequiresPassive"
    bool m_bAIIsMelee;             // +0xf9 key "aiIsMelee"
    bool m_bAIHasSynergyKeyword;   // +0xfa set when "aiSynergyKeyword" is present
    bool m_bAIRequiresLowHealth;   // +0xfb key "aiRequiresLowHealth"
    bool m_bAIPrefAttackSpeed;     // +0xfc key "aiPrefAttackSpeed"
    bool m_bAIPrefAttackDPS;       // +0xfd key "aiPrefAttackDPS"
    bool m_bAIAura;                // +0xfe key "aiAura"
    float m_flAITierOffset;        // +0x100 key "aiTierOffset"
    int32_t m_nStartingCharges;    // +0x104 key "starting_charges"
    int32_t m_nAISynergyKeyword;   // +0x108 key "aiSynergyKeyword", an EUnitKeyword
    CUtlVector<EUnitKeyword> m_vecHighlightKeywords; // +0x110 key "highlight_keywords", EUnitKeyword values (read by client.dll:0x16aa60); own element type: host.dll:0x1d9ae0 calls a separate operator= (0x1db620)
    CUtlVector<const char*> m_vecPrecache;      // +0x128 key "precache" (host.dll:0x1dc9b8 / 0x1deef0; sizeof 0x140)

    DACItemDef& operator=(const DACItemDef& other); // src: host.dll:0x1d9ae0 (899 B)
    void RebindReferences();                        // src: str "DACItemDef::RebindReferences", assert dac_gamedefinitions.cpp:956 (inlined in host.dll:0x1c39c0)

    // src: host.dll:0x1dc9b8 (inlined in CDACBalanceCollection<DACItemDef>::ParseSet 0x1dc930)
    DACItemDef()
        : m_eType(-1),
          m_pUnitDef(nullptr),
          m_nUnitCount(0),
          m_nSupportUnitCount(0),
          m_bStealable(true),
          m_pKVData(nullptr),
          m_nTier(0),
          m_nMaxAllowed(-1),
          m_bCombinable(true),
          m_bRequiresAbility(false),
          m_bMeleeOnly(false),
          m_bRangedOnly(false),
          m_bDropsOnDeath(false),
          m_bHighlander(false),
          m_bAISkip(false),
          m_bAIRequiresAbility(false),
          m_bAIRequiresPassive(false),
          m_bAIIsMelee(false),
          m_bAIHasSynergyKeyword(false),
          m_bAIRequiresLowHealth(false),
          m_bAIPrefAttackSpeed(false),
          m_bAIPrefAttackDPS(false),
          m_bAIAura(false),
          m_flAITierOffset(0.0f),
          m_nStartingCharges(0) {}
};
static_assert(offsetof(DACItemDef, m_eType) == 0x0c, "DACItemDef::m_eType");
static_assert(offsetof(DACItemDef, m_pszUnitName) == 0x30, "DACItemDef::m_pszUnitName");
static_assert(offsetof(DACItemDef, m_pKVData) == 0x50, "DACItemDef::m_pKVData");
static_assert(offsetof(DACItemDef, m_nTier) == 0xe8, "DACItemDef::m_nTier");
static_assert(offsetof(DACItemDef, m_vecHighlightKeywords) == 0x110, "DACItemDef::m_vecHighlightKeywords");
static_assert(offsetof(DACItemDef, m_vecPrecache) == 0x128, "DACItemDef::m_vecPrecache");
static_assert(offsetof(DACItemDef, m_bDropsOnDeath) == 0xf4, "DACItemDef::m_bDropsOnDeath");
static_assert(sizeof(DACItemDef) == 0x140, "DACItemDef size");

// ---- UnderlordBuild_t (RTTI .?AUUnderlordBuild_t@@ : IDACGameDefinition, host.dll; 0x28 bytes). ----
struct UnderlordBuildTalent_t { // guess: name; element of the talent list
    int32_t m_nUnk00;       // +0x00 not read yet
    int32_t m_nItemDefIndex; // +0x04 the item definition of the talent (client.dll:0x1d69a9)
};
struct UnderlordBuild_t : public IDACGameDefinition {
    uint64_t m_nUnk08;                               // +0x08 guess: the build's id
    CUtlVector<UnderlordBuildTalent_t> m_vecTalents; // +0x10
};
static_assert(sizeof(UnderlordBuild_t) == 0x28, "UnderlordBuild_t size");

// ---- DAC_WaveData_t (RTTI .?AUDAC_WaveData_t@@ : IDACGameDefinition, host.dll; sizeof 0x80; loader host.dll:0x1b8d30,
//      operator= host.dll:0x1daa10; str "DAC_WaveData_t::RebindReferences", "waveUnit.pUnitDef"). Complete layout. ----
// Element of the "units" vector. guess: name (str "waveUnit.pUnitDef"); src: loader host.dll:0x1b8f53..0x1b8fc2,
// InsertMultipleBefore host.dll:0x1e3740 (zero-initializes pUnitDef at +0x10).
struct DAC_WaveUnit_t {
    const char* m_pszUnitName;             // +0x00 key "unit" guess: name
    int32_t m_nPosX;                       // +0x08 guess: name
    int32_t m_nPosY;                       // +0x0c guess: name
    const DACUnitDef* pUnitDef = nullptr;  // +0x10
};
static_assert(sizeof(DAC_WaveUnit_t) == 0x18, "DAC_WaveUnit_t size");
struct DAC_WaveData_t : public IDACGameDefinition {
    const char* m_pszName;                 // +0x08 guess: name; the definition's own key name (host.dll:0x1b8d5c)
    int32_t m_nRound;                      // +0x10 key "round" (host.dll:0x1b8d7a)
    CUtlString m_strDisplayName;           // +0x18 key "displayName"
    CUtlString m_strVsImageName;           // +0x20 key "vsImageName"
    CUtlString m_strIntroSoundEvent;       // +0x28 key "introSoundEvent"
    KeyValues3* m_pKeyValues;              // +0x30 guess: name; the loader's KV3 argument (first store, host.dll:0x1b8d3d)
    CUtlVector<DAC_WaveUnit_t> m_vecUnits; // +0x38 key "units" (count +0x38, allocation +0x48 / +0x4c: host.dll:0x1b8e8b..0x1b8eb0)
    CUtlVectorFixed<int32_t, 5> m_vecRewardTiers;        // +0x50 key "rewardTiers" (host.dll:0x1b8fec)
    CUtlVectorFixed<int32_t, 5> m_vecRewardTiersClassic; // +0x68 key "rewardTiers_classic" (host.dll:0x1b9164)

    DAC_WaveData_t& operator=(const DAC_WaveData_t& other); // src: host.dll:0x1daa10 (345 B, 7 chunks)
    void RebindReferences();                                // src: str "DAC_WaveData_t::RebindReferences", assert dac_gamedefinitions.cpp:1235 (inlined in host.dll:0x1c39c0)
};
static_assert(offsetof(DAC_WaveData_t, m_nRound) == 0x10, "DAC_WaveData_t::m_nRound");
static_assert(offsetof(DAC_WaveData_t, m_pKeyValues) == 0x30, "DAC_WaveData_t::m_pKeyValues");
static_assert(offsetof(DAC_WaveData_t, m_vecUnits) == 0x38, "DAC_WaveData_t::m_vecUnits");
static_assert(offsetof(DAC_WaveData_t, m_vecRewardTiers) == 0x50, "DAC_WaveData_t::m_vecRewardTiers");
static_assert(offsetof(DAC_WaveData_t, m_vecRewardTiersClassic) == 0x68, "DAC_WaveData_t::m_vecRewardTiersClassic");
static_assert(sizeof(DAC_WaveData_t) == 0x80, "DAC_WaveData_t size");
